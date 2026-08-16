#pragma once
#include "Helpers.XamlSourceTransparencyHelper.g.h"

namespace winrt::IslandCore::Helpers::implementation
{
    struct XamlSourceTransparencyHelper
    {
        static bool IsBackgroundTransparent();
        static void IsBackgroundTransparent(bool value);

        static bool IsSupportMicaBackdrop();
    };
}
namespace winrt::IslandCore::Helpers::factory_implementation
{
    struct XamlSourceTransparencyHelper : XamlSourceTransparencyHelperT<XamlSourceTransparencyHelper, implementation::XamlSourceTransparencyHelper>
    {
    };
}
