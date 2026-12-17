#version 450 core

// The GLSL counterpart of shader.hlsl. Both stages share this file; the stage
// macro (XL7_VERTEX_SHADER or XL7_PIXEL_SHADER) selects the relevant part, and
// the entry point is renamed to main. The vertex shader inputs are named after
// their semantics, the bindings are stage-local (as with the registers of
// Direct3D).



#ifdef XL7_VERTEX_SHADER

layout(std140, binding = 0) uniform MyVertexConstants
{
    vec3 VertexOffset;
};

in vec3 POSITION0;
in vec4 COLOR0;
in vec2 TEXCOORD0;

// Separable programs require the built-in output block to be redeclared.
out gl_PerVertex
{
    vec4 gl_Position;
};

layout(location = 0) out vec4 vertex_color;
layout(location = 1) out vec2 vertex_tex;

void mainVertex()
{
    gl_Position = vec4(POSITION0 + VertexOffset, 1.0);
    vertex_color = COLOR0;
    vertex_tex = TEXCOORD0;
}

#endif // XL7_VERTEX_SHADER



#ifdef XL7_PIXEL_SHADER

layout(std140, binding = 0) uniform MyPixelConstants
{
    vec4 PixelBaseColor;
};

layout(binding = 0) uniform sampler2D TextureMap;

layout(location = 0) in vec4 vertex_color;
layout(location = 1) in vec2 vertex_tex;

layout(location = 0) out vec4 pixel_color;

void mainPixel()
{
    pixel_color = vertex_color * PixelBaseColor * texture(TextureMap, vertex_tex);
}

#endif // XL7_PIXEL_SHADER
