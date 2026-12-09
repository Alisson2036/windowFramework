#pragma once
#include <Windows.h>
#include <d3d11.h>
#include <vector>
#include <wrl.h>
#include "bindable.h"
#include "depthStencil.h"
#include "..\..\Core\exception.h"
#include "texture.h"
#include "..\..\Math\vec2.h"


class renderTarget : private Bindable
{
public:
	void create(ID3D11Device* device, vec2 targetSize, DXGI_FORMAT format=DXGI_FORMAT_B8G8R8A8_UNORM);
	void create(ID3D11Device* device, Microsoft::WRL::ComPtr<ID3D11Texture2D> texture);

	Texture* getTexture();
	vec2 getResolution();
	D3D11_VIEWPORT getViewport();

	void clear(ID3D11DeviceContext* context);
	void fill(ID3D11DeviceContext* context, float r, float g, float b);

	ID3D11RenderTargetView* getView();
	void bind(ID3D11DeviceContext* context) override;
	void bindCustomViewport(ID3D11DeviceContext* context, UINT x, UINT y, UINT width, UINT height);

private:
	void create_internal(ID3D11Device* device, D3D11_TEXTURE2D_DESC texDesc, Microsoft::WRL::ComPtr<ID3D11Texture2D>& pTexture);

private:
	Texture texInterface;
	
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> renderTargetView;

	vec2 targetResolution;

};