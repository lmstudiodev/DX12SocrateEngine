#pragma once
#include <wrl.h>

namespace SOCRATE
{
	class SC_API SCDXCommandList : public Microsoft::WRL::ComPtr<ID3D12CommandList>
	{
	public:
		SCDXCommandList() = default;

		bool Initialize(ID3D12Device* pDevice);
		void ResetAllocator();
		void ShutDown();

		inline ID3D12GraphicsCommandList* GFXCommand() { return (ID3D12GraphicsCommandList*)Get(); }

	private:
		Microsoft::WRL::ComPtr<ID3D12CommandAllocator> m_cmdAllocator;
	};
}


