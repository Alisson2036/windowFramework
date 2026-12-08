#pragma once
#include "..\ECS\Registry.h"
#include "..\Graphics\Renderer.h"
#include "Components\Renderable.h"



class RenderSystem
{
public:
	RenderSystem(Registry* registry);

	void fetchRenderables();

	RenderBuckets& getRenderBuckets();

private:
	Registry* m_registry; 


	RenderBuckets renderBuckets;

};