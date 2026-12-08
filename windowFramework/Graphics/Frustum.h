#pragma once
#include <DirectXMath.h>
#include <array>
#include "..\Math\vec3.h"

class Frustum
{
public:
	Frustum() = default;
	Frustum(const DirectX::XMMATRIX& projectionMatrix);
	void update(const DirectX::XMMATRIX& projectionMatrix);

	bool isInside(vec3 localCenter, vec3 localExtents, const DirectX::XMMATRIX& worldMatrix);
private:

	struct Plane
	{
		vec3 normal;
		float d;
	};
	void vecToPlane(DirectX::XMVECTOR, Plane* out);

private:

	std::array<Plane, 6> m_planes{};
};