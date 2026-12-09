cbuffer SceneData : register(b0)
{
    float4x4 WVP;
    float4x4 World;
    float4x4 InvWorld;
};

struct VS_INPUT
{
    float3 Pos : POSITION;
    float2 UV : TEXCOORD;
};

struct VS_OUTPUT
{
    float4 Pos : SV_POSITION;
    float2 UV : TEXCOORD;
};

VS_OUTPUT VSMain(VS_INPUT input)
{
    VS_OUTPUT output;
    output.Pos = float4(input.Pos, 1.0f);
    output.UV = input.UV;
    return output;
}

Texture2D SceneTexture : register(t0);
SamplerState PointSampler : register(s0);

static const float offset = 1.0 / 1920.0;

float4 PSMain(VS_OUTPUT input) : SV_Target
{
    float2 offsets[9] =
    {
        float2(-offset, offset),
        float2(0.0f, offset),
        float2(offset, offset),
        float2(-offset, 0.0f),
        float2(0.0f, 0.0f),
        float2(offset, 0.0f),
        float2(-offset, -offset),
        float2(0.0f, -offset),
        float2(offset, -offset)
    };

    float Gx[9] =
    {
        -1, 0, 1,
        -2, 0, 2,
        -1, 0, 1
    };

    float Gy[9] =
    {
        -1, -2, -1,
         0, 0, 0,
         1, 2, 1
    };

    float edgeX = 0.0f;
    float edgeY = 0.0f;

    for (int count = 0; count < 9; count++)
    {
        float3 color = SceneTexture.Sample(
            PointSampler, input.UV + offsets[count]).rgb;

        float intensity = dot(color, float3(0.299f, 0.587f, 0.114f));

        edgeX += intensity * Gx[count];
        edgeY += intensity * Gy[count];
    }

    float magnitude = sqrt(edgeX * edgeX + edgeY * edgeY);

    float alpha = SceneTexture.Sample(PointSampler, input.UV).a;

    if (alpha == 0.0f)
    {
        discard;
    }

    return float4(magnitude, magnitude, magnitude, alpha);
}