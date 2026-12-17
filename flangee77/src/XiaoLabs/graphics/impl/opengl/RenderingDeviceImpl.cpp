#include "RenderingDeviceImpl.h"

#include "./GraphicsSystemImpl.h"
#include "./RenderingContextImpl.h"
#include "./ResourceFactoryImpl.h"
#include "./errors.h"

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
    bool RenderingDeviceImpl::_check_texture_format_impl(graphics::textures::Texture::Type /*texture_type*/, PixelFormat /*pixel_format*/, ChannelOrder /*channel_order*/)
    {
        // Textures are not supported yet.
        return false;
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



} // namespace xl7::graphics::impl::opengl
