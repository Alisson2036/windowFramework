#pragma once
#include <stdint.h>
#include <d3d11.h>
#include "RenderPassMask.h"


class IRenderPass
{
public:
	virtual RenderMask::Layer getRenderMaskFilter() = 0;
	virtual bool hasGeometry() = 0;
	virtual ~IRenderPass() = default;
	
	virtual void execute(ID3D11DeviceContext* context) = 0;
	virtual void bind(ID3D11DeviceContext* context) = 0;
};