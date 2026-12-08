#include "vertexShader.h"



void VertexShader::create(ID3D11Device* device, const wchar_t* _shaderFile)
{
	shaderFile = _shaderFile;

	_throwHr(D3DReadFileToBlob(shaderFile, vertexShaderBlob.ReleaseAndGetAddressOf()));


	createShader(device);

	initialized = true;
}

void VertexShader::create(ID3D11Device* device, const Microsoft::WRL::ComPtr<ID3DBlob>& blob)
{
	vertexShaderBlob = blob;

	createShader(device);

	initialized = true;
}

void VertexShader::bind(ID3D11DeviceContext* context)
{
	context->VSSetShader(vertexShader.Get(), nullptr, 0);
}

ID3DBlob* VertexShader::getBlob()
{
	return vertexShaderBlob.Get();
}

void VertexShader::createShader(ID3D11Device* device)
{
	_throwHr(
		device->CreateVertexShader(
			vertexShaderBlob->GetBufferPointer(),
			vertexShaderBlob->GetBufferSize(),
			nullptr,
			&vertexShader
		)
	);
}
