#ifndef XL7_GRAPHICS_IMPL_OPENGL_GL_TYPES_H
#define XL7_GRAPHICS_IMPL_OPENGL_GL_TYPES_H

#include <CoreLabs/root.h>

#include <cstddef>



// The calling convention of the OpenGL API functions.
// It only differs from the default on 32-bit Windows.
#if F77_IS_WINDOWS && F77_IS_32BIT
#define XL7_GL_APIENTRY __stdcall
#else
#define XL7_GL_APIENTRY
#endif



namespace xl7::graphics::impl::opengl {



    // NOLINTBEGIN(readability-identifier-naming): The names follow the OpenGL specification.

    using GLenum        = unsigned int;
    using GLboolean     = unsigned char;
    using GLbitfield    = unsigned int;
    using GLbyte        = signed char;
    using GLubyte       = unsigned char;
    using GLshort       = short;
    using GLushort      = unsigned short;
    using GLint         = int;
    using GLuint        = unsigned int;
    using GLsizei       = int;
    using GLfloat       = float;
    using GLdouble      = double;
    using GLchar        = char;
    using GLintptr      = std::intptr_t;
    using GLsizeiptr    = std::ptrdiff_t;
    using GLint64       = std::int64_t;
    using GLuint64      = std::uint64_t;

    using GLDEBUGPROC = void (XL7_GL_APIENTRY*)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* user_param);

    // NOLINTEND(readability-identifier-naming)



} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_GL_TYPES_H
