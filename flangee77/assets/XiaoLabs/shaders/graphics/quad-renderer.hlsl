
#include "../include/compat.hlsli"
#include "../include/screen.inc"

cbuffer Constants
{
    float2 InvTargetSize;
};

#if defined(TEXTURED)
DECLARE_TEXTURE2D(QuadTexture, QuadSampler, 0, 0);
#endif

struct VertexIn
{
    float2 pos   : POSITION;
    float2 uv    : TEXCOORD0;
    float4 color : COLOR0;
};

struct VertexOut
{
    float4 pos   : VS_POSITION;
    float2 uv    : TEXCOORD0;
    float4 color : COLOR0;
};

struct PixelIn
{
    float4 pos   : VS_POSITION;
    float2 uv    : TEXCOORD0;
    float4 color : COLOR0;
};

struct PixelOut
{
    float4 color : PS_TARGET;
};

// Screen pixel space (y-down, origin top-left) to NDC, no projection matrix.
VertexOut mainVertex(VertexIn i)
{
    VertexOut o;

    o.pos = float4(pixel_to_ndc(i.pos, InvTargetSize), 0.5, 1.0);
    o.uv = i.uv;
    o.color = i.color;

    return o;
}

PixelOut mainPixel(PixelIn i)
{
    PixelOut o;

#if defined(TEXTURED)
    o.color = SAMPLE_TEX2D(QuadTexture, QuadSampler, i.uv) * i.color;
#else
    o.color = i.color;
#endif

    return o;
}
