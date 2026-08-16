#pragma once
#include "ApplicationAllWindowClosedEventArgs.g.h"

namespace winrt::IslandCore::implementation
{
    struct ApplicationAllWindowClosedEventArgs : ApplicationAllWindowClosedEventArgsT<ApplicationAllWindowClosedEventArgs>
    {
        ApplicationAllWindowClosedEventArgs() = default;

        winrt::IslandCore::Window LastClosedWindow();

        winrt::IslandCore::Window _LastClosedWindow{ nullptr };
    };
}
