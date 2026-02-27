#include "pch.h"
#include "SCDXResource.h"

namespace SOCRATE
{
	bool SCDXResource::Initialize(ID3D12Device* pDevice, const UINT numBytes, D3D12_HEAP_TYPE heapType, D3D12_RESOURCE_STATES initialState)
	{
		D3D12_HEAP_PROPERTIES heapProperties{};
		heapProperties.Type = heapType;
		heapProperties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapProperties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
		heapProperties.CreationNodeMask = 0;
		heapProperties.VisibleNodeMask = 0;

		D3D12_RESOURCE_DESC resDesc{};
		resDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		resDesc.Alignment = 0;
		resDesc.Width = numBytes;
		resDesc.Height = 1;
		resDesc.DepthOrArraySize = 1;
		resDesc.MipLevels = 1;
		resDesc.Format = DXGI_FORMAT_UNKNOWN;
		resDesc.SampleDesc = { 1, 0 };
		resDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		resDesc.Flags = D3D12_RESOURCE_FLAG_NONE;
		
		HRESULT hr = pDevice->CreateCommittedResource(&heapProperties, D3D12_HEAP_FLAG_NONE, &resDesc, initialState, 0, IID_PPV_ARGS(GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12Resource committed creation failed");
			return false;
		}

		SC_D3D12_INFO("ID3D12Resource committed creation success");

		return true;
	}
	bool SCDXResource::InitializeAsDepthBuffer(ID3D12Device* pDevice, const UINT width, const UINT height)
	{
		D3D12_HEAP_PROPERTIES heapProperties{};
		heapProperties.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapProperties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapProperties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
		heapProperties.CreationNodeMask = 0;
		heapProperties.VisibleNodeMask = 0;

		D3D12_RESOURCE_DESC resDesc{};
		resDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		resDesc.Alignment = 0;
		resDesc.Width = width;
		resDesc.Height = height;
		resDesc.DepthOrArraySize = 1;
		resDesc.MipLevels = 0;
		resDesc.Format = DXGI_FORMAT_D32_FLOAT;
		resDesc.SampleDesc = { 1, 0 };
		resDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		resDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

		D3D12_CLEAR_VALUE cv = {};
		cv.Format = DXGI_FORMAT_D32_FLOAT;
		cv.DepthStencil.Depth = 1.0f;
		cv.DepthStencil.Stencil = 0;
		
		HRESULT hr = pDevice->CreateCommittedResource(&heapProperties, D3D12_HEAP_FLAG_NONE, &resDesc, D3D12_RESOURCE_STATE_DEPTH_WRITE, &cv, IID_PPV_ARGS(GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12Resource Depth buffer creation failed");
			return false;
		}

		SC_D3D12_INFO("ID3D12Resource Depth buffer creation success");

		return true;
	}

	void* SCDXResource::GetCPUMemory()
	{
		if (!m_memory)
		{
			Get()->Map(0, 0, &m_memory);
		}
		
		return m_memory;
	}

	void SCDXResource::ShutDown()
	{
		if (m_memory && Get())
		{
			Get()->Unmap(0, 0);
		}
	}
}