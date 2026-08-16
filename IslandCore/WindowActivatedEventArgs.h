#pragma once
#include "WindowActivatedEventArgs.g.h"

namespace winrt::IslandCore::implementation
{
    struct WindowActivatedEventArgs : WindowActivatedEventArgsT<WindowActivatedEventArgs>
    {
        WindowActivatedEventArgs() = default;

        winrt::IslandCore::WindowActivationState WindowActivationState();

        winrt::IslandCore::WindowActivationState _WindowActivationState;
    };
}
