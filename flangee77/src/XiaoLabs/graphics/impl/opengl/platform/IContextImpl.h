#ifndef XL7_GRAPHICS_IMPL_OPENGL_PLATFORM_ICONTEXTIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_PLATFORM_ICONTEXTIMPL_H

#include <CoreLabs/root.h>



namespace xl7::graphics::impl::opengl::platform {



/**
 * The platform-specific part of the OpenGL backend: creating the OpenGL context
 * for a window, presenting, and resolving OpenGL function addresses.
 */
class IContextImpl
{
public:
    struct Desc
    {
        /** The major version of the OpenGL (core profile) context to create. */
        unsigned major_version;
        /** The minor version of the OpenGL (core profile) context to create. */
        unsigned minor_version;
        /** The flag that indicates whether a debug context is requested. */
        bool debug;
    };

    virtual ~IContextImpl() = default;

    /**
     * Creates an OpenGL context for the specified window and makes it current.
     */
    virtual bool create_context(void* window_handle, const Desc& desc) = 0;

    /**
     * Destroys the OpenGL context (if any).
     */
    virtual void destroy_context() = 0;

    /**
     * Presents the contents of the back buffer.
     */
    virtual bool swap_buffers() = 0;

    /**
     * Sets the number of vertical blanks to wait for before presenting (0: no
     * synchronization). Returns false if not supported.
     */
    virtual bool set_swap_interval(int interval) = 0;

    /**
     * Returns the address of the specified OpenGL function, or NULL if it is not
     * available. Requires a current OpenGL context.
     */
    virtual void* get_proc_address(const char* name) const = 0;

}; // class IContextImpl



/**
 * Creates the OpenGL context implementation for the current platform (without
 * creating the actual context yet). Returns NULL if the platform is not
 * supported.
 */
std::unique_ptr<IContextImpl> create_context_impl();



} // namespace xl7::graphics::impl::opengl::platform

#endif // XL7_GRAPHICS_IMPL_OPENGL_PLATFORM_ICONTEXTIMPL_H
