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
    
    //Windows::UI::Xaml::Controls::Border border;
    //
    //border.BorderThickness({ 1,1,1,1 });
    //border.BorderBrush(Windows::UI::Xaml::Media::SolidColorBrush{ Windows::UI::Colors::Red() });
    //border.Margin({ 48,48,48,48 });
    //
    //Windows::UI::Xaml::Controls::Border border2;
    //
    //border2.BorderThickness({ 1,1,1,1 });
    //border2.BorderBrush(Windows::UI::Xaml::Media::SolidColorBrush{ Windows::UI::Colors::Red() });
    //border2.Margin({ 48,48,48,48 });

    _window = BlankApp1::MainWindow{};
    _window.Title(L"DesktopWindowXamlSource");
    //_window.ExtendsContentIntoTitleBar(true);
    //_window.Content(border);
    //_window.Activate();


    //_window2 = IslandCore::Window{};
    //_window2.Title(L"DesktopWindowXamlSource2");
    //_window2.ExtendsContentIntoTitleBar(true);
    //_window2.Content(border2);
    //_window2.Activate();
    
    BlankApp1::MainPage page{};
    _window.Content(page);
    //_window.Activate();
    
    page.Loaded([this](auto const&, auto const&)
    {
        _window.Activate();
    });
}