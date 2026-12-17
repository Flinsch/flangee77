#ifndef XL7_GRAPHICS_IMPL_OPENGL_MAPPINGS_H
#define XL7_GRAPHICS_IMPL_OPENGL_MAPPINGS_H

#include "./prerequisites.h"

#include "../../PixelFormat.h"
#include "../../ChannelOrder.h"
#include "../../meshes/MeshBufferUsage.h"
#include "../../meshes/IndexType.h"
#include "../../meshes/Topology.h"
#include "../../states/ComparisonFunction.h"



namespace xl7::graphics::impl::opengl::mappings {



    /**
     * The OpenGL format of a texture: its (sized) internal format, plus the format
     * and type of its pixel data in memory.
     */
    struct GlPixelFormat
    {
        /** The sized internal format of the texture. */
        GLenum internal_format;
        /** The format of the pixel data in memory. */
        GLenum format;
        /** The (component or packed) type of the pixel data in memory. */
        GLenum type;
        /** Indicates whether the single component is alpha (to be swizzled). */
        bool is_alpha_only;
    };



    /**
     * Determines the OpenGL format of a texture whose pixel data in memory has the
     * specified pixel format and channel order. Returns an empty value if OpenGL
     * cannot take the pixel data as they are.
     */
    std::optional<GlPixelFormat> _gl_pixel_format_from(PixelFormat pixel_format, ChannelOrder channel_order);



    GLenum _gl_buffer_usage_from(graphics::meshes::MeshBufferUsage usage);

    GLenum _gl_index_type_from(graphics::meshes::IndexType index_type);

    GLenum _gl_primitive_mode_from(graphics::meshes::Topology topology);

    GLenum _gl_comparison_function_from(graphics::states::ComparisonFunction comparison_function);



} // namespace xl7::graphics::impl::opengl::mappings

#endif // XL7_GRAPHICS_IMPL_OPENGL_MAPPINGS_H
