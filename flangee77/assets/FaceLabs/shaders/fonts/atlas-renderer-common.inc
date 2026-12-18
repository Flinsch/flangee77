#ifndef ATLAS_RENDERER_COMMON_INC
#define ATLAS_RENDERER_COMMON_INC

// Shared by HLSL and GLSL (see compat.hlsli and compat.glsli). Uses derivatives
// and is therefore only available to the pixel stage.

// The render target is not sRGB, so fixed-function blending happens directly on
// gamma-encoded values instead of linear light. This under-weights partially
// covered edge pixels, making text look thinner than it should. Boosting the
// coverage before blending approximates the effect of correct linear blending.
float boost_coverage(float coverage)
{
    return pow(coverage, 1.0 / 2.2);
}

// Returns the median of the three values. MSDF atlases store three distances
// whose median reconstructs sharp corners that a single one alone would round
// off.
float median(float r, float g, float b)
{
    return max(min(r, g), min(max(r, g), b));
}

// Shades a glyph from its signed distance (0.5 being the glyph edge), applying
// the pseudo-bold weight and the outline, and returns the resulting color.
float4 shade_distance(float dist, float weight, float4 color, float4 outline_color, float outline_width)
{
    // Derive the antialiasing band from how fast the distance changes across
    // screen pixels (via fwidth), so edges stay equally crisp regardless of the
    // glyph's on-screen scale, instead of a fixed-width threshold that would
    // only be correct at one specific size.
    float width = max(fwidth(dist), 1e-5);
    // Pseudo-bold: bias the edge threshold below 0.5 so more of the glyph's
    // interior counts as covered, thickening the stroke without re-rasterizing.
    float edge = 0.5 - weight * 0.10;

    // Outline: a second, further-out threshold for the outline's outer boundary.
    // The outline width is in screen pixels; multiplying it by the width of the
    // antialiasing band (distance field units per screen pixel) converts it into
    // the distance field's own units, so the outline stays a constant width on
    // screen regardless of font size/scale.
    float outline_edge = edge - outline_width * width;

    float fill_coverage = boost_coverage(smoothstep(edge - width, edge + width, dist));
    float outline_coverage = boost_coverage(smoothstep(outline_edge - width, outline_edge + width, dist));

    // Blend from the outline color to the fill color across the fill boundary;
    // the outline boundary's coverage is the overall visible shape (the fill
    // sits inside it).
    float4 blended = lerp(outline_color, color, fill_coverage);
    return float4(blended.rgb, blended.a * outline_coverage);
}

#endif // ATLAS_RENDERER_COMMON_INC
