#pragma once
#include <d3dcompiler.h>
#include <wrl.h>
#include <filesystem>
#include <string>
#include "../../Core/exception.h"


class ShaderCompiler
{
public:
	enum class ShaderType
	{
		PixelShader,
		VertexShader
	};
	static ShaderCompiler fromSource(std::string_view shaderCode, ShaderType type);
	static ShaderCompiler fromFile(const std::filesystem::path& file, ShaderType type);

	void compile();
	void saveToFile(const std::filesystem::path& file);

	Microsoft::WRL::ComPtr<ID3DBlob> getCompiledBlob();


private:

	// Filepath
	std::filesystem::path m_filePath;

	// Shader code
	std::string_view m_shaderCode;

	Microsoft::WRL::ComPtr<ID3DBlob> shaderBlob = nullptr;
	ShaderType m_shaderType;

};