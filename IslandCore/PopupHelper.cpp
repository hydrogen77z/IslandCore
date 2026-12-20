#include "pch.h"
#include "IslandHelper.h"
#include "PopupHelper.h"
#include "Helpers.PopupHelper.g.cpp"

using winrt::IslandCore::Helpers::implementation::PopupHelper;

static void OnIsThemeAwarePropertyChanged(winrt::Windows::UI::Xaml::DependencyObject const& element, winrt::Windows::UI::Xaml::DependencyPropertyChangedEventArgs const& args);
static void OnFixTeachingTipOpeningAnimationPropertyChanged(winrt::Windows::UI::Xaml::DependencyObject const& element, winrt::Windows::UI::Xaml::DependencyPropertyChangedEventArgs const& args);

winrt::Windows::UI::Xaml::DependencyProperty PopupHelper::IsThemeAwareProperty()
{
    static Windows::UI::Xaml::DependencyProperty _IsThemeAwareProperty =
        Windows::UI::Xaml::DependencyProperty::RegisterAttached(L"IsThemeAware", xaml_typename<bool>(), xaml_typename<IslandCore::Helpers::PopupHelper>(), Windows::UI::Xaml::PropertyMetadata{ box_value(false), OnIsThemeAwarePropertyChanged });

    return _IsThemeAwareProperty;
}
winrt::Windows::UI::Xaml::DependencyProperty PopupHelper::PopupNameProperty()
{
    static Windows::UI::Xaml::DependencyProperty _PopupNameProperty =
        Windows::UI::Xaml::DependencyProperty::RegisterAttached(L"PopupName", xaml_typename<hstring>(), xaml_typename<IslandCore::Helpers::PopupHelper>(), Windows::UI::Xaml::PropertyMetadata{ box_value(hstring{}) });

    return _PopupNameProperty;
}
winrt::Windows::UI::Xaml::DependencyProperty PopupHelper::FixTeachingTipOpeningAnimationProperty()
{
    static Windows::UI::Xaml::DependencyProperty _FixTeachingTipOpeningAnimationProperty =
        Windows::UI::Xaml::DependencyProperty::RegisterAttached(L"FixTeachingTipOpeningAnimation", xaml_typename<bool>(), xaml_typename<IslandCore::Helpers::PopupHelper>(), Windows::UI::Xaml::PropertyMetadata{ box_value(false), OnFixTeachingTipOpeningAnimationPropertyChanged });

    return _FixTeachingTipOpeningAnimationProperty;
}

bool PopupHelper::GetIsThemeAware(winrt::Windows::UI::Xaml::FrameworkElement const& element)
{
    return element.GetValue(IsThemeAwareProperty()).as<bool>();
}
void PopupHelper::SetIsThemeAware(winrt::Windows::UI::Xaml::FrameworkElement const& element, bool value)
{
    element.SetValue(IsThemeAwareProperty(), box_value(value));
}

winrt::hstring PopupHelper::GetPopupName(winrt::Windows::UI::Xaml::DependencyObject const& element)
{
    return element.GetValue(PopupNameProperty()).as<hstring>();
}
void PopupHelper::SetPopupName(winrt::Windows::UI::Xaml::DependencyObject const& element, hstring const& value)
{
    element.SetValue(PopupNameProperty(), box_value(value));
}

bool PopupHelper::GetFixTeachingTipOpeningAnimation(winrt::Windows::UI::Xaml::FrameworkElement const& element)
{
    return element.GetValue(FixTeachingTipOpeningAnimationProperty()).as<bool>();
}
void PopupHelper::SetFixTeachingTipOpeningAnimation(winrt::Windows::UI::Xaml::FrameworkElement const& element, bool value)
{
    element.SetValue(FixTeachingTipOpeningAnimationProperty(), box_value(value));
}

using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI::Core;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Controls::Primitives;

static DependencyProperty InnerPopupProperty()
{
    static DependencyProperty _Property = DependencyProperty::RegisterAttached(L"InnerPopup", xaml_typename<Popup>(), xaml_typename<IslandCore::Helpers::PopupHelper>(), { nullptr });

    return _Property;
}

static void OnIsThemeAwarePropertyChanged(DependencyObject const& element, DependencyPropertyChangedEventArgs const& args)
{
    if (auto newValue = args.NewValue().as<bool>())
    {
        auto frameworkElement = element.as<FrameworkElement>();
        PopupHelper::EnableThemeAwareCore(frameworkElement);

        //auto frameworkElement = element.as<FrameworkElement>();
        //
        //auto token = new event_token;
        //*token = frameworkElement.Loaded([token](IInspectable const& sender, RoutedEventArgs const& args)
        //{
        //    auto framework = sender.as<FrameworkElement>();
        //    PopupHelper::EnableThemeAwareCore(framework);
        //
        //    framework.Loaded(*token);
        //    delete token;
        //});
    }
}

static void TryRegisterControlThemeChanged(FrameworkElement const& element, hstring const& popupName)
{
    element.ActualThemeChanged([popupName](FrameworkElement const& sender, IInspectable const& args)
    {
        if (auto popup = sender.as<IControlProtected>().GetTemplateChild(popupName).try_as<Popup>())
        {
            auto theme = sender.ActualTheme();
            popup.RequestedTheme(theme);
            if (auto frameworkChild = popup.Child().try_as<FrameworkElement>())
            {
                frameworkChild.RequestedTheme(theme);
            }
        }
    });
}

constexpr const wchar_t* _MUXC_NumberBox_ClassName = L"Microsoft.UI.Xaml.Controls.NumberBox";
constexpr const wchar_t* _MUXC_TeachingTip_ClassName = L"Microsoft.UI.Xaml.Controls.TeachingTip";

void PopupHelper::EnableThemeAwareCore(FrameworkElement const& element)
{
    if (auto popupName = GetPopupName(element); !popupName.empty())
    {
        TryRegisterControlThemeChanged(element, popupName);
        return;
    }

    if (element.try_as<ComboBox>())
    {
        TryRegisterControlThemeChanged(element, L"Popup");
        return;
    }

    if (element.try_as<CommandBar>())
    {
        TryRegisterControlThemeChanged(element, L"OverflowPopup");
        return;
    }

    if (element.try_as<AutoSuggestBox>())
    {
        TryRegisterControlThemeChanged(element, L"SuggestionsPopup");
        return;
    }

    auto typeName = get_class_name(element);
    if (typeName == _MUXC_NumberBox_ClassName)
    {
        TryRegisterControlThemeChanged(element, L"UpDownPopup");
        return;
    }
}

static void OnFixTeachingTipOpeningAnimationPropertyChanged(DependencyObject const& element, DependencyPropertyChangedEventArgs const& args)
{
    if (auto newValue = args.NewValue().as<bool>())
    {
        if (get_class_name(element) == _MUXC_TeachingTip_ClassName)
        {
            auto teachingTip = element.as<FrameworkElement>();
            if (teachingTip.IsLoaded())
            {
                PopupHelper::FixTeachingTipOpeningAnimationCore(teachingTip);
                return;
            }

            auto token = new event_token{};
            *token = teachingTip.Loaded([token](IInspectable const& sender, RoutedEventArgs const& args)
            {
                auto teachingTip = sender.as<FrameworkElement>();
                PopupHelper::FixTeachingTipOpeningAnimationCore(teachingTip);

                teachingTip.Loaded(*token);
                delete token;
            });
        }
    }
}

void PopupHelper::FixTeachingTipOpeningAnimationCore(FrameworkElement const& teachingtip)
{
    //if (auto secondaryGrid = teachingtip.as<IControlProtected>().GetTemplateChild(L"TailOcclusionGrid").try_as<Grid>())
    //{
    //    secondaryGrid.Loading([teachingtip](FrameworkElement const& sender, IInspectable const& args)
    //    {
    //        if (auto innerPopup = teachingtip.GetValue(InnerPopupProperty()).try_as<Popup>())
    //        {
    //            // Fix Animation
    //            innerPopup.Visibility(Visibility::Collapsed);
    //            teachingtip.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [innerPopup] { innerPopup.Visibility(Visibility::Visible); });
    //        }
    //        
    //        if (auto xamlRoot = teachingtip.XamlRoot())
    //        {
    //            auto parent = VisualTreeHelper::GetParent(sender);
    //            for (auto const& popup : VisualTreeHelper::GetOpenPopupsForXamlRoot(xamlRoot))
    //            {
    //                if (popup.Child() == parent)
    //                {
    //                    teachingtip.SetValue(InnerPopupProperty(), popup);
    //
    //                    // Fix Animation
    //                    popup.Visibility(Visibility::Collapsed);
    //                    teachingtip.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [popup] { popup.Visibility(Visibility::Visible); });
    //                    return;
    //                }
    //            }
    //        }
    //    });
    //}

    if (auto secondaryGrid = teachingtip.as<IControlProtected>().GetTemplateChild(L"TailOcclusionGrid").try_as<FrameworkElement>())
    {
        secondaryGrid.Loading([](FrameworkElement const& sender, IInspectable const& args)
        {
            if (auto innerPopup = sender.GetValue(InnerPopupProperty()).try_as<Popup>())
            {
                // Fix Animation
                innerPopup.Visibility(Visibility::Collapsed);
                sender.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [innerPopup] { innerPopup.Visibility(Visibility::Visible); });
                return;
            }

            if (auto xamlRoot = sender.XamlRoot())
            {
                auto parent = VisualTreeHelper::GetParent(sender);
                for (auto const& popup : VisualTreeHelper::GetOpenPopupsForXamlRoot(xamlRoot))
                {
                    if (popup.Child() == parent)
                    {
                        sender.SetValue(InnerPopupProperty(), popup);

                        // Fix Animation
                        popup.Visibility(Visibility::Collapsed);
                        sender.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [popup] { popup.Visibility(Visibility::Visible); });
                        return;
                    }
                }
            }
        });
    }
}
