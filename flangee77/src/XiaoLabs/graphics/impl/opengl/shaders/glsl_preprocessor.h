#ifndef XL7_GRAPHICS_IMPL_OPENGL_SHADERS_GLSLPREPROCESSOR_H
#define XL7_GRAPHICS_IMPL_OPENGL_SHADERS_GLSLPREPROCESSOR_H

#include "../../../shaders/Shader.h"
#include "../../../shaders/CompileOptions.h"
#include "../../../shaders/IncludeHandler.h"



namespace xl7::graphics::impl::opengl::shaders {



    /**
     * Prepares the given GLSL source code for compilation, since GLSL itself knows
     * neither include files nor externally defined macros. The `#version` directive
     * stays the very first line (`#version 450 core` is added if there is none). It
     * is followed by the definitions of the stage macro (`XL7_VERTEX_SHADER` or
     * `XL7_PIXEL_SHADER`), of the entry point as `main`, and of the given macros.
     * Any `#include "..."` directive is replaced by the content of the file, which
     * is searched for relative to the including file (or the specified include
     * path), then in the include directories of the compile options, and finally
     * in the include root of the include handler. `#line` directives preserve the
     * line numbers in compiler messages: source string 0 is the given code, the
     * included files are numbered in the order of their inclusion.
     * Returns an empty string on failure.
     */
    cl7::u8string preprocess_glsl(cl7::u8string_view source_code, const cl7::u8string& include_path, graphics::shaders::Shader::Type shader_type, const cl7::astring& entry_point, const graphics::shaders::CompileOptions& compile_options, graphics::shaders::IncludeHandler* include_handler);



} // namespace xl7::graphics::impl::opengl::shaders

#endif // XL7_GRAPHICS_IMPL_OPENGL_SHADERS_GLSLPREPROCESSOR_H
