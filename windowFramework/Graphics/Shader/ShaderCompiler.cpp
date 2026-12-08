#include "ShaderCompiler.h"



ShaderCompiler ShaderCompiler::fromSource(std::string_view shaderCode, ShaderType type)
{
	ShaderCompiler compiler;
	compiler.m_shaderCode = shaderCode;
	compiler.m_shaderType = type;
	return compiler;
}

ShaderCompiler ShaderCompiler::fromFile(const std::filesystem::path& filePath, ShaderType type)
{
	ShaderCompiler compiler;
	compiler.m_filePath = filePath;
	compiler.m_shaderType = type;
	return compiler;
}

void ShaderCompiler::compile()
{

	UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#if defined( DEBUG ) || defined( _DEBUG )
	flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

	std::string type;
	switch (m_shaderType)
	{
	case ShaderCompiler::ShaderType::PixelShader:
		type = "ps_5_0";
		break;
	case ShaderCompiler::ShaderType::VertexShader:
		type = "vs_5_0";
		break;
	default:
		break;
	}

	HRESULT hr{};
	Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;

	if (m_filePath.empty()) {
		hr = D3DCompile(
			m_shaderCode.data(),
			m_shaderCode.size(),
			NULL,
			NULL,
			D3D_COMPILE_STANDARD_FILE_INCLUDE,
			"main",
			type.c_str(),
			flags,
			0,
			&shaderBlob,
			&errorBlob
		);
	}
	else
	{
		hr = D3DCompileFromFile(
			m_filePath.c_str(),
			NULL,
			D3D_COMPILE_STANDARD_FILE_INCLUDE,
			"main",
			type.c_str(),
			flags,
			0,
			&shaderBlob,
			&errorBlob
		);
	}

	if (FAILED(hr))
	{
		if (errorBlob)
		{
			std::string msg(
				static_cast<const char*>(errorBlob->GetBufferPointer()),
				errorBlob->GetBufferSize()
			);
			_throwMsg(msg);
		}
		_throwHr(hr);
	}

	if (!shaderBlob.Get())
		_throwMsg("Shader compilation error");
}

void ShaderCompiler::saveToFile(const std::filesystem::path& file)
{
	if (!shaderBlob) _throwMsg("Null shader trying to be saved to file");
	_throwHr(
		D3DWriteBlobToFile(
			shaderBlob.Get(),
			file.c_str(),
			TRUE
		)
	);
}

Microsoft::WRL::ComPtr<ID3DBlob> ShaderCompiler::getCompiledBlob()
{
	return shaderBlob;
}
