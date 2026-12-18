#version 450 core

#include "atlas-renderer-common.glsli"

#if defined(XL7_PIXEL_SHADER)

void mainPixel()
{
    // SDF: signed distance in the red channel.
    float dist = texture(GlyphAtlas, vertex_uv).r;
    pixel_color = shade_distance(dist, vertex_weight, vertex_color, vertex_outline_color, vertex_outline_width);
}

#endif // XL7_PIXEL_SHADER
