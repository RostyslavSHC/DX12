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
    output.Pos = mul(float4(input.Pos, 1.0f), WVP);
    output.UV = input.UV;

    return output;
}

Texture2D WindowTexture : register(t0);
SamplerState PointSampler : register(s0);

float4 PSMain(VS_OUTPUT input) : SV_Target
{
    float4 color = WindowTexture.Sample(PointSampler, input.UV);

    if (color.a == 0.0f)
    {
        discard;
    }

    return color;
}