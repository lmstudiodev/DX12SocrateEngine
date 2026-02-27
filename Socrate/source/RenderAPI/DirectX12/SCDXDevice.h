#pragma once
#include <wrl.h>
#include <d3d12.h>
#include <dxgi1_6.h>

namespace SOCRATE
{
	class SCDXDevice : public Microsoft::WRL::ComPtr<ID3D12Device>
	{
	public:
		SCDXDevice() = default;
		SCDXDevice(IDXGIAdapter* pAdapter);

		void Init(IDXGIAdapter* pAdapter);
	};
}


