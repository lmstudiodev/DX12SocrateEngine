#include "pch.h"
#include "SCDXDebug.h"

namespace SOCRATE
{
	bool DXDebug::Init()
	{
#ifdef _DEBUG
		if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&m_d3d12Debug))))
		{
			m_d3d12Debug->EnableDebugLayer();

			if (SUCCEEDED(DXGIGetDebugInterface1(0, IID_PPV_ARGS(&m_dxgiDebug))))
			{
				m_dxgiDebug->EnableLeakTrackingForThread();

				return true;
			}
		}
#endif

		return false;
	}

	void DXDebug::ShutDown()
	{
		ReportLiveObjects();

#ifdef _DEBUG
		m_d3d12Debug.Reset();
		m_dxgiDebug.Reset();

		SC_D3D12_INFO("DXDEBUG Layer released.");
#endif
	}

	void DXDebug::ReportLiveObjects()
	{
#ifdef _DEBUG
		if (m_dxgiDebug)
		{
			OutputDebugStringW(L"DXGI REPORTS LIVE OBJECTS:\n");
			m_dxgiDebug->ReportLiveObjects(DXGI_DEBUG_ALL, (DXGI_DEBUG_RLO_FLAGS)(DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL));	
		}
#endif
	}
}