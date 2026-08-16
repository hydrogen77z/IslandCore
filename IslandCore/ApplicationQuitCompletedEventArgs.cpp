#include "pch.h"
#include "ApplicationQuitCompletedEventArgs.h"
#include "ApplicationQuitCompletedEventArgs.g.cpp"

namespace winrt::IslandCore::implementation
{
    int32_t ApplicationQuitCompletedEventArgs::ExitCode()
    {
        return _ExitCode;
    }
    void ApplicationQuitCompletedEventArgs::ExitCode(int32_t value)
    {
        _ExitCode = value;
    }
}
