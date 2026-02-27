#pragma once
#include "EngineMin.h"
#include "RenderDataTypes.h"
#include <Windows.h>
#include <vector>
#include <DirectXMath.h>
#include "DirectX12/SCDXGIFactory.h"
#include "DirectX12/SCDXGIAdapter.h"
#include "DirectX12/SCDXDevice.h"
#include "DirectX12/SCDXCommandQueue.h"
#include "DirectX12/SCDXCommandList.h"
#include "DirectX12/SCDXGISwapChain.h"
#include "DirectX12/SCDXResource.h"
#include "DirectX12/Pipeline/SCDXPipelineState.h"
#include "DirectX12/Descriptors/SCDescriptorHeap.h"
#include "DirectX12/MemoryManagement/SCDXBufferLoader.h"
#include "DirectX12/SCCamera.h"

// Episodio 23

namespace SOCRATE
{
constexpr auto VERTEX_COUNT = 24;
constexpr auto INDEX_COUNT = 36;
	
	class SC_API RenderAPI
	{
	public:
		RenderAPI() = default;
		~RenderAPI();

	public:
		void ShutDown();
		void Render();
		bool Initialize(HWND hwnd, UINT width, UINT height);

	private:
		void InitViewPort();
		void InitCamera(float fovAngle, float aspectRatio, float nearZ, float farZ);
		bool InitDepthStencilView();
		void BeginFrame();
		void EndFrame();
		void FinalizeFrame();
		void SetBarrier(D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after);
		bool DataUpload();

	public:
		SCCamera m_camera;

	private:
		SCDXDevice m_device;
		SCDXCommandQueue m_commandQueue;
		SCDXCommandList m_commandList;
		SCDXGISwapChain m_swapChain;

		SCDXResource m_vertexBuffer;
		SCDXResource m_indexBuffer;
		SCDXResource m_constantBufferPassData;
		SCDXResource m_depthBuffer;
		std::vector<SCDXResource> m_materialBuffers;
		std::vector<SCDXResource> m_objTransforms;

		SCDXPipelineState m_pipelineState;
		SCDescriptorHeap m_descriptorHeap;

		SCDXBufferLoader m_bufferLoader;

		D3D12_VERTEX_BUFFER_VIEW m_vertexBufferView{};
		D3D12_INDEX_BUFFER_VIEW m_indexBufferView{};

		D3D12_VIEWPORT m_viewPort{};
		D3D12_RECT m_SRRect{};

		DirectX::XMMATRIX m_viewProjectionMatrix = DirectX::XMMatrixIdentity();

		RENDERTYPE::Light m_lights[8];

	private:
		UINT m_width = 0;
		UINT m_height = 0;
		float m_aspectRatio = 0.0f;

		const float clearColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	};
}




