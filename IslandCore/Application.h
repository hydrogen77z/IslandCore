#pragma once
#include "Application.g.h"
#include "Window.h"

namespace winrt::IslandCore::implementation
{
    struct Application : ApplicationT<Application>
    {
        Application();

        void InitializeXamlManager();

        int32_t RunMessageLoop();

        static winrt::IslandCore::Application Current();

        void Quit();

        void OnLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e);
        void OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e);

        winrt::event_token QuitCompleted(winrt::Windows::Foundation::EventHandler<IInspectable> const& handler);
        void QuitCompleted(winrt::event_token const& token) noexcept;

        //winrt::event_token AddCloseEvent(winrt::Windows::Foundation::EventHandler<IInspectable> const& handler);
        //void RemoveCloseEvent(winrt::event_token const& token);
        winrt::event_token AddWindow(winrt::Windows::Foundation::EventHandler<IInspectable> const& handler);
        void RemoveWindow(winrt::event_token const& token);

        bool _alwaysQuit{};
        winrt::event<winrt::Windows::Foundation::EventHandler<IInspectable>> _QuitCompleted;

        winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager _windowXamlManager{ nullptr };
        winrt::Windows::UI::ViewManagement::UISettings _settings{ nullptr };

        winrt::event<winrt::Windows::Foundation::EventHandler<IInspectable>> _quitForWindows;

        static Application* _current;
    };
}
namespace winrt::IslandCore::factory_implementation
{
    struct Application : ApplicationT<Application, implementation::Application>
    {};
}
