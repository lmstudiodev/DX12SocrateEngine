#pragma once
#include <wrl.h>
#include <d3d12.h>
#include <dxgi1_6.h>

namespace SOCRATE
{
	class SCDXGIAdapter : public Microsoft::WRL::ComPtr<IDXGIAdapter>
	{
	public:
		SCDXGIAdapter() = default;
		SCDXGIAdapter(IDXGIAdapter* pAdapter);
	};
}



