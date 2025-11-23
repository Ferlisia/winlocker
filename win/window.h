#pragma once
#include <windows.h>

HWND CreateMainWindow(HINSTANCE hInstance);
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

