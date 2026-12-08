#include "Renderer.h"

Renderer::Renderer(ID3D11Device* device, ID3D11DeviceContext* context, VertexBufferCache* vbCache)
{
	m_device = device;
	m_context = context;
	m_vbCache = vbCache;

	// Creating instances buffer
	m_instancesBuffer.push_back(StructuredBuffer<DirectX::XMMATRIX>());
	m_instancesBuffer[0].create(m_device, nullptr, 128);
}

void Renderer::setObjects(std::span<RenderObject> bufferSpan)
{
	m_objectBuffer = bufferSpan;
}
void Renderer::execute(IRenderPass& pass)
{

	const size_t capacity = m_instancesBuffer[0].getArraySize();
	if (capacity == 0 || m_objectBuffer.empty()) return; // Early exit

	tempInstBuffer.clear();
	tempInstBuffer.reserve(capacity);

	// Batching
	const RenderObject* batchRepresentative = nullptr;

	// Frustum
	Frustum* frustum = pass.getFrustum();

	for (auto& renderObject : m_objectBuffer)
	{
		

		// Check if it is the same batch
		bool isSameBatch = batchRepresentative &&
			batchRepresentative->sortKey == renderObject.sortKey;

		// Execute batch if type changed
		if (!isSameBatch || tempInstBuffer.size() == capacity)
		{
			if (!tempInstBuffer.empty())
			{
				executeBatch(tempInstBuffer, *batchRepresentative, pass);
				tempInstBuffer.clear();
			}
			batchRepresentative = &renderObject;
		}

		// Push current object
		auto worldMatrix = renderObject.transformation.getMatrix();

		// Culling: if obj needs to be culled, just continue - not implemented yet.
		if (frustum &&
			!frustum->isInside(
				renderObject.mesh->getCenter(),
				renderObject.mesh->getExtents(),
				worldMatrix
			)
			) continue;


		tempInstBuffer.push_back(worldMatrix);
	}

	// Flush remaining instances
	if (!tempInstBuffer.empty() && batchRepresentative)
	{
		executeBatch(tempInstBuffer, *batchRepresentative, pass);
	}
}

void Renderer::executeBatch(std::vector<DirectX::XMMATRIX>& instances, const RenderObject& renderObject, IRenderPass& pass)
{

	// VertexBuffer from cache and getting shaders
	VertexBufferCache::Buffer* buffer{};
	Shader* overrideShader = pass.getOverrideShader();


	if (overrideShader && !renderObject.material->isCustomVs())
	{

		buffer = m_vbCache->getBuffer(
			renderObject.mesh,
			overrideShader
		);
		overrideShader->bind(m_context);
	}
	else
	{
		buffer = m_vbCache->getBuffer(
			renderObject.mesh,
			renderObject.material->getShader()->getShader()
		);
		if (overrideShader && !overrideShader->psInitialized())
			renderObject.material->bindVS(m_context);
		else
			renderObject.material->bindMaterial(m_context);
	}

	// Binds
	buffer->vBuffer.bind(m_context);     // VertexBuffer


	// Calcs the amount of instances to draw in this batch
	const UINT amount = instances.size();

	// Updates instances buffer
	m_instancesBuffer[0].update(m_context, instances.data(), amount);

	// Binding buffer
	m_instancesBuffer[0].bind(m_context);

	// Drawing
	if (buffer->iBuffer.isInitialized())
	{
		buffer->iBuffer.bind(m_context);
		m_context->DrawIndexedInstanced(buffer->vCount, amount, 0, 0, 0);
	}
	else
		m_context->DrawInstanced(buffer->vCount, amount, 0, 0);

}

void Renderer::createNewInstancesBuffer()
{
	StructuredBuffer<DirectX::XMMATRIX> newBuffer;
	newBuffer.create(m_device, nullptr, 128u);
	m_instancesBuffer.push_back(std::move(newBuffer));
}
