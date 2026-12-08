#pragma once

#include "..\..\Assets\MeshAsset.h"
#include "..\..\Assets\MaterialAsset.h"
#include "..\..\Graphics\RenderPass\RenderPassMask.h"


struct CMeshNonIndexed
{
	MaterialAsset* material;
	MeshAsset* mesh;
	RenderMask renderMask{};
    uint64_t sortKey;
};




