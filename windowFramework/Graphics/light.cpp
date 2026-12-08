#include "light.h"

Light::Light(ID3D11Device* device)
{
	DirectX::XMVECTOR b[] =
	{
		DirectX::XMVECTOR{0.0f,0.0f,0.0f,0.0f}
	};
	buf.create(device, b);
	buf.setSlot(0);

	//cria light projection matrix
	DirectX::XMMATRIX mat[] = { DirectX::XMMatrixIdentity() };
	matBuf.create(device, mat);
	matBuf.setSlot(0);
	
}

void Light::updatePos(ID3D11DeviceContext* context, vec3 Position)
{
	if (cam)
	{
		//atualiza shadowmap projection matrix
		DirectX::XMMATRIX mat;
		mat = cam->getMatrix();
		DirectX::XMMATRIX pMat[] = { mat };
		matBuf.update(context, pMat);
	}


	DirectX::XMVECTOR b[] =
	{
		DirectX::XMVECTOR{Position.x, Position.y, Position.z,1.0f},
	};

	buf.update(context, b);
}

void Light::setShadowMapProjectionCam(Camera* _cam)
{
	cam = _cam;
}

Camera* Light::getCamera()
{
	return cam;
}

void Light::bind(ID3D11DeviceContext* context, int pixelBufferSlote, int vertexBufferSlot)
{
	buf.setSlot(pixelBufferSlote);
	buf.bind(context);

	//mudar depois
	if (cam)
	{
		matBuf.setSlot(vertexBufferSlot);
		matBuf.bind(context);
	}
}
