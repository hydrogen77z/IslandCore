#pragma once
#include "App.xaml.g.h"

namespace winrt::NewIslandCpp::implementation
{
    struct App : AppT<App>
    {
        App();
        void OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const&);

        IslandCore::Window _window{ nullptr };
    };
}
