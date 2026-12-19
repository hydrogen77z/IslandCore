#include "pch.h"
#include "IslandHelper.h"
#include "Application.h"
#include "Application.g.cpp"

using winrt::IslandCore::implementation::Application;

Application* Application::_current{ nullptr };

Application::Application()
{
    _current = this;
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
    _settings.Windows::UI::ViewManagement::UISettings::UISettings();

    Windows::System::DispatcherQueue::GetForCurrentThread().TryEnqueue([this, e]
    {
        overridable().OnIslandLaunched(e);
    });
}

void Application::OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e)
{}

void Application::AddWindow()
{
    _windowNumbers++;
}

void Application::ReleaseWindow()
{
    _windowNumbers--;
    if (_windowNumbers == 0 && _quitPolicy == QuitPolicy::OnAllWindowsClosed)
    {
        Quit();
    }
}
