Texture2D SceneTexture : register(t0);
SamplerState PointSampler : register(s0);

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

VS_OUTPUT VSMain(VS_INPUT _input)
{
    VS_OUTPUT output;

    output.Pos = float4(_input.Pos, 1.0f);
    output.UV = _input.UV;

    return output;
}

float4 PSMain(VS_OUTPUT _input) : SV_TARGET
{
    return SceneTexture.Sample(PointSampler, _input.UV);
}