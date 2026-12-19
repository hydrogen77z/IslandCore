#include "pch.h"
#include "MainPage.h"
#include "MainPage.g.cpp"
#include "App.h"

using winrt::BlankApp1::implementation::MainPage;

MainPage::MainPage()
{
    InitializeComponent();

    IslandCore::Helpers::XamlSourceTransparencyHelper::IsBackgroundTransparent(true);
    //Microsoft::UI::Xaml::Controls::BackdropMaterial::SetApplyToRootOrPageBackground(*this, true);

    auto const& window = App::_current->_window;
    window.WindowBackdropType(IslandCore::WindowBackdropType::Mica);
    window.ExtendsContentIntoTitleBar(true);
    window.SetTitleBar(MainTitleBar());
    window.PassthroughElements().Append(SuggestBox());
    //ResetBackground(false);

    // Important
    IslandCore::Helpers::ToolTipHelper::SetNewDefaultToolTipStyle();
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
    dialog.DefaultButton(Windows::UI::Xaml::Controls::ContentDialogButton::Primary);
    dialog.Style(Windows::UI::Xaml::Application::Current().Resources().Lookup(box_value(L"DefaultContentDialogStyle")).as<Windows::UI::Xaml::Style>());
    dialog.RequestedTheme(RequestedTheme());
    Windows::UI::Xaml::VisualStateManager::GoToState(dialog, L"AccentColorBorder", true);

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

void MainPage::Button_Click_1(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    Tips().IsOpen(true);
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
