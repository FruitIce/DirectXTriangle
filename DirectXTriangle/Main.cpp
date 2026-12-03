#include <Windows.h>
#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_2.h>
#include <d3dcompiler.h>
#include <stdio.h>


#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "Dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")


#define RFAILED(x)													\
if(FAILED(x))														\
{																	\
	MessageBoxA(NULL, #x, "Failed Hresult", MB_OK | MB_ICONERROR);	\
	DebugBreak();													\
}

#define FAIL													\
MessageBox(NULL, L"Failed to the result", L"Error", MB_OK);		\
DebugBreak();													\
return NULL;

ID3D12Debug* debug_inter;
ID3D12Device* device;
IDXGIFactory2* dxgi_factory;
ID3D12CommandQueue* graphics_command_queue;
IDXGISwapChain* swap_chain;
ID3D12RootSignature* root_signature;



ID3D12DescriptorHeap* RTV_desc_heap;
ID3D12CommandAllocator* coomand_allocators[4];
D3D12_CPU_DESCRIPTOR_HANDLE CPU_RTV_descriptor[4];
D3D12_DESCRIPTOR_HEAP_DESC desc_heap_desc;
D3D12_GPU_DESCRIPTOR_HANDLE GPU_RTV_descriptor[4];

ID3D12Resource* RT_buffer[4];

HRESULT Result;

void OutErrorMessage(ID3DBlob *errors)
{
	char temp[1024];
	sprintf_s(temp, sizeof(temp), "%.*s", (int)errors->GetBufferSize(), (char*)errors->GetBufferPointer());
	OutputDebugStringA(temp);
}

HRESULT CompileShader(const WCHAR *filename, const char* entry_point, const char*profile, ID3DBlob **out_code)
{
	ID3DBlob* errors;
	HRESULT result = D3DCompileFromFile(filename, 0, 0, entry_point, profile, D3DCOMPILE_DEBUG, 0, out_code, &errors);

	if (result != S_OK)
	{
		OutErrorMessage(errors);
	}
	return result;
}


int CALLBACK wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow)
{
	MSG msg{};

	HWND hwnd{};

	WNDCLASSEX wx{ sizeof(WNDCLASSEX) };
	wx.cbWndExtra = 0;
	wx.cbClsExtra = 0;
	wx.style = CS_HREDRAW | CS_VREDRAW;
	wx.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(WHITE_BRUSH));
	wx.hInstance = hInstance;
	wx.lpfnWndProc = [](HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)->LRESULT 
	{
		switch (uMsg)
		{
			case WM_CREATE:
			{
				break;
			}
			case WM_PAINT:
			{
				break;
			}
			case WM_COMMAND:
			{
				break;
			}
			case WM_DESTROY:
			{
				PostQuitMessage(0);
				break;
			}
		}
		return DefWindowProc(hwnd, uMsg, wParam, lParam);
	};
	wx.hIcon = LoadIcon(wx.hInstance, IDI_APPLICATION);
	wx.hIconSm = wx.hIcon;
	wx.hCursor = LoadCursor(wx.hInstance, IDC_ARROW);

	wx.lpszMenuName = nullptr;
	wx.lpszClassName = L"Window";


	if (!RegisterClassEx(&wx))
	{
		FAIL;
	}


	hwnd = CreateWindow(
		wx.lpszClassName,
		L"App",
		WS_OVERLAPPEDWINDOW,
		0,0,
		900, 900,
		nullptr,
		nullptr,
		wx.hInstance,
		nullptr
	);


	if (!hwnd)
	{
		FAIL;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	Result = D3D12GetDebugInterface(IID_PPV_ARGS(&debug_inter));

	RFAILED(Result);

	debug_inter->EnableDebugLayer();

	Result = CreateDXGIFactory(IID_PPV_ARGS(&dxgi_factory));

	RFAILED(Result);

	Result = D3D12CreateDevice(NULL, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device));

	RFAILED(Result);

	D3D12_COMMAND_QUEUE_DESC graphics_command_queue_desc{};
	graphics_command_queue_desc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
	graphics_command_queue_desc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
	graphics_command_queue_desc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;

	Result = device->CreateCommandQueue(&graphics_command_queue_desc, IID_PPV_ARGS(&graphics_command_queue));

	RFAILED(Result);



	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);

	}

}


















