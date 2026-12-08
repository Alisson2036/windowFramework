#pragma once
#include <wrl.h>
#include <d3d11.h>
#include "..\..\Core\exception.h"
#include "bindable.h"


class BlendState : public Bindable
{
public:
	void create(ID3D11Device* device);

	void bind(ID3D11DeviceContext* context) override;

private:
	
	Microsoft::WRL::ComPtr<ID3D11BlendState> blendState;

};

