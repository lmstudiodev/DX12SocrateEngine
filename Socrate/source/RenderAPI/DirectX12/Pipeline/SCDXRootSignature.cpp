#include "pch.h"
#include "SCDXRootSignature.h"
#include <format>

namespace SOCRATE
{
	bool SCDXRootSignature::Initialize(ID3D12Device* pDevice)
	{
		D3D12_ROOT_PARAMETER rootParams[3];
		//PassData
		rootParams[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
		rootParams[0].Descriptor.ShaderRegister = 0;
		rootParams[0].Descriptor.RegisterSpace = 0;
		rootParams[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

		//Transform
		rootParams[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
		rootParams[1].Descriptor.ShaderRegister = 1;
		rootParams[1].Descriptor.RegisterSpace = 0;
		rootParams[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

		//Material
		rootParams[2].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
		rootParams[2].Descriptor.ShaderRegister = 2;
		rootParams[2].Descriptor.RegisterSpace = 0;
		rootParams[2].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
		
		D3D12_VERSIONED_ROOT_SIGNATURE_DESC rootDesc{};
		rootDesc.Version = D3D_ROOT_SIGNATURE_VERSION_1_0;
		rootDesc.Desc_1_0.pParameters = rootParams;
		rootDesc.Desc_1_0.NumParameters = 3;
		rootDesc.Desc_1_0.NumStaticSamplers = 0;
		rootDesc.Desc_1_0.pStaticSamplers = 0;
		rootDesc.Desc_1_0.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;
		
		ID3DBlob* serializedBlob = nullptr;
		ID3DBlob* errMsg = nullptr;
		
		HRESULT hr = D3D12SerializeVersionedRootSignature(&rootDesc, &serializedBlob, &errMsg);

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12RootSignature signature serialization failed");
		}

		if (errMsg)
		{
			std::string msg = std::format("Error: {}", (const char*)errMsg->GetBufferPointer());
			SC_D3D12_WARNING(msg);
		}

		if (FAILED(hr) || errMsg)
			return false;

		SC_D3D12_INFO("ID3D12RootSignature signature serialization success");

		hr = pDevice->CreateRootSignature(0, serializedBlob->GetBufferPointer(), serializedBlob->GetBufferSize(), IID_PPV_ARGS(GetAddressOf()));

		if (FAILED(hr))
		{
			SC_D3D12_ERROR("ID3D12RootSignature signature creation failed");
			return false;
		}

		SC_D3D12_INFO("ID3D12RootSignature signature creation success");

		return true;
	}
		
	void SCDXRootSignature::ShutDown()
	{
	}
}