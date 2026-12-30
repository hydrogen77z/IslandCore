#include "pch.h"
#include "Application.h"
#include "Window.h"
#include "Window.g.cpp"
#include <inspectable.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>

using winrt::IslandCore::implementation::Window;

static const wchar_t* _className = L"IslandCoreClass";
static const wchar_t* _titleBarClassName = L"IslandCoreTitleClass";

static void Window_TakeFocusRequested(winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource const& sender, winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSourceTakeFocusRequestedEventArgs const& args)
{
    if (args.Request().Reason() < winrt::Windows::UI::Xaml::Hosting::XamlSourceFocusNavigationReason::Left)
    {
        sender.NavigateFocus(args.Request());
    }
}

Window::Window()
{
    auto instance = GetModuleHandleW(nullptr);
    [[maybe_unused]] static int _ = [instance]
    {
        WNDCLASSEXW windowclass{};
        windowclass.cbSize = sizeof windowclass;

        windowclass.hInstance = instance;
        windowclass.lpszClassName = _className;
        windowclass.lpfnWndProc = WndProc<false>;
        windowclass.hCursor = LoadCursorW(instance, IDC_ARROW);

        winrt::check_bool(RegisterClassExW(&windowclass));

        windowclass.lpszClassName = _titleBarClassName;
        windowclass.lpfnWndProc = WndProc<true>;

        winrt::check_bool(RegisterClassExW(&windowclass));
        return 0;
    }();

    _hWnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP, _className, nullptr, WS_OVERLAPPEDWINDOW,
                            CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, nullptr, nullptr, instance, this);

    auto interop = _windowXamlSource.as<IDesktopWindowXamlSourceNative2>();
    interop->AttachToWindow(_hWnd);
    interop->get_WindowHandle(&_hWnd_Xaml_Island);

    _windowXamlSource.TakeFocusRequested(Window_TakeFocusRequested);

    _styles = static_cast<DWORD>(GetWindowLongPtr(_hWnd, GWL_STYLE));
    //_dispatcher = Windows::System::DispatcherQueue::GetForCurrentThread();
    _ClosedFromApplication = Application::_current->AddWindow({ get_strong(), &Window::OnClosedFromApplication});

    // TitleBar Window, WS_EX_LAYERED | WS_EX_NOPARENTNOTIFY | WS_EX_NOREDIRECTIONBITMAP | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT
    _hWnd_TitleBar = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOPARENTNOTIFY | WS_EX_NOREDIRECTIONBITMAP | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, _titleBarClassName, L"", WS_CHILD | WS_MINIMIZEBOX | WS_MAXIMIZEBOX, 0, 0, 0, 0, _hWnd, nullptr, instance, this);
    
    SetLayeredWindowAttributes(_hWnd_TitleBar, 0, 255, LWA_ALPHA);

    if (IslandHelper::_IsWin11)
    {
        ChangeWindowMessageFilterEx(_hWnd, WM_GETTITLEBARINFOEX, MSGFLT_ALLOW, nullptr);
    }

    _rootContainer.Children().Append(_contentPresenter);
    _rootContainer.Children().Append(_captionButtons);
    _rootContainer.SizeChanged({ this, &Window::OnXamlContentSizeChanged });
    _rootContainer.ActualThemeChanged({ this, &Window::OnContentActualThemeChanged });

    _rootContainer.RegisterPropertyChangedCallback(Windows::UI::Xaml::FrameworkElement::RequestedThemeProperty(), [this](Windows::UI::Xaml::DependencyObject const& sender, Windows::UI::Xaml::DependencyProperty const& dp)
    {
        if (_popupRoot)
        {
            _popupRoot.RequestedTheme(_rootContainer.RequestedTheme());
        }
    });

    auto token = new event_token{};
    *token = _rootContainer.Loaded([this, token](Windows::Foundation::IInspectable const& sender, Windows::UI::Xaml::RoutedEventArgs const& args)
    {
        OnRootContainerLoadedOnce();
    
        _rootContainer.Loaded(*token);
        delete token;
    });

    _windowXamlSource.Content(_rootContainer);

    IslandHelper::AllowWindowDarkMode(_hWnd);
    IslandHelper::SetWindowTheme(_hWnd, Application::_current->RequestedTheme() == Windows::UI::Xaml::ApplicationTheme::Dark);

    SetNewDpi(GetDpiForWindow(_hWnd));
    UpdateSystemBorderHeight();
    UpdateWindowPosition();

    RECT rc;
    GetClientRect(_hWnd, &rc);
    SetXamlIslandSize(rc.right, rc.bottom);

    IslandHelper::EnableResizeSync(_hWnd, TRUE);
}

void Window::SetNewDpi(UINT newDpi)
{
    constexpr UINT _MaxSupportDpi = 480;
    constexpr UINT _MinSupportDpi = 96;

    _currentDpi = static_cast<int32_t>(std::clamp(newDpi, _MinSupportDpi, _MaxSupportDpi));
}

void Window::SetXamlIslandSize(int32_t width, int32_t height) const
{
    int32_t topBorder = _isMaximized || !_ExtendsContentIntoTitleBar ? 0 : _clientReserveBorderHeight;
    SetWindowPos(_hWnd_Xaml_Island, nullptr, 0, topBorder, width, height - topBorder , SWP_NOACTIVATE | SWP_NOZORDER | SWP_SHOWWINDOW);
}

void Window::OnXamlContentSizeChanged(Windows::Foundation::IInspectable const& sender, Windows::UI::Xaml::SizeChangedEventArgs const& args)
{
    if (_disableAutoRecomputeDragRegions)
    {
        return;
    }

    RecomputeDragRegions();
}

void Window::OnContentActualThemeChanged(Windows::UI::Xaml::FrameworkElement const& sender, IInspectable const& args)
{
    auto actualTheme = sender.ActualTheme();

    auto isLight = actualTheme == Windows::UI::Xaml::ElementTheme::Light;
    OnReloadCaptionThemeResources(isLight);
    //OnReloadCaptionForegroundResources(isLight);

    IslandHelper::SetWindowTheme(_hWnd, !isLight);
}

void Window::OnReloadCaptionAccentResources(bool reloadSettings)
{
    //auto accent = implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::Accent);
    //auto isAccentLight = ((5 * accent.G) + (2 * accent.R) + accent.B) > (8 * 128);
    //Windows::UI::Xaml::HorizontalAlignment::Left;
    //_accentBrush.Color(accent);
    //_accentLight1Brush.Color(implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::AccentLight1));
    //
    //_foregroundPointerOverBrush.Color(isAccentLight ? _LightPointerOverForeground : _DarkPointerOverForeground);
    //_foregroundPressedBrush.Color(isAccentLight ? _LightPressedForeground : _DarkPressedForeground);
    //
    //if (!Content())
    //{
    //    auto foreground = implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::Foreground);
    //    // foreground: #FF 00 00 00(Light) or #FF FF FF FF(Dark)
    //    OnReloadCaptionForegroundResources(foreground.R == 0);
    //}

    constexpr const wchar_t* _ColorPrevalenceKey = L"Software\\Microsoft\\Windows\\DWM";
    constexpr const wchar_t* _ColorPrevalenceValue = L"ColorPrevalence";

    if (reloadSettings)
    {
        DWORD dwColorPrevalence = 0;
        DWORD dwSize = sizeof(DWORD);
        RegGetValueW(HKEY_CURRENT_USER, _ColorPrevalenceKey, _ColorPrevalenceValue, RRF_RT_REG_DWORD, nullptr, &dwColorPrevalence, &dwSize);
        _isAccentCaptionEnabled = dwColorPrevalence != 0;
    }

    auto accentColor = implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::Accent);
    _isAccentLight = ((5 * accentColor.G) + (2 * accentColor.R) + accentColor.B) > (8 * 128);

    if (_isAccentCaptionEnabled)
    {
        _inactiveForegroundBrush.Color(implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::AccentDark1));
        _pointerOverBackgroundBrush.Color(accentColor);
        _pressedBackgroundBrush.Color(implementation::Application::_current->_settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::AccentLight1));
    }

    OnReloadCaptionThemeResources(_rootContainer.ActualTheme() == Windows::UI::Xaml::ElementTheme::Light);
}
void Window::OnReloadCaptionThemeResources(bool isLight)
{
    //_foregroundBrush.Color(isLight ? _LightForeground : _DarkForeground);
    if (!_isAccentCaptionEnabled)
    {
        _inactiveForegroundBrush.Color(isLight ? _LightNoAccentInactiveForeground : _DarkNoAccentInactiveForeground);
        _pointerOverBackgroundBrush.Color(isLight ? _LightNoAccentPointerOverBackground : _DarkNoAccentPointerOverBackground);
        _pressedBackgroundBrush.Color(isLight ? _LightNoAccentPressedBackground : _DarkNoAccentPressedBackground);
    }

    bool useLight = _isAccentCaptionEnabled ? _isAccentLight : isLight;

    _normalForegroundBrush.Color(isLight ? _LightForeground : _DarkForeground);
    _pointerOverForegroundBrush.Color(useLight ? _LightPointerOverForeground : _DarkPointerOverForeground);
    _pressedForegroundBrush.Color(useLight ? _LightPressedForeground : _DarkPressedForeground);
}

//void Window::OnSystemColorValuesChanged(Windows::UI::ViewManagement::UISettings const& sender, Windows::Foundation::IInspectable const& e)
//{
//    _dispatcher.TryEnqueue([this]
//    {
//        OnReloadCaptionAccentColorResourcesWithoutDispatcher();
//        //if (_closeButton)
//        //{
//        //    SetCaptionNormal();
//        //}
//    });
//}

static void SetXamlIslandPopupPositionWithoutDispatcher(winrt::Windows::UI::Xaml::XamlRoot const& xamlRoot, bool closeFlyout)
{
    using namespace winrt;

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
            _isMaximized = wParam == SIZE_MAXIMIZED;
            if (wParam != SIZE_MINIMIZED)
            {
                int32_t width = GET_X_LPARAM(lParam);
                int32_t height = GET_Y_LPARAM(lParam);

                UpdateWindowTitleBarSize();
                OnSizeChanged(width, height);
                SetXamlIslandSize(width, height);

                PostMessage(IslandHelper::_hWnd_Core, WM_SIZE, wParam, lParam);

                if (_spriteVisual)
                {
                    _spriteVisual.Offset({ static_cast<float>(width - (3 * _actualCaptionButtonWidth)), 0, 0 });
                }

                if (auto content = Content())
                {
                    if (auto xamlRoot = content.XamlRoot())
                    {
                        SetXamlIslandPopupPositionWithoutDispatcher(xamlRoot, true);
                        //_dispatcher.TryEnqueue([xamlRoot]
                        //{
                        //    SetXamlIslandPopupPositionWithoutDispatcher(xamlRoot, true);
                        //});
                    }
                }

                IslandHelper::SetSyncWindow(_hWnd);
            }
            return 0;
        }
        case WM_MOVING:
        {
            if (auto content = Content())
            {
                if (auto xamlRoot = content.XamlRoot())
                {
                    SetXamlIslandPopupPositionWithoutDispatcher(xamlRoot, false);
                }
            }
            return TRUE;
        }
        case WM_ENTERSIZEMOVE:
        {
            _disableAutoRecomputeDragRegions = true;
            _isEnterSizeMove = true;
            break;
        }
        case WM_SIZING:
        {
            if (_isEnterSizeMove && !_isSizing)
            {
                SetWindowRgn(_hWnd_TitleBar, nullptr, FALSE);
            }
            _isSizing = true;
            break;
        }
        case WM_EXITSIZEMOVE:
        {
            if (_isEnterSizeMove && _isSizing)
            {
                RecomputeDragRegions();
            }
            _disableAutoRecomputeDragRegions = false;
            _isEnterSizeMove = false;
            _isSizing = false;
            break;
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
        case WM_NCHITTEST:
        {
            if (!_ExtendsContentIntoTitleBar)
            {
                break;
            }

            RECT rc;
            GetWindowRect(_hWnd_TitleBar, &rc);

            POINT pt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            if (!PtInRect(&rc, pt))
            {
                break;
            }
            return OnNcHitTest(rc.right - pt.x, pt.y - rc.top);
        }
        case WM_GETTITLEBARINFOEX:
        {
            if (_ExtendsContentIntoTitleBar && _IsTitleBarButtonsVisible)
            {
                auto titleBarInfo = (TITLEBARINFOEX*)lParam;
                if (titleBarInfo->cbSize >= sizeof TITLEBARINFOEX)
                {
                    //auto maxButtonWidth = _CaptionButtonWidth * _currentDpi / USER_DEFAULT_SCREEN_DPI;
                    //auto maxButtonHeight = _captionButtonHeight * _currentDpi / USER_DEFAULT_SCREEN_DPI;
                    //auto maxButtonWidth = DipToPixel(_CaptionButtonWidth);
                    //auto maxButtonHeight = DipToPixel(_captionButtonHeight);

                    RECT& rc = titleBarInfo->rgrect[3];
                    GetWindowRect(_hWnd_TitleBar, &rc);

                    rc.right -= _actualCaptionButtonWidth;
                    rc.left = rc.right - _actualCaptionButtonWidth;
                    rc.bottom = rc.top + _actualCaptionButtonHeight;
                    return TRUE;
                }
            }
            break;
        }
        case WM_ACTIVATE:
        {
            if (_isDestroying)
            {
                break;
            }

            auto state = LOWORD(wParam);
            _isActivated = state != WA_INACTIVE;
            if (_isActivated)
            {
                IslandHelper::SetCoreWindowParent(_hWnd);
            }
            SetCaption_Activated();
            OnActivatedChanged(state);
            return 0;
        }
        case WM_GETMINMAXINFO:
        {
            auto pInfo = (PMINMAXINFO)lParam;

            LONG minWidth = DipToPixelCeilTo<LONG>(_MinWidth);
            pInfo->ptMinTrackSize.x = std::clamp(minWidth, pInfo->ptMinTrackSize.x, pInfo->ptMaxTrackSize.x);

            LONG minHeight = DipToPixelCeilTo<LONG>(_MinHeight);
            pInfo->ptMinTrackSize.y = std::clamp(minHeight, pInfo->ptMinTrackSize.y, pInfo->ptMaxTrackSize.y);

            if (!std::isinf(_MaxWidth))
            {
                LONG maxWidth = DipToPixelFloorTo<LONG>(_MaxWidth);
                pInfo->ptMaxTrackSize.x = std::clamp(maxWidth, minWidth, pInfo->ptMaxTrackSize.x);
            }
            if (!std::isinf(_MaxHeight))
            {
                LONG maxHeight = DipToPixelFloorTo<LONG>(_MaxHeight);
                pInfo->ptMaxTrackSize.y = std::clamp(maxHeight, minHeight, pInfo->ptMaxTrackSize.y);
            }
            return 0;
        }
        case WM_KEYDOWN:
        {
            if (wParam == VK_TAB)
            {
                if (_windowXamlSource)
                {
                    auto reason = (GetKeyState(VK_SHIFT) < 0) ? Windows::UI::Xaml::Hosting::XamlSourceFocusNavigationReason::Last : Windows::UI::Xaml::Hosting::XamlSourceFocusNavigationReason::First;
                    _windowXamlSource.NavigateFocus(Windows::UI::Xaml::Hosting::XamlSourceFocusNavigationRequest{ reason });
                }
                return 0;
            }
            break;
        }
        case WM_DPICHANGED:
        {
            SetNewDpi(LOWORD(wParam));
            UpdateSystemBorderHeight();
            UpdateCaptionButtonsScale();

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
                RECT rc;
                GetWindowRect(_hWnd_TitleBar, &rc);

                POINT pt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
                if (!PtInRect(&rc, pt))
                {
                    break;
                }
            
                HMENU systemMenu = GetSystemMenu(_hWnd, FALSE);
                MENUITEMINFO menuInfo
                {
                    .cbSize = sizeof(MENUITEMINFO),
                    .fMask = MIIM_STATE,
                    .fType = MFT_STRING,
                };
            
                auto set_info = [systemMenu, &menuInfo](UINT item, bool enabled)
                {
                    menuInfo.fState = enabled ? MF_ENABLED : MF_DISABLED;
                    SetMenuItemInfoW(systemMenu, item, FALSE, &menuInfo);
                };
                set_info(SC_RESTORE, _isMaximized);
                set_info(SC_MOVE, !_isMaximized);
                set_info(SC_SIZE, !_isMaximized);
                set_info(SC_MINIMIZE, true);
                set_info(SC_MAXIMIZE, !_isMaximized);
                set_info(SC_CLOSE, true);

                SetMenuDefaultItem(systemMenu, static_cast<UINT>(-1), FALSE);
            
                if (auto command = TrackPopupMenu(systemMenu, TPM_RETURNCMD, pt.x, pt.y, 0, _hWnd, nullptr); command > 0)
                {
                    PostMessage(_hWnd, WM_SYSCOMMAND, command, 0);
                }
            }
            break;
        }
        case WM_DWMCOLORIZATIONCOLORCHANGED:
        {
            OnReloadCaptionAccentResources(false);
            return 0;
        }
        case WM_SETTINGCHANGE:
        {
            //const wchar_t* settings = reinterpret_cast<const wchar_t*>(lParam);
            if (lParam != 0 && wcscmp(reinterpret_cast<const wchar_t*>(lParam), L"ImmersiveColorSet") == 0)
            {
                OnReloadCaptionAccentResources(true);
            }
            return 0;
        }
        case WM_CLOSE:
        {
            // On Window Closing
            if (!OnClosing())
            {
                OnClosed();
            }
            return 0;
        }
    }
    return DefWindowProcW(hWnd, Msg, wParam, lParam);
}

LRESULT Window::WindowTitleProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (_ExtendsContentIntoTitleBar)
    {
        switch (Msg)
        {
            case WM_NCHITTEST:
            {
                RECT rc;
                GetWindowRect(_hWnd_TitleBar, &rc);

                POINT pt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
                if (!PtInRect(&rc, pt))
                {
                    break;
                }

                return OnNcHitTest(rc.right - pt.x, pt.y - rc.top);
            }

            case WM_MOUSEMOVE:
            {
                RECT rc;
                GetClientRect(_hWnd_TitleBar, &rc);

                POINT pt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
                if (!PtInRect(&rc, pt))
                {
                    SetCaption_MoveTo(0);
                    break;
                }

                wParam = OnNcHitTest(rc.right - pt.x, pt.y - rc.top);
                [[fallthrough]];
            }
            case WM_NCMOUSEMOVE:
            {
                switch (wParam)
                {
                    case HTCAPTION:
                    case HTTOP:
                    case HTTOPLEFT:
                    case HTTOPRIGHT:
                    {
                        SetCaption_MoveTo(0);
                        return WindowProc(_hWnd, Msg, wParam, lParam);
                    }
                    case HTMINBUTTON:
                    case HTMAXBUTTON:
                    case HTCLOSE:
                    {
                        SetCaption_MoveTo(wParam);
                        if (!_isTracking && Msg == WM_NCMOUSEMOVE)
                        {
                            TRACKMOUSEEVENT mouseEvent
                            {
                                .cbSize = sizeof TRACKMOUSEEVENT,
                                .dwFlags = TME_LEAVE | TME_NONCLIENT,
                                .hwndTrack = _hWnd_TitleBar,
                                .dwHoverTime = HOVER_DEFAULT,
                            };

                            TrackMouseEvent(&mouseEvent);
                            _isTracking = true;
                        }
                        break;
                    }
                    default:
                        SetCaption_MoveTo(0);
                        break;
                }
                break;
            }

            //case WM_MOUSEMOVE:
            //{
            //    POINT pt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            //    ClientToScreen(_hWnd_TitleBar, &pt);
            //    wParam = WindowProc(_hWnd, WM_NCHITTEST, 0, MAKELPARAM(pt.x, pt.y));
            //    //[[fallthrough]];
            //
            //    switch (wParam)
            //    {
            //        //case HTCAPTION:
            //        //case HTTOP:
            //        //case HTTOPLEFT:
            //        //case HTTOPRIGHT:
            //        //{
            //        //    SetCaptionNormal();
            //        //    return WindowProc(_hWnd, Msg, wParam, lParam);
            //        //}
            //        case HTMINBUTTON:
            //        case HTMAXBUTTON:
            //        case HTCLOSE:
            //        {
            //            SetCaptionPointerOver(wParam);
            //
            //            if (!_isTracking && Msg == WM_NCMOUSEMOVE)
            //            {
            //                TRACKMOUSEEVENT mouseEvent;
            //                mouseEvent.cbSize = sizeof mouseEvent;
            //                mouseEvent.dwFlags = TME_LEAVE | TME_NONCLIENT;
            //                mouseEvent.hwndTrack = _hWnd_TitleBar;
            //                mouseEvent.dwHoverTime = HOVER_DEFAULT;
            //
            //                TrackMouseEvent(&mouseEvent);
            //                _isTracking = true;
            //            }
            //            break;
            //        }
            //        default:
            //            SetCaptionNormal();
            //    }
            //    break;
            //}
            //case WM_NCMOUSEMOVE:
            //{
            //    switch (wParam)
            //    {
            //        //case HTCAPTION:
            //        //case HTTOP:
            //        //case HTTOPLEFT:
            //        //case HTTOPRIGHT:
            //        //{
            //        //    SetCaptionNormal();
            //        //    return WindowProc(_hWnd, Msg, wParam, lParam);
            //        //}
            //        case HTMINBUTTON:
            //        case HTMAXBUTTON:
            //        case HTCLOSE:
            //        {
            //            SetCaptionPointerOver(wParam);
            //
            //            if (!_isTracking && Msg == WM_NCMOUSEMOVE)
            //            {
            //                TRACKMOUSEEVENT mouseEvent;
            //                mouseEvent.cbSize = sizeof mouseEvent;
            //                mouseEvent.dwFlags = TME_LEAVE | TME_NONCLIENT;
            //                mouseEvent.hwndTrack = _hWnd_TitleBar;
            //                mouseEvent.dwHoverTime = HOVER_DEFAULT;
            //
            //                TrackMouseEvent(&mouseEvent);
            //                _isTracking = true;
            //            }
            //            break;
            //        }
            //        default:
            //            SetCaptionNormal();
            //    }
            //    break;
            //}
            //case WM_MOUSELEAVE:
            //{
            //    POINT pt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            //    ClientToScreen(_hWnd_TitleBar, &pt);
            //    wParam = OnNcHitTest(pt);
            //}
            //[[fallthrough]];
            //case WM_MOUSELEAVE:
            case WM_NCMOUSELEAVE:
            {
                RECT rc;
                GetWindowRect(_hWnd_TitleBar, &rc);

                POINT pt;
                GetCursorPos(&pt);

                _isTracking = false;
                HWND pointWindow = WindowFromPoint(pt);
                if (pointWindow == _hWnd_TitleBar)
                {
                    WPARAM button = OnNcHitTest(rc.right - pt.x, pt.y - rc.top);
                    if (button == HTMINBUTTON || button == HTMAXBUTTON || button == HTCLOSE)
                    {
                        break; // Not Leave
                    }
                }
                SetCaption_MoveTo(0);
                break;
            }

            case WM_NCLBUTTONDOWN:
            case WM_NCLBUTTONDBLCLK:
            {
                switch (wParam)
                {
                    case HTCAPTION:
                    case HTTOP:
                    case HTTOPLEFT:
                    case HTTOPRIGHT:
                    {
                        return WindowProc(_hWnd, Msg, wParam, lParam);
                    }
                    case HTMINBUTTON:
                    case HTMAXBUTTON:
                    case HTCLOSE:
                    {
                        SetCaption_ButtonDown(wParam);
                        SetCapture(_hWnd_TitleBar);
                        break;
                    }
                }
                return 0;
            }

            case WM_LBUTTONUP:
            {
                ReleaseCapture();

                RECT rc;
                GetClientRect(_hWnd_TitleBar, &rc);

                POINT pt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
                if (!PtInRect(&rc, pt))
                {
                    SetCaption_Cleared();
                    break;
                }

                wParam = OnNcHitTest(rc.right - pt.x, pt.y - rc.top);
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
                        SetCaption_Cleared();
                        return WindowProc(_hWnd, Msg, wParam, lParam);
                    }
                    case HTMINBUTTON:
                    case HTMAXBUTTON:
                    case HTCLOSE:
                    {
                        SetCaption_ButtonUp(wParam);
                        break;
                    }
                    default:
                    {
                        SetCaption_Cleared();
                        break;
                    }
                }
                return 0;
            }

            // Right Button Click
            case WM_NCRBUTTONDOWN:
            case WM_NCRBUTTONDBLCLK:
            case WM_NCRBUTTONUP:
                return WindowProc(_hWnd, Msg, wParam, lParam);
        }
    }

    return DefWindowProcW(hWnd, Msg, wParam, lParam);
}

template <bool _IsTitleBar> LRESULT __stdcall Window::WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (Msg == WM_NCCREATE)
    {
        auto window = (Window*)reinterpret_cast<LPCREATESTRUCTW>(lParam)->lpCreateParams;
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)window);

        if constexpr (_IsTitleBar)
        {
            window->_hWnd_TitleBar = hWnd;
        }
        else
        {
            window->_hWnd = hWnd;
        }
        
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
