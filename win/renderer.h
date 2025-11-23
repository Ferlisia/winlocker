#pragma once
#include <windows.h>
#include <d3d11.h>

bool InitRenderer(HWND hwnd);
void ShutdownRenderer();
void BeginFrame();
void EndFrame();
void ResizeRenderer(UINT width, UINT height);
ID3D11Device* GetD3DDevice();
ID3D11DeviceContext* GetD3DDeviceContext();

