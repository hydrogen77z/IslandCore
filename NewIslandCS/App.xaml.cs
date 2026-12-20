using System.Threading;
using Windows.ApplicationModel.Activation;
using Windows.System;

namespace NewIslandCS;

public static class Programz
{
    [global::System.CodeDom.Compiler.GeneratedCodeAttribute("Microsoft.Windows.UI.Xaml.Build.Tasks", " 10.0.26100.9457")]
    [global::System.Diagnostics.DebuggerNonUserCodeAttribute()]
    [global::System.STAThread]
    static int aMain(string[] args)
    {
        var app = new App();

        int re = app.RunMessageLoop();

        return re;
    }
}

public sealed partial class App : IslandCore.Application
{
    private IslandCore.Window _window;

    public App()
    {
        InitializeComponent();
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
