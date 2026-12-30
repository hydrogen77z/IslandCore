#include "pch.h"
#include "Window.h"

using winrt::IslandCore::implementation::Window;

int32_t Window::GetTitleBarHeight() const
{
    int32_t titleBarHeight = DipToPixelTo<int32_t>(_TitleBarHeight);
    //int32_t titleBarHeight = max(_captionButtonHeight, _TitleBarHeight);

    return max(_actualCaptionButtonHeight, titleBarHeight);
}

void Window::UpdateExtendsContentIntoTitleBar()
{
    TryInitializeCaptionButtons();

    ShowWindow(_hWnd_TitleBar, _ExtendsContentIntoTitleBar ? SW_SHOW : SW_HIDE);
    auto exStyles = GetWindowLongPtrW(_hWnd_TitleBar, GWL_EXSTYLE);
    exStyles = _ExtendsContentIntoTitleBar ? exStyles & ~WS_EX_TRANSPARENT : exStyles | WS_EX_TRANSPARENT;
    SetWindowLongPtrW(_hWnd_TitleBar, GWL_EXSTYLE, exStyles);

    //_rootContainer.XamlRoot().Changed([this](Windows::UI::Xaml::XamlRoot const& sender, Windows::UI::Xaml::XamlRootChangedEventArgs const& args)
    //{
    //    auto newScale = sender.RasterizationScale();
    //
    //    auto newWidth = _closeButton.ActualWidth();
    //
    //    OutputDebugStringW(L"Changed\n");
    //});

    UpdateCaptionButtonsHeightAndVisible();
    UpdateWindowPosition();
}

void Window::UpdateSystemBorderHeight()
{
    _resizeBorderHeight = GetSystemMetricsForDpi(SM_CYSIZEFRAME, _currentDpi);

    if (IslandHelper::_IsWin11)
    {
        _clientReserveBorderHeight = DipToPixel(1);
    }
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
        m.cyTopHeight = 2;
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

    int32_t height = GetTitleBarHeight();
    int32_t topBorder = _isMaximized || !_ExtendsContentIntoTitleBar ? 0 : _clientReserveBorderHeight;

    SetWindowPos(_hWnd_TitleBar, nullptr, 0, topBorder, rc.right, height, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void Window::UpdateWindowTitleBarDragRegions() const
{
    if (!_ExtendsContentIntoTitleBar)
    {
        return;
    }

    RECT rc;
    GetClientRect(_hWnd_TitleBar, &rc);

    if (!IsIconic(_hWnd) && _PassthroughElements.Size() > 0)
    {
        HRGN hFinalRegion = CreateRectRgn(0, 0, rc.right, rc.bottom);

        auto get_rect = [this](Windows::Graphics::RectInt32 const& value) constexpr -> RECT
        {
            LONG left = DipToPixelTo<LONG>(max(0, value.X));
            LONG top = DipToPixelTo<LONG>(max(0, value.Y));
            LONG right = left + DipToPixelTo<LONG>(value.Width);
            LONG bottom = top + DipToPixelTo<LONG>(value.Height);

            //LONG left = max(0, value.X) * _currentDpi / USER_DEFAULT_SCREEN_DPI;
            //LONG top = max(0, value.Y) * _currentDpi / USER_DEFAULT_SCREEN_DPI;
            //LONG right = left + (value.Width * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            //LONG bottom = top + (value.Height * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            return { left, top, right, bottom };
        };

        LONG captionLeft = rc.right - (3 * _actualCaptionButtonWidth);
        LONG captionBottom = _actualCaptionButtonHeight;

        //LONG captionLeft = width - ((_CaptionButtonWidth * 3) * _currentDpi / USER_DEFAULT_SCREEN_DPI);
        //LONG captionBottom = _captionButtonHeight * _currentDpi / USER_DEFAULT_SCREEN_DPI;

        auto reset = false;

        for (auto const& element : _PassthroughElements)
        {
            if (element.Visibility() == Windows::UI::Xaml::Visibility::Collapsed || element.IsHitTestVisible() == false)
            {
                continue;
            }

            auto point = element.TransformToVisual(nullptr).TransformPoint({ 0, 0 });
            auto size = element.ActualSize();

            //LONG left = (LONG)(max(point.X, 0) * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            //LONG top = (LONG)(max(point.Y, 0) * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            //LONG right = left + (LONG)(size.x * _currentDpi / USER_DEFAULT_SCREEN_DPI);
            //LONG bottom = top + (LONG)(size.y * _currentDpi / USER_DEFAULT_SCREEN_DPI);

            LONG left = DipToPixelTo<LONG>(max(0, point.X));
            LONG top = DipToPixelTo<LONG>(max(0, point.Y));
            LONG right = left + DipToPixelTo<LONG>(size.x);
            LONG bottom = top + DipToPixelTo<LONG>(size.y);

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
            HRGN hCaption = CreateRectRgn(captionLeft, 0, rc.right, captionBottom);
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
    //UpdateWindowTitleBarSize();
    UpdateWindowTitleBarDragRegions();
}

//void Window::UpdateTitleBarElementSizeAndDragRegions()
//{
//    if (_ExtendsContentIntoTitleBar)
//    {
//        RecomputeDragRegions();
//    }
//}

//void Window::OnTitleBarElementSizeChanged(IInspectable const& sender, Windows::UI::Xaml::SizeChangedEventArgs const& args)
//{
//    UpdateWindowTitleBarSize();
//    RecomputeDragRegions();
//}

void Window::OnTitleBarPassthroughElementsChanged(Windows::Foundation::Collections::IObservableVector<Windows::UI::Xaml::UIElement> const& sender, Windows::Foundation::Collections::IVectorChangedEventArgs const& args)
{
    if (auto frameworkelement = Content().try_as<Windows::UI::Xaml::FrameworkElement>(); frameworkelement && frameworkelement.IsLoaded())
    {
        RecomputeDragRegions();
    }
}

LRESULT Window::OnNcCalcSize(WPARAM wParam, LPARAM lParam)
{
    if (wParam)
    {
        auto params = (NCCALCSIZE_PARAMS*)lParam;

        auto& rect = params->rgrc[0];

        auto oldRect = rect;
        auto oldTop = rect.top;

        if (auto result = DefWindowProcW(_hWnd, WM_NCCALCSIZE, wParam, lParam))
        {
            return result;
        }
        
        _isMaximized = IsZoomed(_hWnd);
        SetCaption_Maximized();
        if (_isMaximized)
        {
            oldTop = max(oldTop, 0);
        }
        rect.top = oldTop;
    }
    //UpdateExtendedFrame();
    return 0;
}

LRESULT Window::OnNcHitTest(LONG relativeRightX, LONG relativeY)
{
    //RECT rc;
    //GetClientRect(_hWnd_TitleBar, &rc);
    //LONG relativeRightX = rc.right - relativeX;

    if (_IsTitleBarButtonsVisible)
    {
        //LONG buttonWidth = DipToPixel(_CaptionButtonWidth);
        //LONG buttonHeight = DipToPixel(_captionButtonHeight);

        //LONG buttonWidth = (_CaptionButtonWidth * _currentDpi + (USER_DEFAULT_SCREEN_DPI / 2)) / USER_DEFAULT_SCREEN_DPI;
        //LONG buttonHeight = _captionButtonHeight * _currentDpi / USER_DEFAULT_SCREEN_DPI;

        if (relativeY == 0)
        {
            return HTTOP;
        }

        if (relativeY > _actualCaptionButtonHeight)
        {
            return HTCAPTION;
        }

        if (relativeRightX <= _actualCaptionButtonWidth)
        {
            return HTCLOSE;
        }

        if (relativeRightX <= _actualCaptionButtonWidth * 2)
        {
            return HTMAXBUTTON;
        }

        if (relativeRightX <= _actualCaptionButtonWidth * 3)
        {
            return HTMINBUTTON;
        }
    }

    if (relativeY < _resizeBorderHeight)
    {
        return HTTOP;
    }

    return HTCAPTION;
}