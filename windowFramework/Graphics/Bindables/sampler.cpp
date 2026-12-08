#include "sampler.h"

void Sampler::create(ID3D11Device* device, bool isAntialiased, bool wrap)
{
	
	
	D3D11_SAMPLER_DESC sampDesc = {};
	if(isAntialiased)
		sampDesc.Filter = D3D11_FILTER_ANISOTROPIC;
	else
		sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	//linear deixa mais suavizado, para um estilo mais
	//pixel art, usar point

	if(wrap)
	{
		sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	}
	else
	{
		sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
		sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
		sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	}
	sampDesc.MaxAnisotropy = D3D11_MAX_MAXANISOTROPY;
	sampDesc.MipLODBias = 0.0f;
	sampDesc.MinLOD = 0.0f;
	sampDesc.MaxLOD = D3D11_FLOAT32_MAX;


	_throwHr(
		device->CreateSamplerState(&sampDesc, samplerState.ReleaseAndGetAddressOf())
	);
	initialized = true;
}

void Sampler::bind(ID3D11DeviceContext* context)
{

	context->PSSetSamplers(0u, 1u, samplerState.GetAddressOf());
}
