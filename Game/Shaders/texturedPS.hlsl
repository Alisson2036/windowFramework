struct VS_Output
{
    float4 position : SV_POSITION;
    float2 tex : TexCoord;
    float3 normals : Normals;
    float3 tangents : Tangents;
    float3 vertexPos : Position;
    float4 shadowPos : shadowPos;
};
struct PS_Output
{
    float4 albedo : SV_TARGET0;
    float4 normal : SV_TARGET1;
    float4 worldPos : SV_TARGET2;
};


cbuffer light : register(b0)
{
    float3 lightPos;
};
cbuffer cameraPosition : register(b1)
{
    float3 cameraPos;
};

Texture2D tex : register(t0);
Texture2D<float> shadowMap : register(t2);
SamplerState samp;

PS_Output main(VS_Output input) : SV_TARGET
{
    PS_Output output;
    

    float3 worldNormal = input.normals;

    output.albedo = tex.Sample(samp, input.tex);
    output.normal = float4(worldNormal, 1.0f);
    output.worldPos = float4(input.vertexPos, 1.0f);
    return output;
    
}