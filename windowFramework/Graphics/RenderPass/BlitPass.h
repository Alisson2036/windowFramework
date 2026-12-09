#pragma once
#include "ScreenPass.h"



class BlitPass : public ScreenPass
{
public:
	BlitPass(ID3D11Device* device);


	void setTexture(Texture* texture);


private:
	virtual void bindResources(ID3D11DeviceContext* context);
	virtual void unbindResources(ID3D11DeviceContext* context);


	// Texture
	Texture* m_texture;

	// Shaders
	PixelShader m_defaultPS;

};