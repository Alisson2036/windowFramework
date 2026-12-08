#include "RenderSystem.h"

RenderSystem::RenderSystem(Registry* registry)
	:
	renderBuckets(sizeof(RenderMask::Layer) * 8u),
	m_registry(registry)
{ }



void RenderSystem::fetchRenderables()
{
	// Clears buffers
	for (auto& i : renderBuckets) i.clear();


	// Bucketing
	auto view = m_registry->getView<CMeshNonIndexed, SpatialData>();
	view.each(
		[&](Entity ent, CMeshNonIndexed& mesh, SpatialData& pos) {
			uint32_t mask = mesh.renderMask.flags;

			while (mask > 0) {
				// find bucket index
				size_t bucketIndex = std::countr_zero(mask);


				// Adding object
				renderBuckets[bucketIndex].emplace_back(
					mesh.material, mesh.mesh, pos, mesh.sortKey
				);

				// Next mask
				mask &= (mask - 1);
			}
		}
	);

	// Array sorting
	for (size_t i = 0; i < renderBuckets.size(); i++)
	{
		std::sort(
			renderBuckets[i].begin(),
			renderBuckets[i].end(),
			[](const Renderer::RenderObject& a, const Renderer::RenderObject& b) {
				return a.sortKey < b.sortKey;
			}
		);
	}

}

std::vector<std::vector<Renderer::RenderObject>>& RenderSystem::getRenderBuckets()
{
	return renderBuckets;
}


