#include "pch.h"
#include "TeachingTipHelper.h"
#include "Helpers.TeachingTipHelper.g.cpp"

using winrt::IslandCore::Helpers::implementation::TeachingTipHelper;

static void OnIsFixOpeningAnimationPropertyChanged(winrt::Windows::UI::Xaml::DependencyObject const& element, winrt::Windows::UI::Xaml::DependencyPropertyChangedEventArgs const& args);

winrt::Windows::UI::Xaml::DependencyProperty TeachingTipHelper::IsFixOpeningAnimationProperty()
{
    static Windows::UI::Xaml::DependencyProperty _IsFixOpeningAnimationProperty =
        Windows::UI::Xaml::DependencyProperty::RegisterAttached(L"IsFixOpeningAnimation", xaml_typename<bool>(), xaml_typename<IslandCore::Helpers::TeachingTipHelper>(), Windows::UI::Xaml::PropertyMetadata{ box_value(false), OnIsFixOpeningAnimationPropertyChanged });

    return _IsFixOpeningAnimationProperty;
}
bool TeachingTipHelper::GetIsFixOpeningAnimation(winrt::Windows::UI::Xaml::FrameworkElement const& element)
{
    return element.GetValue(IsFixOpeningAnimationProperty()).as<bool>();
}
void TeachingTipHelper::SetIsFixOpeningAnimation(winrt::Windows::UI::Xaml::FrameworkElement const& element, bool value)
{
    element.SetValue(IsFixOpeningAnimationProperty(), box_value(value));
}

using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI::Core;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Controls::Primitives;

constexpr const wchar_t* _MUXC_TeachingTip_ClassName = L"Microsoft.UI.Xaml.Controls.TeachingTip";

static void OnIsFixOpeningAnimationPropertyChanged(DependencyObject const& element, DependencyPropertyChangedEventArgs const& args)
{
    if (auto newValue = args.NewValue().as<bool>())
    {
        if (get_class_name(element) == _MUXC_TeachingTip_ClassName)
        {
            auto teachingTip = element.as<FrameworkElement>();
            if (teachingTip.IsLoaded())
            {
                TeachingTipHelper::FixOpeningAnimation(teachingTip);
                return;
            }

            auto token = new event_token{};
            *token = teachingTip.Loaded([token](IInspectable const& sender, RoutedEventArgs const& args)
            {
                auto teachingTip = sender.as<FrameworkElement>();
                TeachingTipHelper::FixOpeningAnimation(teachingTip);

                teachingTip.Loaded(*token);
                delete token;
            });
        }
    }
}

void TeachingTipHelper::FixOpeningAnimation(FrameworkElement const& teachingTip)
{
    if (auto secondaryGrid = teachingTip.as<IControlProtected>().GetTemplateChild(L"TailOcclusionGrid").try_as<FrameworkElement>())
    {
        secondaryGrid.Loading([](FrameworkElement const& sender, IInspectable const& args)
        {
            auto parent = VisualTreeHelper::GetParent(sender);
            for (auto const& popup : VisualTreeHelper::GetOpenPopupsForXamlRoot(sender.XamlRoot()))
            {
                if (popup.Child() == parent)
                {
                    // Fix Animation
                    popup.Visibility(Visibility::Collapsed);
                    sender.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [popup] { popup.Visibility(Visibility::Visible); });
                    return;
                }
            }

            //auto parent = VisualTreeHelper::GetParent(sender);
            //for (auto const& popup : VisualTreeHelper::GetOpenPopupsForXamlRoot(xamlRoot))
            //{
            //    if (popup.Child() == parent)
            //    {
            //        sender.SetValue(InnerPopupProperty(), popup);
            //
            //        // Fix Animation
            //        popup.Visibility(Visibility::Collapsed);
            //        sender.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [popup] { popup.Visibility(Visibility::Visible); });
            //        return;
            //    }
            //}

            //if (auto innerPopup = sender.GetValue(InnerPopupProperty()).try_as<Popup>())
            //{
            //    // Fix Animation
            //    innerPopup.Visibility(Visibility::Collapsed);
            //    sender.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [innerPopup] { innerPopup.Visibility(Visibility::Visible); });
            //    return;
            //}
            //
            //if (auto xamlRoot = sender.XamlRoot())
            //{
            //    auto parent = VisualTreeHelper::GetParent(sender);
            //    for (auto const& popup : VisualTreeHelper::GetOpenPopupsForXamlRoot(xamlRoot))
            //    {
            //        if (popup.Child() == parent)
            //        {
            //            sender.SetValue(InnerPopupProperty(), popup);
            //
            //            // Fix Animation
            //            popup.Visibility(Visibility::Collapsed);
            //            sender.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [popup] { popup.Visibility(Visibility::Visible); });
            //            return;
            //        }
            //    }
            //}
        });
    }
}