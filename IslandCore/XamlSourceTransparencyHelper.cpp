#include "pch.h"
#include "IslandHelper.h"
#include "XamlSourceTransparencyHelper.h"
#include "Helpers.XamlSourceTransparencyHelper.g.cpp"
#include <inspectable.h>

DECLARE_INTERFACE_IID_(IXamlSourceTransparency, IInspectable, "06636c29-5a17-458d-8ea2-2422d997a922")
{
    virtual bool get_IsBackgroundTransparent() PURE;
    virtual void set_IsBackgroundTransparent(bool value) PURE;
};

namespace winrt::IslandCore::Helpers::implementation
{
    bool XamlSourceTransparencyHelper::IsBackgroundTransparent()
    {
        return Windows::UI::Xaml::Window::Current().as<IXamlSourceTransparency>()->get_IsBackgroundTransparent();
    }
    void XamlSourceTransparencyHelper::IsBackgroundTransparent(bool value)
    {
        Windows::UI::Xaml::Window::Current().as<IXamlSourceTransparency>()->set_IsBackgroundTransparent(value);
    }
    bool XamlSourceTransparencyHelper::IsSupportMicaBackdrop()
    {
        return IslandHelper::_IsWin11;
    }
}
