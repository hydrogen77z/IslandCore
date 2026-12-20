using IslandCore;
using System;
using System.Linq;
using System.Threading;
using Windows.ApplicationModel.Activation;
using Windows.System;
using Windows.UI.Xaml;

namespace App1;

/// <summary>
/// Provides application-specific behavior to supplement the default <see cref="Application"/> class.
/// </summary>
public sealed partial class App : IslandCore.Application
{
    public static App _current;
    public IslandCore.Window _window;
    /// <summary>
    /// Initializes the singleton application object. This is the first line of authored code
    /// executed, and as such is the logical equivalent of main() or WinMain().
    /// </summary>
    public App()
    {
        _current = this;
    }

    protected override void OnLaunched(LaunchActivatedEventArgs args)
    {
        var context = new DispatcherQueueSynchronizationContext(DispatcherQueue.GetForCurrentThread());
        SynchronizationContext.SetSynchronizationContext(context);

        base.OnLaunched(args);
    }

    protected override void OnIslandLaunched(LaunchActivatedEventArgs e)
    {
        ResourceDictionary styles = new()
        {
            Source = new Uri("ms-appx:///Styles/Styles.xaml"),
        };
        Resources.MergedDictionaries.Append(styles);

        _window = new()
        {
            Title = "DesktopWindowXamlSource with C#",
            ExtendsContentIntoTitleBar = true,
        };

        _window.Content = new MainPage();
        _window.Activate();
    }
}
