#pragma once
#include "IRenderPass.h"
#include "RenderPassMask.h"
#include "..\Camera.h"
#include "..\light.h"
#include "..\Bindables\renderTarget.h"
#include "..\Bindables\depthStencil.h"
#include "..\Bindables\vertexShader.h"
#include "..\Bindables\pixelShader.h"
#include "..\Shader\ShaderCompiler.h"


class BlitPass : public IRenderPass
{
public:
	BlitPass(ID3D11Device* device);

	RenderMask::Layer getRenderMaskFilter() override;

	bool hasGeometry() override { return false; }

	void setTexture(Texture* texture);
	void setTarget(renderTarget* rt);
	void setViewport(UINT x, UINT y, UINT width, UINT height);

	void execute(ID3D11DeviceContext* context) override;
	void bind(ID3D11DeviceContext* context) override;

private:
	
	// Texture
	Texture* m_texture;
	renderTarget* m_target;

	// Viewport
	UINT m_x{}, m_y{}, m_width{}, m_height{};

	// Shaders
	VertexShader m_defaultVS;
	PixelShader m_defaultPS;

	PixelShader* m_externalPS = nullptr;
};