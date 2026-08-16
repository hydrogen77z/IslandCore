#pragma once
#include "WindowSizeChangedEventArgs.g.h"

namespace winrt::IslandCore::implementation
{
    struct WindowSizeChangedEventArgs : WindowSizeChangedEventArgsT<WindowSizeChangedEventArgs>
    {
        WindowSizeChangedEventArgs() = default;

        winrt::Windows::Foundation::Size Size();
        int32_t Width();
        int32_t Height();

        int32_t _Width{};
        int32_t _Height{};
    };
}
