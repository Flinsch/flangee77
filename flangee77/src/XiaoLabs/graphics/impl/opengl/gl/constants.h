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
    static constexpr GLenum GL_BYTE                                         = 0x1400;
    static constexpr GLenum GL_UNSIGNED_BYTE                                = 0x1401;
    static constexpr GLenum GL_SHORT                                        = 0x1402;
    static constexpr GLenum GL_UNSIGNED_SHORT                               = 0x1403;
    static constexpr GLenum GL_INT                                          = 0x1404;
    static constexpr GLenum GL_UNSIGNED_INT                                 = 0x1405;
    static constexpr GLenum GL_FLOAT                                        = 0x1406;
    static constexpr GLenum GL_HALF_FLOAT                                   = 0x140B;
    static constexpr GLenum GL_BGRA                                         = 0x80E1;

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

    // Primitives
    static constexpr GLenum GL_POINTS                                       = 0x0000;
    static constexpr GLenum GL_LINES                                        = 0x0001;
    static constexpr GLenum GL_LINE_STRIP                                   = 0x0003;
    static constexpr GLenum GL_TRIANGLES                                    = 0x0004;
    static constexpr GLenum GL_TRIANGLE_STRIP                               = 0x0005;
    static constexpr GLenum GL_PRIMITIVE_RESTART_FIXED_INDEX                = 0x8D69;

    // Shaders and programs
    static constexpr GLenum GL_FRAGMENT_SHADER                              = 0x8B30;
    static constexpr GLenum GL_VERTEX_SHADER                                = 0x8B31;
    static constexpr GLenum GL_LINK_STATUS                                  = 0x8B82;
    static constexpr GLenum GL_INFO_LOG_LENGTH                              = 0x8B84;
    static constexpr GLenum GL_UNIFORM_BUFFER                               = 0x8A11;
    static constexpr GLbitfield GL_VERTEX_SHADER_BIT                        = 0x00000001;
    static constexpr GLbitfield GL_FRAGMENT_SHADER_BIT                      = 0x00000002;

    // Program interfaces and their properties
    static constexpr GLenum GL_UNIFORM                                      = 0x92E1;
    static constexpr GLenum GL_UNIFORM_BLOCK                                = 0x92E2;
    static constexpr GLenum GL_PROGRAM_INPUT                                = 0x92E3;
    static constexpr GLenum GL_ACTIVE_RESOURCES                             = 0x92F5;
    static constexpr GLenum GL_NAME_LENGTH                                  = 0x92F9;
    static constexpr GLenum GL_TYPE                                         = 0x92FA;
    static constexpr GLenum GL_ARRAY_SIZE                                   = 0x92FB;
    static constexpr GLenum GL_OFFSET                                       = 0x92FC;
    static constexpr GLenum GL_BLOCK_INDEX                                  = 0x92FD;
    static constexpr GLenum GL_ARRAY_STRIDE                                 = 0x92FE;
    static constexpr GLenum GL_MATRIX_STRIDE                                = 0x92FF;
    static constexpr GLenum GL_IS_ROW_MAJOR                                 = 0x9300;
    static constexpr GLenum GL_BUFFER_BINDING                               = 0x9302;
    static constexpr GLenum GL_NUM_ACTIVE_VARIABLES                         = 0x9304;
    static constexpr GLenum GL_ACTIVE_VARIABLES                             = 0x9305;
    static constexpr GLenum GL_LOCATION                                     = 0x930E;

    // Uniform types (the scalar types are listed with the data types)
    static constexpr GLenum GL_FLOAT_VEC2                                   = 0x8B50;
    static constexpr GLenum GL_FLOAT_VEC3                                   = 0x8B51;
    static constexpr GLenum GL_FLOAT_VEC4                                   = 0x8B52;
    static constexpr GLenum GL_INT_VEC2                                     = 0x8B53;
    static constexpr GLenum GL_INT_VEC3                                     = 0x8B54;
    static constexpr GLenum GL_INT_VEC4                                     = 0x8B55;
    static constexpr GLenum GL_BOOL                                         = 0x8B56;
    static constexpr GLenum GL_BOOL_VEC2                                    = 0x8B57;
    static constexpr GLenum GL_BOOL_VEC3                                    = 0x8B58;
    static constexpr GLenum GL_BOOL_VEC4                                    = 0x8B59;
    static constexpr GLenum GL_FLOAT_MAT2                                   = 0x8B5A;
    static constexpr GLenum GL_FLOAT_MAT3                                   = 0x8B5B;
    static constexpr GLenum GL_FLOAT_MAT4                                   = 0x8B5C;
    static constexpr GLenum GL_FLOAT_MAT2x3                                 = 0x8B65;
    static constexpr GLenum GL_FLOAT_MAT2x4                                 = 0x8B66;
    static constexpr GLenum GL_FLOAT_MAT3x2                                 = 0x8B67;
    static constexpr GLenum GL_FLOAT_MAT3x4                                 = 0x8B68;
    static constexpr GLenum GL_FLOAT_MAT4x2                                 = 0x8B69;
    static constexpr GLenum GL_FLOAT_MAT4x3                                 = 0x8B6A;
    static constexpr GLenum GL_SAMPLER_1D                                   = 0x8B5D;
    static constexpr GLenum GL_SAMPLER_2D                                   = 0x8B5E;
    static constexpr GLenum GL_SAMPLER_3D                                   = 0x8B5F;
    static constexpr GLenum GL_SAMPLER_CUBE                                 = 0x8B60;
    static constexpr GLenum GL_SAMPLER_1D_SHADOW                            = 0x8B61;
    static constexpr GLenum GL_SAMPLER_2D_SHADOW                            = 0x8B62;
    static constexpr GLenum GL_SAMPLER_1D_ARRAY                             = 0x8DC0;
    static constexpr GLenum GL_SAMPLER_2D_ARRAY                             = 0x8DC1;
    static constexpr GLenum GL_SAMPLER_1D_ARRAY_SHADOW                      = 0x8DC3;
    static constexpr GLenum GL_SAMPLER_2D_ARRAY_SHADOW                      = 0x8DC4;
    static constexpr GLenum GL_SAMPLER_CUBE_SHADOW                          = 0x8DC5;
    static constexpr GLenum GL_INT_SAMPLER_1D                               = 0x8DC9;
    static constexpr GLenum GL_INT_SAMPLER_2D                               = 0x8DCA;
    static constexpr GLenum GL_INT_SAMPLER_3D                               = 0x8DCB;
    static constexpr GLenum GL_INT_SAMPLER_CUBE                             = 0x8DCC;
    static constexpr GLenum GL_INT_SAMPLER_1D_ARRAY                         = 0x8DCE;
    static constexpr GLenum GL_INT_SAMPLER_2D_ARRAY                         = 0x8DCF;
    static constexpr GLenum GL_UNSIGNED_INT_SAMPLER_1D                      = 0x8DD1;
    static constexpr GLenum GL_UNSIGNED_INT_SAMPLER_2D                      = 0x8DD2;
    static constexpr GLenum GL_UNSIGNED_INT_SAMPLER_3D                      = 0x8DD3;
    static constexpr GLenum GL_UNSIGNED_INT_SAMPLER_CUBE                    = 0x8DD4;
    static constexpr GLenum GL_UNSIGNED_INT_SAMPLER_1D_ARRAY                = 0x8DD6;
    static constexpr GLenum GL_UNSIGNED_INT_SAMPLER_2D_ARRAY                = 0x8DD7;

    // Rasterizer states
    static constexpr GLenum GL_POINT                                        = 0x1B00;
    static constexpr GLenum GL_LINE                                         = 0x1B01;
    static constexpr GLenum GL_FILL                                         = 0x1B02;
    static constexpr GLenum GL_CULL_FACE                                    = 0x0B44;
    static constexpr GLenum GL_FRONT                                        = 0x0404;
    static constexpr GLenum GL_BACK                                         = 0x0405;
    static constexpr GLenum GL_FRONT_AND_BACK                               = 0x0408;
    static constexpr GLenum GL_CW                                           = 0x0900;
    static constexpr GLenum GL_CCW                                          = 0x0901;

    // Comparison functions
    static constexpr GLenum GL_NEVER                                        = 0x0200;
    static constexpr GLenum GL_LESS                                         = 0x0201;
    static constexpr GLenum GL_EQUAL                                        = 0x0202;
    static constexpr GLenum GL_LEQUAL                                       = 0x0203;
    static constexpr GLenum GL_GREATER                                      = 0x0204;
    static constexpr GLenum GL_NOTEQUAL                                     = 0x0205;
    static constexpr GLenum GL_GEQUAL                                       = 0x0206;
    static constexpr GLenum GL_ALWAYS                                       = 0x0207;

    // Depth and stencil states
    static constexpr GLenum GL_DEPTH_TEST                                   = 0x0B71;
    static constexpr GLenum GL_STENCIL_TEST                                 = 0x0B90;
    static constexpr GLenum GL_ZERO                                         = 0x0000;
    static constexpr GLenum GL_KEEP                                         = 0x1E00;
    static constexpr GLenum GL_REPLACE                                      = 0x1E01;
    static constexpr GLenum GL_INCR                                         = 0x1E02;
    static constexpr GLenum GL_DECR                                         = 0x1E03;
    static constexpr GLenum GL_INVERT                                       = 0x150A;
    static constexpr GLenum GL_INCR_WRAP                                    = 0x8507;
    static constexpr GLenum GL_DECR_WRAP                                    = 0x8508;

    // Blend states
    static constexpr GLenum GL_BLEND                                        = 0x0BE2;
    static constexpr GLenum GL_ONE                                          = 0x0001;
    static constexpr GLenum GL_SRC_COLOR                                    = 0x0300;
    static constexpr GLenum GL_ONE_MINUS_SRC_COLOR                          = 0x0301;
    static constexpr GLenum GL_SRC_ALPHA                                    = 0x0302;
    static constexpr GLenum GL_ONE_MINUS_SRC_ALPHA                          = 0x0303;
    static constexpr GLenum GL_DST_ALPHA                                    = 0x0304;
    static constexpr GLenum GL_ONE_MINUS_DST_ALPHA                          = 0x0305;
    static constexpr GLenum GL_DST_COLOR                                    = 0x0306;
    static constexpr GLenum GL_ONE_MINUS_DST_COLOR                          = 0x0307;
    static constexpr GLenum GL_SRC_ALPHA_SATURATE                           = 0x0308;
    static constexpr GLenum GL_CONSTANT_COLOR                               = 0x8001;
    static constexpr GLenum GL_ONE_MINUS_CONSTANT_COLOR                     = 0x8002;
    static constexpr GLenum GL_FUNC_ADD                                     = 0x8006;
    static constexpr GLenum GL_MIN                                          = 0x8007;
    static constexpr GLenum GL_MAX                                          = 0x8008;
    static constexpr GLenum GL_FUNC_SUBTRACT                                = 0x800A;
    static constexpr GLenum GL_FUNC_REVERSE_SUBTRACT                        = 0x800B;

    // Samplers
    static constexpr GLenum GL_TEXTURE_MAG_FILTER                           = 0x2800;
    static constexpr GLenum GL_TEXTURE_MIN_FILTER                           = 0x2801;
    static constexpr GLenum GL_TEXTURE_WRAP_S                               = 0x2802;
    static constexpr GLenum GL_TEXTURE_WRAP_T                               = 0x2803;
    static constexpr GLenum GL_TEXTURE_WRAP_R                               = 0x8072;
    static constexpr GLenum GL_TEXTURE_BORDER_COLOR                         = 0x1004;
    static constexpr GLenum GL_TEXTURE_MIN_LOD                              = 0x813A;
    static constexpr GLenum GL_TEXTURE_MAX_LOD                              = 0x813B;
    static constexpr GLenum GL_TEXTURE_LOD_BIAS                             = 0x8501;
    static constexpr GLenum GL_TEXTURE_MAX_ANISOTROPY                       = 0x84FE;
    static constexpr GLenum GL_NEAREST                                      = 0x2600;
    static constexpr GLenum GL_LINEAR                                       = 0x2601;
    static constexpr GLenum GL_NEAREST_MIPMAP_NEAREST                       = 0x2700;
    static constexpr GLenum GL_LINEAR_MIPMAP_NEAREST                        = 0x2701;
    static constexpr GLenum GL_NEAREST_MIPMAP_LINEAR                        = 0x2702;
    static constexpr GLenum GL_LINEAR_MIPMAP_LINEAR                         = 0x2703;
    static constexpr GLenum GL_REPEAT                                       = 0x2901;
    static constexpr GLenum GL_CLAMP_TO_BORDER                              = 0x812D;
    static constexpr GLenum GL_CLAMP_TO_EDGE                                = 0x812F;
    static constexpr GLenum GL_MIRRORED_REPEAT                              = 0x8370;
    static constexpr GLenum GL_MIRROR_CLAMP_TO_EDGE                         = 0x8743;

    // Textures and pixel transfer
    static constexpr GLenum GL_TEXTURE_2D                                   = 0x0DE1;
    static constexpr GLenum GL_TEXTURE_SWIZZLE_RGBA                         = 0x8E46;
    static constexpr GLenum GL_UNPACK_ROW_LENGTH                            = 0x0CF2;
    static constexpr GLenum GL_UNPACK_ALIGNMENT                             = 0x0CF5;
    static constexpr GLenum GL_RED                                          = 0x1903;
    static constexpr GLenum GL_RG                                           = 0x8227;
    static constexpr GLenum GL_RGB                                          = 0x1907;
    static constexpr GLenum GL_RGBA                                         = 0x1908;
    static constexpr GLenum GL_BGR                                          = 0x80E0;
    static constexpr GLenum GL_RED_INTEGER                                  = 0x8D94;
    static constexpr GLenum GL_RG_INTEGER                                   = 0x8228;
    static constexpr GLenum GL_RGB_INTEGER                                  = 0x8D98;
    static constexpr GLenum GL_RGBA_INTEGER                                 = 0x8D99;
    static constexpr GLenum GL_BGR_INTEGER                                  = 0x8D9A;
    static constexpr GLenum GL_BGRA_INTEGER                                 = 0x8D9B;
    static constexpr GLenum GL_UNSIGNED_SHORT_4_4_4_4                       = 0x8033;
    static constexpr GLenum GL_UNSIGNED_SHORT_5_5_5_1                       = 0x8034;
    static constexpr GLenum GL_UNSIGNED_INT_8_8_8_8                         = 0x8035;
    static constexpr GLenum GL_UNSIGNED_INT_10_10_10_2                      = 0x8036;
    static constexpr GLenum GL_UNSIGNED_SHORT_5_6_5                         = 0x8363;
    static constexpr GLenum GL_UNSIGNED_SHORT_5_6_5_REV                     = 0x8364;
    static constexpr GLenum GL_UNSIGNED_SHORT_4_4_4_4_REV                   = 0x8365;
    static constexpr GLenum GL_UNSIGNED_SHORT_1_5_5_5_REV                   = 0x8366;
    static constexpr GLenum GL_UNSIGNED_INT_8_8_8_8_REV                     = 0x8367;
    static constexpr GLenum GL_UNSIGNED_INT_2_10_10_10_REV                  = 0x8368;
    static constexpr GLenum GL_UNSIGNED_INT_10F_11F_11F_REV                 = 0x8C3B;

    // Sized internal formats
    static constexpr GLenum GL_R8                                           = 0x8229;
    static constexpr GLenum GL_R8_SNORM                                     = 0x8F94;
    static constexpr GLenum GL_R8UI                                         = 0x8232;
    static constexpr GLenum GL_R8I                                          = 0x8231;
    static constexpr GLenum GL_R16                                          = 0x822A;
    static constexpr GLenum GL_R16_SNORM                                    = 0x8F98;
    static constexpr GLenum GL_R16UI                                        = 0x8234;
    static constexpr GLenum GL_R16I                                         = 0x8233;
    static constexpr GLenum GL_R16F                                         = 0x822D;
    static constexpr GLenum GL_R32UI                                        = 0x8236;
    static constexpr GLenum GL_R32I                                         = 0x8235;
    static constexpr GLenum GL_R32F                                         = 0x822E;
    static constexpr GLenum GL_RG8                                          = 0x822B;
    static constexpr GLenum GL_RG8_SNORM                                    = 0x8F95;
    static constexpr GLenum GL_RG8UI                                        = 0x8238;
    static constexpr GLenum GL_RG8I                                         = 0x8237;
    static constexpr GLenum GL_RG16                                         = 0x822C;
    static constexpr GLenum GL_RG16_SNORM                                   = 0x8F99;
    static constexpr GLenum GL_RG16UI                                       = 0x823A;
    static constexpr GLenum GL_RG16I                                        = 0x8239;
    static constexpr GLenum GL_RG16F                                        = 0x822F;
    static constexpr GLenum GL_RG32UI                                       = 0x823C;
    static constexpr GLenum GL_RG32I                                        = 0x823B;
    static constexpr GLenum GL_RG32F                                        = 0x8230;
    static constexpr GLenum GL_RGB4                                         = 0x804F;
    static constexpr GLenum GL_RGB5                                         = 0x8050;
    static constexpr GLenum GL_RGB565                                       = 0x8D62;
    static constexpr GLenum GL_RGB8                                         = 0x8051;
    static constexpr GLenum GL_RGB8_SNORM                                   = 0x8F96;
    static constexpr GLenum GL_RGB8UI                                       = 0x8D7D;
    static constexpr GLenum GL_RGB8I                                        = 0x8D8F;
    static constexpr GLenum GL_R11F_G11F_B10F                               = 0x8C3A;
    static constexpr GLenum GL_RGB16                                        = 0x8054;
    static constexpr GLenum GL_RGB16F                                       = 0x881B;
    static constexpr GLenum GL_RGB32UI                                      = 0x8D71;
    static constexpr GLenum GL_RGB32I                                       = 0x8D83;
    static constexpr GLenum GL_RGB32F                                       = 0x8815;
    static constexpr GLenum GL_RGBA4                                        = 0x8056;
    static constexpr GLenum GL_RGB5_A1                                      = 0x8057;
    static constexpr GLenum GL_RGBA8                                        = 0x8058;
    static constexpr GLenum GL_RGBA8_SNORM                                  = 0x8F97;
    static constexpr GLenum GL_RGBA8UI                                      = 0x8D7C;
    static constexpr GLenum GL_RGBA8I                                       = 0x8D8E;
    static constexpr GLenum GL_RGB10_A2                                     = 0x8059;
    static constexpr GLenum GL_RGB10_A2UI                                   = 0x906F;
    static constexpr GLenum GL_RGBA16                                       = 0x805B;
    static constexpr GLenum GL_RGBA16_SNORM                                 = 0x8F9B;
    static constexpr GLenum GL_RGBA16UI                                     = 0x8D76;
    static constexpr GLenum GL_RGBA16I                                      = 0x8D88;
    static constexpr GLenum GL_RGBA16F                                      = 0x881A;
    static constexpr GLenum GL_RGBA32UI                                     = 0x8D70;
    static constexpr GLenum GL_RGBA32I                                      = 0x8D82;
    static constexpr GLenum GL_RGBA32F                                      = 0x8814;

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
