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



} // namespace xl7::graphics::impl::opengl::mappings
