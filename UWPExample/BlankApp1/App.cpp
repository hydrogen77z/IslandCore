#include "pch.h"
#include "App.h"

using winrt::BlankApp1::implementation::App;

App* App::_current{ nullptr };

App::App()
{
    _current = this;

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
}

void App::OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e)
{
    //auto window = Windows::UI::WindowManagement::AppWindow::TryCreateAsync();
    //
    //window.Completed([](Windows::Foundation::IAsyncOperation<Windows::UI::WindowManagement::AppWindow> const& asyncInfo, Windows::Foundation::AsyncStatus asyncStatus)
    //{
    //    Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetAppWindowContent(asyncInfo.get(), Windows::UI::Xaml::Controls::Page{});
    //    auto shown = asyncInfo.get().TryShowAsync().get();
    //});

    //IslandCore::Window a;
    Windows::UI::Xaml::ResourceDictionary styles;
    styles.Source(Windows::Foundation::Uri{ L"ms-appx:///BlankApp1/Styles.xaml" });
    Resources().MergedDictionaries().Append(styles);
    
    _window = BlankApp1::MainWindow{};
    _window.Title(L"DesktopWindowXamlSource");
    _window.ExtendsContentIntoTitleBar(true);
    
    _window.Content(BlankApp1::MainPage{});
    _window.Activate();
    
    BlankApp1::MainPage page{};
    _window.Content(page);
    
    page.Loaded([this](auto const&, auto const&)
    {
        _window.Activate();
    });
}