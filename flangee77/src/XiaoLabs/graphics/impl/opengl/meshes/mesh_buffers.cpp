#include "mesh_buffers.h"

#include "../mappings.h"

#include "../../shared/meshes/MeshBufferDiscardPolicy.h"

#include <CoreLabs/logging.h>



namespace xl7::graphics::impl::opengl::meshes {



    /**
     * Creates an OpenGL buffer object of the size of the given data. An immutable
     * buffer receives the data right away; any other buffer receives it with the
     * first update. Returns 0 on failure.
     */
    GLuint create_gl_mesh_buffer(graphics::meshes::MeshBufferUsage usage, cl7::byte_view data)
    {
        GLuint gl_buffer = 0;
        glCreateBuffers(1, &gl_buffer);
        if (!gl_buffer)
            return 0;

        const auto size = static_cast<GLsizeiptr>(data.size());

        if (usage == graphics::meshes::MeshBufferUsage::Immutable)
            glNamedBufferStorage(gl_buffer, size, data.data(), 0);
        else
            glNamedBufferData(gl_buffer, size, nullptr, mappings::_gl_buffer_usage_from(usage));

        return gl_buffer;
    }

    /**
     * Transfers the dirty range of the given data (or all of it) to the specified
     * OpenGL buffer object, depending on the usage of the buffer.
     */
    bool update_gl_mesh_buffer(GLuint gl_buffer, graphics::meshes::MeshBufferUsage usage, const graphics::meshes::DirtyRange& dirty_range, unsigned element_stride, cl7::byte_view data)
    {
        static constexpr shared::meshes::MeshBufferDiscardPolicy discard_policy;

        // Immutable storage cannot be updated (and the buffer
        // does not allow editing once it has been acquired).
        assert(usage != graphics::meshes::MeshBufferUsage::Immutable);

        const auto update = discard_policy.recommend(
            dirty_range.is_all_dirty(),
            dirty_range.first_element() * element_stride,
            dirty_range.element_count() * element_stride,
            static_cast<unsigned>(data.size()),
            usage);

        if (update.discard)
        {
            // Respecifying the entire data store allows the driver to "orphan"
            // the old one instead of waiting for the GPU to finish with it.
            glNamedBufferData(gl_buffer, static_cast<GLsizeiptr>(data.size()), data.data(), mappings::_gl_buffer_usage_from(usage));
            return true;
        }

        if (usage == graphics::meshes::MeshBufferUsage::Transient)
        {
            // Transient data is (supposed to be) written to a range that pending
            // draw calls do not use, so there is no need to synchronize.
            void* mapped_data = glMapNamedBufferRange(gl_buffer, update.offset, update.size, GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT | GL_MAP_UNSYNCHRONIZED_BIT);
            if (!mapped_data)
            {
                LOG_ERROR(u8"The OpenGL buffer object could not be mapped for writing.");
                return false;
            }

            std::memcpy(mapped_data, data.data() + update.offset, update.size);

            if (glUnmapNamedBuffer(gl_buffer) == GL_FALSE)
            {
                LOG_ERROR(u8"The data store of the OpenGL buffer object has become corrupt while it was mapped.");
                return false;
            }

            return true;
        }

        glNamedBufferSubData(gl_buffer, update.offset, update.size, data.data() + update.offset);
        return true;
    }



} // namespace xl7::graphics::impl::opengl::meshes
