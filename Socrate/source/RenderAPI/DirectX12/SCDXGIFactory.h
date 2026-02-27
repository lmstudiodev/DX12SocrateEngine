#pragma once
#include <wrl.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include "SCDXGIAdapter.h"

namespace SOCRATE
{
	class SCDXGIFactory : public Microsoft::WRL::ComPtr<IDXGIFactory2>
	{
	public:
		SCDXGIFactory();
		SCDXGIAdapter GetAdapter();
	};
}


