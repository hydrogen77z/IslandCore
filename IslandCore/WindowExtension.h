#pragma once
#include "WindowExtension.g.h"

namespace winrt::IslandCore::implementation
{
    struct WindowExtension
    {
        WindowExtension() = default;

        static bool IsXamlBackgroundTransparent();
        static void IsXamlBackgroundTransparent(bool value);
        static bool IsSupportSystemBackdrop();
        static winrt::IslandCore::SystemBackdropType GetWindowSystemBackdrop(winrt::Windows::UI::WindowId const& windowId);
        static void SetWindowSystemBackdrop(winrt::Windows::UI::WindowId const& windowId, winrt::IslandCore::SystemBackdropType const& backdropType);
    };
}
namespace winrt::IslandCore::factory_implementation
{
    struct WindowExtension : WindowExtensionT<WindowExtension, implementation::WindowExtension>
    {
    };
}
