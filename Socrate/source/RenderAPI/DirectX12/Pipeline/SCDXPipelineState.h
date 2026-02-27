#pragma once
#include <wrl.h>
#include "SCDXRootSignature.h"
#include "HLSLShader.h"

namespace SOCRATE
{
	class SC_API SCDXPipelineState : public Microsoft::WRL::ComPtr<ID3D12PipelineState>
	{
	public:
		SCDXPipelineState() = default;

		bool Initialize(ID3D12Device* pDevice);
		void ShutDown();

		inline ID3D12RootSignature* GetRootSignature() { return m_rootSignature.Get(); }

	private:
		SCDXRootSignature m_rootSignature;

		HLSLShader m_shaders[2];
	};
}


