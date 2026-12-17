#ifndef XL7_GRAPHICS_IMPL_OPENGL_GL_FUNCTIONS_H
#define XL7_GRAPHICS_IMPL_OPENGL_GL_FUNCTIONS_H

#include "./types.h"

#include <functional>



namespace xl7::graphics::impl::opengl {



    // NOLINTBEGIN(readability-identifier-naming, cppcoreguidelines-avoid-non-const-global-variables): The names follow the OpenGL specification, and the pointers are set at runtime.
#define XL7_GL_FUNCTION(return_type, name, parameters) extern return_type (XL7_GL_APIENTRY* name) parameters;
#include "./functions.inl"
#undef XL7_GL_FUNCTION
    // NOLINTEND(readability-identifier-naming, cppcoreguidelines-avoid-non-const-global-variables)



    /**
     * The function used to resolve the address of an OpenGL function by its name.
     * It returns NULL if the function is not available.
     */
    using GetProcAddressFunction = std::function<void*(const char* name)>;



    /**
     * Loads all OpenGL functions required by this backend, using the given function
     * to resolve their addresses. Requires a current OpenGL context. Returns false
     * (and logs the missing functions) if any of them is not available.
     */
    bool load_gl_functions(const GetProcAddressFunction& get_proc_address);

    /**
     * Resets all OpenGL function pointers to NULL so that they cannot be used
     * after the OpenGL context has been destroyed.
     */
    void unload_gl_functions();



} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_GL_FUNCTIONS_H
