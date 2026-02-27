#include "pch.h"
#include "SCDXCommandQueue.h"

namespace SOCRATE
{
	bool SCDXCommandQueue::Initialize(ID3D12Device* pDevice)
	{
		D3D12_COMMAND_QUEUE_DESC cmdDesc{};
		cmdDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
		cmdDesc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_HIGH;
		cmdDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
		cmdDesc.NodeMask = 0;

		HRESULT hr = pDevice->CreateCommandQueue(&cmdDesc, IID_PPV_ARGS(GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12CommandQueue creation failed");
			return false;
		}

		SC_D3D12_INFO("ID3D12CommandQueue creation success");

		hr = pDevice->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(m_fence.GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12Fence creation failed");
			return false;
		}

		SC_D3D12_INFO("ID3D12Fence creation success");

		return true;
	}

	void SCDXCommandQueue::ExecCmdList(ID3D12CommandList* pCmdList)
	{
		Get()->ExecuteCommandLists(1, (ID3D12CommandList* const*)&pCmdList);

		m_currentFenceValue++;

		Get()->Signal(m_fence.Get(), m_currentFenceValue);
	}

	void SCDXCommandQueue::ResetFence()
	{
		if (m_fence.Get())
			m_fence.Reset();
	}

	void SCDXCommandQueue::FlushQueue()
	{
		if (Get())
		{
			for (UINT i = 0; i < G_MAX_SWAPCHAIN_BUFFERS; i++)
			{
				Get()->Signal(m_fence.Get(), m_currentFenceValue + i);
			}
		}
	}

	void SCDXCommandQueue::ShutDown()
	{
		if (m_fence.Get())
		{
			m_fence.Reset();
			
			SC_D3D12_INFO("ID3D12Fence released");
		}
	}
}