#include "renderTarget.h"

void renderTarget::create(ID3D11Device* device, vec2 targetSize, DXGI_FORMAT format)
{

	Microsoft::WRL::ComPtr<ID3D11Texture2D> pTexture;

	//criando a textura do buffer
	D3D11_TEXTURE2D_DESC texDesc = {};
	texDesc.Width = (UINT)targetSize.x;
	texDesc.Height = (UINT)targetSize.y;
	texDesc.MipLevels = 1;
	texDesc.ArraySize = 1;
	texDesc.Format = format;
	texDesc.SampleDesc.Count = 1;
	texDesc.SampleDesc.Quality = 0;
	texDesc.CPUAccessFlags = 0;
	texDesc.MiscFlags = 0;
	texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
	texDesc.Usage = D3D11_USAGE_DEFAULT;

	//criando a textura vazia
	_throwHr
	(
		device->CreateTexture2D(&texDesc, nullptr, pTexture.ReleaseAndGetAddressOf())
	);

	create_internal(device, texDesc, pTexture);
}

void renderTarget::create(ID3D11Device* device, Microsoft::WRL::ComPtr<ID3D11Texture2D> texture)
{
	D3D11_TEXTURE2D_DESC texDesc = {};
	texture->GetDesc(&texDesc);


	create_internal(device, texDesc, texture);
}

ID3D11RenderTargetView* renderTarget::getView()
{
	return renderTargetView.Get();
}

void renderTarget::bind(ID3D11DeviceContext* context)
{
	D3D11_VIEWPORT viewport = getViewport();
	context->RSSetViewports(1, &viewport);


}

void renderTarget::bindCustomViewport(ID3D11DeviceContext* context, UINT x, UINT y, UINT width, UINT height)
{
	D3D11_VIEWPORT viewport = { 
		(float)x,
		(float)y,
		(float)width,
		(float)height,
		0.0f, 
		1.0f 
	};
	context->RSSetViewports(1, &viewport);
}

void renderTarget::create_internal(ID3D11Device* device, D3D11_TEXTURE2D_DESC texDesc, Microsoft::WRL::ComPtr<ID3D11Texture2D>& pTexture)
{

	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> textureView;

	targetResolution = vec2(texDesc.Width, texDesc.Height);

	//criando a render target da textura
	_throwHr
	(
		device->CreateRenderTargetView(
			pTexture.Get(),
			nullptr,
			renderTargetView.ReleaseAndGetAddressOf()
		)
	);

	// Creates texture view if it can be bound to a shader
	if(texDesc.BindFlags & D3D11_BIND_SHADER_RESOURCE)
	{
		D3D11_SHADER_RESOURCE_VIEW_DESC viewDesc = {};
		viewDesc.Format = texDesc.Format;
		viewDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		viewDesc.Texture2D.MipLevels = 1;
		viewDesc.Texture2D.MostDetailedMip = 0;

		_throwHr
		(
			device->CreateShaderResourceView(pTexture.Get(), &viewDesc, textureView.ReleaseAndGetAddressOf())
		);

		// Creates texture
		texInterface.create(pTexture.Get(), textureView.Get());
	}


	initialized = true;
}

Texture* renderTarget::getTexture()
{
	if(texInterface.isInitialized())
		return &texInterface;
	return nullptr;
}

vec2 renderTarget::getResolution()
{
	return targetResolution;
}

D3D11_VIEWPORT renderTarget::getViewport()
{
	return D3D11_VIEWPORT{ 0.0f, 0.0f, (float)targetResolution.x, (float)targetResolution.y, 0.0f, 1.0f };
}

void renderTarget::clear(ID3D11DeviceContext* context)
{
	const float f[4] = { 0.f,0.f,0.f, 1.0f };
	context->ClearRenderTargetView(renderTargetView.Get(), f);

}

void renderTarget::fill(ID3D11DeviceContext* context, float r, float g, float b)
{
	const float f[4] = { r, g, b, 1.0f };
	context->ClearRenderTargetView(renderTargetView.Get(), f);
}
