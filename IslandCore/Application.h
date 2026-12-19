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
        winrt::IslandCore::QuitPolicy QuitPolicy();
        void QuitPolicy(winrt::IslandCore::QuitPolicy const& value);

        void Quit();

        winrt::event_token QuitCompleted(winrt::Windows::Foundation::EventHandler<IInspectable> const& handler);
        void QuitCompleted(winrt::event_token const& token) noexcept;

        void OnLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e);
        void OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e);

        void AddWindow();
        void ReleaseWindow();

        winrt::IslandCore::QuitPolicy _quitPolicy{};
        winrt::event<winrt::Windows::Foundation::EventHandler<IInspectable>> _QuitCompleted;

        winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager _windowXamlManager{ nullptr };
        winrt::Windows::UI::ViewManagement::UISettings _settings{ nullptr };

        uint32_t _windowNumbers{ 0 };

        static Application* _current;
    };
}
namespace winrt::IslandCore::factory_implementation
{
    struct Application : ApplicationT<Application, implementation::Application>
    {};
}
