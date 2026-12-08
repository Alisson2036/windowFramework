#include "Frustum.h"

Frustum::Frustum(const DirectX::XMMATRIX& projectionMatrix)
{

	update(projectionMatrix);
}

void Frustum::update(const DirectX::XMMATRIX& projectionMatrix)
{
	auto mT = DirectX::XMMatrixTranspose(projectionMatrix);
	auto r0 = mT.r[0];
	auto r1 = mT.r[1];
	auto r2 = mT.r[2];
	auto r3 = mT.r[3];
	
	
	this->vecToPlane(
		DirectX::XMVectorAdd(r3, r0),
		&m_planes[0]
	);
	this->vecToPlane(
		DirectX::XMVectorSubtract(r3, r0),
		&m_planes[1]
	);
	this->vecToPlane(
		DirectX::XMVectorAdd(r3, r1),
		&m_planes[2]
	);
	this->vecToPlane(
		DirectX::XMVectorSubtract(r3, r1),
		&m_planes[3]
	);
	this->vecToPlane(
		r2,
		&m_planes[4]
	);
	this->vecToPlane(
		DirectX::XMVectorSubtract(r3, r2),
		&m_planes[5]
	);
}

bool Frustum::isInside(vec3 localCenter, vec3 localExtents, const DirectX::XMMATRIX& worldMatrix )
{
	DirectX::XMFLOAT4X4 m;
	DirectX::XMStoreFloat4x4(&m, worldMatrix);

	DirectX::XMVECTOR wc = DirectX::XMVector3Transform(
		DirectX::XMVectorSet(localCenter.x, localCenter.y, localCenter.z, 1.0f),
		worldMatrix
	);
	vec3 worldCenter(DirectX::XMVectorGetX(wc), DirectX::XMVectorGetY(wc), DirectX::XMVectorGetZ(wc));

	vec3 worldExtents(
		std::abs(m._11) * localExtents.x + std::abs(m._21) * localExtents.y + std::abs(m._31) * localExtents.z,
		std::abs(m._12) * localExtents.x + std::abs(m._22) * localExtents.y + std::abs(m._32) * localExtents.z,
		std::abs(m._13) * localExtents.x + std::abs(m._23) * localExtents.y + std::abs(m._33) * localExtents.z
	);

	for (int i = 0; i < 6; i+=1) {
		vec3 normal = m_planes[i].normal;
		float d = m_planes[i].d;
		float dist = vec3::dot(normal, worldCenter) + d;
		float radius = vec3::dot(normal.abs(), worldExtents);
		if (dist + radius < 0.f) return false;
	}
	return true;
}

void Frustum::vecToPlane(DirectX::XMVECTOR vec, Plane* out)
{
	float* vecf = vec.m128_f32;
	out->normal = vec3{
		vecf[0],
		vecf[1],
		vecf[2]
	};
	
	float length = out->normal.length();
	out->normal = out->normal / length;
	out->d = vecf[3] / length;
}
