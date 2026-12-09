#include "ScreenPass.h"


ScreenPass::ScreenPass(ID3D11Device* device)
{

    // Compile shaders
    constexpr std::string_view blitVS = R"(
    struct VSOutput
    {
        float4 position : SV_POSITION;
        float2 uv       : TEXCOORD0;
    };

    VSOutput main(uint vertexID : SV_VertexID)
    {
        VSOutput output;
        output.uv = float2((vertexID << 1) & 2, vertexID & 2);
        output.position = float4(output.uv.x * 2.0f - 1.0f, 1.0f - output.uv.y * 2.0f, 0.0f, 1.0f);
        return output;
    }
    )";

    ShaderCompiler compiler_vs = ShaderCompiler::fromSource(blitVS, ShaderCompiler::ShaderType::VertexShader);

    compiler_vs.compile();

    m_fullscreenVS.create(device, compiler_vs.getCompiledBlob());

}

void ScreenPass::setTarget(renderTarget* rt)
{
    m_target = rt;
}

void ScreenPass::setViewport(UINT x, UINT y, UINT width, UINT height)
{
    m_x = x;
    m_y = y;
    m_width = width;
    m_height = height;
}

void ScreenPass::execute(ID3D11DeviceContext* context)
{
    if (!m_target) _throwMsg("Target not bound on screen pass");

    // bind target
    if (m_width != 0 && m_height != 0)
        m_target->bindCustomViewport(
            context,
            m_x,
            m_y,
            m_width,
            m_height
        );
    else
        m_target->bind(context);

    ID3D11RenderTargetView* rtv = m_target->getView();
    context->OMSetRenderTargets(
        1,
        &rtv,
        nullptr
    );
    // Bind IA
    context->IASetInputLayout(nullptr);

    // bind shaders
    m_fullscreenVS.bind(context);

    bindResources(context);


    context->Draw(3u, 0u);

    // Unbind SRV
    ID3D11ShaderResourceView* nullSRV = nullptr;
    context->PSSetShaderResources(0, 1, &nullSRV);

    unbindResources(context);
}
