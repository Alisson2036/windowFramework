#include "depthStencil.h"

void depthStencil::create(ID3D11Device* device, vec2 bufferResolution)
{
	resolution = bufferResolution; 
	
	Microsoft::WRL::ComPtr<ID3D11Texture2D> pTexture;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> textureView;

	//configura depth buffer
	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	_throwHr(device->CreateDepthStencilState(&depthStencilDesc, depthStencilState.ReleaseAndGetAddressOf()));


	//criando a textura do depth buffer
	D3D11_TEXTURE2D_DESC depthTextureDesc = {};
	depthTextureDesc.Width = (UINT)resolution.x;
	depthTextureDesc.Height = (UINT)resolution.y;
	depthTextureDesc.Usage = D3D11_USAGE_DEFAULT;
	depthTextureDesc.MipLevels = 1u;
	depthTextureDesc.ArraySize = 1u;
	depthTextureDesc.Format = DXGI_FORMAT_R32_TYPELESS;
	depthTextureDesc.SampleDesc.Count = 1u;
	depthTextureDesc.SampleDesc.Quality = 0u;
	depthTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
	_throwHr(device->CreateTexture2D(&depthTextureDesc, nullptr, pTexture.ReleaseAndGetAddressOf()));

	//criando a view da textura
	D3D11_SHADER_RESOURCE_VIEW_DESC viewDesc = {};
	viewDesc.Format = DXGI_FORMAT_R32_FLOAT;
	viewDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	viewDesc.Texture2D.MipLevels = 1;
	viewDesc.Texture2D.MostDetailedMip = 0;
	_throwHr
	(
		device->CreateShaderResourceView(pTexture.Get(), &viewDesc, textureView.ReleaseAndGetAddressOf())
	);

	//criando DepthStencilView
	D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc = {};
	depthStencilViewDesc.Format = DXGI_FORMAT_D32_FLOAT;
	depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	depthStencilViewDesc.Texture2D.MipSlice = 0u;
	_throwHr(device->CreateDepthStencilView(pTexture.Get(), &depthStencilViewDesc, depthStencilView.ReleaseAndGetAddressOf()));

	//criando a textura
	texInterface.create(pTexture.Get(), textureView.Get());

	initialized = true;
}

void depthStencil::bind(ID3D11DeviceContext* context)
{
	context->OMSetDepthStencilState(depthStencilState.Get(), 1u);
	D3D11_VIEWPORT viewport = { 0.0f, 0.0f, (float)resolution.x, (float)resolution.y, 0.0f, 1.0f };
	context->RSSetViewports(1, &viewport);
}

void depthStencil::clear(ID3D11DeviceContext* context)
{
	if (!initialized) _throwMsg("Depth Stencil has not been initialized.");

	context->ClearDepthStencilView(depthStencilView.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0u);
}

ID3D11DepthStencilView* depthStencil::getView()
{
	if (initialized)
		return depthStencilView.Get();
	return nullptr;
}

Texture* depthStencil::getTexture()
{
	return &texInterface;
}

vec2 depthStencil::getResolution()
{
	return resolution;
}
