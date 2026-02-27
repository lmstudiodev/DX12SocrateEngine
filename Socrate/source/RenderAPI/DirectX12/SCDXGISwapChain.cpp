#include "pch.h"
#include "SCDXGISwapChain.h"
#include <format>

namespace SOCRATE
{
	bool SCDXGISwapChain::Initialize(ID3D12Device* pDevice, IDXGIFactory2* pFactory, ID3D12CommandQueue* cmdQueue, const HWND hwnd, const UINT width, const UINT height)
	{
		m_width = width;
		m_height = height;

		D3D12_DESCRIPTOR_HEAP_DESC heapDesc{};
		heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
		heapDesc.NumDescriptors = G_MAX_SWAPCHAIN_BUFFERS;
		heapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
		heapDesc.NodeMask = 0;

		HRESULT hr = pDevice->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(m_rtvHeap.GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12DescriptorHeap creation failed");
			return false;
		}

		m_heapIncrement = pDevice->GetDescriptorHandleIncrementSize(heapDesc.Type);

		SC_D3D12_INFO("ID3D12DescriptorHeap creation success");

		DXGI_SWAP_CHAIN_DESC1 desc{};
		desc.Width = width;
		desc.Height = height;
		desc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
		desc.Stereo = FALSE;
		desc.SampleDesc = { 1,0 };
		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		desc.BufferCount = G_MAX_SWAPCHAIN_BUFFERS;
		desc.Scaling = DXGI_SCALING_NONE;
		desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
		desc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
		desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING | DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

		hr = pFactory->CreateSwapChainForHwnd(cmdQueue, hwnd, &desc, nullptr, nullptr, GetAddressOf());
		
		if (FAILED(hr))
		{
			SC_D3D12_ERROR("IDXGISwapChain creation failed");
			return false;
		}

		SC_D3D12_INFO("IDXGISwapChain creation success");

		m_bufferCount = G_MAX_SWAPCHAIN_BUFFERS;

		m_device = pDevice;

		CreateBuffers();
		
		return true;
	}

	D3D12_CPU_DESCRIPTOR_HANDLE SCDXGISwapChain::GetCurrentRTVHandle()
	{
		D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle = m_rtvHeap->GetCPUDescriptorHandleForHeapStart();
		cpuHandle.ptr += (size_t)m_currentBuffer * m_heapIncrement;
		
		return cpuHandle;
	}

	bool SCDXGISwapChain::CreateBuffers()
	{
		if (!Get())
		{
			SC_D3D12_WARNING("Try to create buffers on NULL SwapChain");
			return false;
		}

		for (int i = 0; i < m_bufferCount; i++)
		{
			m_renderTargets[i].Reset();

			HRESULT hr = Get()->GetBuffer(i, IID_PPV_ARGS(m_renderTargets[i].GetAddressOf()));

			if (FAILED(hr))
			{
				std::string msg = std::format("Failed to create buffer {}", std::to_string(i));
				SC_D3D12_WARNING(msg);

				return false;
			}

			std::string msg = std::format("Buffer {} created", std::to_string(i));
			SC_D3D12_INFO(msg);

			D3D12_CPU_DESCRIPTOR_HANDLE cpuHandleDesc = m_rtvHeap.Get()->GetCPUDescriptorHandleForHeapStart();
			cpuHandleDesc.ptr += (size_t)m_heapIncrement * i;

			m_device->CreateRenderTargetView(m_renderTargets[i].Get(), 0, cpuHandleDesc);
		}

		return true;
	}

	void SCDXGISwapChain::DropBuffers()
	{
		for (int i = 0; i < m_bufferCount; i++)
		{
			m_renderTargets[i].Reset();
		}
	}

	void SCDXGISwapChain::ShutDown()
	{
		for (int i = 0; i < m_bufferCount; i++)
		{
			if (m_renderTargets[i].Get())
			{				
				m_renderTargets[i].Reset();
				
				std::string msg = std::format("ID3D12Resource for buffer {} released", std::to_string(i));
				SC_D3D12_INFO(msg);
			}
		}

		if (m_rtvHeap.Get())
		{
			m_rtvHeap.Reset();
			SC_D3D12_INFO("ID3D12DescriptorHeap released");
		}
	}

	void SCDXGISwapChain::Present()
	{
		Get()->Present(0, 0);

		m_currentBuffer = (m_currentBuffer + 1) % m_bufferCount;
	}
}