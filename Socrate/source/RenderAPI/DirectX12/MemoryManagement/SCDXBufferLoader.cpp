#include "pch.h"
#include "SCDXBufferLoader.h"

namespace SOCRATE
{
	bool SCDXBufferLoader::Initialize(ID3D12Device* pDevice, const UINT memAllocation)
	{
		if (!m_internalBuffer.Initialize(pDevice, memAllocation, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ))
		{
			SC_D3D12_ERROR("SCDXBufferLoader initialization failed");
			return false;
		}

		m_internalMemory = m_internalBuffer.GetCPUMemory();
		m_maxSize = memAllocation;

		SC_D3D12_INFO("SCDXBufferLoader initialized");

		return true;
	}

	bool SCDXBufferLoader::Upload(SCDXResource* pDestination, void* pSourceData, const UINT size, SCDXCommandList* pCmdList, SCDXCommandQueue* pCmdQueue, D3D12_RESOURCE_STATES customState)
	{
		if (size > m_maxSize)
		{
			SC_D3D12_ERROR("SCDXBufferLoader size > max size");
			return false;
		}
		
		memcpy(m_internalMemory, pSourceData, size);

		D3D12_RESOURCE_BARRIER rb{};
		rb.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		rb.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		rb.Transition.pResource = pDestination->Get();
		rb.Transition.Subresource = 0;
		rb.Transition.StateBefore = D3D12_RESOURCE_STATE_COMMON;
		rb.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_DEST;

		pCmdList->GFXCommand()->ResourceBarrier(1, &rb);
		pCmdList->GFXCommand()->CopyBufferRegion(pDestination->Get(), 0, m_internalBuffer.Get(), 0, size);

		rb = {};
		rb.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		rb.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		rb.Transition.pResource = pDestination->Get();
		rb.Transition.Subresource = 0;
		rb.Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_DEST;
		rb.Transition.StateAfter = (customState == D3D12_RESOURCE_STATE_COPY_DEST ? D3D12_RESOURCE_STATE_COPY_DEST : customState);

		pCmdList->GFXCommand()->ResourceBarrier(1, &rb);

		pCmdList->GFXCommand()->Close();

		pCmdQueue->ExecCmdList(pCmdList->Get());

		while (pCmdQueue->GetFence()->GetCompletedValue() < pCmdQueue->GetFenceCurrentValue())
		{
			_mm_pause();
		}

		pCmdList->ResetAllocator();

		return true;
	}

	void SCDXBufferLoader::ShutDown()
	{
		if (m_internalMemory)
			m_internalMemory = nullptr;
		
		if (m_internalBuffer)
		{
			m_internalBuffer.Reset();
			SC_D3D12_INFO("SCDXBufferLoader internal buffer released");
		}
	}
}