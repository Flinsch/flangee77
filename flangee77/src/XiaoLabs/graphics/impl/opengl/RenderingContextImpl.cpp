#include "RenderingContextImpl.h"

#include "./mappings.h"
#include "./meshes/IndexBufferImpl.h"
#include "./meshes/VertexBufferImpl.h"
#include "./shaders/PixelShaderImpl.h"
#include "./shaders/VertexShaderImpl.h"
#include "./shaders/shader_programs.h"

#include "../../meshes/MeshUtil.h"

#include <CoreLabs/logging.h>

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

        const GLuint program_pipeline = get_rendering_device_impl<RenderingDeviceImpl>()->get_gl_program_pipeline();
        glBindProgramPipeline(program_pipeline);
        glUseProgramStages(program_pipeline, GL_VERTEX_SHADER_BIT | GL_FRAGMENT_SHADER_BIT, 0);

        glBindVertexArray(_hardware_states.vertex_array);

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
    bool RenderingContextImpl::_draw_impl(const ResolvedDrawStates& resolved_draw_states, unsigned primitive_count, unsigned start_vertex)
    {
        if (!_flush_draw_states(resolved_draw_states))
            return false;

        const unsigned vertex_count = graphics::meshes::MeshUtil::calculate_vertex_index_count(resolved_draw_states.topology, primitive_count);

        glDrawArrays(mappings::_gl_primitive_mode_from(resolved_draw_states.topology), static_cast<GLint>(start_vertex), static_cast<GLsizei>(vertex_count));

        return true;
    }

    /**
     * Draws indexed, non-instanced primitives.
     */
    bool RenderingContextImpl::_draw_indexed_impl(const ResolvedDrawStates& resolved_draw_states, unsigned primitive_count, unsigned start_index, signed base_vertex)
    {
        const auto* index_buffer = static_cast<const meshes::IndexBufferImpl*>(resolved_draw_states.index_buffer); // NOLINT(*-pro-type-static-cast-downcast)
        if (!index_buffer)
        {
            LOG_ERROR(u8"No index buffer set for indexed drawing.");
            return false;
        }

        if (!_flush_draw_states(resolved_draw_states))
            return false;

        const unsigned index_count = graphics::meshes::MeshUtil::calculate_vertex_index_count(resolved_draw_states.topology, primitive_count);
        // The "pointer" is the byte offset into the bound index buffer.
        const auto offset = static_cast<std::uintptr_t>(start_index) * index_buffer->get_element_stride();

        glDrawElementsBaseVertex(mappings::_gl_primitive_mode_from(resolved_draw_states.topology), static_cast<GLsizei>(index_count), index_buffer->get_gl_index_type(), reinterpret_cast<const void*>(offset), base_vertex); // NOLINT(*-pro-type-reinterpret-cast, performance-no-int-to-ptr)

        return true;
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

    /**
     * Transfers the current draw states to the device if necessary.
     */
    bool RenderingContextImpl::_flush_draw_states(const ResolvedDrawStates& resolved_draw_states)
    {
        if (!_flush_target_states(resolved_draw_states))
            return false;

        const auto* vertex_shader = static_cast<const shaders::VertexShaderImpl*>(resolved_draw_states.vs.shader); // NOLINT(*-pro-type-static-cast-downcast)
        const auto* pixel_shader = static_cast<const shaders::PixelShaderImpl*>(resolved_draw_states.ps.shader); // NOLINT(*-pro-type-static-cast-downcast)
        if (!vertex_shader || !vertex_shader->get_gl_program())
        {
            LOG_ERROR(u8"No (usable) vertex shader set.");
            return false;
        }

        _flush_shader_programs(vertex_shader->get_gl_program(), pixel_shader ? pixel_shader->get_gl_program() : 0);

        if (!_flush_vertex_array(resolved_draw_states, *vertex_shader))
            return false;

        _flush_uniform_buffers(resolved_draw_states);

        _flush_viewport(resolved_draw_states.viewport);

        return true;
    }

    /**
     * Transfers the current shader programs to the program pipeline if necessary.
     */
    void RenderingContextImpl::_flush_shader_programs(GLuint vs_program, GLuint ps_program)
    {
        const GLuint program_pipeline = get_rendering_device_impl<RenderingDeviceImpl>()->get_gl_program_pipeline();

        if (vs_program != _hardware_states.vs_program)
        {
            glUseProgramStages(program_pipeline, GL_VERTEX_SHADER_BIT, vs_program);
            _hardware_states.vs_program = vs_program;
        }

        if (ps_program != _hardware_states.ps_program)
        {
            glUseProgramStages(program_pipeline, GL_FRAGMENT_SHADER_BIT, ps_program);
            _hardware_states.ps_program = ps_program;
        }
    }

    /**
     * Binds the vertex array object for the current vertex buffer(s) and vertex
     * shader and assigns the vertex and index buffers.
     */
    bool RenderingContextImpl::_flush_vertex_array(const ResolvedDrawStates& resolved_draw_states, const shaders::VertexShaderImpl& vertex_shader)
    {
        shared::meshes::VertexBufferBinding vertex_buffer_binding;

        const unsigned max_vertex_stream_count = get_rendering_device()->get_capabilities().max_concurrent_vertex_stream_count;
        for (unsigned stream_index = 0; stream_index < max_vertex_stream_count; ++stream_index)
        {
            const auto* vertex_buffer = resolved_draw_states.vertex_buffers[stream_index];
            if (vertex_buffer)
            {
                vertex_buffer_binding.stream_count = stream_index + 1;
                vertex_buffer_binding.vertex_buffer_ids[stream_index] = vertex_buffer->get_id();
            }
            else
            {
                vertex_buffer_binding.vertex_buffer_ids[stream_index].invalidate();
            }
        } // for each vertex stream

        const GLuint vertex_array = get_rendering_device_impl<RenderingDeviceImpl>()->_find_or_create_gl_vertex_array(vertex_buffer_binding, vertex_shader);
        if (!vertex_array)
            return false;

        if (vertex_array != _hardware_states.vertex_array)
        {
            glBindVertexArray(vertex_array);
            _hardware_states.vertex_array = vertex_array;
        }

        // A vertex array object is shared by all vertex buffers of the same
        // layout, so the buffers are (re)assigned for each draw call.
        for (unsigned stream_index = 0; stream_index < vertex_buffer_binding.stream_count; ++stream_index)
        {
            const auto* vertex_buffer = static_cast<const meshes::VertexBufferImpl*>(resolved_draw_states.vertex_buffers[stream_index]); // NOLINT(*-pro-type-static-cast-downcast)
            if (vertex_buffer)
                glVertexArrayVertexBuffer(vertex_array, stream_index, vertex_buffer->get_gl_buffer(), 0, static_cast<GLsizei>(vertex_buffer->get_element_stride()));
            else
                glVertexArrayVertexBuffer(vertex_array, stream_index, 0, 0, 0);
        } // for each vertex stream

        const auto* index_buffer = static_cast<const meshes::IndexBufferImpl*>(resolved_draw_states.index_buffer); // NOLINT(*-pro-type-static-cast-downcast)
        glVertexArrayElementBuffer(vertex_array, index_buffer ? index_buffer->get_gl_buffer() : 0);

        return true;
    }

    /**
     * Updates the uniform buffers of both shader stages with the data of the
     * current constant buffers and binds them.
     */
    void RenderingContextImpl::_flush_uniform_buffers(const ResolvedDrawStates& resolved_draw_states)
    {
        _temp_uniform_buffer_wrappers.clear();

        const auto vs_uniform_buffer_wrappers = _prepare_uniform_buffers(resolved_draw_states.vs);
        const auto ps_uniform_buffer_wrappers = _prepare_uniform_buffers(resolved_draw_states.ps);

        for (shaders::UniformBufferWrapper* uniform_buffer_wrapper : _temp_uniform_buffer_wrappers)
            uniform_buffer_wrapper->flush();

        _bind_uniform_buffers(vs_uniform_buffer_wrappers, graphics::shaders::Shader::Type::VertexShader);
        _bind_uniform_buffers(ps_uniform_buffer_wrappers, graphics::shaders::Shader::Type::PixelShader);
    }

    /**
     * Updates the uniform buffers of the indirectly/implicitly specified shader
     * with the data of the current constant buffers and returns them, indexed by
     * (stage-local) slot.
     */
    RenderingDeviceImpl::UniformBufferWrappers RenderingContextImpl::_prepare_uniform_buffers(const ResolvedAbstractShaderStates& resolved_shader_states)
    {
        RenderingDeviceImpl::UniformBufferWrappers prepared_uniform_buffer_wrappers{};
        if (!resolved_shader_states.abstract_shader)
            return prepared_uniform_buffer_wrappers;

        const auto& uniform_buffer_wrappers = get_rendering_device_impl<RenderingDeviceImpl>()->_find_or_create_gl_uniform_buffers(*resolved_shader_states.abstract_shader);

        for (unsigned mapping_index = 0; mapping_index < resolved_shader_states.constant_buffer_count; ++mapping_index)
        {
            const auto* constant_buffer = resolved_shader_states.constant_buffers[mapping_index];
            if (!constant_buffer)
                continue;
            const auto* constant_buffer_mapping = resolved_shader_states.constant_buffer_mappings[mapping_index];
            assert(constant_buffer_mapping);

            for (const auto& constant_mapping : constant_buffer_mapping->constant_mappings)
            {
                assert(constant_mapping.slot_index < uniform_buffer_wrappers.size());
                if (constant_mapping.slot_index >= uniform_buffer_wrappers.size())
                    continue;

                shaders::UniformBufferWrapper* uniform_buffer_wrapper = uniform_buffer_wrappers[constant_mapping.slot_index];
                if (!uniform_buffer_wrapper)
                    continue;

                if (std::ranges::find(_temp_uniform_buffer_wrappers, uniform_buffer_wrapper) == _temp_uniform_buffer_wrappers.end())
                    _temp_uniform_buffer_wrappers.push_back(uniform_buffer_wrapper);

                uniform_buffer_wrapper->update(constant_buffer->get_data(), constant_mapping);

                prepared_uniform_buffer_wrappers[constant_mapping.slot_index] = uniform_buffer_wrapper;
            } // for each constant mapping
        } // for each constant buffer (mapping)

        return prepared_uniform_buffer_wrappers;
    }

    /**
     * Binds the given uniform buffers of the specified shader stage.
     */
    void RenderingContextImpl::_bind_uniform_buffers(const RenderingDeviceImpl::UniformBufferWrappers& uniform_buffer_wrappers, graphics::shaders::Shader::Type shader_type)
    {
        // Uniform buffers can be deleted (and their names reused) at any time, so
        // they are bound for each draw call instead of being tracked.
        const unsigned binding_offset = shaders::get_binding_offsets(shader_type).uniform_buffer;

        for (unsigned slot_index = 0; slot_index < uniform_buffer_wrappers.size(); ++slot_index)
        {
            if (uniform_buffer_wrappers[slot_index])
                glBindBufferBase(GL_UNIFORM_BUFFER, binding_offset + slot_index, uniform_buffer_wrappers[slot_index]->get_gl_buffer());
        }
    }



} // namespace xl7::graphics::impl::opengl
