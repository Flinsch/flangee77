#ifndef XL7_GRAPHICS_IMPL_OPENGL_ERRORS_H
#define XL7_GRAPHICS_IMPL_OPENGL_ERRORS_H

#include "./prerequisites.h"

#include <CoreLabs/string.h>



namespace xl7::graphics::impl::opengl::errors {



    cl7::u8string gl_error(GLenum error_code);
    cl7::u8string gl_error(GLenum error_code, cl7::u8string_view context);

    /**
     * Receives the messages of the OpenGL debug output and forwards them to the
     * log, depending on their severity.
     */
    void XL7_GL_APIENTRY debug_message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* user_param);



} // namespace xl7::graphics::impl::opengl::errors

#endif // XL7_GRAPHICS_IMPL_OPENGL_ERRORS_H
