#version 450 core

#include "atlas-renderer-common.glsli"

#if defined(XL7_PIXEL_SHADER)

void mainPixel()
{
    // No texture involved: texcoord is unused, just output the vertex color directly.
    pixel_color = vertex_color;
}

#endif // XL7_PIXEL_SHADER
