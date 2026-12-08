#include "ShadowPass.h"

ShadowMapPass::ShadowMapPass(ID3D11Device* device)
{
	// Depth-only shadow vertex shader (matches ecsVS.hlsl registers and layout)
	constexpr std::string_view shadowVS = R"(
	struct VS_Input
	{
		unsigned int instance : SV_InstanceID;
		float3 pos : Position;
	};

	cbuffer projectionMatrix : register(b1)
	{
		matrix projectionMat;
	};

	StructuredBuffer<matrix> instanceMat : register(t0);

	float4 main(VS_Input input) : SV_POSITION
	{
		matrix tMat = instanceMat[input.instance];
		matrix a = mul(projectionMat, tMat);
		return mul(float4(input.pos, 1.0f), transpose(a));
	}
	)";

	ShaderCompiler compiler_vs = ShaderCompiler::fromSource(shadowVS, ShaderCompiler::ShaderType::VertexShader);
	compiler_vs.compile();
	m_shadowShader.create(device, compiler_vs.getCompiledBlob(), nullptr);

	//cria projection matrix
	DirectX::XMMATRIX mat[] = { DirectX::XMMatrixIdentity() };
	cameraConstantBuffer.create(device, mat);
	cameraConstantBuffer.setSlot(1);

	//cria buffer para posicao da camera
	DirectX::XMVECTOR vec[] = { DirectX::XMVECTOR({0.0f,0.0f,0.0f,0.0f}) };
	cameraPositionBuffer.create(device, vec);
	cameraPositionBuffer.setSlot(1);
}

RenderMask::Layer ShadowMapPass::getRenderMaskFilter()
{
	return RenderMask::Layer::Shadow;
}

void ShadowMapPass::setTarget(depthStencil* ds)
{
	targetDS = ds;
}

void ShadowMapPass::setLight(Light* light)
{
	m_light = light;
}

void ShadowMapPass::execute(ID3D11DeviceContext* context)
{
	// Unbind render target

	ID3D11DepthStencilView* nullDsv = nullptr;
	context->OMSetRenderTargets(
		0,
		nullptr,
		nullptr
	);


}

void ShadowMapPass::bind(ID3D11DeviceContext* context)
{

	//luzes..caso existirem
	if (m_light)
		m_light->bind(context, 0, 2);
	else
		_throwMsg("Trying to render shadowmap without a light source.");

	Camera* camera = m_light->getCamera();
	// Preparacao camera buffers
	if (camera)
	{
		DirectX::XMMATRIX a = camera->getMatrix();
		cameraConstantBuffer.update(context, a);
		DirectX::XMVECTOR b[] = { camera->getPositionVector() };
		cameraPositionBuffer.update(context, b);
	}
	else
		_throwMsg("Camera does not exist in the pipeline.");
	//bind projection matrix
	cameraConstantBuffer.bind(context);
	//bind camera position
	cameraPositionBuffer.bind(context);


	// Bind target
	if (targetDS) targetDS->bind(context);
	else _throwMsg("Target is not provided for shadowmap rendering.");

	ID3D11DepthStencilView* dsv = targetDS->getView();

	context->OMSetRenderTargets(
		0,
		nullptr,
		dsv
	);

}
