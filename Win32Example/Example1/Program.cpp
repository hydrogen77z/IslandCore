#include <Windows.h>
#include <dwmapi.h>

#pragma comment(lib, "dwmapi.lib")

static LRESULT WINAPI WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	switch (Msg)
	{
		case WM_NCCALCSIZE:
		{
			if (wParam)
			{
				auto params = (NCCALCSIZE_PARAMS*)lParam;

				auto& rect = params->rgrc[0];
				auto oldTop = rect.top;

				if (auto result = DefWindowProcW(hWnd, WM_NCCALCSIZE, wParam, lParam))
				{
					return result;
				}
				
				rect.top = oldTop;
			}

			MARGINS m{};
			
			if (!IsZoomed(hWnd))
			{
				RECT frame{};
				AdjustWindowRectExForDpi(&frame, static_cast<DWORD>(GetWindowLongPtrW(hWnd, GWL_STYLE)), FALSE, 0, 96);
				m.cyTopHeight = 2;
			}
			DwmExtendFrameIntoClientArea(hWnd, &m);

			return 0;
		}

		case WM_PAINT:
		{
			//PAINTSTRUCT ps;
			//if (HDC hdc = BeginPaint(hWnd, &ps))
			//{
			//	if (ps.rcPaint.top < 1)
			//	{
			//		RECT rcBorder = ps.rcPaint;
			//		rcBorder.bottom = 1;
			//		static HBRUSH borderBrush = (HBRUSH)GetStockObject(WHITE_BRUSH);
			//		FillRect(hdc, &rcBorder, borderBrush);
			//	}
			//
			//	EndPaint(hWnd, &ps);
			//}
			//return 0;
			break;
		}

		case WM_CLOSE:
		{
			RECT rc;
			GetClientRect(hWnd, &rc);

			RECT rcWindow;
			GetWindowRect(hWnd, &rcWindow);

			DestroyWindow(hWnd);
			break;
		}

		case WM_DESTROY:
		{
			PostQuitMessage(0);
			break;
		}
	}

	return DefWindowProcW(hWnd, Msg, wParam, lParam);
}


int CALLBACK wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE, _In_ PWSTR, _In_ int)
{
	WNDCLASSEXW classEx
	{
		.cbSize = sizeof WNDCLASSEXW,
		.style = CS_HREDRAW | CS_VREDRAW,
		.lpfnWndProc = WndProc,
		.cbClsExtra = 0,
		.cbWndExtra = 0,
		.hInstance = hInstance,
		.hIcon = LoadIconW(NULL, IDI_APPLICATION),
		.hCursor = LoadCursorW(NULL, IDC_ARROW),
		.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH),
		.lpszClassName = L"Win32ExampleClass",
		.hIconSm = LoadIconW(NULL, IDI_APPLICATION),
	};

	RegisterClassExW(&classEx);

	HWND hWnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP, L"Win32ExampleClass", L"Win32 Example", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 800, 600, NULL, NULL, hInstance, NULL);

	//DWORD borderColor = DWMWA_COLOR_NONE;
	//DwmSetWindowAttribute(
	//	hWnd,
	//	DWMWA_BORDER_COLOR,
	//	&borderColor,
	//	sizeof(borderColor));

	UINT thickness = -1;
	DwmGetWindowAttribute(hWnd, DWMWA_VISIBLE_FRAME_BORDER_THICKNESS, &thickness, sizeof(UINT));

	ShowWindow(hWnd, SW_SHOW);

	RECT rc;
	GetClientRect(hWnd, &rc);

	RECT rcWindow;
	GetWindowRect(hWnd, &rcWindow);

	MSG msg;
	while (GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}