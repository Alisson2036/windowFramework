#pragma once
#include <DirectXMath.h>
#include "Bindables\pixelConstantBuffer.h"
#include "Bindables\vertexConstantBuffer.h"
#include "..\Math\vec3.h"
#include "Camera.h"


class Light
{
public:
	Light(ID3D11Device* device);

	void updatePos(ID3D11DeviceContext* context, vec3 Position);
	void setShadowMapProjectionCam(Camera* _cam);

	Camera* getCamera();

	void bind(ID3D11DeviceContext* context, int pixelBufferSlote, int vertexBufferSlot);

private:

private:
	Camera* cam;                     // câmera de projeção da luz, usada para
									 // calcular a matriz de projeção da sombra
	vec3 pos = { 0.0f, 1.0f, 0.0f };
	ConstantPixelBuffer<DirectX::XMVECTOR> buf;         // Pixel constant buffer para posição da luz
	ConstantVertexBuffer<DirectX::XMMATRIX> matBuf;     // Vertex constant buffer para a matriz de projeção da luz
};