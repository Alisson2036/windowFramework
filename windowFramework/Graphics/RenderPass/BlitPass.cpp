#include "BlitPass.h"

BlitPass::BlitPass(ID3D11Device* device)
    :
    ScreenPass(device)
{

    // Compile shaders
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

    ShaderCompiler compiler_ps = ShaderCompiler::fromSource(blitPS, ShaderCompiler::ShaderType::PixelShader);

    compiler_ps.compile();

    m_defaultPS.create(device, compiler_ps.getCompiledBlob());

}



void BlitPass::setTexture(Texture* texture)
{
    m_texture = texture;
}

void BlitPass::bindResources(ID3D11DeviceContext* context)
{

    // texture bind
    if (m_texture->isInitialized())
        m_texture->bind(context);

    m_defaultPS.bind(context);
}

void BlitPass::unbindResources(ID3D11DeviceContext* context)
{
    ID3D11ShaderResourceView* nullSRV = nullptr;
    context->PSSetShaderResources(0, 1, &nullSRV);
}


