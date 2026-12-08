#pragma once
#include <wrl.h>
#include <d3d11.h>
#include "..\..\Core\exception.h"
#include "bindable.h"


class VertexBuffer : public Bindable
{
public:
	void create(ID3D11Device* device, const void* data, int arraySize, int objectSize, bool _isMutable = false);

	void setSlot(unsigned int n);
	void update(ID3D11DeviceContext* context, const void* data);

	void bind(ID3D11DeviceContext* context) override;

private:
	//vertex buffer
	Microsoft::WRL::ComPtr<ID3D11Buffer> vertexBuffer;

	//tamanho de cada vertice em bytes
	UINT slot = 0;
	UINT stride = 0;
	UINT objectCount = 0;
	UINT offset = 0;
	bool isMutable = false;
};

