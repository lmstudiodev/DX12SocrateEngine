#pragma once
#include "..//SCDXResource.h"
#include "..//SCDXCommandList.h"
#include "..//SCDXCommandQueue.h"

namespace SOCRATE
{
	class SC_API SCDXBufferLoader
	{
	public:
		SCDXBufferLoader() = default;

		bool Initialize(ID3D12Device* pDevice, const UINT memAllocation);
		bool Upload(SCDXResource* pDestination, void* pSourceData, const UINT size, SCDXCommandList* pCmdList, SCDXCommandQueue* pCmdQueue, D3D12_RESOURCE_STATES customState = D3D12_RESOURCE_STATE_COMMON);
		void ShutDown();

	private:
		SCDXResource m_internalBuffer;
		void* m_internalMemory = nullptr;

		UINT m_maxSize = 0;
	};
}



