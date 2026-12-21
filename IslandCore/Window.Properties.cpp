#include "pch.h"
#include "Window.h"
#include "Application.h"
#include "WindowActivatedEventArgs.h"
#include "WindowClosingEventArgs.h"
#include "WindowSizeChangedEventArgs.h"

using winrt::IslandCore::implementation::Window;
using winrt::IslandCore::implementation::Application;

void Window::Activate()
{
    ShowWindow(_hWnd, SW_SHOW);
    UpdateWindow(_hWnd);
}
void Window::Close()
{
    SendMessage(_hWnd, WM_CLOSE, 0, 0);
}
void Window::Show()
{
    ShowWindow(_hWnd, SW_SHOW);
}
void Window::Hide()
{
    ShowWindow(_hWnd, SW_HIDE);
}
double Window::MinWidth()
{
    return _MinWidth;
}
void Window::MinWidth(double value)
{
    _MinWidth = value;
}
double Window::MinHeight()
{
    return _MinHeight;
}
void Window::MinHeight(double value)
{
    _MinHeight = value;
}
double Window::MaxWidth()
{
    return _MaxWidth;
}
void Window::MaxWidth(double value)
{
    _MaxWidth = value;
}
double Window::MaxHeight()
{
    return _MaxHeight;
}
void Window::MaxHeight(double value)
{
    _MaxHeight = value;
}

winrt::hstring Window::Title()
{
    int length = GetWindowTextLengthW(_hWnd) + 1;
    if (length == 1)
    {
        return hstring{};
    }

    std::wstring title;
    title.reserve(length);
    GetWindowTextW(_hWnd, title.data(), length);
    return hstring{ title };
}
void Window::Title(hstring const& value)
{
    SetWindowTextW(_hWnd, value.c_str());
}

winrt::Windows::UI::Xaml::UIElement Window::Content()
{
    return _contentPresenter.Content().try_as<winrt::Windows::UI::Xaml::UIElement>();
}
void Window::Content(winrt::Windows::UI::Xaml::UIElement const& value)
{
    if (auto oldContent = _contentPresenter.Content().try_as<Windows::UI::Xaml::FrameworkElement>())
    {
        oldContent.ActualThemeChanged(_ContentActualThemeChangedEvent);
    }

    _contentPresenter.Content(value);

    if (auto newContent = value.try_as<Windows::UI::Xaml::FrameworkElement>())
    {
        OnContentActualThemeChanged(newContent, nullptr);
        _ContentActualThemeChangedEvent = newContent.ActualThemeChanged({ this, &Window::OnContentActualThemeChanged });
    }
}

winrt::Windows::UI::WindowId Window::Handle()
{
    return { (uint64_t)_hWnd };
}

winrt::Windows::Graphics::SizeInt32 Window::Size()
{
    RECT rc;
    GetWindowRect(_hWnd, &rc);
    return { rc.right - rc.left, rc.bottom - rc.top };
}

winrt::Windows::Graphics::RectInt32 Window::Bounds()
{
    RECT rc;
    GetWindowRect(_hWnd, &rc);
    return { rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top };
}

bool Window::IsVisible()
{
    return IsWindowVisible(_hWnd);
}
bool Window::ExtendsContentIntoTitleBar()
{
    return _ExtendsContentIntoTitleBar;
}
void Window::ExtendsContentIntoTitleBar(bool value)
{
    if (_ExtendsContentIntoTitleBar != value)
    {
        _ExtendsContentIntoTitleBar = value;
        UpdateExtendsContentIntoTitleBar();
    }
}

winrt::IslandCore::TitleBarHeightOption Window::TitleBarHeightOption()
{
    return _TitleBarHeightOption;
}
void Window::TitleBarHeightOption(IslandCore::TitleBarHeightOption const& value)
{
    if (_TitleBarHeightOption != value)
    {
        _TitleBarHeightOption = value;

        if (_closeButton)
        {
            UpdateCaptionButtons();
        }
    }
}
void Window::SetTitleBar(Windows::UI::Xaml::UIElement const& titleBar)
{
    if (auto oldFrameworkElement = _titleBarElement.try_as<Windows::UI::Xaml::FrameworkElement>())
    {
        oldFrameworkElement.SizeChanged(_TitleBarElementSizeChangedEvent);
    }
    _titleBarElement = titleBar;

    if (auto frameworkElement = _titleBarElement.try_as<Windows::UI::Xaml::FrameworkElement>())
    {
        OnTitleBarElementSizeChanged(frameworkElement, nullptr);
        _TitleBarElementSizeChangedEvent = frameworkElement.SizeChanged({ this, &Window::OnTitleBarElementSizeChanged });
    }
}
winrt::Windows::Foundation::Collections::IVector<winrt::Windows::UI::Xaml::UIElement> Window::PassthroughElements()
{
    return _PassthroughElements;
}

void Window::Move(int32_t x, int32_t y)
{
    SetWindowPos(_hWnd, nullptr, x, y, 0, 0, SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
}

void Window::Resize(int32_t width, int32_t height)
{
    SetWindowPos(_hWnd, nullptr, 0, 0, width, height, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER | SWP_SHOWWINDOW);
}

void Window::SetPosition(int32_t x, int32_t y, int32_t width, int32_t height)
{
    SetWindowPos(_hWnd, nullptr, x, y, width, height, SWP_NOACTIVATE | SWP_NOZORDER | SWP_SHOWWINDOW);
}

winrt::IslandCore::WindowBackdropType Window::WindowBackdropType()
{
    return _WindowBackdropType;
}

void Window::WindowBackdropType(winrt::IslandCore::WindowBackdropType const& value)
{
    if (_WindowBackdropType != value)
    {
        _WindowBackdropType = value;

        DWM_SYSTEMBACKDROP_TYPE type;
        switch (value)
        {
            case IslandCore::WindowBackdropType::Auto:
                type = DWM_SYSTEMBACKDROP_TYPE::DWMSBT_AUTO;
                break;
            case IslandCore::WindowBackdropType::Mica:
                type = DWM_SYSTEMBACKDROP_TYPE::DWMSBT_MAINWINDOW;
                break;
            case IslandCore::WindowBackdropType::Acrylic:
                type = DWM_SYSTEMBACKDROP_TYPE::DWMSBT_TRANSIENTWINDOW;
                break;
            case IslandCore::WindowBackdropType::MicaAlt:
                type = DWM_SYSTEMBACKDROP_TYPE::DWMSBT_TABBEDWINDOW;
                break;
            default:
                type = DWM_SYSTEMBACKDROP_TYPE::DWMSBT_NONE;
        }

        auto result = DwmSetWindowAttribute(_hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &type, sizeof type);
        OutputDebugStringW(L"\n");
    }
}

winrt::event_token Window::Activated(winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowActivatedEventArgs> const& handler)
{
    return _Activated.add(handler);
}
void Window::Activated(winrt::event_token const& token) noexcept
{
    _Activated.remove(token);
}
winrt::event_token Window::Closing(winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowClosingEventArgs> const& handler)
{
    return _Closing.add(handler);
}
void Window::Closing(winrt::event_token const& token) noexcept
{
    _Closing.remove(token);
}
winrt::event_token Window::Closed(winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::Windows::Foundation::IInspectable> const& handler)
{
    return _Closed.add(handler);
}
void Window::Closed(winrt::event_token const& token) noexcept
{
    _Closed.remove(token);
}
winrt::event_token Window::SizeChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowSizeChangedEventArgs> const& handler)
{
    return _SizeChanged.add(handler);
}
void Window::SizeChanged(winrt::event_token const& token) noexcept
{
    _SizeChanged.remove(token);
}

void Window::OnActivatedChanged(WPARAM activated)
{
    if (_Activated)
    {
        auto args = winrt::make_self<winrt::IslandCore::implementation::WindowActivatedEventArgs>();
        args->_WindowActivationState = (IslandCore::WindowActivationState)activated;
        _Activated(*this, *args);
    }
}
bool Window::OnClosing()
{
    if (_Closing)
    {
        auto args = winrt::make_self<winrt::IslandCore::implementation::WindowClosingEventArgs>();
        _Closing(*this, *args);
        return args->_Cancel;
    }
    return false;
}

void Window::OnClosed()
{
    _Closed(*this, nullptr);
}

void Window::OnCleanWindowResources()
{
    ShowWindow(_hWnd, SW_HIDE);

    Application::_current->_settings.ColorValuesChanged(_ColorValuesChangedEvent);
    Application::_current->RemoveWindow(_ClosedFromApplication);
    OnClosed();

    DestroyWindow(_hWnd);
}

void Window::OnClosedFromApplication(IInspectable const& sender, IInspectable const& args)
{
    OnCleanWindowResources();
}

void Window::OnSizeChanged(int width, int height)
{
    if (_SizeChanged)
    {
        auto args = winrt::make_self<winrt::IslandCore::implementation::WindowSizeChangedEventArgs>();
        args->_Width = width;
        args->_Height = height;
        _SizeChanged(*this, *args);
    }
}
