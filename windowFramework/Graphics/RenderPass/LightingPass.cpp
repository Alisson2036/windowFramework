#include "LightingPass.h"

LightingPass::LightingPass(ID3D11Device* device, std::filesystem::path shader)
	:
	ScreenPass(device)
{
	//cria projection matrix
	DirectX::XMMATRIX mat[] = { DirectX::XMMatrixIdentity() };//camera->getProjectionMatrix() };
	lightProjectionMatrix.create(device, mat);
	lightProjectionMatrix.setSlot(2);

	//cria buffer para posicao da camera
	DirectX::XMVECTOR vec[] = { DirectX::XMVECTOR({0.0f,0.0f,0.0f,0.0f}) };
	cameraPositionBuffer.create(device, vec);
	cameraPositionBuffer.setSlot(1);

	ShaderCompiler compiler_ps = ShaderCompiler::fromFile(shader, ShaderCompiler::ShaderType::PixelShader);
	
	compiler_ps.compile();

	m_defaultPS.create(device, compiler_ps.getCompiledBlob());
}

void LightingPass::bindResources(ID3D11DeviceContext* context)
{
	if(m_light)
	{
		// light projection
		DirectX::XMMATRIX a = m_light->getCamera()->getMatrix();
		lightProjectionMatrix.update(context, a);
		lightProjectionMatrix.bind(context);

		m_light->bind(context, 0, 0);
	}

	// camera position
	if (m_camera)
	{

		DirectX::XMVECTOR b = m_camera->getPositionVector();
		cameraPositionBuffer.update(context, b);
		cameraPositionBuffer.bind(context);
	}

	// texture bind
	if(m_albedo) 
	{
		m_albedo->setSlot(0);
		m_albedo->bind(context);
	}
	if(m_normal)   
	{
		m_normal->setSlot(1);
		m_normal->bind(context);
	}
	if(m_worldPos) 
	{
		m_worldPos->setSlot(2);
		m_worldPos->bind(context);
	}
	if (m_shadowMap)
	{
		m_shadowMap->setSlot(3);
		m_shadowMap->bind(context);
	}

	m_defaultPS.bind(context);

}

void LightingPass::unbindResources(ID3D11DeviceContext* context)
{
	ID3D11ShaderResourceView* nullSRVs[4] = { nullptr, nullptr, nullptr, nullptr };
	context->PSSetShaderResources(0, 4, nullSRVs);
}
