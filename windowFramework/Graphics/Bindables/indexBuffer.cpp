#include "indexBuffer.h"

void IndexBuffer::create(ID3D11Device* device, const UINT data[], int arraySize)
{
	D3D11_SUBRESOURCE_DATA subresource = { data };

	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.ByteWidth = sizeof(int) * arraySize;
	bufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

	_throwHr(
		device->CreateBuffer(
			&bufferDesc,
			&subresource,
			&indexBuffer
		)
	);

	initialized = true;
}

void IndexBuffer::bind(ID3D11DeviceContext* context)
{
	context->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
}
