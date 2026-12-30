#pragma once
#include "WindowSizeChangedEventArgs.g.h"

namespace winrt::IslandCore::implementation
{
    struct WindowSizeChangedEventArgs : WindowSizeChangedEventArgsT<WindowSizeChangedEventArgs>
    {
        WindowSizeChangedEventArgs() = default;

        winrt::Windows::Graphics::SizeInt32 Size();

        winrt::Windows::Graphics::SizeInt32 _Size{};
    };
}
