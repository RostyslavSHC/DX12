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

static const float offset = 1.0 / 300.0;
Texture2D SceneTexture : register(t0);
SamplerState PointSampler : register(s0);

float4 PSMain(VS_OUTPUT input) : SV_Target
{
    // Offset definitions
    float2 offsets[9] =
    {
        float2(-offset, offset), // top-left
        float2(0.0f, offset), // top-center
        float2(offset, offset), // top-right
        float2(-offset, 0.0f), // center-left
        float2(0.0f, 0.0f), // center-center
        float2(offset, 0.0f), // center-right
        float2(-offset, -offset), // bottom-left
        float2(0.0f, -offset), // bottom-center
        float2(offset, -offset) // bottom-right
    };

    // Blur kernel (Gaussian-ish)
    float kernel[9] =
    {
        1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0,
        2.0 / 16.0, 4.0 / 16.0, 2.0 / 16.0,
        1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0
    };

    float3 sampleTex[9];
    for (int i = 0; i < 9; i++)
    {
        sampleTex[i] = SceneTexture.Sample(PointSampler, input.UV + offsets[i]).rgb;
    }

    float3 col = float3(0.0, 0.0, 0.0);
    for (int j = 0; j < 9; j++)
    {
        col += sampleTex[j] * kernel[j];
    }

    return float4(col, 1.0f);
}