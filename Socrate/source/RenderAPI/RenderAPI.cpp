#include "pch.h"
#include "RenderAPI.h"
#include <format>
#include <vector>
#include "RenderAPI/DirectX12/SCDXDebug.h"

namespace SOCRATE
{
	RenderAPI::~RenderAPI()
	{
	}

	bool RenderAPI::Initialize(HWND hwnd, UINT width, UINT height)
	{
		SC_D3D12_INFO("Initialize DirectX.");

		m_width = width;
		m_height = height;
		m_aspectRatio = static_cast<float>(this->m_width) / static_cast<float>(this->m_height);

		if (SOCRATE::DXDebug::Get().Init())
		{
			SC_D3D12_INFO("DXDebugLayer initialized.");
		}
		else
		{
			SC_D3D12_WARNING("DXDEBUG layer initialization failed or not in debug mode.");
		}

		SCDXGIFactory m_factory;
		SCDXGIAdapter m_adapter;

		if (!m_factory)
			return false;

		m_adapter = m_factory.GetAdapter();

		if (!m_adapter)
			return false;

		m_device.Init(m_adapter.Get());

		if (!m_device)
			return false;

		if (!m_commandQueue.Initialize(m_device.Get()))
			return false;

		if (!m_commandList.Initialize(m_device.Get()))
			return false;

		if (!m_swapChain.Initialize(m_device.Get(), m_factory.Get(), m_commandQueue.Get(), hwnd, m_width, m_height))
			return false;

		if (!DataUpload())
			return false;

		if (!m_pipelineState.Initialize(m_device.Get()))
			return false;

		if (!InitDepthStencilView())
			return false;

		InitViewPort();

		InitCamera(70.0f, m_aspectRatio, 1.0f, 1000.0f);

		if (!m_constantBufferPassData.Initialize(m_device.Get(), SOCRATE::Utils::CalculateConstantBufferAlignment(sizeof(RENDERTYPE::PassData)), D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ))
			return false;

		return true;
	}

	void RenderAPI::InitViewPort()
	{
		m_viewPort.TopLeftX = 0;
		m_viewPort.TopLeftY = 0;
		m_viewPort.Width = m_width;
		m_viewPort.Height = m_height;
		m_viewPort.MinDepth = 0.0f;
		m_viewPort.MaxDepth = 1.0f;

		m_SRRect.left = 0;
		m_SRRect.right = m_width;
		m_SRRect.top = 0;
		m_SRRect.bottom = m_height;
	}

	void RenderAPI::InitCamera(float fovAngle, float aspectRatio, float nearZ, float farZ)
	{
		DirectX::XMFLOAT3 lookAtPos = { 0.0f, 0.0f, 0.0f };

		m_camera.SetPosition(0.0f, 4.0f, -9.0f);
		m_camera.SetLookAtPos(lookAtPos);
		m_camera.SetProjectionValue(fovAngle, aspectRatio, nearZ, farZ);
		
		m_viewProjectionMatrix = m_camera.GetViewMatrix() * m_camera.GetProjectionMatrix();
	}

	bool RenderAPI::InitDepthStencilView()
	{
		if (!m_depthBuffer.InitializeAsDepthBuffer(m_device.Get(), m_width, m_height))
			return false;

		if (!m_descriptorHeap.Initialize(m_device.Get()))
			return false;

		D3D12_DEPTH_STENCIL_VIEW_DESC stencilViewDesc{};
		stencilViewDesc.Format = DXGI_FORMAT_D32_FLOAT;
		stencilViewDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
		stencilViewDesc.Texture2D.MipSlice = 0;
		stencilViewDesc.Flags = D3D12_DSV_FLAG_NONE;

		m_device->CreateDepthStencilView(m_depthBuffer.Get(), &stencilViewDesc, m_descriptorHeap.Get()->GetCPUDescriptorHandleForHeapStart());

		SC_D3D12_INFO("DepthStencilView creation success");

		return true;
	}

	void RenderAPI::Render()
	{
		BeginFrame();

		//DRAW RED CUBE
		{
			m_commandList.GFXCommand()->SetGraphicsRootConstantBufferView(0, m_constantBufferPassData.Get()->GetGPUVirtualAddress());
			m_commandList.GFXCommand()->SetGraphicsRootConstantBufferView(1, m_objTransforms[0].Get()->GetGPUVirtualAddress());
			m_commandList.GFXCommand()->SetGraphicsRootConstantBufferView(2, m_materialBuffers[0].Get()->GetGPUVirtualAddress());

			m_commandList.GFXCommand()->DrawIndexedInstanced(INDEX_COUNT, 1, 0, 0, 0);
		}

		//DRAW BLUE CUBE
		{
			m_commandList.GFXCommand()->SetGraphicsRootConstantBufferView(0, m_constantBufferPassData.Get()->GetGPUVirtualAddress());
			m_commandList.GFXCommand()->SetGraphicsRootConstantBufferView(1, m_objTransforms[1].Get()->GetGPUVirtualAddress());
			m_commandList.GFXCommand()->SetGraphicsRootConstantBufferView(2, m_materialBuffers[1].Get()->GetGPUVirtualAddress());

			m_commandList.GFXCommand()->DrawIndexedInstanced(INDEX_COUNT, 1, 0, 0, 0);
		}

		EndFrame();

		FinalizeFrame();
	}

	void RenderAPI::BeginFrame()
	{
		DirectX::XMMATRIX world = DirectX::XMMatrixIdentity();
		m_viewProjectionMatrix = world * m_camera.GetViewMatrix() * m_camera.GetProjectionMatrix();
		
		memcpy(m_constantBufferPassData.GetCPUMemory(), &m_viewProjectionMatrix, sizeof(RENDERTYPE::PassData::viewProject));
		memcpy((BYTE*)m_constantBufferPassData.GetCPUMemory() + sizeof(RENDERTYPE::PassData::viewProject), &m_lights[0], sizeof(RENDERTYPE::Light));

		SetBarrier(D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);

		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = m_swapChain.GetCurrentRTVHandle();
		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = m_descriptorHeap->GetCPUDescriptorHandleForHeapStart();

		m_commandList.GFXCommand()->ClearRenderTargetView(rtvHandle, clearColor, 0, 0);
		m_commandList.GFXCommand()->ClearDepthStencilView(dsvHandle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, 0);
		m_commandList.GFXCommand()->OMSetRenderTargets(1, &rtvHandle, false, &dsvHandle);
		m_commandList.GFXCommand()->RSSetViewports(1, &m_viewPort);
		m_commandList.GFXCommand()->RSSetScissorRects(1, &m_SRRect);
		m_commandList.GFXCommand()->SetGraphicsRootSignature(m_pipelineState.GetRootSignature());
		m_commandList.GFXCommand()->SetPipelineState(m_pipelineState.Get());
		m_commandList.GFXCommand()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		m_commandList.GFXCommand()->IASetVertexBuffers(0, 1, &m_vertexBufferView);
		m_commandList.GFXCommand()->IASetIndexBuffer(&m_indexBufferView);
	}

	void RenderAPI::EndFrame()
	{
		SetBarrier(D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
		m_commandList.GFXCommand()->Close();

		m_commandQueue.ExecCmdList(m_commandList.Get());
	}

	void RenderAPI::FinalizeFrame()
	{
		m_swapChain.Present();

		while (m_commandQueue.GetFence()->GetCompletedValue() < m_commandQueue.GetFenceCurrentValue())
		{
			_mm_pause();
		}

		m_commandList.ResetAllocator();
	}

	void RenderAPI::SetBarrier(D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
	{
		D3D12_RESOURCE_BARRIER rb{};
		rb.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		rb.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		rb.Transition.pResource = m_swapChain.GetRenderTarget();
		rb.Transition.Subresource = 0;
		rb.Transition.StateBefore = before;
		rb.Transition.StateAfter = after;

		m_commandList.GFXCommand()->ResourceBarrier(1, &rb);
	}
	
	void RenderAPI::ShutDown()
	{
		m_commandQueue.FlushQueue();

		if (m_descriptorHeap.Get())
		{
			m_descriptorHeap.Reset();

			SC_D3D12_INFO("SCDescriptorHeap released");
		}

		if (m_depthBuffer.Get())
		{
			m_depthBuffer.ShutDown();

			m_depthBuffer.Reset();

			SC_D3D12_INFO("Depth Buffer released");
		}

		if (m_pipelineState.Get())
		{
			m_pipelineState.ShutDown();

			m_pipelineState.Reset();

			SC_D3D12_INFO("SCDXPipelineState released");
		}

		if (m_constantBufferPassData.Get())
		{
			m_constantBufferPassData.ShutDown();

			m_constantBufferPassData.Reset();

			SC_D3D12_INFO("Constant Buffer released");
		}

		if (m_vertexBuffer.Get())
		{						
			m_vertexBuffer.Reset();

			SC_D3D12_INFO("Vertex Buffer released");
		}

		if (m_indexBuffer.Get())
		{
			m_indexBuffer.Reset();

			SC_D3D12_INFO("Index Buffer released");
		}

		//if (m_materialBuffer1.Get())
		//{
		//	m_materialBuffer1.Reset();

		//	SC_D3D12_INFO("Material Buffer released");
		//}

		m_bufferLoader.ShutDown();
		
		if (m_swapChain.Get())
		{
			m_swapChain.ShutDown();

			m_swapChain.Reset();

			SC_D3D12_INFO("IDXGISwapChain released");
		}
		
		if (m_commandList.Get())
		{
			m_commandList.ShutDown();

			m_commandList.Reset();

			SC_D3D12_INFO("ID3D12CommandList released");
		}

		if (m_commandQueue.Get())
		{
			m_commandQueue.ShutDown();

			m_commandQueue.Reset();

			SC_D3D12_INFO("ID3D12CommandQueue released");
		}

		m_device.Reset();

		SC_D3D12_INFO("ID3D12Device released");

		SOCRATE::DXDebug::Get().ShutDown();
	}

	bool RenderAPI::DataUpload()
	{
		RENDERTYPE::Vertex verticesbox[VERTEX_COUNT];
		verticesbox[0].position = { -1.000000, 1.000000, 1.000000 };
		verticesbox[0].normal = { 0.0000, 1.0000, 0.0000 };

		verticesbox[1].position = { -1.000000, 1.000000, -1.000000 };
		verticesbox[1].normal = { 0.0000, 1.0000, 0.0000 };

		verticesbox[2].position = { 1.000000, 1.000000, 1.000000 };
		verticesbox[2].normal = { 0.0000, 1.0000, 0.0000 };

		verticesbox[3].position = { -1.000000, -1.000000, -1.000000 };
		verticesbox[3].normal = { 0.0000, 0.0000, -1.0000 };

		verticesbox[4].position = { 1.000000, -1.000000, -1.000000 };
		verticesbox[4].normal = { 0.0000, 0.0000, -1.0000 };

		verticesbox[5].position = { -1.000000, 1.000000, -1.000000 };
		verticesbox[5].normal = { 0.0000, 0.0000, -1.0000 };

		verticesbox[6].position = { 1.000000, -1.000000, -1.000000 };
		verticesbox[6].normal = { 1.0000, 0.0000, 0.0000 };

		verticesbox[7].position = { 1.000000, -1.000000, 1.00000 };
		verticesbox[7].normal = { 1.0000, 0.0000 ,0.0000 };

		verticesbox[8].position = { 1.000000, 1.000000, -1.000000 };
		verticesbox[8].normal = { 1.0000, 0.0000, 0.0000 };

		verticesbox[9].position = { 1.000000, -1.000000, 1.000000 };
		verticesbox[9].normal = { 0.0000, -1.0000, 0.0000 };

		verticesbox[10].position = { 1.000000, -1.000000, -1.000000 };
		verticesbox[10].normal = { 0.0000, -1.0000, 0.0000 };

		verticesbox[11].position = { -1.000000, -1.000000, 1.000000 };
		verticesbox[11].normal = { 0.0000, -1.0000, 0.0000 };

		verticesbox[12].position = { -1.000000, -1.000000, 1.000000 };
		verticesbox[12].normal = { -1.0000, 0.0000 ,0.0000 };

		verticesbox[13].position = { -1.000000, -1.000000, -1.000000 };
		verticesbox[13].normal = { -1.0000, 0.0000, 0.0000 };

		verticesbox[14].position = { -1.000000, 1.000000, 1.000000 };
		verticesbox[14].normal = { -1.0000, 0.0000, 0.0000 };

		verticesbox[15].position = { 1.000000, -1.000000, 1.00000 };
		verticesbox[15].normal = { 0.0000, 0.0000 ,1.0000 };

		verticesbox[16].position = { -1.000000, -1.000000, 1.000000 };
		verticesbox[16].normal = { 0.0000, 0.0000, 1.0000 };

		verticesbox[17].position = { 1.000000, 1.000000, 1.000000 };
		verticesbox[17].normal = { 0.0000, 0.0000, 1.0000 };

		verticesbox[18].position = { 1.000000, 1.000000, -1.000000 };
		verticesbox[18].normal = { 0.0000, 1.0000, 0.0000 };

		verticesbox[19].position = { 1.000000, 1.000000, -1.000000 };
		verticesbox[19].normal = { 0.0000, 0.0000 ,-1.0000 };

		verticesbox[20].position = { 1.000000, 1.000000, 1.000000 };
		verticesbox[20].normal = { 1.0000, 0.0000, 0.0000 };

		verticesbox[21].position = { -1.000000, -1.000000, -1.000000 };
		verticesbox[21].normal = { 0.0000 ,-1.0000, 0.0000 };

		verticesbox[22].position = { -1.000000, 1.000000, -1.000000 };
		verticesbox[22].normal = { -1.0000, 0.0000, 0.0000 };

		verticesbox[23].position = { -1.000000, 1.000000, 1.000000 };
		verticesbox[23].normal = { 0.0000, 0.0000, 1.0000 };

		UINT32 indicies[INDEX_COUNT];

		indicies[0] = 0;
		indicies[1] = 1;
		indicies[2] = 2;

		indicies[3] = 3;
		indicies[4] = 4;
		indicies[5] = 5;

		indicies[6] = 6;
		indicies[7] = 7;
		indicies[8] = 8;

		indicies[9] = 9;
		indicies[10] = 10;
		indicies[11] = 11;

		indicies[12] = 12;
		indicies[13] = 13;
		indicies[14] = 14;

		indicies[15] = 15;
		indicies[16] = 16;
		indicies[17] = 17;

		indicies[18] = 1;
		indicies[19] = 18;
		indicies[20] = 2;

		indicies[21] = 4;
		indicies[22] = 19;
		indicies[23] = 5;

		indicies[24] = 7;
		indicies[25] = 20;
		indicies[26] = 8;

		indicies[27] = 10;
		indicies[28] = 21;
		indicies[29] = 11;

		indicies[30] = 13;
		indicies[31] = 22;
		indicies[32] = 14;

		indicies[33] = 16;
		indicies[34] = 23;
		indicies[35] = 17;

		if (!m_bufferLoader.Initialize(m_device.Get(), kilobyte(64)))
			return false;

		//VERTEX BUFFER
		if (!m_vertexBuffer.Initialize(m_device.Get(), kilobyte(8), D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON))
			return false;

		m_vertexBuffer.Get()->SetName(L"Vertex Buffer");

		m_bufferLoader.Upload((SCDXResource*)m_vertexBuffer.GetAddressOf(),
			verticesbox,
			sizeof(verticesbox),
			(SCDXCommandList*)m_commandList.GetAddressOf(),
			(SCDXCommandQueue*)m_commandQueue.GetAddressOf(),
			D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		SC_LOG_INFO("Vertex buffer loaded");

		m_vertexBufferView.BufferLocation = m_vertexBuffer.Get()->GetGPUVirtualAddress();
		m_vertexBufferView.StrideInBytes = sizeof(RENDERTYPE::Vertex);
		m_vertexBufferView.SizeInBytes = kilobyte(8);

		//INDEX BUFFER
		if (!m_indexBuffer.Initialize(m_device.Get(), kilobyte(16), D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON))
			return false;

		m_indexBuffer.Get()->SetName(L"Index Buffer");

		m_bufferLoader.Upload((SCDXResource*)m_indexBuffer.GetAddressOf(),
			indicies,
			sizeof(indicies),
			(SCDXCommandList*)m_commandList.GetAddressOf(),
			(SCDXCommandQueue*)m_commandQueue.GetAddressOf());

		SC_LOG_INFO("Index buffer loaded");

		m_indexBufferView.BufferLocation = m_indexBuffer.Get()->GetGPUVirtualAddress();
		m_indexBufferView.Format = DXGI_FORMAT_R32_UINT;
		m_indexBufferView.SizeInBytes = kilobyte(16);

		//MATERIAL BUFFER
		{
			//RED MATERIAL [0]
			m_materialBuffers.emplace_back(SCDXResource());

			if (!m_materialBuffers[0].Initialize(m_device.Get(), SOCRATE::Utils::CalculateConstantBufferAlignment(sizeof(RENDERTYPE::MaterialCellShader)), D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON))
				return false;

			m_materialBuffers[0].Get()->SetName(L"Material Buffer RED");

			RENDERTYPE::MaterialCellShader material_red;
			material_red.diffuse = { 1.0f, 0.0f, 0.0f, 1.0f };

			m_bufferLoader.Upload((SCDXResource*)m_materialBuffers[0].GetAddressOf(),
				&material_red,
				sizeof(RENDERTYPE::MaterialCellShader),
				(SCDXCommandList*)m_commandList.GetAddressOf(),
				(SCDXCommandQueue*)m_commandQueue.GetAddressOf(),
				D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

			//BLUE MATERIAL [1]
			m_materialBuffers.emplace_back(SCDXResource());

			if (!m_materialBuffers[1].Initialize(m_device.Get(), SOCRATE::Utils::CalculateConstantBufferAlignment(sizeof(RENDERTYPE::MaterialCellShader)), D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON))
				return false;

			m_materialBuffers[1].Get()->SetName(L"Material Buffer BLUE");

			RENDERTYPE::MaterialCellShader material_blue;
			material_blue.diffuse = { 0.0f, 0.0f, 1.0f, 1.0f };

			m_bufferLoader.Upload((SCDXResource*)m_materialBuffers[1].GetAddressOf(),
				&material_blue,
				sizeof(RENDERTYPE::MaterialCellShader),
				(SCDXCommandList*)m_commandList.GetAddressOf(),
				(SCDXCommandQueue*)m_commandQueue.GetAddressOf(),
				D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

			SC_LOG_INFO("Material buffer loaded");
		}
		
		//OBJECT TRANSFORM
		{
			m_objTransforms.emplace_back(SCDXResource());
			m_objTransforms[0].Initialize(m_device.Get(),
				SOCRATE::Utils::CalculateConstantBufferAlignment(sizeof(RENDERTYPE::ObjectData)),
				D3D12_HEAP_TYPE_UPLOAD,
				D3D12_RESOURCE_STATE_GENERIC_READ);

			RENDERTYPE::ObjectData tempData;

			memcpy(m_objTransforms[0].GetCPUMemory(), &tempData, sizeof(RENDERTYPE::ObjectData));

			m_objTransforms.emplace_back(SCDXResource());
			m_objTransforms[1].Initialize(m_device.Get(),
				SOCRATE::Utils::CalculateConstantBufferAlignment(sizeof(RENDERTYPE::ObjectData)),
				D3D12_HEAP_TYPE_UPLOAD,
				D3D12_RESOURCE_STATE_GENERIC_READ);

			tempData.transform.r[3] = { -3.0f, 0.0f, -2.0f, 0.0f };

			memcpy(m_objTransforms[1].GetCPUMemory(), &tempData, sizeof(RENDERTYPE::ObjectData));
		}

		m_lights[0].position = { 0.0f, 0.0f, 0.0f };
		m_lights[0].strenght = 1.0f;
		m_lights[0].direction = { 0.0f, 3.0f, -10.0f };
		m_lights[0].color = { 1.0f, 1.0f, 1.0f, 1.0f };

		return true;
	}
}
