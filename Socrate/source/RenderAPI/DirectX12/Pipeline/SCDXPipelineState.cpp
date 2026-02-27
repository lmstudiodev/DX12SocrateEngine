#include "pch.h"
#include "SCDXPipelineState.h"

namespace SOCRATE
{
	bool SCDXPipelineState::Initialize(ID3D12Device* pDevice)
	{
		if (!m_rootSignature.Initialize(pDevice))
			return false;

		if (!m_shaders[0].Initialize(L"data/shaders/VS.hlsl", HLSLShader::ShaderType::VERTEX))
			return false;

		if (!m_shaders[1].Initialize(L"data/shaders/PS.hlsl", HLSLShader::ShaderType::PIXEL))
			return false;

		D3D12_GRAPHICS_PIPELINE_STATE_DESC pStateDesc{};
		pStateDesc.pRootSignature = m_rootSignature.Get();
		pStateDesc.VS.pShaderBytecode = m_shaders[0].GetByteCode()->GetBufferPointer();
		pStateDesc.VS.BytecodeLength = m_shaders[0].GetByteCode()->GetBufferSize();
		pStateDesc.PS.pShaderBytecode = m_shaders[1].GetByteCode()->GetBufferPointer();
		pStateDesc.PS.BytecodeLength = m_shaders[1].GetByteCode()->GetBufferSize();

		pStateDesc.BlendState.AlphaToCoverageEnable = false;
		pStateDesc.BlendState.IndependentBlendEnable = false;
		pStateDesc.BlendState.RenderTarget[0].BlendEnable = false;
		pStateDesc.BlendState.RenderTarget[0].LogicOpEnable = false;
		pStateDesc.BlendState.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;

		pStateDesc.SampleMask = 0xFFFFFFFF;
		pStateDesc.SampleDesc = { 1, 0 };

		pStateDesc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
		pStateDesc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
		pStateDesc.RasterizerState.FrontCounterClockwise = false;
		pStateDesc.RasterizerState.DepthClipEnable = true;
		pStateDesc.RasterizerState.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;

		pStateDesc.DSVFormat = DXGI_FORMAT_D32_FLOAT;
		pStateDesc.DepthStencilState.DepthEnable = true;
		pStateDesc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS;
		pStateDesc.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;

		D3D12_INPUT_ELEMENT_DESC elements[] = 
		{
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 }
		};

		//{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 }

		D3D12_INPUT_LAYOUT_DESC inputLayout = {};
		inputLayout.NumElements = 2;
		inputLayout.pInputElementDescs = elements;

		pStateDesc.InputLayout = inputLayout;
		pStateDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
		pStateDesc.NumRenderTargets = 1;
		pStateDesc.RTVFormats[0] = DXGI_FORMAT_R16G16B16A16_FLOAT;
		pStateDesc.NodeMask = 0;
		pStateDesc.Flags = D3D12_PIPELINE_STATE_FLAG_NONE;

		HRESULT hr = pDevice->CreateGraphicsPipelineState(&pStateDesc, IID_PPV_ARGS(GetAddressOf()));
		
		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12PipelineState creation failed");
			return false;
		}

		SC_D3D12_INFO("ID3D12PipelineState creation success");

		return true;
	}

	void SCDXPipelineState::ShutDown()
	{
		if (m_rootSignature)
		{
			m_rootSignature.ShutDown();
			m_rootSignature.Reset();
		}
		
		m_shaders[0].ShutDown();
		m_shaders[1].ShutDown();
	}
}