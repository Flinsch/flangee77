#include "RenderingDeviceImpl.h"

#include "./GraphicsSystemImpl.h"
#include "./RenderingContextImpl.h"
#include "./ResourceFactoryImpl.h"
#include "./errors.h"
#include "./mappings.h"
#include "./shaders/VertexShaderImpl.h"

#include <XiaoLabs/MainWindow.h>

#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>

#include <algorithm>



namespace xl7::graphics::impl::opengl {



namespace {

    unsigned _get_gl_unsigned(GLenum pname)
    {
        GLint value = 0;
        glGetIntegerv(pname, &value);
        return value > 0 ? static_cast<unsigned>(value) : 0;
    }

    cl7::u8string _get_gl_string(GLenum name)
    {
        const GLubyte* value = glGetString(name);
        if (!value)
            return {};

        return cl7::text::codec::to_utf8(cl7::astring_view{reinterpret_cast<const char*>(value)});
    }

} // namespace



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    RenderingDeviceImpl::RenderingDeviceImpl()
        : RenderingDevice(std::unique_ptr<IResourceFactory>(ResourceFactoryImpl::Attorney::create()))
    {
    }



    // #############################################################################
    // RenderingDevice Implementations
    // #############################################################################

    /**
     * Initializes the rendering device and determines the capabilities (as far as
     * they can be determined).
     */
    bool RenderingDeviceImpl::_init_impl(Capabilities& capabilities)
    {
        _context_impl = platform::create_context_impl();
        if (!_context_impl)
        {
            LOG_ERROR(u8"OpenGL is not supported on this platform.");
            return false;
        }

        platform::IContextImpl::Desc context_desc{
            .major_version = REQUIRED_MAJOR_VERSION,
            .minor_version = REQUIRED_MINOR_VERSION,
            .debug = false,
        };
#ifdef _DEBUG
        context_desc.debug = true;
#endif

        if (!_context_impl->create_context(MainWindow::instance().get_handle(), context_desc))
        {
            LOG_ERROR(u8"The OpenGL context could not be created.");
            return false;
        }

        if (!load_gl_functions([this](const char* name) { return _context_impl->get_proc_address(name); }))
        {
            LOG_ERROR(u8"The OpenGL functions could not be loaded.");
            return false;
        }

        GLint major_version = 0;
        GLint minor_version = 0;
        glGetIntegerv(GL_MAJOR_VERSION, &major_version);
        glGetIntegerv(GL_MINOR_VERSION, &minor_version);
        _gl_version = {.major = static_cast<unsigned>(major_version), .minor = static_cast<unsigned>(minor_version)};

        _log_implementation_info();
        _query_extension_names();

        if (context_desc.debug)
        {
            GLint context_flags = 0;
            glGetIntegerv(GL_CONTEXT_FLAGS, &context_flags);
            if ((static_cast<GLbitfield>(context_flags) & GL_CONTEXT_FLAG_DEBUG_BIT) != 0)
            {
                // Synchronous output makes the call stack of the callback point
                // to the offending OpenGL call.
                glEnable(GL_DEBUG_OUTPUT);
                glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
                glDebugMessageCallback(errors::debug_message_callback, nullptr);
                glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
            }
            else
            {
                LOG_WARNING(u8"The OpenGL debug output is not available.");
            }
        }

        // Adopt the depth range of Direct3D (and of this framework): [0, 1] in
        // clip space. The origin stays in the lower left corner, which is where
        // the default framebuffer has it, so only the viewport has to be flipped
        // vertically.
        glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);

        const bool vsync_enabled = GraphicsSystem::instance().get_config().video.vsync_enabled;
        if (!_context_impl->set_swap_interval(vsync_enabled ? 1 : 0))
            LOG_WARNING(u8"The swap interval (vertical synchronization) could not be set.");

        if (MainWindow::instance().get_display_mode() == DisplayMode::Fullscreen)
            LOG_WARNING(u8"The exclusive fullscreen mode is not supported by the OpenGL backend. The display mode remains unchanged.");

        _determine_capabilities(capabilities);

        // The separable programs of the shader stages are combined by one program
        // pipeline object that stays bound.
        glCreateProgramPipelines(1, &_gl_program_pipeline);
        if (!_gl_program_pipeline)
        {
            LOG_ERROR(u8"The OpenGL program pipeline object could not be created.");
            return false;
        }
        glBindProgramPipeline(_gl_program_pipeline);

        // Like Direct3D 10 and later, restart strips at the maximum index value.
        glEnable(GL_PRIMITIVE_RESTART_FIXED_INDEX);

        // The rows of the pixel data are tightly packed, without any alignment.
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        return true;
    }

    /**
     * De-initializes the component.
     */
    bool RenderingDeviceImpl::_shutdown_impl()
    {
        _extension_names.clear();

        if (_context_impl)
        {
            _delete_gl_objects();
            _context_impl->destroy_context();
            _context_impl.reset();
        }

        unload_gl_functions();

        return true;
    }

    /**
     * Creates a new rendering context with the specified index (0: primary context).
     * Returns NULL if the rendering context could not be created.
     */
    RenderingContext* RenderingDeviceImpl::_create_rendering_context_impl(unsigned index)
    {
        assert(index == 0);
        if (index == 0)
            return new RenderingContextImpl(this, index);

        LOG_ERROR(u8"OpenGL has no equivalent of deferred contexts.");
        return nullptr;
    }

    /**
     * Checks whether the device is lost. If so, true is returned.
     */
    bool RenderingDeviceImpl::_check_device_lost_impl()
    {
        return false;
    }

    /**
     * Tries to reset/reinitialize the device after it has been lost. If the device
     * has been restored to an operational state, true is returned.
     */
    bool RenderingDeviceImpl::_handle_device_lost_impl()
    {
        return true;
    }

    /**
     * Presents the contents of the next buffer in the device's swap chain.
     */
    bool RenderingDeviceImpl::_present_impl()
    {
        return _context_impl->swap_buffers();
    }

    /**
     * Checks whether the device (generally) supports the specified combination of
     * pixel format and channel order for the specified texture type.
     */
    bool RenderingDeviceImpl::_check_texture_format_impl(graphics::textures::Texture::Type /*texture_type*/, PixelFormat pixel_format, ChannelOrder channel_order)
    {
        // OpenGL (4.5) supports all of its sized internal formats for all texture
        // types, so it only depends on whether the pixel data can be taken as they
        // are.
        return mappings::_gl_pixel_format_from(pixel_format, channel_order).has_value();
    }



    // #############################################################################
    // "Public" (Internal) Helpers
    // #############################################################################

    /**
     * Tries to find a suitable OpenGL vertex array object for the specified vertex
     * buffer(s) and vertex shader, and otherwise creates a new one. Returns 0 on
     * failure.
     */
    GLuint RenderingDeviceImpl::_find_or_create_gl_vertex_array(const shared::meshes::VertexBufferBinding& vertex_buffer_binding, const shaders::VertexShaderImpl& vertex_shader)
    {
        meshes::VertexArrayBindingKey binding_key{.vertex_buffer_binding = vertex_buffer_binding, .vertex_shader_id = vertex_shader.get_id()};

        auto it = _gl_vertex_arrays_by_binding.find(binding_key);
        if (it != _gl_vertex_arrays_by_binding.end())
            return it->second;

        meshes::VertexArrayLayoutKey layout_key{.composed_vertex_layout = shared::meshes::ComposedVertexLayout{vertex_buffer_binding}, .vertex_attribute_locations = vertex_shader.get_vertex_attribute_locations()};

        GLuint vertex_array;
        auto it2 = _gl_vertex_arrays_by_layout.find(layout_key);
        if (it2 != _gl_vertex_arrays_by_layout.end())
        {
            vertex_array = it2->second;
        }
        else
        {
            vertex_array = meshes::create_gl_vertex_array(layout_key.composed_vertex_layout, layout_key.vertex_attribute_locations);
            if (!vertex_array)
                return 0;
            _gl_vertex_arrays_by_layout.emplace(std::move(layout_key), vertex_array);
        }

        _gl_vertex_arrays_by_binding.emplace(std::move(binding_key), vertex_array);
        return vertex_array;
    }

    /**
     * Releases the lookup entries of the vertex array objects for the specified
     * vertex buffer. The vertex array objects themselves do not depend on specific
     * vertex buffers and are kept.
     */
    void RenderingDeviceImpl::_release_gl_vertex_arrays_of_vertex_buffer(resources::ResourceId vertex_buffer_id)
    {
        std::erase_if(_gl_vertex_arrays_by_binding, [vertex_buffer_id](const auto& entry) {
            return entry.first.vertex_buffer_binding.contains(vertex_buffer_id);
        });
    }

    /**
     * Releases the lookup entries of the vertex array objects for the specified
     * vertex shader. The vertex array objects themselves can be shared by other
     * vertex shaders and are kept.
     */
    void RenderingDeviceImpl::_release_gl_vertex_arrays_of_vertex_shader(resources::ResourceId vertex_shader_id)
    {
        std::erase_if(_gl_vertex_arrays_by_binding, [vertex_shader_id](const auto& entry) {
            return entry.first.vertex_shader_id == vertex_shader_id;
        });
    }

    /**
     * Tries to find uniform buffers for the specified shader, and otherwise
     * creates some.
     */
    const RenderingDeviceImpl::UniformBufferWrappers& RenderingDeviceImpl::_find_or_create_gl_uniform_buffers(const graphics::shaders::Shader& shader)
    {
        auto it = _uniform_buffers_by_shader_id.find(shader.get_id());
        if (it != _uniform_buffers_by_shader_id.end())
            return it->second;

        UniformBufferWrappers& uniform_buffer_wrappers = _uniform_buffers_by_shader_id[shader.get_id()];
        uniform_buffer_wrappers.fill(nullptr);

        for (const auto& constant_buffer_declaration : shader.get_reflection_result().constant_buffer_declarations)
        {
            assert(constant_buffer_declaration.index < uniform_buffer_wrappers.size());
            if (constant_buffer_declaration.index >= uniform_buffer_wrappers.size())
                continue;

            shaders::UniformBufferWrapper* uniform_buffer_wrapper = _find_or_create_gl_uniform_buffer(constant_buffer_declaration.layout);
            if (!uniform_buffer_wrapper)
                continue;

            uniform_buffer_wrapper->add_reference();
            uniform_buffer_wrappers[constant_buffer_declaration.index] = uniform_buffer_wrapper;
        } // for each constant buffer declaration

        return uniform_buffer_wrappers;
    }

    /**
     * Releases the uniform buffers associated with the specified shader.
     */
    void RenderingDeviceImpl::_release_gl_uniform_buffers(resources::ResourceId shader_id)
    {
        auto it = _uniform_buffers_by_shader_id.find(shader_id);
        if (it == _uniform_buffers_by_shader_id.end())
            return;

        for (shaders::UniformBufferWrapper* uniform_buffer_wrapper : it->second)
        {
            if (!uniform_buffer_wrapper || uniform_buffer_wrapper->release() > 0)
                continue;

            std::erase_if(_uniform_buffer_registry, [uniform_buffer_wrapper](const auto& entry_ptr) {
                return entry_ptr.get() == uniform_buffer_wrapper;
            });
        }

        _uniform_buffers_by_shader_id.erase(it);
    }



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Logs the information about the OpenGL implementation.
     */
    void RenderingDeviceImpl::_log_implementation_info()
    {
        LOG_TYPE(u8"OpenGL implementation:", cl7::logging::LogType::Caption);
        LOG_TYPE(u8"Vendor\t" + _get_gl_string(GL_VENDOR), cl7::logging::LogType::Item);
        LOG_TYPE(u8"Renderer\t" + _get_gl_string(GL_RENDERER), cl7::logging::LogType::Item);
        LOG_TYPE(u8"Version\t" + _get_gl_string(GL_VERSION), cl7::logging::LogType::Item);
        LOG_TYPE(u8"GLSL version\t" + _get_gl_string(GL_SHADING_LANGUAGE_VERSION), cl7::logging::LogType::Item);
    }

    /**
     * Queries the names of the supported OpenGL extensions.
     */
    void RenderingDeviceImpl::_query_extension_names()
    {
        _extension_names.clear();

        const unsigned extension_count = _get_gl_unsigned(GL_NUM_EXTENSIONS);
        for (unsigned i = 0; i < extension_count; ++i)
        {
            const GLubyte* extension_name = glGetStringi(GL_EXTENSIONS, i);
            if (extension_name)
                _extension_names.emplace(reinterpret_cast<const char*>(extension_name));
        }
    }

    /**
     * Determines the capabilities of the OpenGL implementation.
     */
    void RenderingDeviceImpl::_determine_capabilities(Capabilities& capabilities) const
    {
        capabilities.shaders.language = graphics::shaders::ShadingLanguage::GLSL;

        // Since OpenGL 3.3, the GLSL version matches the OpenGL version.
        capabilities.shaders.max_vertex_shader_profile = {.major = _gl_version.major, .minor = _gl_version.minor};
        capabilities.shaders.max_pixel_shader_profile = {.major = _gl_version.major, .minor = _gl_version.minor};

        capabilities.buffers.max_constant_buffer_size = _get_gl_unsigned(GL_MAX_UNIFORM_BLOCK_SIZE);
        capabilities.buffers.max_vertex_buffer_size = 0x7fffffff;
        capabilities.buffers.max_index_buffer_size = 0x7fffffff;

        capabilities.textures.max_texture_2d_width = _get_gl_unsigned(GL_MAX_TEXTURE_SIZE);
        capabilities.textures.max_texture_2d_height = _get_gl_unsigned(GL_MAX_TEXTURE_SIZE);
        capabilities.textures.max_texture_3d_size = _get_gl_unsigned(GL_MAX_3D_TEXTURE_SIZE);
        capabilities.textures.max_cubemap_size = _get_gl_unsigned(GL_MAX_CUBE_MAP_TEXTURE_SIZE);
        capabilities.textures.max_texture_array_size = _get_gl_unsigned(GL_MAX_ARRAY_TEXTURE_LAYERS);
        // OpenGL (4.5) supports non-power-of-two (NPOT) textures,
        // does not require textures to be square, and does not
        // impose any aspect ratio limits on textures.
        capabilities.textures.texture_2d_pow2_only = false;
        capabilities.textures.texture_3d_pow2_only = false;
        capabilities.textures.cubemap_pow2_only = false;
        capabilities.textures.square_only = false;
        capabilities.textures.max_aspect_ratio = 0;

        // Anisotropic filtering is core since OpenGL 4.6, but it has been widely
        // available as an extension (with the same values) long before.
        capabilities.max_anisotropy = 1;
        if (_gl_version.major > 4 || (_gl_version.major == 4 && _gl_version.minor >= 6) || is_extension_supported("GL_ARB_texture_filter_anisotropic") || is_extension_supported("GL_EXT_texture_filter_anisotropic"))
        {
            GLfloat max_anisotropy = 1.0f;
            glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY, &max_anisotropy);
            capabilities.max_anisotropy = (std::max)(1u, static_cast<unsigned>(max_anisotropy));
        }

        capabilities.max_simultaneous_render_target_count = _get_gl_unsigned(GL_MAX_DRAW_BUFFERS);
        capabilities.max_concurrent_vertex_stream_count = _get_gl_unsigned(GL_MAX_VERTEX_ATTRIB_BINDINGS);

        // Unlike in Direct3D (and in this framework), the texture units and the
        // uniform buffer binding points are shared by all shader stages. The
        // slots of the (two) stages are laid out one after the other, so each
        // stage gets half of the combined bindings at most.
        capabilities.max_constant_buffer_slot_count = (std::min)({
            _get_gl_unsigned(GL_MAX_VERTEX_UNIFORM_BLOCKS),
            _get_gl_unsigned(GL_MAX_FRAGMENT_UNIFORM_BLOCKS),
            _get_gl_unsigned(GL_MAX_UNIFORM_BUFFER_BINDINGS) / 2,
        });
        capabilities.max_texture_sampler_slot_count = (std::min)({
            _get_gl_unsigned(GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS),
            _get_gl_unsigned(GL_MAX_TEXTURE_IMAGE_UNITS),
            _get_gl_unsigned(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS) / 2,
        });

        // OpenGL has no standard query for the amount of video memory.
        if (is_extension_supported("GL_NVX_gpu_memory_info"))
            capabilities.memory.dedicated_video_memory = static_cast<size_t>(_get_gl_unsigned(GL_GPU_MEMORY_INFO_DEDICATED_VIDMEM_NVX)) * 1024;
    }

    /**
     * Tries to find a uniform buffer that matches the specified layout, otherwise
     * creates a new one based on said layout.
     */
    shaders::UniformBufferWrapper* RenderingDeviceImpl::_find_or_create_gl_uniform_buffer(const graphics::shaders::ConstantBufferLayout& constant_buffer_layout)
    {
        for (const auto& entry_ptr : _uniform_buffer_registry)
        {
            if (entry_ptr->matches(constant_buffer_layout))
                return entry_ptr.get();
        }

        auto entry_ptr = std::make_unique<shaders::UniformBufferWrapper>(constant_buffer_layout);
        if (!entry_ptr->get_gl_buffer())
            return nullptr;

        _uniform_buffer_registry.emplace_back(std::move(entry_ptr));
        return _uniform_buffer_registry.back().get();
    }

    /**
     * Deletes the OpenGL objects owned by the device (vertex arrays, uniform
     * buffers, program pipeline).
     */
    void RenderingDeviceImpl::_delete_gl_objects()
    {
        _gl_vertex_arrays_by_binding.clear();
        for (const auto& entry : _gl_vertex_arrays_by_layout)
            glDeleteVertexArrays(1, &entry.second);
        _gl_vertex_arrays_by_layout.clear();

        _uniform_buffers_by_shader_id.clear();
        _uniform_buffer_registry.clear();

        if (_gl_program_pipeline)
        {
            glDeleteProgramPipelines(1, &_gl_program_pipeline);
            _gl_program_pipeline = 0;
        }
    }



} // namespace xl7::graphics::impl::opengl
