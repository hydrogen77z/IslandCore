#include "pch.h"
#include "IslandHelper.h"
#include "ToolTipHelper.h"
#include "Helpers.ToolTipHelper.g.cpp"

//#define FORCE_ENABLE_DEBUG_ON_WIN11

using winrt::IslandCore::Helpers::implementation::ToolTipHelper;

static void OnIsThemeAwarePropertyChanged(winrt::Windows::UI::Xaml::DependencyObject const& element, winrt::Windows::UI::Xaml::DependencyPropertyChangedEventArgs const& args);

winrt::Windows::UI::Xaml::DependencyProperty ToolTipHelper::IsThemeAwareProperty()
{
    static Windows::UI::Xaml::DependencyProperty _Property =
        Windows::UI::Xaml::DependencyProperty::RegisterAttached(L"IsThemeAware", xaml_typename<bool>(), xaml_typename<IslandCore::Helpers::ToolTipHelper>(), Windows::UI::Xaml::PropertyMetadata{ box_value(false), OnIsThemeAwarePropertyChanged });

    return _Property;
}

bool ToolTipHelper::GetIsThemeAware(winrt::Windows::UI::Xaml::DependencyObject const& element)
{
    return element.GetValue(IsThemeAwareProperty()).as<bool>();
}
void ToolTipHelper::SetIsThemeAware(winrt::Windows::UI::Xaml::DependencyObject const& element, bool value)
{
    element.SetValue(IsThemeAwareProperty(), box_value(value));
}
void ToolTipHelper::SetNewDefaultToolTipStyle()
{
    auto style = Application::Current().Resources().Lookup(box_value(L"DefaultToolTipStyle")).as<Windows::UI::Xaml::Style>();

    Windows::UI::Xaml::Setter setter;
    setter.Property(IsThemeAwareProperty());
    setter.Value(box_value(true));

    style.Setters().Append(setter);
}
void ToolTipHelper::SetGlobalToolTipThemeProvider(winrt::Windows::UI::Xaml::FrameworkElement const& element)
{
#ifndef FORCE_ENABLE_DEBUG_ON_WIN11
    if (IslandHelper::_IsWin11)
    {
        return;
    }
#endif
    SetNewDefaultToolTipStyle();
    _GlobalProvider = element;
}

winrt::Windows::UI::Xaml::FrameworkElement ToolTipHelper::_GlobalProvider{ nullptr };

using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Controls::Primitives;

static void OnTemporaryToolTipOpened(IInspectable const& sender, RoutedEventArgs const& args)
{
    if (ToolTipHelper::_GlobalProvider)
    {
        sender.as<ToolTip>().RequestedTheme(ToolTipHelper::_GlobalProvider.ActualTheme());
    }
}

static void OnIsThemeAwarePropertyChanged(DependencyObject const& element, DependencyPropertyChangedEventArgs const& args)
{
#ifndef FORCE_ENABLE_DEBUG_ON_WIN11
    if (IslandHelper::_IsWin11)
    {
        return;
    }
#endif
    if (auto newValue = args.NewValue().as<bool>())
    {
        if (auto tooltip = element.try_as<ToolTip>())
        {
            OnTemporaryToolTipOpened(tooltip, nullptr);
            tooltip.Opened({ OnTemporaryToolTipOpened });
            return;
        }

        //auto tooltipContent = ToolTipService::GetToolTip(element);
        //auto frameworkElement = element.try_as<FrameworkElement>();
        //if (tooltipContent != nullptr && frameworkElement != nullptr)
        //{
        //    auto tooltipControl = tooltipContent.try_as<ToolTip>();
        //    if (tooltipControl == nullptr)
        //    {
        //        ToolTip newToolTip;
        //        newToolTip.Content(tooltipContent);
        //        ToolTipService::SetToolTip(element, newToolTip);
        //        tooltipControl = newToolTip;
        //    }
        //    
        //    tooltipControl.RequestedTheme(frameworkElement.ActualTheme());
        //    frameworkElement.ActualThemeChanged({ OnActualThemeChangedToSyncWithToolTip });
        //    return;
        //}
    }
}