#pragma once
#include "pch.h"

//DECLARE_INTERFACE_IID_(IFrameworkApplicationPrivate, IInspectable, "B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")
//{
//    STDMETHOD(StartOnCurrentThread)(void* callback) PURE;
//    STDMETHOD(CreateIsland)(void** island) PURE;
//    STDMETHOD(CreateIslandWithAppWindow)(void* app_window, void** island) PURE;
//    STDMETHOD(CreateIslandWithContentBridge)(void* owner, void* content_bridge, void** island) PURE;
//    STDMETHOD(RemoveIsland)(void* island) PURE;
//    STDMETHOD(SetSynchronizationWindow)(HWND hwnd) PURE;
//};

struct IslandHelper
{
	static bool _IsWin11;

    static void LoadResizeSyncInterface(void* application);
	static void EnableResizeSync(HWND hWnd, BOOL enable) noexcept;
    static void SetSyncWindow(HWND hWnd) noexcept;

	static void GetCurrentCoreHWnd(HWND* hWnd);

	static void InitializeWindowThemeFunction() noexcept;
	static void AllowWindowDarkMode(HWND hWnd);
	static void SetWindowTheme(HWND hWnd, bool useDarkMode);
};