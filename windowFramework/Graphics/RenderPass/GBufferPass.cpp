#include "GBufferPass.h"

GBufferPass::GBufferPass(ID3D11Device* device, UINT width, UINT height)
	:
	m_camera(nullptr)
{


	// Create VS cbuffer to store projection matrix
	DirectX::XMMATRIX mat[] = { DirectX::XMMatrixIdentity() };
	cameraConstantBuffer.create(device, mat);
	cameraConstantBuffer.setSlot(1);

	// Create PS cbuffer to store camera world position
	DirectX::XMVECTOR vec[] = { DirectX::XMVECTOR({0.0f,0.0f,0.0f,0.0f}) };
	cameraPositionBuffer.create(device, vec);
	cameraPositionBuffer.setSlot(1);

	// Create render targets
	vec2 windowSize(width, height);
	m_albedo.create(device, windowSize, DXGI_FORMAT::DXGI_FORMAT_B8G8R8A8_UNORM);
	m_normal.create(device, windowSize, DXGI_FORMAT::DXGI_FORMAT_R16G16B16A16_FLOAT);
	m_worldPos.create(device, windowSize, DXGI_FORMAT::DXGI_FORMAT_R16G16B16A16_FLOAT);

	m_depthStencil.create(device, windowSize);

}

RenderMask::Layer GBufferPass::getRenderMaskFilter()
{
	return RenderMask::Layer::Opaque;
}

void GBufferPass::setCamera(Camera* camera)
{
	m_camera = camera;
}

Frustum* GBufferPass::getFrustum()
{
	return &frustum;
}

void GBufferPass::execute(ID3D11DeviceContext* context)
{
	context->OMSetRenderTargets(0, nullptr, nullptr);
}

void GBufferPass::bind(ID3D11DeviceContext* context)
{
	// Clear buffers
	m_albedo.clear(context);
	m_normal.clear(context);
	m_worldPos.clear(context);
	m_depthStencil.clear(context);

	// Update camera cbuffers
	if (m_camera)
	{
		DirectX::XMMATRIX a = m_camera->getMatrix();
		cameraConstantBuffer.update(context, a);
		frustum.update(a);
		DirectX::XMVECTOR b = m_camera->getPositionVector();
		cameraPositionBuffer.update(context, b);
	}
	else
		_throwMsg("Camera does not exist in the pipeline.");
	//bind projection matrix
	cameraConstantBuffer.bind(context);
	//bind camera position
	cameraPositionBuffer.bind(context);


	// Bind target
	m_depthStencil.bind(context);


	D3D11_VIEWPORT viewport = m_albedo.getViewport();
	ID3D11RenderTargetView* rtv[] = {
		m_albedo.getView(),
		m_normal.getView(),
		m_worldPos.getView()
	};
	ID3D11DepthStencilView* dsv = m_depthStencil.getView();

	context->RSSetViewports(
		3, 
		&viewport
	);
	context->OMSetRenderTargets(
		3,
		rtv,
		dsv
	);
}
