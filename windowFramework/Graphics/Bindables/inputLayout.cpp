#include "inputLayout.h"



void InputLayout::create(ID3D11Device* device, VertexShader* vs, std::vector<D3D11_INPUT_ELEMENT_DESC> elementDescription, D3D11_PRIMITIVE_TOPOLOGY _topology)
{
	topology = _topology;

	device->CreateInputLayout(
		elementDescription.data(),
		(UINT)elementDescription.size(),
		vs->getBlob()->GetBufferPointer(),
		vs->getBlob()->GetBufferSize(),
		&pInputLayout
	);
	initialized = true;
}

void InputLayout::bind(ID3D11DeviceContext* context)
{
	context->IASetPrimitiveTopology(topology);
	context->IASetInputLayout(pInputLayout.Get());

}
