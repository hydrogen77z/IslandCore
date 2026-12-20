#include "pch.h"

#include "App.h"
#include "MainPage.h"

using winrt::NewIslandCpp::implementation::App;

App::App()
{
#if defined _DEBUG && !defined DISABLE_XAML_GENERATED_BREAK_ON_UNHANDLED_EXCEPTION
    UnhandledException([this](IInspectable const&, Windows::UI::Xaml::UnhandledExceptionEventArgs const& e)
    {
        if (IsDebuggerPresent())
        {
            auto errorMessage = e.Message();
            __debugbreak();
        }
    });
#endif

    //InitializeXamlManager();
}

void App::OnIslandLaunched(winrt::Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e)
{
    _window = NewIslandCpp::MainWindow{};
    _window.Title(L"IslandCore with C++");

    _window.Content(NewIslandCpp::MainPage{});
    _window.Activate();
}
