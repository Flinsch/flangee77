#ifndef XL7_GRAPHICS_IMPL_OPENGL_RENDERINGDEVICEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_RENDERINGDEVICEIMPL_H
#include "../../RenderingDevice.h"

#include "./prerequisites.h"

#include "./platform/IContextImpl.h"

#include <CoreLabs/Version.h>

#include <unordered_set>



namespace xl7::graphics::impl::opengl {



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

}; // class RenderingDeviceImpl



} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_RENDERINGDEVICEIMPL_H
