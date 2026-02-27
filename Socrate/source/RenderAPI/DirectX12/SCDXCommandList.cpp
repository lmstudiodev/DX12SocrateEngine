#include "pch.h"
#include "SCDXCommandList.h"

namespace SOCRATE
{
	bool SCDXCommandList::Initialize(ID3D12Device* pDevice)
	{
		HRESULT hr = pDevice->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(m_cmdAllocator.GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12CommandAllocator creation failed");
			return false;
		}

		SC_D3D12_INFO("ID3D12CommandAllocator creation success");

		hr = pDevice->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, m_cmdAllocator.Get(), nullptr, IID_PPV_ARGS(GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12CommandList creation failed");
			return false;
		}

		SC_D3D12_INFO("ID3D12CommandList creation success");

		return true;
	}

	void SCDXCommandList::ResetAllocator()
	{
		if (m_cmdAllocator.Get())
			m_cmdAllocator.Get()->Reset();

		GFXCommand()->Reset(m_cmdAllocator.Get(), 0);
	}

	void SCDXCommandList::ShutDown()
	{
		if (m_cmdAllocator.Get())
		{
			m_cmdAllocator.Reset();

			SC_D3D12_INFO("ID3D12CommandAllocator released");
		}
	}
}