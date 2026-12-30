#include "pch.h"
#include "Window.h"
#include "Application.h"
#include "WindowActivatedEventArgs.h"
#include "WindowClosingEventArgs.h"
#include "WindowSizeChangedEventArgs.h"
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>

using winrt::IslandCore::implementation::Window;
using winrt::IslandCore::implementation::Application;

void Window::Activate()
{
    ShowWindow(_hWnd, SW_SHOW);
    SetForegroundWindow(_hWnd);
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
    title.resize(length);
    title.resize(GetWindowTextW(_hWnd, title.data(), length));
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
    //if (auto oldContent = _contentPresenter.Content().try_as<Windows::UI::Xaml::FrameworkElement>())
    //{
    //    oldContent.ActualThemeChanged(_ContentActualThemeChangedEvent);
    //}

    _contentPresenter.Content(value);

    //if (auto newContent = value.try_as<Windows::UI::Xaml::FrameworkElement>())
    //{
    //    OnContentActualThemeChanged(newContent, nullptr);
    //    _ContentActualThemeChangedEvent = newContent.ActualThemeChanged({ this, &Window::OnContentActualThemeChanged });
    //}
}

winrt::Windows::UI::WindowId Window::Handle()
{
    return { reinterpret_cast<uint64_t>(_hWnd) };
}

winrt::Windows::Graphics::SizeInt32 Window::Size()
{
    RECT rc;
    GetClientRect(_hWnd, &rc);
    return { rc.right, rc.bottom };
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
bool Window::IsMaximized()
{
    return _isMaximized;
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

bool Window::IsTitleBarButtonsVisible()
{
    return _IsTitleBarButtonsVisible;
}
void Window::IsTitleBarButtonsVisible(bool value)
{
    if (_IsTitleBarButtonsVisible != value)
    {
        _IsTitleBarButtonsVisible = value;
        UpdateCaptionButtonsHeightAndVisible();
    }
}

double Window::TitleBarHeight()
{
    return _TitleBarHeight;
}
void Window::TitleBarHeight(double value)
{
    if (_TitleBarHeight != value)
    {
        _TitleBarHeight = value;
        UpdateWindowTitleBarSize();
    }
}

winrt::IslandCore::TitleBarButtonHeightOption Window::TitleBarButtonHeightOption()
{
    return _TitleBarButtonHeightOption;
}
void Window::TitleBarButtonHeightOption(IslandCore::TitleBarButtonHeightOption const& value)
{
    if (_TitleBarButtonHeightOption != value)
    {
        _TitleBarButtonHeightOption = value;
        UpdateCaptionButtonsHeightAndVisible();
    }
}

//winrt::Windows::UI::Xaml::Media::Brush Window::Background()
//{
//    return _rootContainer.Background();
//}

//void Window::Background(Windows::UI::Xaml::Media::Brush const& value)
//{
//    _rootContainer.Background(value);
//}

//winrt::Windows::UI::Xaml::BrushTransition Window::BackgroundTransition()
//{
//    return _rootContainer.BackgroundTransition();
//}

//void Window::BackgroundTransition(Windows::UI::Xaml::BrushTransition const& value)
//{
//    _rootContainer.BackgroundTransition(value);
//}

winrt::Windows::UI::Xaml::ElementTheme Window::RequestedTheme()
{
    return _rootContainer.RequestedTheme();
}

void Window::RequestedTheme(winrt::Windows::UI::Xaml::ElementTheme const& value)
{
    _rootContainer.RequestedTheme(value);
}

winrt::Windows::UI::Xaml::ElementTheme Window::ActualTheme()
{
    return _rootContainer.ActualTheme();
}

winrt::Windows::Foundation::Collections::IVector<winrt::Windows::UI::Xaml::UIElement> Window::PassthroughElements()
{
    return _PassthroughElements;
}

void Window::Move(int32_t x, int32_t y)
{
    SetWindowPos(_hWnd, nullptr, x, y, 0, 0, SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER);
}

void Window::Resize(int32_t width, int32_t height)
{
    SetWindowPos(_hWnd, nullptr, 0, 0, width, height, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER);
}

void Window::SetPosition(int32_t x, int32_t y, int32_t width, int32_t height)
{
    SetWindowPos(_hWnd, nullptr, x, y, width, height, SWP_NOACTIVATE | SWP_NOZORDER);
}

winrt::event_token Window::ActualThemeChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::UI::Xaml::FrameworkElement, winrt::Windows::Foundation::IInspectable> const& handler)
{
    return _rootContainer.ActualThemeChanged(handler);
}
void Window::ActualThemeChanged(winrt::event_token const& token) noexcept
{
    _rootContainer.ActualThemeChanged(token);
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
    _isDestroying = true;

    IslandHelper::RemoveCoreWindowParent(_hWnd);

    DestroyWindow(_hWnd);
    
    //if (auto oldContent = _contentPresenter.Content().try_as<Windows::UI::Xaml::FrameworkElement>())
    //{
    //    oldContent.ActualThemeChanged(_ContentActualThemeChangedEvent);
    //}

    _Closed(*this, nullptr);

    if (_desktopWindowTarget)
    {
        _desktopWindowTarget.Root(nullptr);
        _desktopWindowTarget.Close();
    }
    _windowXamlSource.Content(nullptr);
    _windowXamlSource.Close();

    Application::_current->RemoveWindow(_ClosedFromApplication);
}

void Window::OnClosedFromApplication(IInspectable const& sender, IInspectable const& args)
{
    OnClosed();
}

void Window::OnSizeChanged(int32_t width, int32_t height)
{
    if (_SizeChanged)
    {
        auto args = winrt::make_self<winrt::IslandCore::implementation::WindowSizeChangedEventArgs>();
        args->_Size = { width, height };
        _SizeChanged(*this, *args);
    }
}

void Window::OnRootContainerLoadedOnce()
{
    //AccentPolicy policy{};
    //policy.AccentState = AccentState::ACCENT_ENABLE_ACRYLICBLURBEHIND;
    //
    //auto result = IslandHelper::SetWindowCompositionAttribute(_hWnd, WindowCompositionAttribute::WCA_ACCENT_POLICY, &policy, sizeof(policy));

    Windows::UI::Xaml::Controls::Border border;
    Windows::UI::Xaml::Controls::Primitives::Popup popup;
    popup.Child(border);

    auto elements = _rootContainer.Children();
    {
        elements.Append(popup);

        popup.IsOpen(true);
        _popupRoot = Windows::UI::Xaml::Media::VisualTreeHelper::GetParent(border).try_as<Windows::UI::Xaml::FrameworkElement>();
        if (_popupRoot)
        {
            _popupRoot.RequestedTheme(_rootContainer.RequestedTheme());
        }

        popup.IsOpen(false);

        elements.RemoveAt(elements.Size() - 1);
    }
}
