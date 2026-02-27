#pragma once
#include <wrl.h>
#include "EngineSettings.h"

namespace SOCRATE
{
	class SC_API SCDXGISwapChain : public Microsoft::WRL::ComPtr<IDXGISwapChain1>
	{
	public:
		SCDXGISwapChain() = default;

		bool Initialize(ID3D12Device* pDevice, IDXGIFactory2* pFactory, ID3D12CommandQueue* cmdQueue, const HWND hwnd, const UINT width, const UINT height);
		D3D12_CPU_DESCRIPTOR_HANDLE GetCurrentRTVHandle();
		bool CreateBuffers();
		void DropBuffers();
		void ShutDown();
		void Present();

		inline ID3D12Resource* GetRenderTarget() { return m_renderTargets[m_currentBuffer].Get(); }

	private:
		ID3D12Device* m_device = nullptr;

		Microsoft::WRL::ComPtr<ID3D12Resource> m_renderTargets[G_MAX_SWAPCHAIN_BUFFERS];
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_rtvHeap;

		UINT m_bufferCount = 0;
		UINT m_currentBuffer = 0;
		UINT m_width = 0;
		UINT m_height = 0;
		UINT m_heapIncrement = 0;
	};
}



