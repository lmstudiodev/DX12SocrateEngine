#ifndef PCH_H
#define PCH_H
#define _CRT_SECURE_NO_WARNINGS


#include <d3d12.h>
#include <dxgi1_6.h>
#include <dxgidebug.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>

#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "D3D12.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "D3DCompiler.lib")

#include "EngineMin.h"
#include "EngineSettings.h"
#include "Helpers.h"
#include "Logger.h"

#include "Utilities/Utilities.h"

#endif 
