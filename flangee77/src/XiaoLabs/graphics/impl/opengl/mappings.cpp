#include "mappings.h"



namespace xl7::graphics::impl::opengl::mappings {



    GLenum _gl_buffer_usage_from(graphics::meshes::MeshBufferUsage usage)
    {
        switch (usage)
        {
        case graphics::meshes::MeshBufferUsage::Immutable:  return GL_STATIC_DRAW; // Actually uses immutable storage.
        case graphics::meshes::MeshBufferUsage::Default:    return GL_STATIC_DRAW;
        case graphics::meshes::MeshBufferUsage::Dynamic:    return GL_DYNAMIC_DRAW;
        case graphics::meshes::MeshBufferUsage::Transient:  return GL_STREAM_DRAW;
        default:
            assert(false);
        }

        return GL_STATIC_DRAW;
    }

    GLenum _gl_index_type_from(graphics::meshes::IndexType index_type)
    {
        switch (index_type)
        {
        case graphics::meshes::IndexType::UINT16:   return GL_UNSIGNED_SHORT;
        case graphics::meshes::IndexType::UINT32:   return GL_UNSIGNED_INT;
        default:
            assert(false);
        }

        return GL_UNSIGNED_SHORT;
    }

    GLenum _gl_primitive_mode_from(graphics::meshes::Topology topology)
    {
        switch (topology)
        {
        case graphics::meshes::Topology::PointList:     return GL_POINTS;
        case graphics::meshes::Topology::LineList:      return GL_LINES;
        case graphics::meshes::Topology::LineStrip:     return GL_LINE_STRIP;
        case graphics::meshes::Topology::TriangleList:  return GL_TRIANGLES;
        case graphics::meshes::Topology::TriangleStrip: return GL_TRIANGLE_STRIP;
        default:
            assert(false);
        }

        return GL_TRIANGLES;
    }

    GLenum _gl_comparison_function_from(graphics::states::ComparisonFunction comparison_function)
    {
        switch (comparison_function)
        {
        case graphics::states::ComparisonFunction::Never:          return GL_NEVER;
        case graphics::states::ComparisonFunction::Less:           return GL_LESS;
        case graphics::states::ComparisonFunction::Equal:          return GL_EQUAL;
        case graphics::states::ComparisonFunction::LessEqual:      return GL_LEQUAL;
        case graphics::states::ComparisonFunction::Greater:        return GL_GREATER;
        case graphics::states::ComparisonFunction::NotEqual:       return GL_NOTEQUAL;
        case graphics::states::ComparisonFunction::GreaterEqual:   return GL_GEQUAL;
        case graphics::states::ComparisonFunction::Always:         return GL_ALWAYS;
        default:
            assert(false);
        }

        return GL_ALWAYS;
    }



} // namespace xl7::graphics::impl::opengl::mappings
