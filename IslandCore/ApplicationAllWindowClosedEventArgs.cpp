#include "pch.h"
#include "ApplicationAllWindowClosedEventArgs.h"
#include "ApplicationAllWindowClosedEventArgs.g.cpp"

namespace winrt::IslandCore::implementation
{
    winrt::IslandCore::Window ApplicationAllWindowClosedEventArgs::LastClosedWindow()
    {
        return *_LastClosedWindow;
    }
}
