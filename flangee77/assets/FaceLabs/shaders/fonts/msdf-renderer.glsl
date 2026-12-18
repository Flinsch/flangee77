#version 450 core

#include "atlas-renderer-common.glsli"

#if defined(XL7_PIXEL_SHADER)

void mainPixel()
{
    // MSDF: multi-channel signed distance in the RGB channels.
    vec3 texel = texture(GlyphAtlas, vertex_uv).rgb;
    float dist = median(texel.r, texel.g, texel.b);
    pixel_color = shade_distance(dist, vertex_weight, vertex_color, vertex_outline_color, vertex_outline_width);
}

#endif // XL7_PIXEL_SHADER
