using IslandCore.Helpers;
using System;
using System.Buffers;
using Windows.ApplicationModel.Core;
using Windows.UI;
using Windows.UI.ViewManagement;
using Windows.UI.Xaml;
using Windows.UI.Xaml.Controls;

namespace App1;

/// <summary>
/// An empty page that can be used on its own or navigated to within a <see cref="Frame">.
/// </summary>
public sealed partial class MainPage : Page
{
    public MainPage()
    {
        InitializeComponent();

        XamlSourceTransparencyHelper.IsBackgroundTransparent = true;

        App._current._window.WindowBackdropType = IslandCore.WindowBackdropType.Mica;
    }

    public async void Button_Click(object sender, RoutedEventArgs e)
    {
        ContentDialog dialog = new()
        {
            Title = "Title",
            Content = "This is a test ContentDialog for ExtendsContentIntoTitleBar when show the dialog!",
            PrimaryButtonText = "Save",
            SecondaryButtonText = "Don't Save",
            CloseButtonText = "Cancel",
            DefaultButton = ContentDialogButton.Primary,
            Style = (Style)App.Current.Resources["DefaultContentDialogStyle"],
            XamlRoot = this.XamlRoot,
        };

        await dialog.ShowAsync();
    }

    private void Button_Click_1(object sender, RoutedEventArgs e)
    {
        Tips.IsOpen = true;
    }

    private void ThemeComboBox_SelectionChanged(object sender, SelectionChangedEventArgs e)
    {
        var theme = (ElementTheme)ThemeComboBox.SelectedIndex;
        RequestedTheme = theme;
    }

    private void ExtendToggleSwitch_Toggled(object sender, RoutedEventArgs e)
    {
        App._current._window.ExtendsContentIntoTitleBar = ExtendToggleSwitch.IsOn;
    }
}
