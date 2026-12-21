#include "pch.h"
#include "MainPage.h"
#include "MainPage.g.cpp"
#include "App.h"

using winrt::BlankApp1::implementation::MainPage;

MainPage::MainPage()
{
    InitializeComponent();

    //NumberBox1().ActualThemeChanged([this](FrameworkElement const& sender, IInspectable const& args)
    //{
    //    auto theme = sender.ActualTheme();
    //    auto popup = sender.as<Windows::UI::Xaml::Controls::IControlProtected>().GetTemplateChild(L"UpDownPopup").as<Windows::UI::Xaml::Controls::Primitives::Popup>();
    //    popup.RequestedTheme(theme);
    //    if (auto frameworkChild = popup.Child().try_as<FrameworkElement>())
    //    {
    //        frameworkChild.RequestedTheme(theme);
    //    }
    //});
    //IslandCore::Helpers::PopupHelper::SetIsThemeAware(NumberBox1(), true);

    IslandCore::Helpers::XamlSourceHelper::IsBackgroundTransparent(true);
    //Microsoft::UI::Xaml::Controls::BackdropMaterial::SetApplyToRootOrPageBackground(*this, true);

    auto const& window = App::_current->_window;
    window.WindowBackdropType(IslandCore::WindowBackdropType::Mica);
    window.ExtendsContentIntoTitleBar(true);
    window.SetTitleBar(MainTitleBar());
    window.PassthroughElements().Append(SuggestBox());
    //ResetBackground(false);

    // Important
    IslandCore::Helpers::ToolTipHelper::SetExtendedToolTipStyle();
    IslandCore::Helpers::ToolTipHelper::SetGlobalToolTipThemeProvider(*this);

    //Windows::ApplicationModel::Resources::ResourceLoader loader;
    auto loader = Windows::ApplicationModel::Resources::ResourceLoader::GetForCurrentView(L"BlankApp1/Resources");
    auto string = loader.GetString(L"Click/Content");

    Loaded([window, this](IInspectable const& sender, Windows::UI::Xaml::RoutedEventArgs const& args)
    {
        RootNavigation().PaneTitle(L" ");
        RootNavigation().PaneTitle(L"");
    });
}

winrt::Windows::Foundation::IAsyncAction MainPage::Button_Click(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    Windows::UI::Xaml::Controls::ContentDialog dialog;
    dialog.XamlRoot(this->XamlRoot());
    dialog.Title(box_value(L"Title"));
    dialog.Content(box_value(L"This is a test ContentDialog for ExtendsContentIntoTitleBar when show the dialog!"));
    dialog.PrimaryButtonText(L"Save");
    dialog.SecondaryButtonText(L"Don't Save");
    dialog.CloseButtonText(L"Cancel");

    //dialog.PrimaryButtonStyle(Windows::UI::Xaml::Application::Current().Resources().Lookup(box_value(L"AccentButtonStyle")).as<Windows::UI::Xaml::Style>());
    dialog.DefaultButton(Windows::UI::Xaml::Controls::ContentDialogButton::Primary);

    dialog.Style(Windows::UI::Xaml::Application::Current().Resources().Lookup(box_value(L"ExtendedContentDialogStyle")).as<Windows::UI::Xaml::Style>());
    dialog.RequestedTheme(RequestedTheme());
    //Windows::UI::Xaml::VisualStateManager::GoToState(dialog, L"AccentColorBorder", true);

    co_await dialog.ShowAsync();
}

void MainPage::ExtendToggleSwitch_Toggled(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    App::_current->_window.ExtendsContentIntoTitleBar(ExtendToggleSwitch().IsOn());
}

void MainPage::ComboBox_SelectionChanged(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::Controls::SelectionChangedEventArgs const& e)
{
    auto theme = (Windows::UI::Xaml::ElementTheme)ThemeComboBox().SelectedIndex();
    RequestedTheme(theme);

    bool islight = ActualTheme() == Windows::UI::Xaml::ElementTheme::Light;
    ResetBackground(islight);
}

void MainPage::NewThreadMethod()
{

}

winrt::Windows::Foundation::IAsyncAction MainPage::Button_Click_1(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    Windows::UI::WindowManagement::AppWindow window = co_await Windows::UI::WindowManagement::AppWindow::TryCreateAsync();
    Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetAppWindowContent(window, Windows::UI::Xaml::Controls::Page{});
    auto shown = co_await window.TryShowAsync();
    OutputDebugStringW(L"Test");
    //window.Completed([](Windows::Foundation::IAsyncOperation<Windows::UI::WindowManagement::AppWindow> const& asyncInfo, Windows::Foundation::AsyncStatus asyncStatus)
    //{
    //    Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetAppWindowContent(asyncInfo.get(), Windows::UI::Xaml::Controls::Page{});
    //    auto shown = asyncInfo.get().TryShowAsync().get();
    //});

    //Tips().IsOpen(true);
}

void MainPage::ThemeComboBox_DropDownOpened(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::Foundation::IInspectable const& e)
{}


void MainPage::Button_Click_2(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{

}

void MainPage::ResetBackground(bool islight)
{
    auto acrylic = Resources().Lookup(box_value(L"PageAcrylic")).as<Windows::UI::Xaml::Media::AcrylicBrush>();

    auto dark = Windows::UI::ColorHelper::FromArgb(0xff, 0x20, 0x20, 0x20);
    auto light = Windows::UI::ColorHelper::FromArgb(0xff, 0xf3, 0xf3, 0xf3);

    acrylic.FallbackColor(islight ? light : dark);
    acrylic.TintColor(islight ? light : dark);
}
void MainPage::Tips_Closing(winrt::Microsoft::UI::Xaml::Controls::TeachingTip const& sender, winrt::Microsoft::UI::Xaml::Controls::TeachingTipClosedEventArgs const& args)
{
    //SuggestBox().Focus(Windows::UI::Xaml::FocusState::Unfocused);
    //SetFocus(nullptr);
    //SetFocus((HWND)App::_current->_window.Handle().Value);
}

void MainPage::SuggestBox_GotFocus(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    OutputDebugStringW(L"Focused");
}
