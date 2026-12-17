// The list of OpenGL functions loaded by this backend, as X-macro entries of the
// form XL7_GL_FUNCTION(return type, name, parameter list). It is included more
// than once, with different definitions of the macro, and therefore has no
// include guard. All of the functions are required (OpenGL 4.5 core profile).

// Errors and queries
XL7_GL_FUNCTION(GLenum, glGetError, (void))
XL7_GL_FUNCTION(const GLubyte*, glGetString, (GLenum name))
XL7_GL_FUNCTION(const GLubyte*, glGetStringi, (GLenum name, GLuint index))
XL7_GL_FUNCTION(void, glGetIntegerv, (GLenum pname, GLint* data))
XL7_GL_FUNCTION(void, glGetFloatv, (GLenum pname, GLfloat* data))

// Capabilities
XL7_GL_FUNCTION(void, glEnable, (GLenum cap))
XL7_GL_FUNCTION(void, glDisable, (GLenum cap))

// Viewport and clipping
XL7_GL_FUNCTION(void, glViewport, (GLint x, GLint y, GLsizei width, GLsizei height))
XL7_GL_FUNCTION(void, glDepthRangef, (GLfloat n, GLfloat f))
XL7_GL_FUNCTION(void, glClipControl, (GLenum origin, GLenum depth))

// Framebuffers
XL7_GL_FUNCTION(void, glBindFramebuffer, (GLenum target, GLuint framebuffer))
XL7_GL_FUNCTION(void, glClearNamedFramebufferiv, (GLuint framebuffer, GLenum buffer, GLint drawbuffer, const GLint* value))
XL7_GL_FUNCTION(void, glClearNamedFramebufferfv, (GLuint framebuffer, GLenum buffer, GLint drawbuffer, const GLfloat* value))
XL7_GL_FUNCTION(void, glClearNamedFramebufferfi, (GLuint framebuffer, GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil))

// Buffers
XL7_GL_FUNCTION(void, glCreateBuffers, (GLsizei n, GLuint* buffers))
XL7_GL_FUNCTION(void, glDeleteBuffers, (GLsizei n, const GLuint* buffers))
XL7_GL_FUNCTION(void, glNamedBufferStorage, (GLuint buffer, GLsizeiptr size, const void* data, GLbitfield flags))
XL7_GL_FUNCTION(void, glNamedBufferData, (GLuint buffer, GLsizeiptr size, const void* data, GLenum usage))
XL7_GL_FUNCTION(void, glNamedBufferSubData, (GLuint buffer, GLintptr offset, GLsizeiptr size, const void* data))
XL7_GL_FUNCTION(void*, glMapNamedBufferRange, (GLuint buffer, GLintptr offset, GLsizeiptr length, GLbitfield access))
XL7_GL_FUNCTION(GLboolean, glUnmapNamedBuffer, (GLuint buffer))

// Debug output
XL7_GL_FUNCTION(void, glDebugMessageCallback, (GLDEBUGPROC callback, const void* user_param))
XL7_GL_FUNCTION(void, glDebugMessageControl, (GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint* ids, GLboolean enabled))
