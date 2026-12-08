#include "pipeline.h"





Pipeline::Pipeline(
	ID3D11Device* _device,
	ID3D11DeviceContext* _context,
	renderTarget* _backBuffer,
	VertexBufferCache* _vbCache,
	depthStencil* _backDSBuffer,
	vec2 _windowResolution
	)
	:
	device(_device),
	context(_context),
	camera(nullptr),
	currentRenderTarget(nullptr),
	light(nullptr),
	vbCache(_vbCache),
	backDSBuffer(_backDSBuffer),
	backBuffer(_backBuffer),
	windowResolution(_windowResolution),
	renderer(device, context, vbCache)
{
	aliasedSampler.create(device, true, false);
	sampler.create(device, false, false);

	// Allocates render buckets
	
	//cria projection matrix
	DirectX::XMMATRIX mat[] = { DirectX::XMMatrixIdentity() };//camera->getProjectionMatrix() };
	cameraConstantBuffer.create(device, mat);
	cameraConstantBuffer.setSlot(1);
	//cria buffer para posicao da camera
	DirectX::XMVECTOR vec[] = { DirectX::XMVECTOR({0.0f,0.0f,0.0f,0.0f})};
	cameraPositionBuffer.create(device, vec);
	cameraPositionBuffer.setSlot(1);
	//cria o blendState
	blendState.create(device);


	// Cria o structured buffer para instancias, apenas para teste
	instancesBuffer.create(
		device,
		nullptr,
		128
	);
	instancesBuffer.setSlot(0);

}




void Pipeline::drawScene(std::vector<IRenderPass*>&& renderPasses, RenderBuckets& renderBuckets)
{
	//Registry::View view = registry->getView<CMeshNonIndexed, SpatialData>();


	// bind sampler
	aliasedSampler.bind(context);


	// Rendering passes
	for (auto pass : renderPasses)
	{
		// Render pass bind
		pass->bind(context);

		if (pass->hasGeometry())
		{
			uint32_t mask = pass->getRenderMaskFilter();
			size_t bucketIndex = std::countr_zero(mask);
			renderer.setObjects(renderBuckets[bucketIndex]);
			renderer.execute(*pass);
		}

		pass->execute(context);
	}

}

void Pipeline::setLight(Light* _light)
{
	light = _light;
}

void Pipeline::setCamera(Camera* _camera)
{
	camera = _camera;
}

void Pipeline::setRenderTarget(renderTarget* target, depthStencil* dtTarget)
{
	currentRenderTarget = target;

	if (target)   target->bind(context);
	if (dtTarget) dtTarget->bind(context);

	ID3D11RenderTargetView* rtv = target ? target->getView() : nullptr;
	ID3D11DepthStencilView* dsv = dtTarget ? dtTarget->getView() : nullptr;

	context->OMSetRenderTargets(
		rtv ? 1 : 0,
		rtv ? &rtv : nullptr,
		dsv
	);
}

void Pipeline::drawToScreen()
{
	//configura viewport
	D3D11_VIEWPORT viewport = { 0.0f, 0.0f, windowResolution.x, windowResolution.y, 0.0f, 1.0f };
	context->RSSetViewports(1, &viewport);
	//bind depth stencil state na pipeline
	backDSBuffer->bind(context);
	//configura render target

	ID3D11RenderTargetView* rtv = backBuffer->getView();
	context->OMSetRenderTargets(1, &rtv, backDSBuffer->getView());
}

renderTarget* Pipeline::getBackBuffer()
{
	return backBuffer;
}

void Pipeline::fillScreen(float r, float g, float b)
{
	backBuffer->fill(context, r, g, b);
}

void Pipeline::fillScreen(color c)
{
	fillScreen(
		float(1.0f) * c.r / 255.f,
		float(1.0f) * c.g / 255.f,
		float(1.0f) * c.b / 255.f
		);
}

vec2 Pipeline::getWindowResolution() const
{
	return windowResolution;
}


