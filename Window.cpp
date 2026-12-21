#include <windows.h>
#include <windowsx.h>

#include "CBitmap4444.h"

LRESULT CALLBACK WndProcMe(HWND hWnd, INT MSG, WPARAM wParam, LPARAM lParam) {

	static HWND TextWindow = nullptr;

	switch (MSG) {
	case WM_CREATE: {

		TextWindow = CreateWindow(TEXT("EDIT"), nullptr, WS_CHILD | WS_BORDER | WS_OVERLAPPED, 32, 4, 16, 32, hWnd, (HMENU)1, GetModuleHandle(NULL), nullptr);
		ShowWindow(TextWindow, SW_SHOWNORMAL);
	
	
	
	}		
		break;

	case WM_KEYDOWN:
		MessageBox(hWnd, TEXT("Hello,"), TEXT("Cap"), MB_OK);
		break;

	case WM_PAINT: {
		InvalidateRect(hWnd, nullptr, TRUE);
		const int W = 128;
		const int H = 128;
		CBitmap16<W, H> B;
		decltype(B)::Bits4 C;
		C._ = 0;
		C.R = 13;

		Line(B, 3, 3, 25, 25, C);
		Circle(B, { 64,64 }, 32, C);
		Paint(B, { 64,64 }, C);

		Point<int> P{ W*2 - B.Width() / 2,H*2 - B.Height() / 2 };

		PAINTSTRUCT PS;
		HDC hDC = BeginPaint(hWnd,&PS);

		for (std::intmax_t H = 0; H < B.Height(); H++) {
			for (std::intmax_t W = 0; W < B.Width(); W++) {
				SetPixel(hDC, P.X + W, P.Y + H, COLORREF(B.Index(W, H).R * 16));
			}
		}

		BOOL b= EndPaint(hWnd, &PS);
	
		
	}
		 break;
	case WM_CLOSE:
		CloseWindow(hWnd);
		PostQuitMessage(EXIT_SUCCESS);
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProc(hWnd, MSG, wParam, lParam);
	}

	return 0;
}

WNDPROC WP = (WNDPROC)&WndProcMe;


int  WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{

	CREATESTRUCT CS{};
	HWND hwnd = CreateWindow(TEXT("STATIC"), TEXT("Hello World"), WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 400, 300, NULL, NULL, hInstance, &CS);

	MSG msg{};
	BOOL b{};
	LRESULT R{};

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	do {
		do {
			b = PeekMessage(&msg, msg.hwnd, 1, 1, TRUE);
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		
			R = CallWindowProc(WP, msg.hwnd, msg.message, msg.wParam, msg.lParam);

		} while (b);
		b = GetMessage(&msg, msg.hwnd, 0, 0);
		if (b == 3) { break; }
		if (b == -1) { break; }

	} while (b);

	return msg.lParam;
}