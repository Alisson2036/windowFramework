#include "pixelShader.h"



void PixelShader::create(ID3D11Device* device, const wchar_t* _shaderFile)
{
	shaderFile = _shaderFile;

	//criando o pixel shader
	_throwHr(D3DReadFileToBlob(shaderFile, pixelShaderBlob.ReleaseAndGetAddressOf()));

	createShader(device);

	initialized = true;
}

void PixelShader::create(ID3D11Device* device, const Microsoft::WRL::ComPtr<ID3DBlob>& blob)
{
	pixelShaderBlob = blob;

	createShader(device);

	initialized = true;
}


void PixelShader::bind(ID3D11DeviceContext* context)
{

	context->PSSetShader(pixelShader.Get(), nullptr, 0);
}

ID3DBlob* PixelShader::getBlob()
{
	return pixelShaderBlob.Get();
}

void PixelShader::createShader(ID3D11Device* device)
{
	_throwHr(
		device->CreatePixelShader(
			pixelShaderBlob->GetBufferPointer(),
			pixelShaderBlob->GetBufferSize(),
			nullptr,
			&pixelShader
		)
	);
}