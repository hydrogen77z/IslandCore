#include "pch.h"
#include "IslandHelper.h"
#include "Application.h"
#include "Application.g.cpp"

using winrt::IslandCore::implementation::Application;

Application* Application::_current{ nullptr };

Application::Application()
{
    _current = this;

    IslandHelper::LoadResizeSyncInterface(this);
    IslandHelper::InitializeWindowThemeFunction();
}

void Application::InitializeXamlManager()
{
    if (_windowXamlManager == nullptr)
    {
        _windowXamlManager = Windows::UI::Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    }
}

int32_t Application::RunMessageLoop()
{
    InitializeXamlManager();

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int32_t>(msg.wParam);
}

winrt::IslandCore::Application Application::Current()
{
    return *_current;
}

void Application::Quit()
{
    if (_alwaysQuit)
    {
        return;
    }

    _alwaysQuit = true;

    _quitForWindows(*this, nullptr);
    _QuitCompleted(*this, nullptr);

    PostQuitMessage(0);
}

winrt::event_token Application::QuitCompleted(winrt::Windows::Foundation::EventHandler<IInspectable> const& handler)
{
    return _QuitCompleted.add(handler);
}

void Application::QuitCompleted(winrt::event_token const& token) noexcept
{
    _QuitCompleted.remove(token);
}

void Application::OnLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e)
{
    IslandHelper::LoadCoreWindow();

    _settings = Windows::UI::ViewManagement::UISettings();
    Windows::System::DispatcherQueue::GetForCurrentThread().TryEnqueue([this, e]
    {
        overridable().OnIslandLaunched(e);
    });
}

void Application::OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e)
{}

winrt::event_token Application::AddWindow(winrt::Windows::Foundation::EventHandler<IInspectable> const& handler)
{
    return _quitForWindows.add(handler);
}
void Application::RemoveWindow(winrt::event_token const& token)
{
    _quitForWindows.remove(token);

    if (!_quitForWindows)
    {
        Quit();
    }
}
