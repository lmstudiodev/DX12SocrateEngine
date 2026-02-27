#pragma once
#include <wrl.h>

namespace SOCRATE
{
	class SCDescriptorHeap : public Microsoft::WRL::ComPtr<ID3D12DescriptorHeap>
	{
	public:
		SCDescriptorHeap() = default;

		bool Initialize(ID3D12Device* pDevice);
	};
}


