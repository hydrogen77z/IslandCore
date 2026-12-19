#include "pch.h"
#include "Application.h"
#include "Window.h"
#include "Window.g.cpp"
#include <inspectable.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>

DECLARE_INTERFACE_IID_(IFrameworkApplicationPrivate, IInspectable, "B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")
{
    //STDMETHOD(StartOnCurrentThread)(void* callback) PURE;
    //STDMETHOD(CreateIsland)(void** island) PURE;
    //STDMETHOD(CreateIslandWithAppWindow)(void* app_window, void** island) PURE;
    //STDMETHOD(CreateIslandWithContentBridge)(void* owner, void* content_bridge, void** island) PURE;
    //STDMETHOD(RemoveIsland)(void* island) PURE;
    STDMETHOD(Reversed3)() PURE;
    STDMETHOD(Reversed4)() PURE;
    STDMETHOD(Reversed5)() PURE;
    STDMETHOD(Reversed6)() PURE;
    STDMETHOD(Reversed7)() PURE;

    STDMETHOD(SetSynchronizationWindow)(HWND hwnd) PURE;
};

using winrt::IslandCore::implementation::Window;

static const wchar_t* _className = L"IslandCoreClass";
static const wchar_t* _titleBarClassName = L"IslandCoreTitleClass";

Window::Window()
{
    auto instance = GetModuleHandleW(nullptr);
    [[maybe_unused]] static int _ = [instance]
    {
        WNDCLASSEXW windowclass{};
        auto check = [](ATOM result)
        {
            if (0 == result)
            {
                throw hresult_error{ E_FAIL, L"RegisterClassExW failed." };
            }
        };

        windowclass.cbSize = sizeof windowclass;

        windowclass.hInstance = instance;
        windowclass.lpszClassName = _className;
        windowclass.lpfnWndProc = WndProc<false>;
        windowclass.hCursor = LoadCursorW(instance, IDC_ARROW);

        check(RegisterClassExW(&windowclass));

        windowclass.lpszClassName = _titleBarClassName;
        windowclass.lpfnWndProc = WndProc<true>;

        check(RegisterClassExW(&windowclass));
        return 0;
    }();

    _hWnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP, _className, nullptr, WS_OVERLAPPEDWINDOW,
                            CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, nullptr, nullptr, instance, this);

    _windowXamlSource.Windows::UI::Xaml::Hosting::DesktopWindowXamlSource::DesktopWindowXamlSource();
    auto interop = _windowXamlSource.as<IDesktopWindowXamlSourceNative2>();
    interop->AttachToWindow(_hWnd);
    interop->get_WindowHandle(&_hWnd_Xaml_Island);

    _windowXamlSource.TakeFocusRequested([](Windows::UI::Xaml::Hosting::DesktopWindowXamlSource const& sender, Windows::UI::Xaml::Hosting::DesktopWindowXamlSourceTakeFocusRequestedEventArgs const& args)
    {
        if (args.Request().Reason() < Windows::UI::Xaml::Hosting::XamlSourceFocusNavigationReason::Left)
        {
            sender.NavigateFocus(args.Request());
        }
    });

    _styles = GetWindowLongPtr(_hWnd, GWL_STYLE);
    _currentDpi = GetDpiForWindow(_hWnd);
    _dispatcher = Windows::System::DispatcherQueue::GetForCurrentThread();
    Application::_current->AddWindow();

    // TitleBar
    _hWnd_TitleBar = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOPARENTNOTIFY | WS_EX_NOREDIRECTIONBITMAP | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, _titleBarClassName, L"", WS_CHILD | WS_MINIMIZEBOX | WS_MAXIMIZEBOX, 0, 0, 0, 0, _hWnd, nullptr, instance, this);
    SetLayeredWindowAttributes(_hWnd_TitleBar, 0, 255, LWA_ALPHA);

    if (IslandHelper::_IsWin11)
    {
        ChangeWindowMessageFilterEx(_hWnd, WM_GETTITLEBARINFOEX, MSGFLT_ALLOW, nullptr);
    }

    Windows::UI::Xaml::Controls::Canvas::SetZIndex(_contentPresenter, 0);
    Windows::UI::Xaml::Controls::Canvas::SetZIndex(_captionButtons, 1);

    _rootContainer.Children().Append(_contentPresenter);
    _rootContainer.Children().Append(_captionButtons);
    _windowXamlSource.Content(_rootContainer);

    IslandHelper::SetWindowTheme(_hWnd, Application::_current->RequestedTheme() == Windows::UI::Xaml::ApplicationTheme::Light);
    //UpdateExtendedFrameSize();
    UpdateWindowPosition();

    IslandHelper::GetCurrentCoreHWnd(&_hWnd_Core);
    if ((_interface = implementation::Application::_current->try_as<IFrameworkApplicationPrivate>().get()))
    {
        IslandHelper::EnableResizeSync(_hWnd, TRUE);
    }
}

void Window::SetXamlIslandSize(int width, int height) const
{
    // 此处与其他项目中获得的参考数据不同，不需要获取经过DPI计算后的边框，直接使用常量1，在win10/win11下均能正常工作。
    auto topBorder = _isMaximized || !_ExtendsContentIntoTitleBar ? 0 : 1;
    SetWindowPos(_hWnd_Xaml_Island, nullptr, 0, topBorder, width, height - topBorder, SWP_NOACTIVATE | SWP_NOZORDER | SWP_SHOWWINDOW);
}

void Window::OnContentActualThemeChanged(Windows::UI::Xaml::FrameworkElement const& sender, IInspectable const& args)
{
    auto actualTheme = sender.ActualTheme();

    _captionButtons.RequestedTheme(actualTheme);
    auto lightTheme = actualTheme == Windows::UI::Xaml::ElementTheme::Light;
    OnReloadCaptionForegroundResources(lightTheme);
    IslandHelper::SetWindowTheme(_hWnd, !lightTheme);
}

void Window::OnReloadCaptionForegroundResources(bool isLight)
{
    _foregroundBrush.Color(isLight ? _LightForeground : _DarkForeground);
}
void Window::OnReloadCaptionAccentColorResourcesWithoutDispatcher()
{
    auto accent = implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::Accent);
    auto isLight = ((5 * accent.G) + (2 * accent.R) + accent.B) > (8 * 128);
    Windows::UI::Xaml::HorizontalAlignment::Left;
    _accentBrush.Color(accent);
    _accentLight1Brush.Color(implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::AccentLight1));

    _foregroundPointerOverBrush.Color(isLight ? _LightPointerOverForeground : _DarkPointerOverForeground);
    _foregroundPressedBrush.Color(isLight ? _LightPressedForeground : _DarkPressedForeground);

    if (!Content())
    {
        auto foreground = implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::Foreground);
        // foreground: #FF 00 00 00(Light) or #FF FF FF FF(Dark)
        OnReloadCaptionForegroundResources(foreground.R == 0);
    }
}

void Window::OnSystemColorValuesChanged(Windows::UI::ViewManagement::UISettings const& sender, Windows::Foundation::IInspectable const& e)
{
    _dispatcher.TryEnqueue([this]
    {
        OnReloadCaptionAccentColorResourcesWithoutDispatcher();
        if (_closeButton)
        {
            SetCaptionNormal();
        }
    });
}

static void SetXamlIslandPopupPositionWithoutDispatcher(winrt::Windows::UI::Xaml::XamlRoot const& xamlRoot, bool closeFlyout)
{
    using namespace winrt;
    if (xamlRoot == nullptr)
    {
        return;
    }

    for (auto&& popup : Windows::UI::Xaml::Media::VisualTreeHelper::GetOpenPopupsForXamlRoot(xamlRoot))
    {
        if (closeFlyout)
        {
            auto child = popup.Child();
            if (child.try_as<Windows::UI::Xaml::Controls::FlyoutPresenter>() || child.try_as<Windows::UI::Xaml::Controls::MenuFlyoutPresenter>())
            {
                popup.IsOpen(false);
                continue;
            }
        }

        auto compositeMode = popup.CompositeMode();
        popup.CompositeMode(compositeMode == Windows::UI::Xaml::Media::ElementCompositeMode::SourceOver
                            ? Windows::UI::Xaml::Media::ElementCompositeMode::MinBlend
                            : Windows::UI::Xaml::Media::ElementCompositeMode::SourceOver);
        popup.CompositeMode(compositeMode);
    }
}

LRESULT Window::WindowProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    switch (Msg)
    {
        case WM_SIZE:
        {
            _isMaximized = IsZoomed(_hWnd);
            if (wParam != SIZE_MINIMIZED)
            {
                int width = LOWORD(lParam);
                int height = HIWORD(lParam);

                OnSizeChanged(width, height);
                SetXamlIslandSize(width, height);
                UpdateWindowTitleBarSize();
                PostMessage(_hWnd_Core, WM_SIZE, wParam, lParam);


                if (auto content = Content())
                {
                    if (auto xamlRoot = content.XamlRoot())
                    {
                        _dispatcher.TryEnqueue([xamlRoot]
                        {
                            SetXamlIslandPopupPositionWithoutDispatcher(xamlRoot, true);
                        });
                    }
                }

                if (_interface)
                {
                    reinterpret_cast<IFrameworkApplicationPrivate*>(_interface)->SetSynchronizationWindow(_hWnd);
                }
            }
            return 0;
        }
        case WM_MOVING:
        {
            if (auto content = Content())
            {
                SetXamlIslandPopupPositionWithoutDispatcher(content.XamlRoot(), false);
            }
            return TRUE;
        }
        case WM_NCCALCSIZE:
        {
            if (!_ExtendsContentIntoTitleBar)
            {
                UpdateExtendedFrameSize();
                break;
            }

            auto result = OnNcCalcSize(wParam, lParam);
            UpdateExtendedFrameSize();
            return result;
        }
        case WM_PAINT:
        {
            if (IslandHelper::_IsWin11 || _isMaximized)
            {
                break;
            }

            PAINTSTRUCT ps;
            if (HDC hdc = BeginPaint(_hWnd, &ps))
            {
                if (ps.rcPaint.top < 1)
                {
                    RECT rc = ps.rcPaint;
                    rc.bottom = 1;

                    static HBRUSH borderBrush = (HBRUSH)GetStockObject(BLACK_BRUSH);
                    FillRect(hdc, &rc, borderBrush);
                }

                EndPaint(_hWnd, &ps);
            }
            return 0;
        }
        case WM_NCHITTEST:
        {
            if (!_ExtendsContentIntoTitleBar)
            {
                break;
            }

            if (auto result = OnNcHitTest({ LOWORD(lParam), HIWORD(lParam) }); result != -1)
            {
                return result;
            }
            break;
        }
        case WM_GETTITLEBARINFOEX:
        {
            if (_ExtendsContentIntoTitleBar && _TitleBarHeightOption != IslandCore::TitleBarHeightOption::Collapsed)
            {
                auto titleBarInfo = (TITLEBARINFOEX*)lParam;
                if (titleBarInfo->cbSize >= sizeof TITLEBARINFOEX)
                {
                    auto maxButtonWidth = _CaptionButtonWidth * _currentDpi / USER_DEFAULT_SCREEN_DPI;
                    auto maxButtonHeight = _maximizeButton.ActualHeight() * _currentDpi / USER_DEFAULT_SCREEN_DPI;

                    RECT& rc = titleBarInfo->rgrect[3];
                    GetWindowRect(_hWnd_TitleBar, &rc);
                    rc.right -= maxButtonWidth;
                    rc.left = rc.right - maxButtonWidth;
                    rc.bottom = rc.top + maxButtonHeight;
                    return TRUE;
                }
            }
            break;
        }
        case WM_ACTIVATE:
        {
            _isActivated = LOWORD(wParam);
            SetCaptionActivated();
            OnActivatedChanged(wParam);
            return 0;
        }
        case WM_GETMINMAXINFO:
        {
            auto pInfo = (PMINMAXINFO)lParam;
            pInfo->ptMinTrackSize.x = (LONG)_MinWidth;
            pInfo->ptMinTrackSize.y = (LONG)_MinHeight;

            if (!std::isinf(_MaxWidth))
            {
                pInfo->ptMaxTrackSize.x = _MaxWidth;
            }
            if (!std::isinf(_MaxHeight))
            {
                pInfo->ptMaxTrackSize.y = _MaxHeight;
            }
            return 0;
        }
        case WM_KEYDOWN:
        {
            if (wParam == VK_TAB)
            {
                if (_windowXamlSource)
                {
                    auto reason = (GetKeyState(VK_SHIFT) & 0x80) ? Windows::UI::Xaml::Hosting::XamlSourceFocusNavigationReason::Last : Windows::UI::Xaml::Hosting::XamlSourceFocusNavigationReason::First;
                    _windowXamlSource.NavigateFocus(Windows::UI::Xaml::Hosting::XamlSourceFocusNavigationRequest{ reason });
                }
                return 0;
            }
            break;
        }
        case WM_DPICHANGED:
        {
            _currentDpi = LOWORD(wParam);

            RECT* newRect = (RECT*)lParam;
            SetWindowPos(_hWnd,
                         NULL,
                         newRect->left,
                         newRect->top,
                         newRect->right - newRect->left,
                         newRect->bottom - newRect->top,
                         SWP_NOZORDER | SWP_NOACTIVATE
            );
            break;
        }
        case WM_NCRBUTTONUP:
        {
            if (_ExtendsContentIntoTitleBar && wParam == HTCAPTION)
            {
                POINT pt{ LOWORD(lParam), HIWORD(lParam) };
                RECT rect;
                GetWindowRect(_hWnd_TitleBar, &rect);

                if (!PtInRect(&rect, pt))
                {
                    break;
                }

                HMENU systemMenu = GetSystemMenu(_hWnd, FALSE);

                auto set_info = [systemMenu](UINT item, bool enabled)
                {
                    MENUITEMINFO info
                    {
                        .cbSize = sizeof(MENUITEMINFO),
                        .fMask = MIIM_STATE,
                        .fType = MFT_STRING,
                        .fState = (UINT)(enabled ? MF_ENABLED : MF_DISABLED)
                    };
                    SetMenuItemInfoW(systemMenu, item, FALSE, &info);
                };
                set_info(SC_RESTORE, _isMaximized);
                set_info(SC_MOVE, !_isMaximized);
                set_info(SC_SIZE, !_isMaximized);
                set_info(SC_MINIMIZE, true);
                set_info(SC_MAXIMIZE, !_isMaximized);
                set_info(SC_CLOSE, true);
                SetMenuDefaultItem(systemMenu, -1, FALSE);

                if (auto command = TrackPopupMenu(systemMenu, TPM_RETURNCMD, pt.x, pt.y, 0, _hWnd, nullptr); command > 0)
                {
                    PostMessage(_hWnd, WM_SYSCOMMAND, command, 0);
                }
            }
            break;
        }
        case WM_CLOSE:
        {
            // On Window Closing
            if (OnClosing())
            {
                return 0;
            }

            // True Close
            ShowWindow(_hWnd, SW_HIDE);

            Application::_current->_settings.ColorValuesChanged(_ColorValuesChangedEvent);
            OnClosed();

            DestroyWindow(_hWnd);
            return 0;
        }
        case WM_DESTROY:
        {
            // Release Resources
            //_windowXamlSource.Close();
            Application::_current->ReleaseWindow();
            return 0;
        }
    }
    return DefWindowProcW(hWnd, Msg, wParam, lParam);
}

LRESULT Window::WindowTitleProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (_ExtendsContentIntoTitleBar) switch (Msg)
    {
        case WM_NCHITTEST:
        {
            if (auto result = OnNcHitTest({ LOWORD(lParam), HIWORD(lParam) }); result != -1)
            {
                return result;
            }
            return HTCLIENT;
        }
        case WM_MOUSEMOVE:
        {
            POINT pt{ LOWORD(lParam), HIWORD(lParam) };
            ClientToScreen(_hWnd_TitleBar, &pt);
            wParam = WindowProc(_hWnd, WM_NCHITTEST, 0, MAKELPARAM(pt.x, pt.y));
            [[fallthrough]];
        }
        case WM_NCMOUSEMOVE:
        {
            switch (wParam)
            {
                case HTTOP:
                case HTTOPLEFT:
                case HTTOPRIGHT:
                case HTCAPTION:
                {
                    SetCaptionNormal();
                    return WindowProc(_hWnd, Msg, wParam, lParam);
                }
                case HTMINBUTTON:
                case HTMAXBUTTON:
                case HTCLOSE:
                {
                    SetCaptionPointerOver(wParam);

                    if (!_isTracking && Msg == WM_NCMOUSEMOVE)
                    {
                        TRACKMOUSEEVENT mouseEvent;
                        mouseEvent.cbSize = sizeof mouseEvent;
                        mouseEvent.dwFlags = TME_LEAVE | TME_NONCLIENT;
                        mouseEvent.hwndTrack = _hWnd_TitleBar;
                        mouseEvent.dwHoverTime = HOVER_DEFAULT;

                        TrackMouseEvent(&mouseEvent);
                        _isTracking = true;
                    }
                    break;
                }
                default:
                    SetCaptionNormal();
            }
            break;
        }
        case WM_MOUSELEAVE:
        case WM_NCMOUSELEAVE:
        {
            //SetCaptionNormal();

            POINT pt;
            GetCursorPos(&pt);
            HWND cursorWindow = WindowFromPoint(pt);
            if (cursorWindow != _hWnd && cursorWindow != _hWnd_TitleBar)
            {
                // True Leave
                SetCaptionNormal();
            }
            else
            {
                auto hitButton = OnNcHitTest(pt);
                if (hitButton != HTMINBUTTON && hitButton != HTMAXBUTTON && hitButton != HTCLOSE)
                {
                    SetCaptionNormal();
                }
            }

            _isTracking = false;
            break;
        }
        case WM_NCLBUTTONDOWN:
        case WM_NCLBUTTONDBLCLK:
        {
            switch (wParam)
            {
                case HTTOP:
                case HTTOPLEFT:
                case HTTOPRIGHT:
                case HTCAPTION:
                {
                    return WindowProc(_hWnd, Msg, wParam, lParam);
                }
                case HTMINBUTTON:
                case HTMAXBUTTON:
                case HTCLOSE:
                {
                    SetCaptionPressed(wParam);
                    SetCapture(_hWnd_TitleBar);
                }
            }
            return 0;
        }
        case WM_LBUTTONUP:
        {
            ReleaseCapture();

            POINT pt{ LOWORD(lParam), HIWORD(lParam) };
            ClientToScreen(_hWnd_TitleBar, &pt);
            wParam = WindowProc(_hWnd, WM_NCHITTEST, 0, MAKELPARAM(pt.x, pt.y));
            [[fallthrough]];
        }
        case WM_NCLBUTTONUP:
        {
            switch (wParam)
            {
                case HTTOP:
                case HTTOPLEFT:
                case HTTOPRIGHT:
                case HTCAPTION:
                {
                    SetCaptionReleased();
                    return WindowProc(_hWnd, Msg, wParam, lParam);
                }
                case HTMINBUTTON:
                case HTMAXBUTTON:
                case HTCLOSE:
                {
                    SetCaptionReleased(wParam);
                    break;
                }
                default:
                    SetCaptionReleased();
            }
            return 0;
        }
        case WM_NCRBUTTONDOWN:
        case WM_NCRBUTTONDBLCLK:
        case WM_NCRBUTTONUP:
            return WindowProc(_hWnd, Msg, wParam, lParam);
    }
    return DefWindowProcW(hWnd, Msg, wParam, lParam);
}

template <bool _IsTitleBar> LRESULT __stdcall Window::WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (Msg == WM_NCCREATE)
    {
        auto params = (LPCREATESTRUCTW)lParam;
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)params->lpCreateParams);
        return 1;
    }

    if (auto window = (Window*)GetWindowLongPtr(hWnd, GWLP_USERDATA))
    {
        if constexpr (_IsTitleBar)
        {
            return window->WindowTitleProc(hWnd, Msg, wParam, lParam);
        }
        else
        {
            return window->WindowProc(hWnd, Msg, wParam, lParam);
        }
    }
    return DefWindowProcW(hWnd, Msg, wParam, lParam);
}
