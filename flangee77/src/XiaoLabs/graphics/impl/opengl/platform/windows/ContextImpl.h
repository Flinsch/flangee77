#ifndef XL7_GRAPHICS_IMPL_OPENGL_PLATFORM_WINDOWS_CONTEXTIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_PLATFORM_WINDOWS_CONTEXTIMPL_H
#include "../IContextImpl.h"
#if F77_IS_WINDOWS

#include <windows.h>



namespace xl7::graphics::impl::opengl::platform::windows {



class ContextImpl final
    : public IContextImpl
{
public:
    ContextImpl() = default;

    ContextImpl(const ContextImpl&) = delete;
    ContextImpl& operator=(const ContextImpl&) = delete;
    ContextImpl(ContextImpl&&) = delete;
    ContextImpl& operator=(ContextImpl&&) = delete;

    ~ContextImpl() override;

    /**
     * Creates an OpenGL context for the specified window and makes it current.
     */
    bool create_context(void* window_handle, const Desc& desc) override;

    /**
     * Destroys the OpenGL context (if any).
     */
    void destroy_context() override;

    /**
     * Presents the contents of the back buffer.
     */
    bool swap_buffers() override;

    /**
     * Sets the number of vertical blanks to wait for before presenting (0: no
     * synchronization). Returns false if not supported.
     */
    bool set_swap_interval(int interval) override;

    /**
     * Returns the address of the specified OpenGL function, or NULL if it is not
     * available. Requires a current OpenGL context.
     */
    void* get_proc_address(const char* name) const override;

private:
    using WglCreateContextAttribsArbFunction = HGLRC (WINAPI*)(HDC hdc, HGLRC share_context, const int* attrib_list);
    using WglSwapIntervalExtFunction = BOOL (WINAPI*)(int interval);

    /**
     * Sets a pixel format suitable for OpenGL rendering on the device context.
     */
    bool _set_pixel_format();

    /** The handle of the window. */
    HWND _hwnd = nullptr;
    /** The handle of the window's device context. */
    HDC _hdc = nullptr;
    /** The handle of the OpenGL rendering context. */
    HGLRC _hglrc = nullptr;
    /** The handle of the OpenGL module, to resolve the functions of OpenGL 1.1. */
    HMODULE _opengl_module = nullptr;

    /** The function to set the swap interval (WGL_EXT_swap_control), if available. */
    WglSwapIntervalExtFunction _wgl_swap_interval_ext = nullptr;

}; // class ContextImpl



} // namespace xl7::graphics::impl::opengl::platform::windows

#endif // F77_IS_WINDOWS
#endif // XL7_GRAPHICS_IMPL_OPENGL_PLATFORM_WINDOWS_CONTEXTIMPL_H
