#pragma once
#include <stdint.h>
#include <d3d11.h>
#include "RenderPassMask.h"
#include "..\Shader\shader.h"
#include "..\Frustum.h"


class IRenderPass
{
public:
	virtual RenderMask::Layer getRenderMaskFilter() = 0;
	virtual bool hasGeometry() = 0;
	virtual ~IRenderPass() = default;
	
	virtual Shader* getOverrideShader() { return nullptr; }
	virtual Frustum* getFrustum() { return nullptr; }
	virtual void execute(ID3D11DeviceContext* context) = 0;
	virtual void bind(ID3D11DeviceContext* context) = 0;
};