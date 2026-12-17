#include "errors.h"

#include <CoreLabs/platform/errors.h>
#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>
#include <CoreLabs/text/format.h>



namespace xl7::graphics::impl::opengl::errors {



namespace {

    cl7::u8string_view _gl_error_name(GLenum error_code)
    {
        switch (error_code)
        {
        case GL_NO_ERROR:                       return u8"GL_NO_ERROR";
        case GL_INVALID_ENUM:                   return u8"GL_INVALID_ENUM";
        case GL_INVALID_VALUE:                  return u8"GL_INVALID_VALUE";
        case GL_INVALID_OPERATION:              return u8"GL_INVALID_OPERATION";
        case GL_STACK_OVERFLOW:                 return u8"GL_STACK_OVERFLOW";
        case GL_STACK_UNDERFLOW:                return u8"GL_STACK_UNDERFLOW";
        case GL_OUT_OF_MEMORY:                  return u8"GL_OUT_OF_MEMORY";
        case GL_INVALID_FRAMEBUFFER_OPERATION:  return u8"GL_INVALID_FRAMEBUFFER_OPERATION";
        case GL_CONTEXT_LOST:                   return u8"GL_CONTEXT_LOST";
        default:                                return u8"unknown error";
        }
    }

    cl7::u8string_view _debug_source_name(GLenum source)
    {
        switch (source)
        {
        case GL_DEBUG_SOURCE_API:               return u8"API";
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:     return u8"window system";
        case GL_DEBUG_SOURCE_SHADER_COMPILER:   return u8"shader compiler";
        case GL_DEBUG_SOURCE_THIRD_PARTY:       return u8"third party";
        case GL_DEBUG_SOURCE_APPLICATION:       return u8"application";
        default:                                return u8"other";
        }
    }

    cl7::u8string_view _debug_type_name(GLenum type)
    {
        switch (type)
        {
        case GL_DEBUG_TYPE_ERROR:               return u8"error";
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: return u8"deprecated behavior";
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  return u8"undefined behavior";
        case GL_DEBUG_TYPE_PORTABILITY:         return u8"portability";
        case GL_DEBUG_TYPE_PERFORMANCE:         return u8"performance";
        case GL_DEBUG_TYPE_MARKER:              return u8"marker";
        case GL_DEBUG_TYPE_PUSH_GROUP:          return u8"push group";
        case GL_DEBUG_TYPE_POP_GROUP:           return u8"pop group";
        default:                                return u8"other";
        }
    }

} // namespace



    cl7::u8string gl_error(GLenum error_code)
    {
        return cl7::u8string{_gl_error_name(error_code)} + u8" (" + cl7::text::format::to_hex<cl7::u8string>(error_code, {.with_prefix = true, .zero_pad_width = 4}) + u8")";
    }

    cl7::u8string gl_error(GLenum error_code, cl7::u8string_view context)
    {
        return cl7::platform::errors::with_context(gl_error(error_code), context);
    }

    /**
     * Receives the messages of the OpenGL debug output and forwards them to the
     * log, depending on their severity.
     */
    void XL7_GL_APIENTRY debug_message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* /*user_param*/)
    {
        const std::string_view message_view = length >= 0 ? std::string_view{message, static_cast<size_t>(length)} : std::string_view{message};

        const cl7::u8string text =
            u8"OpenGL (" + cl7::u8string{_debug_source_name(source)} + u8", " + cl7::u8string{_debug_type_name(type)} + u8", " + cl7::to_string(id) + u8"): " +
            cl7::u8string{cl7::text::codec::reinterpret_utf8(message_view)};

        if (type == GL_DEBUG_TYPE_ERROR || severity == GL_DEBUG_SEVERITY_HIGH)
            LOG_ERROR(text);
        else if (severity == GL_DEBUG_SEVERITY_MEDIUM)
            LOG_WARNING(text);
        else if (severity == GL_DEBUG_SEVERITY_LOW)
            LOG_INFO(text);
        else
            LOG(text);
    }



} // namespace xl7::graphics::impl::opengl::errors
