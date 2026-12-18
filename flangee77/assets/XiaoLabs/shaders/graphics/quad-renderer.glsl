#version 450 core

#include "../include/compat.glsli"
#include "../include/screen.inc"

VARYING(0, vec2, vertex_uv);
VARYING(1, vec4, vertex_color);



#if defined(XL7_VERTEX_SHADER)

layout(std140, binding = 0) uniform Constants
{
    vec2 InvTargetSize;
};

in vec2 POSITION0;
in vec2 TEXCOORD0;
in vec4 COLOR0;

// Screen pixel space (y-down, origin top-left) to NDC, no projection matrix.
void mainVertex()
{
    gl_Position = vec4(pixel_to_ndc(POSITION0, InvTargetSize), 0.5, 1.0);
    vertex_uv = TEXCOORD0;
    vertex_color = COLOR0;
}

#endif // XL7_VERTEX_SHADER



#if defined(XL7_PIXEL_SHADER)

#if defined(TEXTURED)
layout(binding = 0) uniform sampler2D QuadTexture;
#endif

layout(location = 0) out vec4 pixel_color;

void mainPixel()
{
#if defined(TEXTURED)
    pixel_color = texture(QuadTexture, vertex_uv) * vertex_color;
#else
    pixel_color = vertex_color;
#endif
}

#endif // XL7_PIXEL_SHADER
