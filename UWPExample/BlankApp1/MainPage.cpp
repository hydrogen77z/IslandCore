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

    //IslandCore::Helpers::XamlSourceHelper::IsBackgroundTransparent(true);
    //Microsoft::UI::Xaml::Controls::BackdropMaterial::SetApplyToRootOrPageBackground(*this, true);

    auto& window = App::_current->_window;
    window.TitleBarHeight(48);
    window.PassthroughElements().Append(SuggestBox());
    //window.WindowBackdropType(IslandCore::WindowBackdropType::None);
    //window.SetTitleBar(MainTitleBar());
    //ResetBackground(false);

    //if (IslandCore::WindowExtension::IsSupportSystemBackdrop())
    //{
    //    IslandCore::WindowExtension::IsXamlBackgroundTransparent(true);
    //    IslandCore::WindowExtension::SetWindowSystemBackdrop(window.Handle(), IslandCore::SystemBackdropType::Acrylic);
    //}

    // Important
    //IslandCore::Helpers::ToolTipHelper::SetExtendedToolTipStyle();
    //IslandCore::Helpers::ToolTipHelper::SetGlobalToolTipThemeProvider(*this);

    //Windows::ApplicationModel::Resources::ResourceLoader loader;
    auto loader = Windows::ApplicationModel::Resources::ResourceLoader::GetForCurrentView(L"BlankApp1/Resources");
    auto string = loader.GetString(L"Click/Content");

    Loaded([this](IInspectable const& sender, Windows::UI::Xaml::RoutedEventArgs const& args)
    {
        RootNavigation().PaneTitle(L" ");
        RootNavigation().PaneTitle(L"");

        _pageAcrylic = Resources().Lookup(box_value(L"PageAcrylic")).as<Windows::UI::Xaml::Media::AcrylicBrush>();
    });

    window.ActualThemeChanged([this](Windows::UI::Xaml::FrameworkElement const& sender, Windows::Foundation::IInspectable const& args)
    {
        bool islight = sender.ActualTheme() == Windows::UI::Xaml::ElementTheme::Light;
        
        auto u = islight ? 0xf3 : 0x20;

        _pageAcrylic.TintColor(Windows::UI::ColorHelper::FromArgb(0xff, u, u, u));
        _pageAcrylic.FallbackColor(Windows::UI::ColorHelper::FromArgb(0xff, u, u, u));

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
    App::_current->_window.RequestedTheme(theme);

    bool islight = ActualTheme() == Windows::UI::Xaml::ElementTheme::Light;
    ResetBackground(islight);
}

void MainPage::NewThreadMethod()
{

}

void MainPage::Button_Click_1(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    //window.Completed([](Windows::Foundation::IAsyncOperation<Windows::UI::WindowManagement::AppWindow> const& asyncInfo, Windows::Foundation::AsyncStatus asyncStatus)
    //{
    //    Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetAppWindowContent(asyncInfo.get(), Windows::UI::Xaml::Controls::Page{});
    //    auto shown = asyncInfo.get().TryShowAsync().get();
    //});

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

void MainPage::VisibleToggleSwitch_Toggled(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    App::_current->_window.IsTitleBarButtonsVisible(VisibleToggleSwitch().IsOn());
}

void MainPage::TitleBarButtonHeightComboBox_SelectionChanged(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::Controls::SelectionChangedEventArgs const& e)
{
    if (TitleBarButtonHeightComboBox().SelectedIndex() == 0)
    {
        // Handle Standard selection
        App::_current->_window.TitleBarButtonHeightOption(IslandCore::TitleBarButtonHeightOption::Standard);
    }
    else if (TitleBarButtonHeightComboBox().SelectedIndex() == 1)
    {
        // Handle Tall selection
        App::_current->_window.TitleBarButtonHeightOption(IslandCore::TitleBarButtonHeightOption::Tall);
    }
}

void MainPage::CreateMainPage_Click(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    Windows::UI::Xaml::Controls::Border border;

    border.BorderThickness({ 1,1,1,1 });
    border.BorderBrush(Windows::UI::Xaml::Media::SolidColorBrush{ Windows::UI::Colors::Black() });
    border.Margin({ 48, 48, 48, 48 });

    IslandCore::Window window;

    window.Title(L"DesktopWindowXamlSource");
    window.ExtendsContentIntoTitleBar(true);
    window.RequestedTheme(Windows::UI::Xaml::ElementTheme::Light);
    //window.Background(Windows::UI::Xaml::Media::SolidColorBrush{ Windows::UI::Colors::White() });
    //window.Content(border);
    window.Activate();
}

void MainPage::ShowPopup_Click(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    Popup1().IsOpen(true);

    auto popups = Windows::UI::Xaml::Media::VisualTreeHelper::GetOpenPopupsForXamlRoot(XamlRoot());
    auto counts = popups.Size();
    auto popup = popups.GetAt(0);

    auto popupRoot = Windows::UI::Xaml::Media::VisualTreeHelper::GetParent(popup.Child());
    auto name = winrt::get_class_name(popupRoot);

    auto host = Windows::UI::Xaml::Media::VisualTreeHelper::GetParent(popupRoot);
    hstring str;
    if (host)
    {
        str = winrt::get_class_name(host);
    }

    //Popup1().RequestedTheme();
}

void winrt::BlankApp1::implementation::MainPage::Button_Click_3(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::RoutedEventArgs const& e)
{
    Popup1().IsOpen(false);
}

void winrt::BlankApp1::implementation::MainPage::TintOpacitySlider_ValueChanged(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::Controls::Primitives::RangeBaseValueChangedEventArgs const& e)
{
    auto newValue = TintOpacitySlider().Value();
    _pageAcrylic.TintOpacity(newValue);
}

void winrt::BlankApp1::implementation::MainPage::TintLuminosityOpacitySlider_ValueChanged(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::UI::Xaml::Controls::Primitives::RangeBaseValueChangedEventArgs const& e)
{
    auto newValue = TintLuminosityOpacitySlider().Value();
    _pageAcrylic.TintLuminosityOpacity(newValue);
}
