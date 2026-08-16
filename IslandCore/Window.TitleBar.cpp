#include "pch.h"
#include "Window.h"

using winrt::IslandCore::implementation::Window;

void Window::UpdateExtendsContentIntoTitleBar()
{
    TryInitializeCaptionButtons();
    UpdateCaptionButtons();

    ShowWindow(_hWnd_TitleBar, _ExtendsContentIntoTitleBar ? SW_SHOW : SW_HIDE);
    auto exStyles = GetWindowLongPtrW(_hWnd_TitleBar, GWL_EXSTYLE);
    exStyles = _ExtendsContentIntoTitleBar ? exStyles & ~WS_EX_TRANSPARENT : exStyles | WS_EX_TRANSPARENT;
    SetWindowLongPtrW(_hWnd_TitleBar, GWL_EXSTYLE, exStyles);
    UpdateWindowPosition();
}

void Window::UpdateWindowPosition() const
{
    SetWindowPos(_hWnd, nullptr, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void Window::UpdateExtendedFrameSize() const
{
    if (IslandHelper::_IsWin11)
    {
        return;
    }

    MARGINS m{};
    if (!_isMaximized)
    {
        RECT frame{};
        AdjustWindowRectExForDpi(&frame, _styles, FALSE, 0, _currentDpi);
        m.cyTopHeight = -frame.top;
    }
    DwmExtendFrameIntoClientArea(_hWnd, &m);
}

void Window::UpdateWindowTitleBarSize() const
{
    if (!_ExtendsContentIntoTitleBar)
    {
        return;
    }

    RECT rc;
    GetClientRect(_hWnd, &rc);

    auto height = GetTitleBarHeight();
    auto topBorder = _isMaximized || !_ExtendsContentIntoTitleBar ? 0 : 1;
    SetWindowPos(_hWnd_TitleBar, nullptr, 0, topBorder, rc.right, height - topBorder, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void Window::UpdateWindowTitleBarRegions(int width, int height) const
{
    if (!IsIconic(_hWnd) && _PassthroughElements.Size() > 0)
    {
        HRGN hFinalRegion = CreateRectRgn(0, 0, width, height);

        auto get_rect = [this](Windows::Graphics::RectInt32 const& value) constexpr -> RECT
        {
            LONG left = max(0, value.X) * _currentDpi / USER_DEFAULT_SCREEN_DPI;
            LONG top = max(0, value.Y) * _currentDpi / USER_DEFAULT_SCREEN_DPI;
            LONG right = left + (value.Width * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            LONG bottom = top + (value.Height * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            return { left, top, right, bottom };
        };

        LONG captionLeft = width - (3 * _CaptionButtonWidth);
        LONG captionBottom = _titleBarMinHeight * _currentDpi / USER_DEFAULT_SCREEN_DPI;
        auto reset = false;

        for (auto const& element : _PassthroughElements)
        {
            if (element.Visibility() == Windows::UI::Xaml::Visibility::Collapsed || element.IsHitTestVisible() == false)
            {
                continue;
            }

            auto point = element.TransformToVisual(nullptr).TransformPoint({ 0, 0 });
            auto size = element.ActualSize();
            auto left = (LONG)(max(point.X, 0) * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            auto top = (LONG)(max(point.Y, 0) * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            auto right = left + (LONG)(size.x * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            auto bottom = top + (LONG)(size.y * _currentDpi / USER_DEFAULT_SCREEN_DPI);

            if (right >= captionLeft && top <= captionBottom)
            {
                reset = true;
            }

            HRGN hRegion = CreateRectRgn(left, top, right, bottom);
            CombineRgn(hFinalRegion, hFinalRegion, hRegion, RGN_DIFF);
            DeleteObject(hRegion);
        }
        if (reset)
        {
            HRGN hCaption = CreateRectRgn(captionLeft, 0, width, captionBottom);
            CombineRgn(hFinalRegion, hFinalRegion, hCaption, RGN_OR);
            DeleteObject(hCaption);
        }
        SetWindowRgn(_hWnd_TitleBar, hFinalRegion, FALSE);
    }
    else
    {
        SetWindowRgn(_hWnd_TitleBar, nullptr, FALSE);
    }
}

void Window::RecomputeDragRegions()
{
    RECT rc;
    GetClientRect(_hWnd, &rc);
    UpdateWindowTitleBarRegions(rc.right, GetTitleBarHeight());
}

void Window::OnTitleBarElementSizeChanged(IInspectable const& sender, Windows::UI::Xaml::SizeChangedEventArgs const& args)
{
    UpdateWindowTitleBarSize();
    RecomputeDragRegions();
}

void Window::OnTitleBarPassthroughElementsChanged(Windows::Foundation::Collections::IObservableVector<Windows::UI::Xaml::UIElement> const& sender, Windows::Foundation::Collections::IVectorChangedEventArgs const& args)
{
    if (auto frameworkelement = Content().try_as<Windows::UI::Xaml::FrameworkElement>(); frameworkelement && frameworkelement.IsLoaded())
    {
        RecomputeDragRegions();
    }
}

uint32_t Window::GetTitleBarHeight() const
{
    uint32_t titleBarHeight;
    if (_titleBarElement)
    {
        auto height = (uint32_t)_titleBarElement.ActualSize().y;
        titleBarHeight = max(_titleBarMinHeight, height);
    }
    else
    {
        titleBarHeight = _titleBarMinHeight;
    }

    return titleBarHeight * _currentDpi / USER_DEFAULT_SCREEN_DPI;
}

LRESULT Window::OnNcCalcSize(WPARAM wParam, LPARAM lParam)
{
    if (wParam)
    {
        auto params = (NCCALCSIZE_PARAMS*)lParam;

        auto oldTop = params->rgrc[0].top;

        if (auto result = DefWindowProcW(_hWnd, WM_NCCALCSIZE, wParam, lParam))
        {
            return result;
        }

        _isMaximized = IsZoomed(_hWnd);
        SetCaptionMaximized();
        if (_isMaximized)
        {
            oldTop = max(oldTop, 0);
        }
        params->rgrc[0].top = oldTop;
    }
    //UpdateExtendedFrame();
    return 0;
}

LRESULT Window::OnNcHitTest(POINT pt)
{
    int borderHeight = GetSystemMetricsForDpi(SM_CYSIZEFRAME, _currentDpi);

    RECT rc;
    {
        GetWindowRect(_hWnd_TitleBar, &rc);
    }

    if (!PtInRect(&rc, pt))
        return -1;

    if (!_isMaximized)
    {
        if (pt.y <= rc.top + borderHeight)
        {
            if (pt.x <= rc.left + borderHeight)
            {
                return HTTOPLEFT;
            }
            else if (pt.x >= rc.right - borderHeight)
            {
                return HTTOPRIGHT;
            }
            else
            {
                return HTTOP;
            }
        }
    }

    LRESULT hitButton = 0;
    if (auto systemButton = TryGetButtonForPoint(pt, rc.right - rc.left, hitButton))
    {
        return hitButton;
    }

    return HTCAPTION;
}