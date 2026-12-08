#pragma once
#include "IRenderPass.h"
#include "RenderPassMask.h"
#include "..\Camera.h"
#include "..\light.h"
#include "..\Bindables\renderTarget.h"
#include "..\Bindables\depthStencil.h"


class ShadowMapPass : public IRenderPass
{
public:
	ShadowMapPass(ID3D11Device* device);

	RenderMask::Layer getRenderMaskFilter() override;

	bool hasGeometry() override { return true; }

	void setTarget(depthStencil* ds);
	void setLight(Light* light);

	void execute(ID3D11DeviceContext* context) override {};
	void bind(ID3D11DeviceContext* context) override;

private:
	Light* m_light;

	// Camera buffers
	ConstantVertexBuffer<DirectX::XMMATRIX> cameraConstantBuffer;
	ConstantPixelBuffer<DirectX::XMVECTOR> cameraPositionBuffer;

	// Targets
	depthStencil* targetDS;

};