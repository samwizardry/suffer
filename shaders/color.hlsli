struct VertexIn
{
    float3 PosL : POSITION0;
    float4 Color : COLOR0;
};

struct VertexOut
{
    float4 PosW : POSITION0;
    float4 PosH : SV_Position;
    float4 Color : COLOR0;
};
