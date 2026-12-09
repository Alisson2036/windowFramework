#pragma once
#include "IRenderPass.h"
#include "RenderPassMask.h"
#include "..\Camera.h"
#include "..\light.h"
#include "..\Bindables\renderTarget.h"
#include "..\Bindables\depthStencil.h"
#include "..\Frustum.h"


class GBufferPass : public IRenderPass
{
public:
	GBufferPass(ID3D11Device* device, UINT width, UINT height);

	RenderMask::Layer getRenderMaskFilter() override;

	bool hasGeometry() override { return true; }

	void setCamera(Camera* camera);

	Frustum* getFrustum() override;

	void execute(ID3D11DeviceContext* context) override;
	void bind(ID3D11DeviceContext* context) override;

	Texture* getAlbedoTexture() { return m_albedo.getTexture(); };
	Texture* getNormalTexture() { return m_normal.getTexture(); };
	Texture* getWorldPosTexture() { return m_worldPos.getTexture(); };
	depthStencil* getDepthStencil() { return &m_depthStencil; };


private:
	Camera* m_camera;

	// Camera buffers
	ConstantVertexBuffer<DirectX::XMMATRIX> cameraConstantBuffer;
	ConstantPixelBuffer<DirectX::XMVECTOR> cameraPositionBuffer;

	// Targets
	renderTarget m_albedo;
	renderTarget m_normal;
	renderTarget m_worldPos;
	depthStencil m_depthStencil;

	//Frustum
	Frustum frustum;

};