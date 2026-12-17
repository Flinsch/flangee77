#ifndef XL7_GRAPHICS_IMPL_OPENGL_RENDERINGCONTEXTIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_RENDERINGCONTEXTIMPL_H
#include "../../RenderingContext.h"

#include "./prerequisites.h"

#include "./RenderingDeviceImpl.h"

#include <vector>



namespace xl7::graphics::impl::opengl {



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

        GLuint vertex_array = 0;

        GLuint vs_program = 0;
        GLuint ps_program = 0;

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

    /**
     * Transfers the current draw states to the device if necessary.
     */
    bool _flush_draw_states(const ResolvedDrawStates& resolved_draw_states);

    /**
     * Transfers the current shader programs to the program pipeline if necessary.
     */
    void _flush_shader_programs(GLuint vs_program, GLuint ps_program);

    /**
     * Binds the vertex array object for the current vertex buffer(s) and vertex
     * shader and assigns the vertex and index buffers.
     */
    bool _flush_vertex_array(const ResolvedDrawStates& resolved_draw_states, const shaders::VertexShaderImpl& vertex_shader);

    /**
     * Updates the uniform buffers of both shader stages with the data of the
     * current constant buffers and binds them.
     */
    void _flush_uniform_buffers(const ResolvedDrawStates& resolved_draw_states);

    /**
     * Updates the uniform buffers of the indirectly/implicitly specified shader
     * with the data of the current constant buffers and returns them, indexed by
     * (stage-local) slot.
     */
    RenderingDeviceImpl::UniformBufferWrappers _prepare_uniform_buffers(const ResolvedAbstractShaderStates& resolved_shader_states);

    /**
     * Binds the given uniform buffers of the specified shader stage.
     */
    static void _bind_uniform_buffers(const RenderingDeviceImpl::UniformBufferWrappers& uniform_buffer_wrappers, graphics::shaders::Shader::Type shader_type);



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The states currently set on the device, to avoid redundant state changes.
     */
    HardwareStates _hardware_states;

    /**
     * The uniform buffers updated for the current draw call, to flush each of
     * them only once (kept as a member to avoid reallocations).
     */
    std::vector<shaders::UniformBufferWrapper*> _temp_uniform_buffer_wrappers;

}; // class RenderingContextImpl



} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_RENDERINGCONTEXTIMPL_H
