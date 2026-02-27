#include "pch.h"
#include "SCDXGIFactory.h"

namespace SOCRATE
{
	SCDXGIFactory::SCDXGIFactory()
	{
		HRESULT hr = CreateDXGIFactory2(0, IID_PPV_ARGS(GetAddressOf()));

		if (FAILED(hr))
		{
			Logger::D3D12Error("DXGIFactory creation failed.");
		}

		Logger::D3D12Info("DXGIFactory creation success.");
	}

	SCDXGIAdapter SCDXGIFactory::GetAdapter()
	{
		Microsoft::WRL::ComPtr<IDXGIFactory6> factory;
		Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;

		if (SUCCEEDED(Get()->QueryInterface(IID_PPV_ARGS(&factory))))
		{
			HRESULT hr = factory->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&adapter));

			if (FAILED(hr))
			{
				SC_D3D12_ERROR("Failed enumerate adapters.");
			}

			SC_D3D12_INFO("DXGIAdapter creation success.");

			return SCDXGIAdapter(adapter.Get());
		}
		else
		{
			SC_D3D12_ERROR("Failed Query interface.");
	
		}

		Logger::SC_D3D12_INFO("DXGIAdapter creation failed.");
		
		return SCDXGIAdapter();
	}
}