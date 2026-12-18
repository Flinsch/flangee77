
#include "atlas-renderer-common.hlsli"

PixelOut mainPixel(PixelIn i)
{
    PixelOut o;

    // MSDF: multi-channel signed distance in the RGB channels.
    float3 texel = SAMPLE_TEX2D(GlyphAtlas, GlyphSampler, i.uv).rgb;
    float dist = median(texel.r, texel.g, texel.b);
    o.color = shade_distance(dist, i.weight, i.color, i.outline_color, i.outline_width);

    return o;
}
