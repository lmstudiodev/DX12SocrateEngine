#include "pch.h"
#include "SCDXDevice.h"

namespace SOCRATE
{
	SCDXDevice::SCDXDevice(IDXGIAdapter* pAdapter)
	{
		Init(pAdapter);
	}

	void SCDXDevice::Init(IDXGIAdapter* pAdapter)
	{
		HRESULT hr =  D3D12CreateDevice(pAdapter, D3D_FEATURE_LEVEL_12_2, IID_PPV_ARGS(GetAddressOf()));

		if(FAILED(hr))
			SC_D3D12_ERROR("Failed D3D12Device creation.");

		SC_D3D12_INFO("D3D12Device creation success.");
	}
}