#include "BlitPass.h"

BlitPass::BlitPass(ID3D11Device* device)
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

    constexpr std::string_view blitPS = R"(
    Texture2D sourceTexture : register(t0);
    SamplerState blitSampler : register(s0);

    struct PSInput
    {
        float4 position : SV_POSITION;
        float2 uv       : TEXCOORD0;
    };

    float4 main(PSInput input) : SV_TARGET
    {
        return sourceTexture.Sample(blitSampler, input.uv);
    }
    )";

    ShaderCompiler compiler_vs = ShaderCompiler::fromSource(blitVS, ShaderCompiler::ShaderType::VertexShader);
    ShaderCompiler compiler_ps = ShaderCompiler::fromSource(blitPS, ShaderCompiler::ShaderType::PixelShader);

    compiler_vs.compile();
    compiler_ps.compile();

    m_defaultVS.create(device, compiler_vs.getCompiledBlob());
    m_defaultPS.create(device, compiler_ps.getCompiledBlob());

}

RenderMask::Layer BlitPass::getRenderMaskFilter()
{
    return RenderMask::Layer::None;
}

void BlitPass::setTexture(Texture* texture)
{
    m_texture = texture;
}

void BlitPass::setTarget(renderTarget* rt)
{
    m_target = rt;
}

void BlitPass::setViewport(UINT x, UINT y, UINT width, UINT height)
{
    m_x = x;
    m_y = y;
    m_width = width;
    m_height = height;
}

void BlitPass::bind(ID3D11DeviceContext* context)
{
}

void BlitPass::execute(ID3D11DeviceContext* context)
{
    // bind target
    if (m_width!=0 && m_height!=0)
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


    // texture bind
    if (m_texture->isInitialized())
        m_texture->bind(context);

    // Bind IA
    context->IASetInputLayout(nullptr);

    // bind shaders
    m_defaultVS.bind(context);
    if (m_externalPS) m_externalPS->bind(context);
    else m_defaultPS.bind(context);


    context->Draw(3u, 0u);

    // Unbind SRV
    ID3D11ShaderResourceView* nullSRV = nullptr;
    context->PSSetShaderResources(0, 1, &nullSRV);
}
