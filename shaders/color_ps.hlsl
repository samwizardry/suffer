#include "color.hlsli"

float4 main(VertexOut pin) : SV_Target0
{
    return pin.Color;
}
