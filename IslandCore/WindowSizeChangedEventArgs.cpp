#include "pch.h"
#include "WindowSizeChangedEventArgs.h"
#include "WindowSizeChangedEventArgs.g.cpp"

namespace winrt::IslandCore::implementation
{
    winrt::Windows::Foundation::Size WindowSizeChangedEventArgs::Size()
    {
        return { (float)_Width, (float)_Height };
    }
    int32_t WindowSizeChangedEventArgs::Width()
    {
        return _Width;
    }
    int32_t WindowSizeChangedEventArgs::Height()
    {
        return _Height;
    }
}
