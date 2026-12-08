#pragma once
#include "IRenderPass.h"
#include "RenderPassMask.h"
#include "..\Camera.h"
#include "..\light.h"
#include "..\Bindables\renderTarget.h"
#include "..\Bindables\depthStencil.h"
#include "..\Frustum.h"


class ForwardRenderPass : public IRenderPass
{
public:
	ForwardRenderPass(ID3D11Device* device);

	RenderMask::Layer getRenderMaskFilter() override;
	
	bool hasGeometry() override { return true; }

	void setTargets(renderTarget* rt, depthStencil* ds);
	void setLight(Light* light);
	void setCamera(Camera* camera);

	Frustum* getFrustum() override;

	void execute(ID3D11DeviceContext* context) override {};
	void bind(ID3D11DeviceContext* context) override;

private:
	Camera* m_camera;
	Light* m_light;

	// Camera buffers
	ConstantVertexBuffer<DirectX::XMMATRIX> cameraConstantBuffer;
	ConstantPixelBuffer<DirectX::XMVECTOR> cameraPositionBuffer;

	// Targets
	renderTarget* target;
	depthStencil* targetDS;

	//Frustum
	Frustum frustum;

};