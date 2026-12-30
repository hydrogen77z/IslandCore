#pragma once
#include "pch.h"

struct IslandHelper
{
	static bool _IsWin11;

	static HWND _hWnd_Core;

    static void LoadResizeSyncInterface(void* application) noexcept;

	static void LoadCoreWindow() noexcept;

	static void SetCoreWindowParent(HWND hWnd) noexcept;
	static void RemoveCoreWindowParent(HWND hWnd) noexcept;

	static void EnableResizeSync(HWND hWnd, BOOL enable) noexcept;
    static void SetSyncWindow(HWND hWnd) noexcept;

	static void InitializeWindowThemeFunction() noexcept;
	static void AllowWindowDarkMode(HWND hWnd);
	static void SetWindowTheme(HWND hWnd, bool useDarkMode);
};