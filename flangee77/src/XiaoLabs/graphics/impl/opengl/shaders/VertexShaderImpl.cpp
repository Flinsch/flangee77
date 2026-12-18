#include "VertexShaderImpl.h"

#include "./glsl_preprocessor.h"
#include "./shader_programs.h"

#include "../GraphicsSystemImpl.h"
#include "../RenderingDeviceImpl.h"

#include "../../../shaders/FileIncludeHandler.h"

#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>

#include <utility>



namespace xl7::graphics::impl::opengl::shaders {



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    VertexShaderImpl::VertexShaderImpl(const CreateContext& ctx, const graphics::shaders::ShaderDesc& desc)
        : VertexShader(ctx, desc)
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool VertexShaderImpl::_acquire_impl()
    {
        _gl_program = _take_or_create_gl_program(get_bytecode());
        if (!_gl_program)
            return false;

        _vertex_attribute_locations = meshes::query_vertex_attribute_locations(_gl_program);

        return true;
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool VertexShaderImpl::_dispose_impl()
    {
        _release_device_objects(get_id());
        _vertex_attribute_locations.clear();

        _delete_pending_gl_program();
        if (_gl_program)
        {
            glDeleteProgram(_gl_program);
            _gl_program = 0;
        }

        return true;
    }



    // #############################################################################
    // Shader Implementations
    // #############################################################################

    /**
     * (Re)compiles the given high-level shader code and returns the compiled
     * bytecode (or empty data on failure).
     */
    cl7::byte_vector VertexShaderImpl::_compile_impl(cl7::byte_view code_data, const graphics::shaders::CompileOptions& compile_options)
    {
        // OpenGL (4.5) has no portable bytecode, so the "bytecode" is the
        // preprocessed GLSL code, which is compiled when creating the program.
        const cl7::astring entry_point = _cascade_entry_point(compile_options);
        graphics::shaders::FileIncludeHandler include_handler;
        const cl7::u8string glsl_code = preprocess_glsl(cl7::text::codec::to_utf8_unchecked(code_data), u8"", get_type(), entry_point, compile_options, &include_handler);
        return cl7::text::codec::to_bytes(glsl_code);
    }

    /**
     * Performs a "reflection" on the given (compiled) shader bytecode to determine
     * parameter declarations etc.
     */
    graphics::shaders::ReflectionResult VertexShaderImpl::_reflect_impl(cl7::byte_view bytecode)
    {
        _delete_pending_gl_program();
        _pending_gl_program = create_gl_shader_program(get_type(), bytecode);
        return reflect_gl_shader_program(_pending_gl_program, get_type());
    }

    /**
     * Recreates the shader resource after recompiling the high-level code, or
     * whatever is necessary to effectively incorporate the newly compiled bytecode.
     */
    bool VertexShaderImpl::_on_recompile_impl(cl7::byte_view bytecode)
    {
        const GLuint gl_program = _take_or_create_gl_program(bytecode);
        if (!gl_program)
            return false;

        // The uniform blocks and the vertex attribute locations may have changed.
        _release_device_objects(get_id());

        if (_gl_program)
            glDeleteProgram(_gl_program);
        _gl_program = gl_program;

        _vertex_attribute_locations = meshes::query_vertex_attribute_locations(_gl_program);

        return true;
    }



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Returns the program created for the reflection of the given (preprocessed)
     * GLSL code, or creates a new one if there is none.
     */
    GLuint VertexShaderImpl::_take_or_create_gl_program(cl7::byte_view bytecode)
    {
        GLuint gl_program = std::exchange(_pending_gl_program, 0);
        if (!gl_program)
            gl_program = create_gl_shader_program(get_type(), bytecode);

        if (!gl_program)
            LOG_ERROR(u8"The OpenGL shader program for the " + get_qualified_identifier() + u8" could not be created.");

        return gl_program;
    }

    /**
     * Deletes the program created for the reflection, if it has not been taken.
     */
    void VertexShaderImpl::_delete_pending_gl_program()
    {
        if (_pending_gl_program)
        {
            glDeleteProgram(_pending_gl_program);
            _pending_gl_program = 0;
        }
    }

    /**
     * Releases the device objects (uniform buffers, vertex arrays) associated with
     * this shader.
     */
    void VertexShaderImpl::_release_device_objects(resources::ResourceId shader_id)
    {
        auto* rendering_device = GraphicsSystem::instance().get_rendering_device_impl<RenderingDeviceImpl>();
        rendering_device->_release_gl_uniform_buffers(shader_id);
        rendering_device->_release_gl_vertex_arrays_of_vertex_shader(shader_id);
    }



} // namespace xl7::graphics::impl::opengl::shaders
