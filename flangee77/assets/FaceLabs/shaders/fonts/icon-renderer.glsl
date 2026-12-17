#version 450 core

#include "atlas-renderer-common.glsli"

#if defined(XL7_PIXEL_SHADER)

void mainPixel()
{
    // Unlike the glyph/bitmap/sdf/msdf shaders, icons sample their texture
    // directly and keep its own colors: the texture isn't coverage/distance
    // data, it's the actual image. Only alpha is modulated by the vertex
    // color (see AbstractTextureAtlasBasedRenderer::_emit_icon).
    vec4 icon = texture(GlyphAtlas, vertex_uv);
    pixel_color = vec4(icon.rgb, icon.a * vertex_color.a);
}

#endif // XL7_PIXEL_SHADER
