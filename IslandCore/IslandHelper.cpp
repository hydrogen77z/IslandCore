#include "pch.h"
#include "IslandHelper.h"
#include <CoreWindow.h>

typedef void(WINAPI* tEnableResizeLayoutSynchronization)(HWND hWnd, BOOL enable);
static auto _EnableResizeLayoutSynchronization = (tEnableResizeLayoutSynchronization)GetProcAddress(GetModuleHandle(L"user32"), MAKEINTRESOURCEA(2615));

void IslandHelper::EnableResizeSync(HWND hWnd, BOOL enable) noexcept
{
	_EnableResizeLayoutSynchronization(hWnd, enable);
}

void IslandHelper::GetCurrentCoreHWnd(HWND* hWnd)
{
	winrt::Windows::UI::Core::CoreWindow::GetForCurrentThread().as<ICoreWindowInterop>()->get_WindowHandle(hWnd);

	if (!_IsWin11)
	{
		ShowWindow(*hWnd, SW_HIDE);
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

template <WORD name, typename F> inline static void get_function(HMODULE module, F& func)
{
	func = (F)GetProcAddress(module, MAKEINTRESOURCEA(name));
}

void IslandHelper::InitializeWindowThemeFunction() noexcept
{
	auto uxtheme = GetModuleHandle(L"uxtheme.dll");
	if (!uxtheme)
		return;
	
	get_function<135>(uxtheme, SetPreferredAppMode);
	get_function<133>(uxtheme, AllowDarkModeForWindow);
	get_function<104>(uxtheme, RefreshImmersiveColorPolicyState);
	get_function<136>(uxtheme, FlushMenuThemes);

	SetPreferredAppMode(PreferredAppMode::AllowDark);
	RefreshImmersiveColorPolicyState();
}

void IslandHelper::SetWindowTheme(HWND hWnd, bool useDarkMode)
{
	if (SetPreferredAppMode)
	{
		AllowDarkModeForWindow(hWnd, useDarkMode);
		SetPreferredAppMode(useDarkMode ? PreferredAppMode::ForceDark : PreferredAppMode::ForceLight);
	}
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

	BOOL darkMode = !IslandHelper::_IsWin11 || useDarkMode;
	DwmSetWindowAttribute(hWnd, _DWMWA_USE_IMMERSIVE_DARK_MODE, &darkMode, sizeof darkMode);

	if (SetPreferredAppMode)
	{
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