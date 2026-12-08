#pragma once
#include <Windows.h>
#include <d3d11.h>
#include <wrl.h>
#include "bindable.h"
#include "..\..\Resources\image.h"
#include "..\..\Core\exception.h"
#include "..\..\Math\vec2.h"


class Texture : public Bindable
{
public:

	void create(ID3D11Device* device, Image& img, bool hasAntiAliasing=true);
	void create(
		Microsoft::WRL::ComPtr<ID3D11Texture2D> pTexture,
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> textureView
	);
	void createWithMipMap(ID3D11Device* device, ID3D11DeviceContext* context, Image& img, bool hasAntiAliasing = true);

	void update(ID3D11DeviceContext* context, Image& img);

	bool isAntialiased();

	void setSlot(unsigned short slot);

	void bind(ID3D11DeviceContext* context) override;

	vec2 getResolution();

private:
	Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> textureView;
	bool antialiased = true;
	unsigned short textureSlot = 0u;
	vec2 resolution;

};