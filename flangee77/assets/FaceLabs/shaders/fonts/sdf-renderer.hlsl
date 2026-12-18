
#include "atlas-renderer-common.hlsli"

PixelOut mainPixel(PixelIn i)
{
    PixelOut o;

    // SDF: signed distance in the red channel.
    float dist = SAMPLE_TEX2D(GlyphAtlas, GlyphSampler, i.uv).r;
    o.color = shade_distance(dist, i.weight, i.color, i.outline_color, i.outline_width);

    return o;
}
