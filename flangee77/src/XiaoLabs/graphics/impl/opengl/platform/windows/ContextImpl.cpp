#include "ContextImpl.h"
#if F77_IS_WINDOWS

#include <CoreLabs/logging.h>
#include <CoreLabs/platform/errors.h>



namespace xl7::graphics::impl::opengl::platform::windows {



namespace {

    // WGL_ARB_create_context, WGL_ARB_create_context_profile
    constexpr int WGL_CONTEXT_MAJOR_VERSION_ARB         = 0x2091;
    constexpr int WGL_CONTEXT_MINOR_VERSION_ARB         = 0x2092;
    constexpr int WGL_CONTEXT_FLAGS_ARB                 = 0x2094;
    constexpr int WGL_CONTEXT_PROFILE_MASK_ARB          = 0x9126;
    constexpr int WGL_CONTEXT_DEBUG_BIT_ARB             = 0x0001;
    constexpr int WGL_CONTEXT_CORE_PROFILE_BIT_ARB      = 0x0001;

} // namespace



    ContextImpl::~ContextImpl()
    {
        destroy_context();
    }



    /**
     * Creates an OpenGL context for the specified window and makes it current.
     */
    bool ContextImpl::create_context(void* window_handle, const Desc& desc)
    {
        if (_hglrc)
        {
            LOG_WARNING(u8"The OpenGL context has already been created.");
            return true;
        }

        _hwnd = static_cast<HWND>(window_handle);
        _hdc = ::GetDC(_hwnd);
        if (!_hdc)
        {
            LOG_ERROR(u8"The device context of the window could not be retrieved.");
            return false;
        }

        if (!_set_pixel_format())
        {
            destroy_context();
            return false;
        }

        // A modern (core profile) context can only be created with an extension
        // function, which in turn can only be resolved with a current context.
        // So create a legacy context first, just to bootstrap the real one.
        HGLRC legacy_hglrc = ::wglCreateContext(_hdc);
        if (!legacy_hglrc)
        {
            LOG_ERROR(cl7::platform::errors::system_result(static_cast<int>(::GetLastError()), u8"::wglCreateContext"));
            destroy_context();
            return false;
        }

        if (!::wglMakeCurrent(_hdc, legacy_hglrc))
        {
            LOG_ERROR(cl7::platform::errors::system_result(static_cast<int>(::GetLastError()), u8"::wglMakeCurrent"));
            ::wglDeleteContext(legacy_hglrc);
            destroy_context();
            return false;
        }

        auto wgl_create_context_attribs_arb = reinterpret_cast<WglCreateContextAttribsArbFunction>(::wglGetProcAddress("wglCreateContextAttribsARB"));

        if (wgl_create_context_attribs_arb)
        {
            const int attrib_list[] = {
                WGL_CONTEXT_MAJOR_VERSION_ARB, static_cast<int>(desc.major_version),
                WGL_CONTEXT_MINOR_VERSION_ARB, static_cast<int>(desc.minor_version),
                WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
                WGL_CONTEXT_FLAGS_ARB, desc.debug ? WGL_CONTEXT_DEBUG_BIT_ARB : 0,
                0,
            };

            _hglrc = wgl_create_context_attribs_arb(_hdc, nullptr, attrib_list);
            if (!_hglrc)
                LOG_ERROR(cl7::platform::errors::system_result(static_cast<int>(::GetLastError()), u8"wglCreateContextAttribsARB"));
        }
        else
        {
            LOG_ERROR(u8"The WGL extension WGL_ARB_create_context is not supported.");
        }

        ::wglMakeCurrent(nullptr, nullptr);
        ::wglDeleteContext(legacy_hglrc);

        if (!_hglrc)
        {
            LOG_ERROR(u8"An OpenGL " + cl7::to_string(desc.major_version) + u8"." + cl7::to_string(desc.minor_version) + u8" core profile context could not be created.");
            destroy_context();
            return false;
        }

        if (!::wglMakeCurrent(_hdc, _hglrc))
        {
            LOG_ERROR(cl7::platform::errors::system_result(static_cast<int>(::GetLastError()), u8"::wglMakeCurrent"));
            destroy_context();
            return false;
        }

        // Extension functions are resolved for the context that is current,
        // so this one has to wait for the actual context.
        _wgl_swap_interval_ext = reinterpret_cast<WglSwapIntervalExtFunction>(::wglGetProcAddress("wglSwapIntervalEXT"));

        _opengl_module = ::GetModuleHandleW(L"opengl32.dll");

        return true;
    }

    /**
     * Destroys the OpenGL context (if any).
     */
    void ContextImpl::destroy_context()
    {
        if (_hglrc)
        {
            ::wglMakeCurrent(nullptr, nullptr);
            ::wglDeleteContext(_hglrc);
            _hglrc = nullptr;
        }

        if (_hdc)
        {
            ::ReleaseDC(_hwnd, _hdc);
            _hdc = nullptr;
        }

        _hwnd = nullptr;
        _opengl_module = nullptr;
        _wgl_swap_interval_ext = nullptr;
    }

    /**
     * Presents the contents of the back buffer.
     */
    bool ContextImpl::swap_buffers()
    {
        if (!::SwapBuffers(_hdc))
        {
            LOG_ERROR(cl7::platform::errors::system_result(static_cast<int>(::GetLastError()), u8"::SwapBuffers"));
            return false;
        }

        return true;
    }

    /**
     * Sets the number of vertical blanks to wait for before presenting (0: no
     * synchronization). Returns false if not supported.
     */
    bool ContextImpl::set_swap_interval(int interval)
    {
        if (!_wgl_swap_interval_ext)
            return false;

        return _wgl_swap_interval_ext(interval) != FALSE;
    }

    /**
     * Returns the address of the specified OpenGL function, or NULL if it is not
     * available. Requires a current OpenGL context.
     */
    void* ContextImpl::get_proc_address(const char* name) const
    {
        PROC proc = ::wglGetProcAddress(name);

        // The functions of OpenGL 1.1 are exported by the OpenGL module itself
        // and are not returned by wglGetProcAddress. Some drivers return one of
        // these small values instead of NULL on failure.
        const auto value = reinterpret_cast<std::intptr_t>(proc);
        if (value == 0 || value == 1 || value == 2 || value == 3 || value == -1)
            proc = _opengl_module ? ::GetProcAddress(_opengl_module, name) : nullptr;

        return reinterpret_cast<void*>(proc);
    }



    /**
     * Sets a pixel format suitable for OpenGL rendering on the device context.
     */
    bool ContextImpl::_set_pixel_format()
    {
        // The default framebuffer only needs 8-bit RGBA color and a 24/8-bit
        // depth/stencil buffer for now, so the classic pixel format selection
        // suffices (sRGB or multisampling would require WGL_ARB_pixel_format).
        PIXELFORMATDESCRIPTOR pfd = {};
        pfd.nSize = sizeof(pfd);
        pfd.nVersion = 1;
        pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32;
        pfd.cAlphaBits = 8;
        pfd.cDepthBits = 24;
        pfd.cStencilBits = 8;
        pfd.iLayerType = PFD_MAIN_PLANE;

        const int pixel_format = ::ChoosePixelFormat(_hdc, &pfd);
        if (pixel_format == 0)
        {
            LOG_ERROR(cl7::platform::errors::system_result(static_cast<int>(::GetLastError()), u8"::ChoosePixelFormat"));
            return false;
        }

        // A window's pixel format can only be set once.
        if (!::SetPixelFormat(_hdc, pixel_format, &pfd))
        {
            LOG_ERROR(cl7::platform::errors::system_result(static_cast<int>(::GetLastError()), u8"::SetPixelFormat"));
            return false;
        }

        return true;
    }



} // namespace xl7::graphics::impl::opengl::platform::windows



namespace xl7::graphics::impl::opengl::platform {

    /**
     * Creates the OpenGL context implementation for the current platform (without
     * creating the actual context yet). Returns NULL if the platform is not
     * supported.
     */
    std::unique_ptr<IContextImpl> create_context_impl()
    {
        return std::make_unique<windows::ContextImpl>();
    }

} // namespace xl7::graphics::impl::opengl::platform

#endif // F77_IS_WINDOWS
