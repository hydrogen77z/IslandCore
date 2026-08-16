#pragma once
#include "pch.h"

struct IslandHelper
{
	static bool _IsWin11;

	static void EnableResizeSync(HWND hWnd, BOOL enable) noexcept;
	static void GetCurrentCoreHWnd(HWND* hWnd);

	static void InitializeWindowThemeFunction() noexcept;
	static void SetWindowTheme(HWND hWnd, bool useDarkMode);
};