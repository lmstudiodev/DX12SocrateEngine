#include "pch.h"
#include "SCDXGIAdapter.h"
#include <format>

namespace SOCRATE
{
	SCDXGIAdapter::SCDXGIAdapter(IDXGIAdapter* pAdapter) : Microsoft::WRL::ComPtr<IDXGIAdapter>(pAdapter)
	{
		DXGI_ADAPTER_DESC adapterDesc;

		pAdapter->GetDesc(&adapterDesc);

		std::wstring _ad(adapterDesc.Description);
		std::string _adapterName(_ad.begin(), _ad.end());
		SC_D3D12_ADAPTER_INFO(_adapterName);

		auto vm = (FLOAT)((adapterDesc.DedicatedVideoMemory / 1024) / 1024) / 1000;
		std::string _videoMemory = std::format("VRAM {} GB", std::to_string((UINT)std::ceil(vm)));
		SC_D3D12_ADAPTER_INFO(_videoMemory);
	}
}
