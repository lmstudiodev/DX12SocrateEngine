#pragma once

namespace SOCRATE
{
	class HLSLShader
	{
	public:
		enum ShaderType
		{
			VERTEX,
			PIXEL
		};

	public:
		HLSLShader() = default;

		bool Initialize(const LPCWSTR fileName, const ShaderType shaderType);
		void ShutDown();

		inline ID3DBlob* GetByteCode() { return m_byteCode; }
		inline SIZE_T Foo() { return m_byteCode->GetBufferSize(); }

	private:
		std::string ConvertToString(const LPCWSTR inputValue);

	private:
		ID3DBlob* m_byteCode = nullptr;
	};
}



