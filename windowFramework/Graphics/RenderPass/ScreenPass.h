#pragma once
#include "IRenderPass.h"
#include "RenderPassMask.h"
#include "..\Camera.h"
#include "..\light.h"
#include "..\Bindables\renderTarget.h"
#include "..\Bindables\depthStencil.h"
#include "..\Bindables\vertexShader.h"
#include "..\Bindables\pixelShader.h"
#include "..\Shader\ShaderCompiler.h"
#include "..\..\Core\exception.h"

class ScreenPass : public IRenderPass
{
public:
    ScreenPass(ID3D11Device* device);

    RenderMask::Layer getRenderMaskFilter() override { return RenderMask::Layer::None; }
    bool hasGeometry() override { return false; }

    void setTarget(renderTarget* rt);
    void setViewport(UINT x, UINT y, UINT width, UINT height);

    void bind(ID3D11DeviceContext* context) override {}
    void execute(ID3D11DeviceContext* context) override final;

protected:
    virtual void bindResources(ID3D11DeviceContext* context) = 0;
    virtual void unbindResources(ID3D11DeviceContext* context) = 0;

private:
    renderTarget* m_target = nullptr;
    UINT m_x{}, m_y{}, m_width{}, m_height{};
    VertexShader m_fullscreenVS;
};
