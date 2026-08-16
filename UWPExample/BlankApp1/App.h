#pragma once
#include "App.xaml.g.h"

namespace winrt::BlankApp1::implementation
{
    struct App : AppT<App>
    {
        App();
        void OnIslandLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs const& e);

        static App* _current;
        winrt::IslandCore::Window _window{ nullptr };
        winrt::IslandCore::Window _window2{ nullptr };
    };
}
