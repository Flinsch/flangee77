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
XL7_GL_FUNCTION(void, glBindBufferBase, (GLenum target, GLuint index, GLuint buffer))

// Vertex arrays
XL7_GL_FUNCTION(void, glCreateVertexArrays, (GLsizei n, GLuint* arrays))
XL7_GL_FUNCTION(void, glDeleteVertexArrays, (GLsizei n, const GLuint* arrays))
XL7_GL_FUNCTION(void, glBindVertexArray, (GLuint array))
XL7_GL_FUNCTION(void, glEnableVertexArrayAttrib, (GLuint vaobj, GLuint index))
XL7_GL_FUNCTION(void, glVertexArrayAttribFormat, (GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset))
XL7_GL_FUNCTION(void, glVertexArrayAttribIFormat, (GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset))
XL7_GL_FUNCTION(void, glVertexArrayAttribBinding, (GLuint vaobj, GLuint attribindex, GLuint bindingindex))
XL7_GL_FUNCTION(void, glVertexArrayBindingDivisor, (GLuint vaobj, GLuint bindingindex, GLuint divisor))
XL7_GL_FUNCTION(void, glVertexArrayVertexBuffer, (GLuint vaobj, GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride))
XL7_GL_FUNCTION(void, glVertexArrayElementBuffer, (GLuint vaobj, GLuint buffer))

// Shader programs and program pipelines
XL7_GL_FUNCTION(GLuint, glCreateShaderProgramv, (GLenum type, GLsizei count, const GLchar* const* strings))
XL7_GL_FUNCTION(void, glDeleteProgram, (GLuint program))
XL7_GL_FUNCTION(void, glGetProgramiv, (GLuint program, GLenum pname, GLint* params))
XL7_GL_FUNCTION(void, glGetProgramInfoLog, (GLuint program, GLsizei buf_size, GLsizei* length, GLchar* info_log))
XL7_GL_FUNCTION(void, glGetProgramInterfaceiv, (GLuint program, GLenum program_interface, GLenum pname, GLint* params))
XL7_GL_FUNCTION(void, glGetProgramResourceiv, (GLuint program, GLenum program_interface, GLuint index, GLsizei prop_count, const GLenum* props, GLsizei count, GLsizei* length, GLint* params))
XL7_GL_FUNCTION(void, glGetProgramResourceName, (GLuint program, GLenum program_interface, GLuint index, GLsizei buf_size, GLsizei* length, GLchar* name))
XL7_GL_FUNCTION(void, glUniformBlockBinding, (GLuint program, GLuint uniform_block_index, GLuint uniform_block_binding))
XL7_GL_FUNCTION(void, glGetUniformiv, (GLuint program, GLint location, GLint* params))
XL7_GL_FUNCTION(void, glProgramUniform1i, (GLuint program, GLint location, GLint v0))
XL7_GL_FUNCTION(void, glCreateProgramPipelines, (GLsizei n, GLuint* pipelines))
XL7_GL_FUNCTION(void, glDeleteProgramPipelines, (GLsizei n, const GLuint* pipelines))
XL7_GL_FUNCTION(void, glBindProgramPipeline, (GLuint pipeline))
XL7_GL_FUNCTION(void, glUseProgramStages, (GLuint pipeline, GLbitfield stages, GLuint program))

// Drawing
XL7_GL_FUNCTION(void, glDrawArrays, (GLenum mode, GLint first, GLsizei count))
XL7_GL_FUNCTION(void, glDrawElementsBaseVertex, (GLenum mode, GLsizei count, GLenum type, const void* indices, GLint basevertex))

// Rasterizer states
XL7_GL_FUNCTION(void, glPolygonMode, (GLenum face, GLenum mode))
XL7_GL_FUNCTION(void, glCullFace, (GLenum mode))
XL7_GL_FUNCTION(void, glFrontFace, (GLenum mode))

// Depth and stencil states
XL7_GL_FUNCTION(void, glDepthMask, (GLboolean flag))
XL7_GL_FUNCTION(void, glDepthFunc, (GLenum func))
XL7_GL_FUNCTION(void, glStencilFuncSeparate, (GLenum face, GLenum func, GLint ref, GLuint mask))
XL7_GL_FUNCTION(void, glStencilOpSeparate, (GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass))
XL7_GL_FUNCTION(void, glStencilMaskSeparate, (GLenum face, GLuint mask))

// Blend states
XL7_GL_FUNCTION(void, glBlendFuncSeparate, (GLenum sfactor_rgb, GLenum dfactor_rgb, GLenum sfactor_alpha, GLenum dfactor_alpha))
XL7_GL_FUNCTION(void, glBlendEquationSeparate, (GLenum mode_rgb, GLenum mode_alpha))
XL7_GL_FUNCTION(void, glBlendColor, (GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha))
XL7_GL_FUNCTION(void, glColorMask, (GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha))

// Samplers
XL7_GL_FUNCTION(void, glCreateSamplers, (GLsizei n, GLuint* samplers))
XL7_GL_FUNCTION(void, glDeleteSamplers, (GLsizei count, const GLuint* samplers))
XL7_GL_FUNCTION(void, glSamplerParameteri, (GLuint sampler, GLenum pname, GLint param))
XL7_GL_FUNCTION(void, glSamplerParameterf, (GLuint sampler, GLenum pname, GLfloat param))
XL7_GL_FUNCTION(void, glSamplerParameterfv, (GLuint sampler, GLenum pname, const GLfloat* param))
XL7_GL_FUNCTION(void, glBindSamplers, (GLuint first, GLsizei count, const GLuint* samplers))

// Textures
XL7_GL_FUNCTION(void, glCreateTextures, (GLenum target, GLsizei n, GLuint* textures))
XL7_GL_FUNCTION(void, glDeleteTextures, (GLsizei n, const GLuint* textures))
XL7_GL_FUNCTION(void, glTextureStorage2D, (GLuint texture, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height))
XL7_GL_FUNCTION(void, glTextureSubImage2D, (GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void* pixels))
XL7_GL_FUNCTION(void, glTextureParameteriv, (GLuint texture, GLenum pname, const GLint* param))
XL7_GL_FUNCTION(void, glInvalidateTexImage, (GLuint texture, GLint level))
XL7_GL_FUNCTION(void, glBindTextures, (GLuint first, GLsizei count, const GLuint* textures))
XL7_GL_FUNCTION(void, glPixelStorei, (GLenum pname, GLint param))

// Debug output
XL7_GL_FUNCTION(void, glDebugMessageCallback, (GLDEBUGPROC callback, const void* user_param))
XL7_GL_FUNCTION(void, glDebugMessageControl, (GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint* ids, GLboolean enabled))
