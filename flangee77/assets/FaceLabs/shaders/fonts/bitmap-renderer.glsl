#version 450 core

#include "atlas-renderer-common.glsli"

#if defined(XL7_PIXEL_SHADER)

void mainPixel()
{
    float alpha = boost_coverage(texture(GlyphAtlas, vertex_uv).a);
    pixel_color = vec4(vertex_color.rgb, vertex_color.a * alpha);
}

#endif // XL7_PIXEL_SHADER
