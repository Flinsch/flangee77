#version 450 core

#include "atlas-renderer-common.glsli"

#if defined(XL7_PIXEL_SHADER)

void mainPixel()
{
    float alpha = texture(GlyphAtlas, vertex_uv).a;
    // The render target is not sRGB, so fixed-function blending happens directly on
    // gamma-encoded values instead of linear light. This under-weights partially
    // covered edge pixels, making text look thinner than it should. Boosting the
    // coverage before blending approximates the effect of correct linear blending.
    alpha = pow(alpha, 1.0 / 2.2);

    pixel_color = vec4(vertex_color.rgb, vertex_color.a * alpha);
}

#endif // XL7_PIXEL_SHADER
