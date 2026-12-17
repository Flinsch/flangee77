#ifndef XL7_GRAPHICS_IMPL_OPENGL_SHADERS_SHADERPROGRAMS_H
#define XL7_GRAPHICS_IMPL_OPENGL_SHADERS_SHADERPROGRAMS_H

#include "../../../shaders/Shader.h"
#include "../../../shaders/ReflectionResult.h"

#include "../prerequisites.h"

#include <CoreLabs/byte_view.h>



namespace xl7::graphics::impl::opengl::shaders {



/**
 * The offsets added to the (stage-local) slots of a shader stage to get the
 * actual OpenGL binding points. Unlike in Direct3D (and in this framework), the
 * uniform buffer binding points and the texture units are shared by all shader
 * stages, so the slots of the pixel shader stage are laid out after those of
 * the vertex shader stage.
 */
struct BindingOffsets
{
    /** The offset of the uniform buffer binding points (constant buffer slots). */
    unsigned uniform_buffer;
    /** The offset of the texture units (texture/sampler slots). */
    unsigned texture_unit;
};



/**
 * Returns the offsets added to the (stage-local) slots of the specified shader
 * stage to get the actual OpenGL binding points.
 */
BindingOffsets get_binding_offsets(graphics::shaders::Shader::Type shader_type);

/**
 * Creates a separable OpenGL shader program from the given (preprocessed) GLSL
 * code and moves the binding points of its uniform blocks and samplers from
 * the stage-local slots (as declared via `layout(binding = N)`) to the actual
 * OpenGL binding points. Returns 0 on failure, after logging the compiler and
 * linker messages.
 */
GLuint create_gl_shader_program(graphics::shaders::Shader::Type shader_type, cl7::byte_view glsl_code);

/**
 * Performs a "reflection" on the specified OpenGL shader program (as created by
 * `create_gl_shader_program`) to determine its uniform blocks (constant
 * buffers) and samplers. The reported indices are the stage-local slots. A
 * sampler is reported as both texture and sampler declaration, because GLSL
 * combines the two.
 */
graphics::shaders::ReflectionResult reflect_gl_shader_program(GLuint program, graphics::shaders::Shader::Type shader_type);



} // namespace xl7::graphics::impl::opengl::shaders

#endif // XL7_GRAPHICS_IMPL_OPENGL_SHADERS_SHADERPROGRAMS_H
