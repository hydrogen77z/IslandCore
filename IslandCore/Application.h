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
        winrt::IslandCore::Window MainWindow();
        void MainWindow(winrt::IslandCore::Window const& value);
        winrt::Windows::Foundation::Collections::IVectorView<winrt::IslandCore::Window> Windows();
        winrt::IslandCore::QuitPolicy QuitPolicy();
        void QuitPolicy(winrt::IslandCore::QuitPolicy const& value);

        void Quit();

        winrt::event_token AllWindowClosed(winrt::Windows::Foundation::EventHandler<winrt::IslandCore::ApplicationAllWindowClosedEventArgs> const& handler);
        void AllWindowClosed(winrt::event_token const& token) noexcept;
        winrt::event_token QuitCompleted(winrt::Windows::Foundation::EventHandler<winrt::IslandCore::ApplicationQuitCompletedEventArgs> const& handler);
        void QuitCompleted(winrt::event_token const& token) noexcept;

        void OnLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e);
        void OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e);

        void RegisterWindow(winrt::IslandCore::Window const& window);
        void CloseWindow(winrt::IslandCore::implementation::Window* window);

        winrt::IslandCore::Window _mainWindow{ nullptr };
        winrt::IslandCore::QuitPolicy _quitPolicy{};
        winrt::Windows::Foundation::Collections::IVector<winrt::IslandCore::Window> _windows{ single_threaded_vector<winrt::IslandCore::Window>() };
        winrt::event<winrt::Windows::Foundation::EventHandler<winrt::IslandCore::ApplicationAllWindowClosedEventArgs>> _AllWindowClosed;
        winrt::event<winrt::Windows::Foundation::EventHandler<winrt::IslandCore::ApplicationQuitCompletedEventArgs>> _QuitCompleted;

        winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager _windowXamlManager{ nullptr };
        winrt::Windows::UI::ViewManagement::UISettings _settings{ nullptr };

        static Application* _current;
    };
}
namespace winrt::IslandCore::factory_implementation
{
    struct Application : ApplicationT<Application, implementation::Application>
    {};
}
