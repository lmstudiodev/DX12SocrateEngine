#pragma once
#include <wrl.h>

namespace SOCRATE
{
	class SC_API DXDebug
	{
	public:
		DXDebug(const DXDebug&) = delete;
		DXDebug& operator = (const DXDebug&) = delete;

		inline static DXDebug& Get()
		{
			static DXDebug instance;
			return instance;
		}

	private:
		DXDebug() = default;

	public:
		bool Init();
		void ShutDown();
		void ReportLiveObjects();

	private:
#ifdef _DEBUG
		Microsoft::WRL::ComPtr<ID3D12Debug6> m_d3d12Debug;
		Microsoft::WRL::ComPtr<IDXGIDebug1> m_dxgiDebug;
#endif



	};
}


