#pragma once
#include "WindowClosingEventArgs.g.h"

namespace winrt::IslandCore::implementation
{
    struct WindowClosingEventArgs : WindowClosingEventArgsT<WindowClosingEventArgs>
    {
        WindowClosingEventArgs() = default;

        bool Cancel();
        void Cancel(bool value);

        bool _Cancel{ false };
    };
}
