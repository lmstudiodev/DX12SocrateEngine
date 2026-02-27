#pragma once
#include <wrl.h>

namespace SOCRATE
{
	class SCDXRootSignature : public Microsoft::WRL::ComPtr<ID3D12RootSignature>
	{
	public:
		SCDXRootSignature() = default;

		bool Initialize(ID3D12Device* pDevice);
		void ShutDown();

	private:
	};
}


