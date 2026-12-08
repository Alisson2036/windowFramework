#pragma once
#include <wrl.h>
#include "..\..\Core\exception.h"
#include <d3d11.h>


class Bindable
{
public:
	virtual ~Bindable() = default;
	virtual void bind(ID3D11DeviceContext* context) {};

	bool isInitialized() const;
protected:
	bool initialized = false;
};