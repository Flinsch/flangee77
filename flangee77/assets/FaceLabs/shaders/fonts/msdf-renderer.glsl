#version 450 core

#include "atlas-renderer-common.glsli"

#if defined(XL7_PIXEL_SHADER)

float median(float r, float g, float b)
{
    return max(min(r, g), min(max(r, g), b));
}

void mainPixel()
{
    // MSDF: multi-channel signed distance in RGB channels; the median of the
    // three reconstructs sharp corners that a single channel alone would round off.
    // (Unlike in the HLSL version, "sample" is a reserved word in GLSL.)
    vec3 texel = texture(GlyphAtlas, vertex_uv).rgb;
    float dist = median(texel.r, texel.g, texel.b);
    // See sdf-renderer.glsl for why the antialiasing band is derived via fwidth
    // instead of a fixed threshold, and for the pseudo-bold edge bias and the
    // outline dual-threshold blend below.
    float width = max(fwidth(dist), 1e-5);
    float edge = 0.5 - vertex_weight * 0.10;
    float outline_edge = edge - vertex_outline_width * width;

    float fill_coverage = pow(smoothstep(edge - width, edge + width, dist), 1.0 / 2.2);
    float outline_coverage = pow(smoothstep(outline_edge - width, outline_edge + width, dist), 1.0 / 2.2);

    vec4 blended = mix(vertex_outline_color, vertex_color, fill_coverage);
    pixel_color = vec4(blended.rgb, blended.a * outline_coverage);
}

#endif // XL7_PIXEL_SHADER
