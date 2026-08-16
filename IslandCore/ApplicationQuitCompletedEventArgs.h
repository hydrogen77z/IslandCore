#pragma once
#include "ApplicationQuitCompletedEventArgs.g.h"

namespace winrt::IslandCore::implementation
{
    struct ApplicationQuitCompletedEventArgs : ApplicationQuitCompletedEventArgsT<ApplicationQuitCompletedEventArgs>
    {
        ApplicationQuitCompletedEventArgs() = default;

        int32_t ExitCode();
        void ExitCode(int32_t value);

        int32_t _ExitCode{};
    };
}
