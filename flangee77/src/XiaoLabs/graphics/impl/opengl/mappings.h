#ifndef XL7_GRAPHICS_IMPL_OPENGL_MAPPINGS_H
#define XL7_GRAPHICS_IMPL_OPENGL_MAPPINGS_H

#include "./prerequisites.h"

#include "../../meshes/MeshBufferUsage.h"
#include "../../meshes/IndexType.h"
#include "../../meshes/Topology.h"
#include "../../states/ComparisonFunction.h"



namespace xl7::graphics::impl::opengl::mappings {



    GLenum _gl_buffer_usage_from(graphics::meshes::MeshBufferUsage usage);

    GLenum _gl_index_type_from(graphics::meshes::IndexType index_type);

    GLenum _gl_primitive_mode_from(graphics::meshes::Topology topology);

    GLenum _gl_comparison_function_from(graphics::states::ComparisonFunction comparison_function);



} // namespace xl7::graphics::impl::opengl::mappings

#endif // XL7_GRAPHICS_IMPL_OPENGL_MAPPINGS_H
