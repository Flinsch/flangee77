#include "functions.h"

#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>



namespace xl7::graphics::impl::opengl {



    // NOLINTBEGIN(readability-identifier-naming, cppcoreguidelines-avoid-non-const-global-variables): The names follow the OpenGL specification, and the pointers are set at runtime.
#define XL7_GL_FUNCTION(return_type, name, parameters) return_type (XL7_GL_APIENTRY* name) parameters = nullptr;
#include "./functions.inl"
#undef XL7_GL_FUNCTION
    // NOLINTEND(readability-identifier-naming, cppcoreguidelines-avoid-non-const-global-variables)



    /**
     * Loads all OpenGL functions required by this backend, using the given function
     * to resolve their addresses. Requires a current OpenGL context. Returns false
     * (and logs the missing functions) if any of them is not available.
     */
    bool load_gl_functions(const GetProcAddressFunction& get_proc_address)
    {
        bool all_loaded = true;

        auto load = [&get_proc_address, &all_loaded]<typename TFunction>(TFunction& function, const char* name) {
            function = reinterpret_cast<TFunction>(get_proc_address(name));
            if (!function)
            {
                LOG_ERROR(u8"The OpenGL function " + cl7::u8string(cl7::text::codec::reinterpret_utf8(std::string_view{name})) + u8" is not available.");
                all_loaded = false;
            }
        };

#define XL7_GL_FUNCTION(return_type, name, parameters) load(name, #name);
#include "./functions.inl"
#undef XL7_GL_FUNCTION

        return all_loaded;
    }

    /**
     * Resets all OpenGL function pointers to NULL so that they cannot be used
     * after the OpenGL context has been destroyed.
     */
    void unload_gl_functions()
    {
#define XL7_GL_FUNCTION(return_type, name, parameters) name = nullptr;
#include "./functions.inl"
#undef XL7_GL_FUNCTION
    }



} // namespace xl7::graphics::impl::opengl
