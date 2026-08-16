#pragma once
#include "Helpers.ToolTipHelper.g.h"

namespace winrt::IslandCore::Helpers::implementation
{
    struct ToolTipHelper
    {
        static winrt::Windows::UI::Xaml::DependencyProperty IsThemeAwareProperty();
        static bool GetIsThemeAware(winrt::Windows::UI::Xaml::DependencyObject const& element);
        static void SetIsThemeAware(winrt::Windows::UI::Xaml::DependencyObject const& element, bool value);

        static void SetNewDefaultToolTipStyle();
        static void SetGlobalToolTipThemeProvider(winrt::Windows::UI::Xaml::FrameworkElement const& element);

        static winrt::Windows::UI::Xaml::FrameworkElement _GlobalProvider;
    };
}
namespace winrt::IslandCore::Helpers::factory_implementation
{
    struct ToolTipHelper : ToolTipHelperT<ToolTipHelper, implementation::ToolTipHelper>
    {
    };
}
