#pragma once
#include <wrl.h>

namespace SOCRATE
{
	class SC_API SCDXCommandQueue : public Microsoft::WRL::ComPtr<ID3D12CommandQueue>
	{
	public:
		SCDXCommandQueue() = default;

		bool Initialize(ID3D12Device* pDevice);
		void ExecCmdList(ID3D12CommandList* pCmdList);
		void ResetFence();
		void FlushQueue();
		void ShutDown();

		inline ID3D12Fence* GetFence() { return m_fence.Get(); }
		inline UINT64 GetFenceCurrentValue() const { return m_currentFenceValue; }

	private:
		Microsoft::WRL::ComPtr<ID3D12Fence> m_fence;

		UINT64 m_currentFenceValue = 0 ;
	};
}



