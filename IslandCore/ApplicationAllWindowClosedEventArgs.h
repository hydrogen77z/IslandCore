#pragma once
#include "ApplicationAllWindowClosedEventArgs.g.h"
#include "Window.h"

namespace winrt::IslandCore::implementation
{
    struct ApplicationAllWindowClosedEventArgs : ApplicationAllWindowClosedEventArgsT<ApplicationAllWindowClosedEventArgs>
    {
        ApplicationAllWindowClosedEventArgs() = default;

        winrt::IslandCore::Window LastClosedWindow();

        winrt::IslandCore::implementation::Window* _LastClosedWindow{ nullptr };
    };
}
