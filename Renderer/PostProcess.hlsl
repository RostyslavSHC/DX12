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


// static const float offset = 1.0 / 2000.0; // Increased the offset because the original value was too small for our screen resolution, resulting in a black screen
// static const float offset = 1.0 / 300.0;
Texture2D SceneTexture : register(t0);
SamplerState PointSampler : register(s0);

float4 PSMain(VS_OUTPUT input) : SV_Target
{
    float3 color = SceneTexture.Sample(PointSampler, input.UV).rgb;
    return float4(color, 1.0f);
}