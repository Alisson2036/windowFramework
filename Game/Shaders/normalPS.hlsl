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
Texture2D normal : register(t1);
Texture2D<float> shadowMap : register(t2);

SamplerState samp;

PS_Output main(VS_Output input) : SV_TARGET
{
    PS_Output output;
    
    float3 bitan = cross(input.normals, input.tangents);
    float3 n = normal.Sample(samp, input.tex).xyz;
    n.x = (n.x * 2.0f) - 1.0f;
    n.y = (n.y * 2.0f) - 1.0f;

    float3x3 tbn = float3x3(
            normalize(input.tangents),
            normalize(bitan),
            normalize(input.normals)
        );
    float3 worldNormal = normalize(mul(n, tbn));

    output.albedo = tex.Sample(samp, input.tex);
    output.normal = float4(worldNormal, 1.0f);
    output.worldPos = float4(input.vertexPos, 1.0f);
    return output;

}