#pragma once
#include <wrl.h>
#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include "..\..\Core\exception.h"
#include "bindable.h"

class VertexShader : public Bindable
{
public:

	void create(ID3D11Device* device, const wchar_t* _shaderFile);
	void create(ID3D11Device* device, const Microsoft::WRL::ComPtr<ID3DBlob>& blob);

	void bind(ID3D11DeviceContext* context) override;

	ID3DBlob* getBlob();

private:
	void createShader(ID3D11Device* device);

	const wchar_t* shaderFile;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader;
	Microsoft::WRL::ComPtr<ID3DBlob>           vertexShaderBlob;

};