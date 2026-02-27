#pragma once
#include <wrl.h>

namespace SOCRATE
{
	class SCDXResource : public Microsoft::WRL::ComPtr<ID3D12Resource>
	{
	public:
		SCDXResource() = default;

		bool Initialize(ID3D12Device* pDevice, const UINT numBytes, D3D12_HEAP_TYPE heapType, D3D12_RESOURCE_STATES initialState);
		bool InitializeAsDepthBuffer(ID3D12Device* pDevice, const UINT width, const UINT height);

		void* GetCPUMemory();

	public:
		void ShutDown();

	private:
		void* m_memory = nullptr;
	};
}


