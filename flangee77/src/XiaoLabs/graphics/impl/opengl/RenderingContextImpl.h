#ifndef XL7_GRAPHICS_IMPL_OPENGL_RENDERINGCONTEXTIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_RENDERINGCONTEXTIMPL_H
#include "../../RenderingContext.h"

#include "./prerequisites.h"



namespace xl7::graphics::impl::opengl {



class RenderingDeviceImpl;



class RenderingContextImpl final
    : public RenderingContext
{
    friend class RenderingDeviceImpl;

public:
    RenderingContextImpl() = delete;

    RenderingContextImpl(const RenderingContextImpl&) = delete;
    RenderingContextImpl& operator=(const RenderingContextImpl&) = delete;
    RenderingContextImpl(RenderingContextImpl&&) = delete;
    RenderingContextImpl& operator=(RenderingContextImpl&&) = delete;



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    RenderingContextImpl(RenderingDeviceImpl* rendering_device, unsigned index);
    ~RenderingContextImpl() override = default;



private:

    struct HardwareStates
    {
        GLuint draw_framebuffer = 0;

        GLint viewport[4] = {};
        GLfloat depth_range[2] = {0.0f, 1.0f};

        HardwareStates() = default;
    };



    // #############################################################################
    // RenderingContext Implementations
    // #############################################################################

    /**
     * Performs a forced synchronization with the hardware state.
     */
    bool _synchronize_hardware_state_impl() override;

    /**
     * Begins a scene.
     */
    bool _begin_scene_impl() override;

    /**
     * Ends a scene that was begun by calling `begin_scene`.
     */
    bool _end_scene_impl() override;

    /**
     * Clears the currently bound render target(s).
     */
    bool _clear_impl(const ResolvedTargetStates& resolved_target_states, ClearFlags clear_flags, const Color& color, float depth, unsigned stencil) override;

    /**
     * Draws non-indexed, non-instanced primitives.
     */
    bool _draw_impl(const ResolvedDrawStates& resolved_draw_states, unsigned primitive_count, unsigned start_vertex) override;

    /**
     * Draws indexed, non-instanced primitives.
     */
    bool _draw_indexed_impl(const ResolvedDrawStates& resolved_draw_states, unsigned primitive_count, unsigned start_index, signed base_vertex) override;



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Transfers the current render target states to the device if necessary.
     */
    bool _flush_target_states(const ResolvedTargetStates& resolved_target_states);

    /**
     * Transfers the specified viewport to the device if necessary.
     */
    void _flush_viewport(const Viewport& viewport);



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The states currently set on the device, to avoid redundant state changes.
     */
    HardwareStates _hardware_states;

}; // class RenderingContextImpl



} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_RENDERINGCONTEXTIMPL_H
