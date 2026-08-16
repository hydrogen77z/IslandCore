#include "pch.h"
#include "WindowClosingEventArgs.h"
#include "WindowClosingEventArgs.g.cpp"

namespace winrt::IslandCore::implementation
{
    bool WindowClosingEventArgs::Cancel()
    {
        return _Cancel;
    }
    void WindowClosingEventArgs::Cancel(bool value)
    {
        _Cancel = value;
    }
}
