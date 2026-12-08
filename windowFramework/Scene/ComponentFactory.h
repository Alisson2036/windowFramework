#pragma once
#include "Components\Renderable.h"
#include "..\ECS\Registry.h"

#include "..\Assets\MeshAsset.h"
#include "..\Assets\MaterialAsset.h"
#include "..\Math\SpatialData.h"
#include "..\Graphics\Caching\VertexBufferCache.h"



class ComponentFactory
{
public:
	ComponentFactory(Registry* registry);


	Entity createObject(
		MaterialAsset* materialAsset,
		MeshAsset* meshAsset,
		SpatialData initialPos,
		RenderMask mask = RenderMask{}
	);



private:
	VertexBufferCacheHash vbHash;

	Registry* reg;

};