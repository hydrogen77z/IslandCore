#include "pch.h"
#include "WindowSizeChangedEventArgs.h"
#include "WindowSizeChangedEventArgs.g.cpp"

namespace winrt::IslandCore::implementation
{
    winrt::Windows::Graphics::SizeInt32 WindowSizeChangedEventArgs::Size()
    {
        return _Size;
    }
}
