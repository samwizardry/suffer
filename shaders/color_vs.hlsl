#include "color.hlsli"

cbuffer cbPerFrame : register(b0)
{
    float4x4 gViewProj;
};

cbuffer cbPerObject : register(b1)
{
    float4x4 gModel;
};

VertexOut main(VertexIn vin)
{
    VertexOut vout;

    vout.PosW = mul(float4(vin.PosL, 1.0), gModel);
    vout.PosH = mul(vout.PosW, gViewProj);
    vout.Color = vin.Color;

    return vout;
}
