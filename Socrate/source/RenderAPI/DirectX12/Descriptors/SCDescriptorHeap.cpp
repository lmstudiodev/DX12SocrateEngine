#include "pch.h"
#include "SCDescriptorHeap.h"

namespace SOCRATE
{
	bool SCDescriptorHeap::Initialize(ID3D12Device* pDevice)
	{
		D3D12_DESCRIPTOR_HEAP_DESC heapDesc{};
		heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
		heapDesc.NumDescriptors = 1;
		heapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
		heapDesc.NodeMask = 0;
		
		HRESULT hr = pDevice->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("SCDescriptorHeap creation failed");
			return false;
		}

		SC_D3D12_INFO("SCDescriptorHeap creation success");

		return true;
	}
}