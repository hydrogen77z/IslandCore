#include "pch.h"
#include "Application.h"
#include "IslandHelper.h"
#include <CoreWindow.h>

//DECLARE_INTERFACE_IID_(IFrameworkApplicationPrivate, IInspectable, "B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")
//{
//    STDMETHOD(StartOnCurrentThread)(void* callback) PURE;
//    STDMETHOD(CreateIsland)(void** island) PURE;
//    STDMETHOD(CreateIslandWithAppWindow)(void* appWindow, void** island) PURE;
//    STDMETHOD(CreateIslandWithContentBridge)(void* owner, void* contentBridge, void** island) PURE;
//    STDMETHOD(RemoveIsland)(void* island) PURE;
//    STDMETHOD(SetSynchronizationWindow)(HWND hwnd) PURE;
//};

DECLARE_INTERFACE_IID_(IFrameworkApplicationPrivate, ::IInspectable, "B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")
{
	STDMETHOD(Reversed3)() PURE;
	STDMETHOD(Reversed4)() PURE;
	STDMETHOD(Reversed5)() PURE;
	STDMETHOD(Reversed6)() PURE;
	STDMETHOD(Reversed7)() PURE;
	STDMETHOD(SetSynchronizationWindow)(HWND hwnd) PURE;
};

HWND IslandHelper::_hWnd_Core{ nullptr };

static HWND _hWnd_CoreParent{ nullptr };
static IFrameworkApplicationPrivate* _interface{ nullptr };

typedef BOOL(WINAPI* tEnableResizeLayoutSynchronization)(HWND hWnd, BOOL enable);
static tEnableResizeLayoutSynchronization _EnableResizeLayoutSynchronization;

void IslandHelper::LoadResizeSyncInterface(void* application) noexcept
{
	if (HMODULE user32 = GetModuleHandle(L"user32"))
	{
		if ((_EnableResizeLayoutSynchronization = (tEnableResizeLayoutSynchronization)GetProcAddress(user32, MAKEINTRESOURCEA(2615))))
		{
			_interface = reinterpret_cast<winrt::IslandCore::implementation::Application*>(application)->try_as<IFrameworkApplicationPrivate>().get();
		}
	}
}

void IslandHelper::LoadCoreWindow() noexcept
{
	winrt::Windows::UI::Core::CoreWindow::GetForCurrentThread().as<ICoreWindowInterop>()->get_WindowHandle(&_hWnd_Core);

	if (!_IsWin11)
	{
		ShowWindow(_hWnd_Core, SW_HIDE);
	}
}

void IslandHelper::SetCoreWindowParent(HWND hWnd) noexcept
{
	if (_hWnd_CoreParent != hWnd)
	{
		SetParent(_hWnd_Core, hWnd);
		_hWnd_CoreParent = hWnd;
	}
}

void IslandHelper::RemoveCoreWindowParent(HWND hWnd) noexcept
{
	if (_hWnd_CoreParent == hWnd)
	{
		SetCoreWindowParent(nullptr);
		//SetParent(_hWnd_Core, nullptr);
		//_hWnd_CoreParent = nullptr;
	}
}

void IslandHelper::EnableResizeSync(HWND hWnd, BOOL enable) noexcept
{
	if (_interface)
	{
		_EnableResizeLayoutSynchronization(hWnd, enable);
	}
}

void IslandHelper::SetSyncWindow(HWND hWnd) noexcept
{
	if (_interface)
	{
		_interface->SetSynchronizationWindow(hWnd);
	}
}

enum class PreferredAppMode
{
	Default,
	AllowDark,
	ForceDark,
	ForceLight,
	Max
};

typedef PreferredAppMode(WINAPI* pSetPreferredAppMode)(PreferredAppMode appMode);
typedef bool(WINAPI* pAllowDarkModeForWindow)(HWND hWnd, bool allow);
typedef void(WINAPI* pRefreshImmersiveColorPolicyState)();
typedef void(WINAPI* pFlushMenuThemes)();

static pSetPreferredAppMode SetPreferredAppMode = nullptr;
static pAllowDarkModeForWindow AllowDarkModeForWindow = nullptr;
static pRefreshImmersiveColorPolicyState RefreshImmersiveColorPolicyState = nullptr;
static pFlushMenuThemes FlushMenuThemes = nullptr;

static DWORD _DWMWA_USE_IMMERSIVE_DARK_MODE = []
{
	OSVERSIONINFOEXW osvi{};
	osvi.dwMajorVersion = 10;
	osvi.dwMinorVersion = 0;
	osvi.dwBuildNumber = 18985;
	auto cond = VerSetConditionMask(0, VER_MAJORVERSION, VER_EQUAL);
	cond = VerSetConditionMask(cond, VER_MINORVERSION, VER_EQUAL);
	cond = VerSetConditionMask(cond, VER_BUILDNUMBER, VER_LESS);
	auto before = VerifyVersionInfoW(&osvi, VER_MAJORVERSION | VER_MINORVERSION | VER_BUILDNUMBER, cond);

	return before ? 19 : DWMWA_USE_IMMERSIVE_DARK_MODE;
}();

void IslandHelper::InitializeWindowThemeFunction() noexcept
{
	auto uxtheme = GetModuleHandle(L"uxtheme");
	if (!uxtheme)
		return;

	AllowDarkModeForWindow = (decltype(AllowDarkModeForWindow))GetProcAddress(uxtheme, MAKEINTRESOURCEA(133));

	if ((FlushMenuThemes = (decltype(FlushMenuThemes))GetProcAddress(uxtheme, MAKEINTRESOURCEA(136))))
	{
		if ((RefreshImmersiveColorPolicyState = (decltype(RefreshImmersiveColorPolicyState))GetProcAddress(uxtheme, MAKEINTRESOURCEA(104))))
		{
			SetPreferredAppMode = (decltype(SetPreferredAppMode))GetProcAddress(uxtheme, MAKEINTRESOURCEA(135));
		}
	}
}

void IslandHelper::AllowWindowDarkMode(HWND hWnd)
{
	if (AllowDarkModeForWindow)
	{
		AllowDarkModeForWindow(hWnd, true);
	}
}

void IslandHelper::SetWindowTheme(HWND hWnd, bool useDarkMode)
{
	BOOL darkMode = useDarkMode;
	DwmSetWindowAttribute(hWnd, _DWMWA_USE_IMMERSIVE_DARK_MODE, &darkMode, sizeof darkMode);

	if (SetPreferredAppMode)
	{
		SetPreferredAppMode(useDarkMode ? PreferredAppMode::ForceDark : PreferredAppMode::ForceLight);
		RefreshImmersiveColorPolicyState();
		FlushMenuThemes();
	}
}

bool IslandHelper::_IsWin11 = []
{
	OSVERSIONINFOEXW osvi{};
	osvi.dwMajorVersion = 10;
	osvi.dwMinorVersion = 0;
	osvi.dwBuildNumber = 22000;
	auto cond = VerSetConditionMask(0, VER_MAJORVERSION, VER_EQUAL);
	cond = VerSetConditionMask(cond, VER_MINORVERSION, VER_EQUAL);
	cond = VerSetConditionMask(cond, VER_BUILDNUMBER, VER_GREATER_EQUAL);
	return VerifyVersionInfoW(&osvi, VER_MAJORVERSION | VER_MINORVERSION | VER_BUILDNUMBER, cond);
}();