#include "pch.h"
#include "IslandHelper.h"
#include "WindowExtension.h"
#include "WindowExtension.g.cpp"

#include <inspectable.h>

DECLARE_INTERFACE_IID_(IXamlSourceTransparency, ::IInspectable, "06636c29-5a17-458d-8ea2-2422d997a922")
{
    virtual bool get_IsBackgroundTransparent() PURE;
    virtual void set_IsBackgroundTransparent(bool value) PURE;
};

using winrt::IslandCore::implementation::WindowExtension;

bool WindowExtension::IsXamlBackgroundTransparent()
{
    return Windows::UI::Xaml::Window::Current().as<IXamlSourceTransparency>()->get_IsBackgroundTransparent();
}
void WindowExtension::IsXamlBackgroundTransparent(bool value)
{
    Windows::UI::Xaml::Window::Current().as<IXamlSourceTransparency>()->set_IsBackgroundTransparent(value);
}
bool WindowExtension::IsSupportSystemBackdrop()
{
    static bool _IsBuild22621_OrGreater = []
    {
        OSVERSIONINFOEXW osvi{};
        osvi.dwMajorVersion = 10;
        osvi.dwMinorVersion = 0;
        osvi.dwBuildNumber = 22621;
        auto cond = VerSetConditionMask(0, VER_MAJORVERSION, VER_EQUAL);
        cond = VerSetConditionMask(cond, VER_MINORVERSION, VER_EQUAL);
        cond = VerSetConditionMask(cond, VER_BUILDNUMBER, VER_GREATER_EQUAL);
        return VerifyVersionInfoW(&osvi, VER_MAJORVERSION | VER_MINORVERSION | VER_BUILDNUMBER, cond);
    }();

    return _IsBuild22621_OrGreater;
}
winrt::IslandCore::SystemBackdropType WindowExtension::GetWindowSystemBackdrop(winrt::Windows::UI::WindowId const& windowId)
{
    DWORD dwType = 0;
    check_hresult(DwmGetWindowAttribute(reinterpret_cast<HWND>(windowId.Value), DWMWA_SYSTEMBACKDROP_TYPE, &dwType, sizeof dwType));
    
    return static_cast<winrt::IslandCore::SystemBackdropType>(dwType);
}
void WindowExtension::SetWindowSystemBackdrop(winrt::Windows::UI::WindowId const& windowId, winrt::IslandCore::SystemBackdropType const& backdropType)
{
    static_assert(sizeof(backdropType) == sizeof(DWORD));
    check_hresult(DwmSetWindowAttribute(reinterpret_cast<HWND>(windowId.Value), DWMWA_SYSTEMBACKDROP_TYPE, &backdropType, sizeof backdropType));
}