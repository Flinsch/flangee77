#ifndef XL7_GRAPHICS_IMPL_OPENGL_RENDERINGDEVICEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_RENDERINGDEVICEIMPL_H
#include "../../RenderingDevice.h"

#include "./prerequisites.h"

#include "./platform/IContextImpl.h"
#include "./meshes/vertex_arrays.h"
#include "./shaders/UniformBufferWrapper.h"

#include "../../pipeline/AbstractShaderStage.h"
#include "../../shaders/Shader.h"

#include <CoreLabs/Version.h>

#include <array>
#include <unordered_map>
#include <unordered_set>
#include <vector>



namespace xl7::graphics::impl::opengl {



namespace shaders {
    class VertexShaderImpl;
}



class RenderingDeviceImpl final
    : public RenderingDevice
{
    friend class GraphicsSystemImpl;

public:
    /** The minimum OpenGL (core profile) version required by this backend. */
    static constexpr unsigned REQUIRED_MAJOR_VERSION = 4;
    /** The minimum OpenGL (core profile) version required by this backend. */
    static constexpr unsigned REQUIRED_MINOR_VERSION = 5;



    RenderingDeviceImpl(const RenderingDeviceImpl&) = delete;
    RenderingDeviceImpl& operator=(const RenderingDeviceImpl&) = delete;
    RenderingDeviceImpl(RenderingDeviceImpl&&) = delete;
    RenderingDeviceImpl& operator=(RenderingDeviceImpl&&) = delete;



    /**
     * Returns the version of the OpenGL context actually created.
     */
    const cl7::Version& get_gl_version() const { return _gl_version; }

    /**
     * Indicates whether the specified OpenGL extension is supported.
     */
    bool is_extension_supported(const cl7::astring& extension_name) const { return _extension_names.contains(extension_name); }

    /**
     * Returns the name of the OpenGL program pipeline object, which combines the
     * separable programs of the shader stages.
     */
    GLuint get_gl_program_pipeline() const { return _gl_program_pipeline; }



    // #############################################################################
    // "Public" (Internal) Helpers
    // #############################################################################

    /**
     * The uniform buffers of a shader, indexed by (stage-local) slot.
     */
    using UniformBufferWrappers = std::array<shaders::UniformBufferWrapper*, pipeline::AbstractShaderStage::MAX_CONSTANT_BUFFER_SLOTS>;

    /**
     * Tries to find a suitable OpenGL vertex array object for the specified vertex
     * buffer(s) and vertex shader, and otherwise creates a new one. Returns 0 on
     * failure.
     */
    GLuint _find_or_create_gl_vertex_array(const shared::meshes::VertexBufferBinding& vertex_buffer_binding, const shaders::VertexShaderImpl& vertex_shader);

    /**
     * Releases the lookup entries of the vertex array objects for the specified
     * vertex buffer. The vertex array objects themselves do not depend on specific
     * vertex buffers and are kept.
     */
    void _release_gl_vertex_arrays_of_vertex_buffer(resources::ResourceId vertex_buffer_id);

    /**
     * Releases the lookup entries of the vertex array objects for the specified
     * vertex shader. The vertex array objects themselves can be shared by other
     * vertex shaders and are kept.
     */
    void _release_gl_vertex_arrays_of_vertex_shader(resources::ResourceId vertex_shader_id);

    /**
     * Tries to find uniform buffers for the specified shader, and otherwise
     * creates some.
     */
    const UniformBufferWrappers& _find_or_create_gl_uniform_buffers(const graphics::shaders::Shader& shader);

    /**
     * Releases the uniform buffers associated with the specified shader.
     */
    void _release_gl_uniform_buffers(resources::ResourceId shader_id);



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    RenderingDeviceImpl();
    ~RenderingDeviceImpl() override = default;



private:

    // #############################################################################
    // RenderingDevice Implementations
    // #############################################################################

    /**
     * Initializes the rendering device and determines the capabilities (as far as
     * they can be determined).
     */
    bool _init_impl(Capabilities& capabilities) override;

    /**
     * De-initializes the component.
     */
    bool _shutdown_impl() override;

    /**
     * Creates a new rendering context with the specified index (0: primary context).
     * Returns NULL if the rendering context could not be created.
     */
    RenderingContext* _create_rendering_context_impl(unsigned index) override;

    /**
     * Checks whether the device is lost. If so, true is returned.
     */
    bool _check_device_lost_impl() override;

    /**
     * Tries to reset/reinitialize the device after it has been lost. If the device
     * has been restored to an operational state, true is returned.
     */
    bool _handle_device_lost_impl() override;

    /**
     * Presents the contents of the next buffer in the device's swap chain.
     */
    bool _present_impl() override;

    /**
     * Checks whether the device (generally) supports the specified combination of
     * pixel format and channel order for the specified texture type.
     */
    bool _check_texture_format_impl(graphics::textures::Texture::Type texture_type, PixelFormat pixel_format, ChannelOrder channel_order) override;



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Logs the information about the OpenGL implementation.
     */
    static void _log_implementation_info();

    /**
     * Queries the names of the supported OpenGL extensions.
     */
    void _query_extension_names();

    /**
     * Determines the capabilities of the OpenGL implementation.
     */
    void _determine_capabilities(Capabilities& capabilities) const;

    /**
     * Tries to find a uniform buffer that matches the specified layout, otherwise
     * creates a new one based on said layout.
     */
    shaders::UniformBufferWrapper* _find_or_create_gl_uniform_buffer(const graphics::shaders::ConstantBufferLayout& constant_buffer_layout);

    /**
     * Deletes the OpenGL objects owned by the device (vertex arrays, uniform
     * buffers, program pipeline).
     */
    void _delete_gl_objects();



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The platform-specific OpenGL context.
     */
    std::unique_ptr<platform::IContextImpl> _context_impl;

    /**
     * The version of the OpenGL context actually created.
     */
    cl7::Version _gl_version;

    /**
     * The names of the supported OpenGL extensions.
     */
    std::unordered_set<cl7::astring> _extension_names;

    /**
     * The name of the OpenGL program pipeline object.
     */
    GLuint _gl_program_pipeline = 0;

    /**
     * The vertex array objects by vertex buffer(s) and vertex shader, for quick
     * lookup (not owning).
     */
    std::unordered_map<meshes::VertexArrayBindingKey, GLuint> _gl_vertex_arrays_by_binding;

    /**
     * The vertex array objects by vertex layout and vertex attribute locations
     * (owning).
     */
    std::unordered_map<meshes::VertexArrayLayoutKey, GLuint> _gl_vertex_arrays_by_layout;

    /**
     * The uniform buffers, shared by the shaders.
     */
    std::vector<std::unique_ptr<shaders::UniformBufferWrapper>> _uniform_buffer_registry;

    /**
     * The uniform buffers by shader.
     */
    std::unordered_map<resources::ResourceId, UniformBufferWrappers> _uniform_buffers_by_shader_id;

}; // class RenderingDeviceImpl



} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_RENDERINGDEVICEIMPL_H
