struct VSOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
};


Texture2D gAlbedo : register(t0);
Texture2D gNormal : register(t1);
Texture2D gWorldPos : register(t2);
Texture2D<float> shadowMap : register(t3);
SamplerState samp : register(s0);

cbuffer light : register(b0)
{
    float3 lightPos;
};
cbuffer cameraPosition : register(b1)
{
    float3 cameraPos;
};
cbuffer lightMatBuf : register(b2)
{
    matrix lightMat;
};

float4 main(VSOutput input) : SV_TARGET
{
    // Load() por pixel exato — evita borrado bilinear nas bordas do G-Buffer
    int3 coord = int3(input.position.xy, 0);
    float4 albedo = gAlbedo.Load(coord);
    float3 normals = gNormal.Load(coord).xyz;
    float3 worldPos = gWorldPos.Load(coord).xyz;

    // Sky
    if (dot(normals, normals) < 0.001f)
        discard;

    normals = normalize(normals);

        // Mesma conta de luz do normalPS.hlsl...
    float3 directionLight = normalize(lightPos - worldPos);
    float3 cameraVertexDif = normalize(cameraPos - worldPos);
    float att = max(0.0f, 1.0f - (distance(worldPos, lightPos) * 0.03f));

    float3 refraction = reflect(cameraVertexDif, normals);
    float specular = max(0.0f, dot(refraction, -directionLight));
    specular = (dot(normals, directionLight) < 0.0f) ? 0.0f : pow(specular, 5) / 4.0f;

    
    float4 shadowPos = mul(float4(worldPos, 1.0f), transpose(lightMat));
    shadowPos /= shadowPos.w;
    float2 shadowUV = float2(shadowPos.x, -shadowPos.y) * 0.5f + 0.5f;
    float shadowDist = shadowMap.Sample(samp, shadowUV);
    float shadow = (shadowPos.z - shadowDist > 0.005f) ? 0.0f : 1.0f;

    float diffuse = att * max(0.0f, dot(directionLight, normals)) * shadow;
    specular *= att * shadow;

    float4 finalColor = saturate(albedo * (diffuse + 0.2f) + float4(1, 1, 1, 1) * specular);
    return float4(finalColor.rgb, 1.0f);
}