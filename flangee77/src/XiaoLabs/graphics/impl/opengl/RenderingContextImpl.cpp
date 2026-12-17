#include "RenderingContextImpl.h"

#include "./RenderingDeviceImpl.h"

#include <algorithm>



namespace xl7::graphics::impl::opengl {



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    RenderingContextImpl::RenderingContextImpl(RenderingDeviceImpl* rendering_device, unsigned index)
        : RenderingContext(rendering_device, index)
    {
    }



    // #############################################################################
    // RenderingContext Implementations
    // #############################################################################

    /**
     * Performs a forced synchronization with the hardware state.
     */
    bool RenderingContextImpl::_synchronize_hardware_state_impl()
    {
        _hardware_states = HardwareStates();

        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, _hardware_states.draw_framebuffer);

        // Invalid values force the viewport and depth range to be set.
        _hardware_states.viewport[2] = -1;
        _hardware_states.depth_range[0] = -1.0f;
        _flush_viewport(get_rendering_device()->get_default_viewport());

        return true;
    }

    /**
     * Begins a scene.
     */
    bool RenderingContextImpl::_begin_scene_impl()
    {
        return true;
    }

    /**
     * Ends a scene that was begun by calling `begin_scene`.
     */
    bool RenderingContextImpl::_end_scene_impl()
    {
        return true;
    }

    /**
     * Clears the currently bound render target(s).
     */
    bool RenderingContextImpl::_clear_impl(const ResolvedTargetStates& resolved_target_states, ClearFlags clear_flags, const Color& color, float depth, unsigned stencil)
    {
        if (!_flush_target_states(resolved_target_states))
            return false;

        const GLuint framebuffer = _hardware_states.draw_framebuffer;

        if ((clear_flags & ClearFlags::ColorBuffer) == ClearFlags::ColorBuffer)
            glClearNamedFramebufferfv(framebuffer, GL_COLOR, 0, color.get_rgba().data());

        const bool clear_depth = (clear_flags & ClearFlags::DepthBuffer) == ClearFlags::DepthBuffer;
        const bool clear_stencil = (clear_flags & ClearFlags::StencilBuffer) == ClearFlags::StencilBuffer;
        const auto stencil_value = static_cast<GLint>(stencil);

        if (clear_depth && clear_stencil)
            glClearNamedFramebufferfi(framebuffer, GL_DEPTH_STENCIL, 0, depth, stencil_value);
        else if (clear_depth)
            glClearNamedFramebufferfv(framebuffer, GL_DEPTH, 0, &depth);
        else if (clear_stencil)
            glClearNamedFramebufferiv(framebuffer, GL_STENCIL, 0, &stencil_value);

        return true;
    }

    /**
     * Draws non-indexed, non-instanced primitives.
     */
    bool RenderingContextImpl::_draw_impl(const ResolvedDrawStates& /*resolved_draw_states*/, unsigned /*primitive_count*/, unsigned /*start_vertex*/)
    {
        // Drawing is not supported yet.
        return false;
    }

    /**
     * Draws indexed, non-instanced primitives.
     */
    bool RenderingContextImpl::_draw_indexed_impl(const ResolvedDrawStates& /*resolved_draw_states*/, unsigned /*primitive_count*/, unsigned /*start_index*/, signed /*base_vertex*/)
    {
        // Drawing is not supported yet.
        return false;
    }



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Transfers the current render target states to the device if necessary.
     */
    bool RenderingContextImpl::_flush_target_states(const ResolvedTargetStates& /*resolved_target_states*/)
    {
        // Only the default framebuffer is supported so far,
        // just like in the other backends.
        const GLuint framebuffer = 0;

        if (framebuffer != _hardware_states.draw_framebuffer)
        {
            glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
            _hardware_states.draw_framebuffer = framebuffer;
        }

        return true;
    }

    /**
     * Transfers the specified viewport to the device if necessary.
     */
    void RenderingContextImpl::_flush_viewport(const Viewport& viewport)
    {
        // The viewport is specified with a top-left origin, whereas OpenGL
        // expects the lower left corner (of the default framebuffer).
        const auto target_height = static_cast<GLint>(get_rendering_device()->get_back_buffer_height());

        const GLint gl_viewport[4] = {
            static_cast<GLint>(viewport.x),
            target_height - static_cast<GLint>(viewport.y + viewport.height),
            static_cast<GLint>(viewport.width),
            static_cast<GLint>(viewport.height),
        };

        if (gl_viewport[0] != _hardware_states.viewport[0] || gl_viewport[1] != _hardware_states.viewport[1] || gl_viewport[2] != _hardware_states.viewport[2] || gl_viewport[3] != _hardware_states.viewport[3])
        {
            glViewport(gl_viewport[0], gl_viewport[1], gl_viewport[2], gl_viewport[3]);
            std::ranges::copy(gl_viewport, _hardware_states.viewport);
        }

        if (viewport.min_z != _hardware_states.depth_range[0] || viewport.max_z != _hardware_states.depth_range[1])
        {
            glDepthRangef(viewport.min_z, viewport.max_z);
            _hardware_states.depth_range[0] = viewport.min_z;
            _hardware_states.depth_range[1] = viewport.max_z;
        }
    }



} // namespace xl7::graphics::impl::opengl
