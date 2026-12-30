#pragma once
#include "Helpers.TeachingTipHelper.g.h"

namespace winrt::IslandCore::Helpers::implementation
{
    struct TeachingTipHelper
    {
        TeachingTipHelper() = default;

        static winrt::Windows::UI::Xaml::DependencyProperty IsFixOpeningAnimationProperty();
        static bool GetIsFixOpeningAnimation(winrt::Windows::UI::Xaml::FrameworkElement const& element);
        static void SetIsFixOpeningAnimation(winrt::Windows::UI::Xaml::FrameworkElement const& element, bool value);

        static void FixOpeningAnimation(winrt::Windows::UI::Xaml::FrameworkElement const& teachingTip);
    };
}
namespace winrt::IslandCore::Helpers::factory_implementation
{
    struct TeachingTipHelper : TeachingTipHelperT<TeachingTipHelper, implementation::TeachingTipHelper>
    {
    };
}
