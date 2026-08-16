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

bool PopupHelper::GetIsThemeAware(winrt::Windows::UI::Xaml::DependencyObject const& element)
{
    return element.GetValue(IsThemeAwareProperty()).as<bool>();
}
void PopupHelper::SetIsThemeAware(winrt::Windows::UI::Xaml::DependencyObject const& element, bool value)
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

bool PopupHelper::GetFixTeachingTipOpeningAnimation(winrt::Windows::UI::Xaml::DependencyObject const& element)
{
    return element.GetValue(FixTeachingTipOpeningAnimationProperty()).as<bool>();
}
void PopupHelper::SetFixTeachingTipOpeningAnimation(winrt::Windows::UI::Xaml::DependencyObject const& element, bool value)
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

static DependencyProperty TeachingTipInnerPopupProperty()
{
    static DependencyProperty _Property = DependencyProperty::RegisterAttached(L"TeachingTipInnerPopup", xaml_typename<Popup>(), xaml_typename<IslandCore::Helpers::PopupHelper>(), { nullptr });

    return _Property;
}

static void OnIsThemeAwarePropertyChanged(DependencyObject const& element, DependencyPropertyChangedEventArgs const& args)
{
    if (auto newValue = args.NewValue().as<bool>())
    {
        if (auto frameworkElement = element.try_as<FrameworkElement>())
        {
            auto token = new event_token;
            *token = frameworkElement.Loaded([token](IInspectable const& sender, RoutedEventArgs const& args)
            {
                auto framework = sender.as<FrameworkElement>();
                PopupHelper::EnableThemeAwareCore(framework);

                framework.Loaded(*token);
                delete token;
            });
        }
    }
}

static void OnFixTeachingTipOpeningAnimationPropertyChanged(DependencyObject const& element, DependencyPropertyChangedEventArgs const& args)
{
    if (auto newValue = args.NewValue().as<bool>())
    {
        if (auto className = get_class_name(element); className == L"Microsoft.UI.Xaml.Controls.TeachingTip")
        {
            auto teachingTip = element.as<ContentControl>();
            auto token = new event_token;
            *token = teachingTip.Loaded([token](IInspectable const& sender, RoutedEventArgs const& args)
            {
                auto teachingTip = sender.as<ContentControl>();
                PopupHelper::FixTeachingTipOpeningAnimationCore(teachingTip);

                teachingTip.Loaded(*token);
                delete token;
            });
        }
    }
}

static void TryRegisterControlThemeChanged(FrameworkElement const& element, hstring const& popupName)
{
    if (auto popup = element.as<IControlProtected>().GetTemplateChild(popupName).try_as<Popup>())
    {
        element.ActualThemeChanged([popupName](FrameworkElement const& sender, IInspectable const& args)
        {
            auto theme = sender.ActualTheme();
            auto popup = sender.as<IControlProtected>().GetTemplateChild(popupName).as<Popup>();
            popup.RequestedTheme(theme);
            if (auto frameworkChild = popup.Child().try_as<FrameworkElement>())
            {
                frameworkChild.RequestedTheme(theme);
            }
        });
    }
}

static void TryRegisterTeachingTipClosedSetFocusEvent(IInspectable const& sender, IInspectable const& args)
{
    if (auto window = PopupHelper::GetWindowFromOpenedPopup(sender.as<Popup>()))
    {
        SetFocus((HWND)window.Handle().Value);
    }
}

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
    if (typeName == L"Microsoft.UI.Xaml.Controls.NumberBox")
    {
        TryRegisterControlThemeChanged(element, L"UpDownPopup");
        return;
    }
}

void PopupHelper::FixTeachingTipOpeningAnimationCore(ContentControl const& teachingtip)
{
    if (auto secondaryGrid = teachingtip.as<IControlProtected>().GetTemplateChild(L"TailOcclusionGrid").try_as<Grid>())
    {
        secondaryGrid.Loading([teachingtip](FrameworkElement const& sender, IInspectable const& args)
        {
            auto innerPopup = teachingtip.GetValue(TeachingTipInnerPopupProperty()).try_as<Popup>();
            if (innerPopup == nullptr)
            {
                if (auto xamlRoot = teachingtip.XamlRoot())
                {
                    for (auto const& popup : VisualTreeHelper::GetOpenPopupsForXamlRoot(xamlRoot))
                    {
                        if (popup.Child() == VisualTreeHelper::GetParent(sender))
                        {
                            teachingtip.SetValue(TeachingTipInnerPopupProperty(), popup);
                            innerPopup = popup;
                            innerPopup.Closed({ TryRegisterTeachingTipClosedSetFocusEvent });
                            break;
                        }
                    }
                }
            }

            innerPopup.Visibility(Visibility::Collapsed);
            teachingtip.Dispatcher().RunAsync(CoreDispatcherPriority::Low, [innerPopup] { innerPopup.Visibility(Visibility::Visible); });
            return;
        });
    }
}

IslandCore::Window PopupHelper::GetWindowFromOpenedPopup(Popup const& openedPopup)
{
    auto windows = Application::Current().Windows();
    if (windows.Size() == 1)
    {
        return windows.GetAt(0);
    }

    auto xamlRoot = openedPopup.XamlRoot();
    for (auto const& window : windows)
    {
        if (auto content = window.Content())
        {
            if (content.XamlRoot() == xamlRoot)
            {
                return window;
            }
        }
    }
    return nullptr;
}