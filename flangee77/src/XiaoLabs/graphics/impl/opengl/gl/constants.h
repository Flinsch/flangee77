#ifndef XL7_GRAPHICS_IMPL_OPENGL_GL_CONSTANTS_H
#define XL7_GRAPHICS_IMPL_OPENGL_GL_CONSTANTS_H

#include "./types.h"



// This is deliberately not a complete set of the OpenGL constants, but only the
// subset this backend needs (plus their closest relatives). The names and values
// are taken from the OpenGL 4.6 core profile specification and the extensions
// noted, and they are extended as needed.



namespace xl7::graphics::impl::opengl {



    // Boolean values
    static constexpr GLboolean GL_FALSE                                     = 0;
    static constexpr GLboolean GL_TRUE                                      = 1;

    // Error codes
    static constexpr GLenum GL_NO_ERROR                                     = 0;
    static constexpr GLenum GL_INVALID_ENUM                                 = 0x0500;
    static constexpr GLenum GL_INVALID_VALUE                                = 0x0501;
    static constexpr GLenum GL_INVALID_OPERATION                            = 0x0502;
    static constexpr GLenum GL_STACK_OVERFLOW                               = 0x0503;
    static constexpr GLenum GL_STACK_UNDERFLOW                              = 0x0504;
    static constexpr GLenum GL_OUT_OF_MEMORY                                = 0x0505;
    static constexpr GLenum GL_INVALID_FRAMEBUFFER_OPERATION                = 0x0506;
    static constexpr GLenum GL_CONTEXT_LOST                                 = 0x0507;

    // Strings
    static constexpr GLenum GL_VENDOR                                       = 0x1F00;
    static constexpr GLenum GL_RENDERER                                     = 0x1F01;
    static constexpr GLenum GL_VERSION                                      = 0x1F02;
    static constexpr GLenum GL_EXTENSIONS                                   = 0x1F03;
    static constexpr GLenum GL_SHADING_LANGUAGE_VERSION                     = 0x8B8C;

    // Context
    static constexpr GLenum GL_MAJOR_VERSION                                = 0x821B;
    static constexpr GLenum GL_MINOR_VERSION                                = 0x821C;
    static constexpr GLenum GL_NUM_EXTENSIONS                               = 0x821D;
    static constexpr GLenum GL_CONTEXT_FLAGS                                = 0x821E;
    static constexpr GLbitfield GL_CONTEXT_FLAG_DEBUG_BIT                   = 0x00000002;

    // Implementation limits
    static constexpr GLenum GL_MAX_TEXTURE_SIZE                             = 0x0D33;
    static constexpr GLenum GL_MAX_3D_TEXTURE_SIZE                          = 0x8073;
    static constexpr GLenum GL_MAX_CUBE_MAP_TEXTURE_SIZE                    = 0x851C;
    static constexpr GLenum GL_MAX_ARRAY_TEXTURE_LAYERS                     = 0x88FF;
    static constexpr GLenum GL_MAX_TEXTURE_MAX_ANISOTROPY                   = 0x84FF; // Core since 4.6, same value as with EXT_texture_filter_anisotropic.
    static constexpr GLenum GL_MAX_DRAW_BUFFERS                             = 0x8824;
    static constexpr GLenum GL_MAX_VERTEX_ATTRIB_BINDINGS                   = 0x82DA;
    static constexpr GLenum GL_MAX_UNIFORM_BLOCK_SIZE                       = 0x8A30;
    static constexpr GLenum GL_MAX_VERTEX_UNIFORM_BLOCKS                    = 0x8A2B;
    static constexpr GLenum GL_MAX_FRAGMENT_UNIFORM_BLOCKS                  = 0x8A2D;
    static constexpr GLenum GL_MAX_UNIFORM_BUFFER_BINDINGS                  = 0x8A2F;
    static constexpr GLenum GL_MAX_TEXTURE_IMAGE_UNITS                      = 0x8872;
    static constexpr GLenum GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS               = 0x8B4C;
    static constexpr GLenum GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS             = 0x8B4D;

    // NVX_gpu_memory_info (values in kilobytes)
    static constexpr GLenum GL_GPU_MEMORY_INFO_DEDICATED_VIDMEM_NVX         = 0x9047;

    // Clip control
    static constexpr GLenum GL_LOWER_LEFT                                   = 0x8CA1;
    static constexpr GLenum GL_UPPER_LEFT                                   = 0x8CA2;
    static constexpr GLenum GL_NEGATIVE_ONE_TO_ONE                          = 0x935E;
    static constexpr GLenum GL_ZERO_TO_ONE                                  = 0x935F;

    // Framebuffers
    static constexpr GLenum GL_READ_FRAMEBUFFER                             = 0x8CA8;
    static constexpr GLenum GL_DRAW_FRAMEBUFFER                             = 0x8CA9;
    static constexpr GLenum GL_FRAMEBUFFER                                  = 0x8D40;
    static constexpr GLenum GL_COLOR                                        = 0x1800;
    static constexpr GLenum GL_DEPTH                                        = 0x1801;
    static constexpr GLenum GL_STENCIL                                      = 0x1802;
    static constexpr GLenum GL_DEPTH_STENCIL                                = 0x84F9;

    // Data types
    static constexpr GLenum GL_UNSIGNED_BYTE                                = 0x1401;
    static constexpr GLenum GL_UNSIGNED_SHORT                               = 0x1403;
    static constexpr GLenum GL_UNSIGNED_INT                                 = 0x1405;
    static constexpr GLenum GL_FLOAT                                        = 0x1406;

    // Buffers
    static constexpr GLenum GL_STREAM_DRAW                                  = 0x88E0;
    static constexpr GLenum GL_STATIC_DRAW                                  = 0x88E4;
    static constexpr GLenum GL_DYNAMIC_DRAW                                 = 0x88E8;
    static constexpr GLbitfield GL_MAP_READ_BIT                             = 0x0001;
    static constexpr GLbitfield GL_MAP_WRITE_BIT                            = 0x0002;
    static constexpr GLbitfield GL_MAP_INVALIDATE_RANGE_BIT                 = 0x0004;
    static constexpr GLbitfield GL_MAP_INVALIDATE_BUFFER_BIT                = 0x0008;
    static constexpr GLbitfield GL_MAP_FLUSH_EXPLICIT_BIT                   = 0x0010;
    static constexpr GLbitfield GL_MAP_UNSYNCHRONIZED_BIT                   = 0x0020;
    static constexpr GLbitfield GL_DYNAMIC_STORAGE_BIT                      = 0x0100;

    // Debug output
    static constexpr GLenum GL_DONT_CARE                                    = 0x1100;
    static constexpr GLenum GL_DEBUG_OUTPUT                                 = 0x92E0;
    static constexpr GLenum GL_DEBUG_OUTPUT_SYNCHRONOUS                     = 0x8242;
    static constexpr GLenum GL_DEBUG_SOURCE_API                             = 0x8246;
    static constexpr GLenum GL_DEBUG_SOURCE_WINDOW_SYSTEM                   = 0x8247;
    static constexpr GLenum GL_DEBUG_SOURCE_SHADER_COMPILER                 = 0x8248;
    static constexpr GLenum GL_DEBUG_SOURCE_THIRD_PARTY                     = 0x8249;
    static constexpr GLenum GL_DEBUG_SOURCE_APPLICATION                     = 0x824A;
    static constexpr GLenum GL_DEBUG_SOURCE_OTHER                           = 0x824B;
    static constexpr GLenum GL_DEBUG_TYPE_ERROR                             = 0x824C;
    static constexpr GLenum GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR               = 0x824D;
    static constexpr GLenum GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR                = 0x824E;
    static constexpr GLenum GL_DEBUG_TYPE_PORTABILITY                       = 0x824F;
    static constexpr GLenum GL_DEBUG_TYPE_PERFORMANCE                       = 0x8250;
    static constexpr GLenum GL_DEBUG_TYPE_OTHER                             = 0x8251;
    static constexpr GLenum GL_DEBUG_TYPE_MARKER                            = 0x8268;
    static constexpr GLenum GL_DEBUG_TYPE_PUSH_GROUP                        = 0x8269;
    static constexpr GLenum GL_DEBUG_TYPE_POP_GROUP                         = 0x826A;
    static constexpr GLenum GL_DEBUG_SEVERITY_HIGH                          = 0x9146;
    static constexpr GLenum GL_DEBUG_SEVERITY_MEDIUM                        = 0x9147;
    static constexpr GLenum GL_DEBUG_SEVERITY_LOW                           = 0x9148;
    static constexpr GLenum GL_DEBUG_SEVERITY_NOTIFICATION                  = 0x826B;



} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_GL_CONSTANTS_H
