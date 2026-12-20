#pragma once
#include "Helpers.XamlSourceHelper.g.h"

namespace winrt::IslandCore::Helpers::implementation
{
    struct XamlSourceHelper
    {
        static bool IsBackgroundTransparent();
        static void IsBackgroundTransparent(bool value);

        static bool IsSupportMicaBackdrop();
    };
}
namespace winrt::IslandCore::Helpers::factory_implementation
{
    struct XamlSourceHelper : XamlSourceHelperT<XamlSourceHelper, implementation::XamlSourceHelper>
    {
    };
}
