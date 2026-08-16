using System;
using System.Threading;
using Windows.System;
using Windows.ApplicationModel.Activation;
using IslandCore;
using IslandCore.Helpers;

namespace NewIslandCS;

public sealed partial class App : IslandCore.Application
{
    private IslandCore.Window _window;

    public App()
    {
        InitializeComponent();

        // This line of code is responsible for initialization.
        InitializeXamlManager();
    }

    protected override void OnLaunched(LaunchActivatedEventArgs args)
    {
        // In C#, you need to handle the SynchronizationContext separately.
        var context = new DispatcherQueueSynchronizationContext(DispatcherQueue.GetForCurrentThread());
        SynchronizationContext.SetSynchronizationContext(context);

        base.OnLaunched(args);
    }

    protected override void OnIslandLaunched(LaunchActivatedEventArgs e)
    {
        _window = new()
        {
            Title = "C# IslandCore Window",
            Content = new MainPage(),
        };
        _window.Activate();
    }
}
