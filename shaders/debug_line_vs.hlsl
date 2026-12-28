cbuffer cbPerFrame : register(b0)
{
    float4x4 gViewProj;
};

struct VertexIn
{
    float3 PosW : POSITION;
    float4 Color : COLOR;
};

struct VertexOut
{
    float4 PosH : SV_POSITION;
    float4 Color : COLOR;
};

VertexOut main(VertexIn vin)
{
    VertexOut vout;
    vout.PosH = mul(float4(vin.PosW, 1.0), gViewProj);
    vout.Color = vin.Color;
    return vout;
}
