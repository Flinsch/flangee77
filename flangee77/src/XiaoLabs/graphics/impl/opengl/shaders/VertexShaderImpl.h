#ifndef XL7_GRAPHICS_IMPL_OPENGL_SHADERS_VERTEXSHADERIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_SHADERS_VERTEXSHADERIMPL_H
#include "../../../shaders/VertexShader.h"

#include "../prerequisites.h"

#include "../meshes/vertex_arrays.h"



namespace xl7::graphics::impl::opengl {
    class ResourceFactoryImpl;
namespace shaders {



class VertexShaderImpl final
    : public graphics::shaders::VertexShader
{

public:
    class Attorney
    {
        static VertexShaderImpl* create(const CreateContext& ctx, const graphics::shaders::ShaderDesc& desc) { return new VertexShaderImpl(ctx, desc); }
        friend class opengl::ResourceFactoryImpl;
    };



    VertexShaderImpl() = delete;

    VertexShaderImpl(const VertexShaderImpl&) = delete;
    VertexShaderImpl& operator=(const VertexShaderImpl&) = delete;
    VertexShaderImpl(VertexShaderImpl&&) = delete;
    VertexShaderImpl& operator=(VertexShaderImpl&&) = delete;



    /**
     * Returns the name of the (separable) OpenGL shader program.
     */
    GLuint get_gl_program() const { return _gl_program; }

    /**
     * Returns the vertex attribute locations of the shader program, as determined
     * by the naming convention of its inputs.
     */
    const meshes::VertexAttributeLocations& get_vertex_attribute_locations() const { return _vertex_attribute_locations; }



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    explicit VertexShaderImpl(const CreateContext& ctx, const graphics::shaders::ShaderDesc& desc);
    ~VertexShaderImpl() override = default;



private:

    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool _acquire_impl() override;

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool _dispose_impl() override;



    // #############################################################################
    // Shader Implementations
    // #############################################################################

    /**
     * (Re)compiles the given high-level shader code and returns the compiled
     * bytecode (or empty data on failure).
     */
    cl7::byte_vector _compile_impl(cl7::byte_view code_data, const graphics::shaders::CompileOptions& compile_options) override;

    /**
     * Performs a "reflection" on the given (compiled) shader bytecode to determine
     * parameter declarations etc.
     */
    graphics::shaders::ReflectionResult _reflect_impl(cl7::byte_view bytecode) override;

    /**
     * Recreates the shader resource after recompiling the high-level code, or
     * whatever is necessary to effectively incorporate the newly compiled bytecode.
     */
    bool _on_recompile_impl(cl7::byte_view bytecode) override;



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Returns the program created for the reflection of the given (preprocessed)
     * GLSL code, or creates a new one if there is none.
     */
    GLuint _take_or_create_gl_program(cl7::byte_view bytecode);

    /**
     * Deletes the program created for the reflection, if it has not been taken.
     */
    void _delete_pending_gl_program();

    /**
     * Releases the device objects (uniform buffers, vertex arrays) associated with
     * this shader.
     */
    static void _release_device_objects(resources::ResourceId shader_id);



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The name of the (separable) OpenGL shader program.
     */
    GLuint _gl_program = 0;

    /**
     * The program created for the reflection. OpenGL can only reflect on a
     * program, so it is kept to be taken over when (re)acquiring the shader
     * instead of compiling the same code twice.
     */
    GLuint _pending_gl_program = 0;

    /**
     * The vertex attribute locations of the shader program, as determined by the
     * naming convention of its inputs.
     */
    meshes::VertexAttributeLocations _vertex_attribute_locations;

}; // class VertexShaderImpl



} // namespace shaders
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_SHADERS_VERTEXSHADERIMPL_H
