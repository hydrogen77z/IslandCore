#include "pch.h"
#include "WindowActivatedEventArgs.h"
#include "WindowActivatedEventArgs.g.cpp"

namespace winrt::IslandCore::implementation
{
    winrt::IslandCore::WindowActivationState WindowActivatedEventArgs::WindowActivationState()
    {
        return _WindowActivationState;
    }
}
