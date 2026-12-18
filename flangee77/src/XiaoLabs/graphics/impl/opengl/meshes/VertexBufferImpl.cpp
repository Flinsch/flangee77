#include "VertexBufferImpl.h"

#include "./mesh_buffers.h"

#include "../GraphicsSystemImpl.h"
#include "../RenderingDeviceImpl.h"

#include <CoreLabs/logging.h>



namespace xl7::graphics::impl::opengl::meshes {



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    VertexBufferImpl::VertexBufferImpl(const CreateContext& ctx, const graphics::meshes::VertexBufferDesc& desc)
        : VertexBuffer(ctx, desc)
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool VertexBufferImpl::_acquire_impl()
    {
        _gl_buffer = create_gl_mesh_buffer(get_desc().usage, get_data());
        if (!_gl_buffer)
        {
            LOG_ERROR(u8"The OpenGL buffer object for the " + get_qualified_identifier() + u8" could not be created.");
            return false;
        }

        // An immutable buffer already got its data, any other buffer gets it now.
        if (is_immutable())
            return true;

        return _flush_data();
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool VertexBufferImpl::_dispose_impl()
    {
        GraphicsSystem::instance().get_rendering_device_impl<RenderingDeviceImpl>()->_release_gl_vertex_arrays_of_vertex_buffer(get_id());

        if (_gl_buffer)
        {
            glDeleteBuffers(1, &_gl_buffer);
            _gl_buffer = 0;
        }

        return true;
    }

    /**
     * Flushes recent changes made to the local data copy by transferring them
     * "dirty" parts to the hardware and returns true after a successful transfer.
     */
    bool VertexBufferImpl::_flush_data_impl()
    {
        if (!update_gl_mesh_buffer(_gl_buffer, get_desc().usage, get_dirty_state(), get_element_stride(), get_data()))
        {
            LOG_ERROR(u8"The " + get_qualified_identifier() + u8" could not be updated.");
            return false;
        }

        return true;
    }



} // namespace xl7::graphics::impl::opengl::meshes
