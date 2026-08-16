#pragma once
#include "Helpers.PopupHelper.g.h"

namespace winrt::IslandCore::Helpers::implementation
{
    struct PopupHelper
    {
        PopupHelper() = default;

        static winrt::Windows::UI::Xaml::DependencyProperty IsThemeAwareProperty();
        static winrt::Windows::UI::Xaml::DependencyProperty PopupNameProperty();

        static winrt::Windows::UI::Xaml::DependencyProperty FixTeachingTipOpeningAnimationProperty();
        
        static bool GetIsThemeAware(winrt::Windows::UI::Xaml::DependencyObject const& element);
        static void SetIsThemeAware(winrt::Windows::UI::Xaml::DependencyObject const& element, bool value);

        static hstring GetPopupName(winrt::Windows::UI::Xaml::DependencyObject const& element);
        static void SetPopupName(winrt::Windows::UI::Xaml::DependencyObject const& element, hstring const& value);

        static bool GetFixTeachingTipOpeningAnimation(winrt::Windows::UI::Xaml::DependencyObject const& element);
        static void SetFixTeachingTipOpeningAnimation(winrt::Windows::UI::Xaml::DependencyObject const& element, bool value);

        static void EnableThemeAwareCore(winrt::Windows::UI::Xaml::FrameworkElement const& element);
        static void FixTeachingTipOpeningAnimationCore(winrt::Windows::UI::Xaml::Controls::ContentControl const& teachingtip);

        static IslandCore::Window GetWindowFromOpenedPopup(Windows::UI::Xaml::Controls::Primitives::Popup const& openedPopup);
    };
}
namespace winrt::IslandCore::Helpers::factory_implementation
{
    struct PopupHelper : PopupHelperT<PopupHelper, implementation::PopupHelper>
    {};
}
