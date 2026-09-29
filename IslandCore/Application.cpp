#include "pch.h"
#include "IslandHelper.h"
#include "Application.h"
#include "Application.g.cpp"

#include "ApplicationQuitCompletedEventArgs.h"
#include "ApplicationAllWindowClosedEventArgs.h"

using winrt::IslandCore::implementation::Application;

Application* Application::_current{ nullptr };

Application::Application()
{
    _current = this;
    IslandHelper::InitializeWindowThemeFunction();
}

void Application::InitializeXamlManager()
{
    _windowXamlManager = Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
}

int32_t Application::RunMessageLoop()
{
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return (int32_t)msg.wParam;
}

winrt::IslandCore::Application Application::Current()
{
    return *_current;
}

winrt::IslandCore::Window Application::MainWindow()
{
    return _mainWindow;
}

void Application::MainWindow(winrt::IslandCore::Window const& value)
{
    _mainWindow = value;
}

winrt::Windows::Foundation::Collections::IVectorView<winrt::IslandCore::Window> Application::Windows()
{
    return _windows.GetView();
}

winrt::IslandCore::QuitPolicy Application::QuitPolicy()
{
    return _quitPolicy;
}

void Application::QuitPolicy(winrt::IslandCore::QuitPolicy const& value)
{
    _quitPolicy = value;
}

void Application::Quit()
{
    auto args = make_self<implementation::ApplicationQuitCompletedEventArgs>();
    _QuitCompleted(*this, *args);

    PostQuitMessage(args->_ExitCode);
}

winrt::event_token Application::AllWindowClosed(winrt::Windows::Foundation::EventHandler<winrt::IslandCore::ApplicationAllWindowClosedEventArgs> const& handler)
{
    return _AllWindowClosed.add(handler);
}

void Application::AllWindowClosed(winrt::event_token const& token) noexcept
{
    _AllWindowClosed.remove(token);
}

winrt::event_token Application::QuitCompleted(winrt::Windows::Foundation::EventHandler<winrt::IslandCore::ApplicationQuitCompletedEventArgs> const& handler)
{
    return _QuitCompleted.add(handler);
}

void Application::QuitCompleted(winrt::event_token const& token) noexcept
{
    _QuitCompleted.remove(token);
}

void Application::OnLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e)
{
    _settings.Windows::UI::ViewManagement::UISettings::UISettings();

    Windows::System::DispatcherQueue::GetForCurrentThread().TryEnqueue([this, e]
    {
        overridable().OnIslandLaunched(e);
    });
}

void Application::OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e)
{}

void Application::RegisterWindow(winrt::IslandCore::Window const& window)
{
    _windows.Append(window);

    if (_mainWindow == nullptr)
    {
        _mainWindow = window;
    }
}

void Application::CloseWindow(winrt::IslandCore::implementation::Window* window)
{
    uint32_t index;
    if (auto exist = _windows.IndexOf(*window, index))
    {
        _windows.RemoveAt(index);
    }

    auto empty = _windows.Size() == 0;
    if (empty)
    {
        auto args = make_self<implementation::ApplicationAllWindowClosedEventArgs>();
        args->_LastClosedWindow = window;
        _AllWindowClosed(*this, *args);
    }

    if (_quitPolicy == winrt::IslandCore::QuitPolicy::OnMainWindowClosed && get_abi(_mainWindow) == window)
    {
        _mainWindow = nullptr;
        Quit();
        return;
    }

    if (_quitPolicy != winrt::IslandCore::QuitPolicy::OnExplicitQuit && empty)
    {
        Quit();
        return;
    }
}
