#include "ShadowPass.h"

ShadowMapPass::ShadowMapPass()
{

	//cria projection matrix
	DirectX::XMMATRIX mat[] = { DirectX::XMMatrixIdentity() };//camera->getProjectionMatrix() };
	cameraConstantBuffer.create(mat);
	cameraConstantBuffer.setSlot(1);

	//cria buffer para posicao da camera
	DirectX::XMVECTOR vec[] = { DirectX::XMVECTOR({0.0f,0.0f,0.0f,0.0f}) };
	cameraPositionBuffer.create(vec);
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

void ShadowMapPass::bind(ID3D11DeviceContext* context)
{

	//luzes..caso existirem
	if (m_light)
		m_light->bind(0, 2);
	else
		_throwMsg("Trying to render shadowmap without a light source.");

	Camera* camera = m_light->getCamera();
	// Preparacao camera buffers
	if (camera)
	{
		DirectX::XMMATRIX a = camera->getMatrix();
		cameraConstantBuffer.update(a);
		DirectX::XMVECTOR b[] = { camera->getPositionVector() };
		cameraPositionBuffer.update(b);
	}
	else
		_throwMsg("Camera does not exist in the pipeline.");
	//bind projection matrix
	cameraConstantBuffer.bind();
	//bind camera position
	cameraPositionBuffer.bind();


	// Bind target
	if (targetDS) targetDS->bind();
	else _throwMsg("Target is not provided for shadowmap rendering.");

	ID3D11DepthStencilView* dsv = targetDS->getView();

	context->OMSetRenderTargets(
		0,
		nullptr,
		dsv
	);

}
