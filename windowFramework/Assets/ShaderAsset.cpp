#include "ShaderAsset.h"

ShaderAsset::ShaderAsset(ID3D11Device* device, const std::filesystem::path& vsShader, const std::filesystem::path& vsCompiled, const std::filesystem::path& psShader, const std::filesystem::path& psCompiled)
	: 
	m_device(device)
{
	vsShaderFile = vsShader;
	psShaderFile = psShader;
	vsCompiledFile = vsCompiled;
	psCompiledFile = psCompiled;
}

ShaderAsset::ShaderAsset(ID3D11Device* device, const std::filesystem::path& vsShader, const std::filesystem::path& vsCompiled)
	: 
	m_device(device)
{
	vsShaderFile = vsShader;
	vsCompiledFile = vsCompiled;
}

void ShaderAsset::Load()
{
	if (loaded) return;

	ShaderCompiler vs = ShaderCompiler::fromFile(vsShaderFile, ShaderCompiler::ShaderType::VertexShader);
	vs.compile();

	// both shaders path
	if(!psShaderFile.empty())
	{
		ShaderCompiler ps = ShaderCompiler::fromFile(psShaderFile, ShaderCompiler::ShaderType::PixelShader);
		ps.compile();

		shader.create(m_device, vs.getCompiledBlob(), ps.getCompiledBlob());
		
		loaded = true;
		return;
	}

	// VS-only path
	shader.create(m_device, vs.getCompiledBlob(), nullptr);

	loaded = true;
}

void ShaderAsset::Unload()
{
}

bool ShaderAsset::IsLoaded() const
{
	return loaded;
}

const std::filesystem::path ShaderAsset::GetFilePath() const
{
	return "";
}

const std::string ShaderAsset::GetFileName() const
{
	return "";
}

Shader* ShaderAsset::getShader()
{
	return &shader;
}
