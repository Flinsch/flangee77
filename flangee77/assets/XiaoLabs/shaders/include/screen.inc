#ifndef SCREEN_INC
#define SCREEN_INC

// Shared by HLSL and GLSL (see compat.hlsli and compat.glsli).

// Converts a position in screen pixel space (y-down, origin top-left) to
// normalized device coordinates, without a projection matrix.
float2 pixel_to_ndc(float2 pixel_position, float2 inv_target_size)
{
    return float2(
        pixel_position.x * inv_target_size.x * 2.0 - 1.0,
        1.0 - pixel_position.y * inv_target_size.y * 2.0);
}

#endif // SCREEN_INC
