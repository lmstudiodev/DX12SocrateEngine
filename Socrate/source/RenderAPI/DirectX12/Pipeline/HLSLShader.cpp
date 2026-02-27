#include "pch.h"
#include "HLSLShader.h"
#include <format>
#include <codecvt>

namespace SOCRATE
{
	bool HLSLShader::Initialize(const LPCWSTR fileName, const ShaderType shaderType)
	{
		UINT flags = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION | D3DCOMPILE_WARNINGS_ARE_ERRORS |D3DCOMPILE_ALL_RESOURCES_BOUND;

		ID3DBlob* errMsg = nullptr;

		const char* target = "";

		switch (shaderType)
		{
		case HLSLShader::ShaderType::VERTEX:
		{
			target = "vs_5_1";
			break;
		}
		case HLSLShader::ShaderType::PIXEL:
		{
			target = "ps_5_1";
			break;
		}
		default:
		{
			SC_D3D12_WARNING("Shader type not supported");
			return false;
		}	
		}

		HRESULT hr = D3DCompileFromFile(fileName, 0, D3D_COMPILE_STANDARD_FILE_INCLUDE, "main", target, flags, 0, &m_byteCode, &errMsg);

		if (FAILED(hr))
		{
			std::string msg = std::format("{} Shader loading failed with error: ", ConvertToString(fileName));
			msg += std::format("{}", hr);
			SC_D3D12_WARNING(msg);
		}

		if (errMsg)
		{
			std::string msg = std::format("{} Shader compilation failed with error: {}", ConvertToString(fileName), (const char*)errMsg->GetBufferPointer());
			SC_D3D12_WARNING(msg);
		}

		if (FAILED(hr) || errMsg)
			return false;

		std::string msg = std::format("Shader loaded: {} ", ConvertToString(fileName));
		SC_D3D12_INFO(msg);

		return true;
	}

	void HLSLShader::ShutDown()
	{
		if (m_byteCode)
		{
			SC_D3D12_INFO("Shader released");
			m_byteCode->Release();
		}
	}

	std::string HLSLShader::ConvertToString(const LPCWSTR inputValue)
	{
		char ch[260];
		char DefChar = ' ';
		WideCharToMultiByte(CP_ACP, 0, inputValue, -1, ch, 260, &DefChar, NULL);
		std::string result(ch);

		return result;
	}
}