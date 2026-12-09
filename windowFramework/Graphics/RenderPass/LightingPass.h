#pragma once
#include <filesystem>
#include "ScreenPass.h"
#include "..\Camera.h"
#include "..\light.h"

class LightingPass : public ScreenPass
{
public:
	LightingPass(ID3D11Device* device, std::filesystem::path shader);

	void setCamera(Camera* camera) { m_camera = camera; };
	void setLight(Light* light) { m_light = light; }

	void setAlbedoTexture(Texture* tex)    { m_albedo = tex;    }
	void setNormalTexture(Texture* tex)    { m_normal = tex;    }
	void setWorldPosTexture(Texture* tex)  { m_worldPos = tex;  }
	void setShadowMapTexture(Texture* tex) { m_shadowMap = tex; }

private:
	virtual void bindResources(ID3D11DeviceContext* context);
	virtual void unbindResources(ID3D11DeviceContext* context);

	// Camera buffers
	ConstantPixelBuffer<DirectX::XMVECTOR> cameraPositionBuffer;
	ConstantPixelBuffer<DirectX::XMMATRIX> lightProjectionMatrix;

	Camera* m_camera;
	Light* m_light;

	// Texture
	Texture* m_albedo;
	Texture* m_normal;
	Texture* m_worldPos;
	Texture* m_shadowMap;

	// Shaders
	PixelShader m_defaultPS;

};