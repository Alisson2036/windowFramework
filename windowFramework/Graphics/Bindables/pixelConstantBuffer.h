#pragma once
#include "vertexConstantBuffer.h"

template <typename T>
class ConstantPixelBuffer : public ConstantVertexBuffer<T>
{
public:
	void bind(ID3D11DeviceContext* context) override
	{
		context->PSSetConstantBuffers(this->bufferSlot, 1, this->constantBuffer.GetAddressOf());
	}
};