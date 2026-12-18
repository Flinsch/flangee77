#ifndef XL7_GRAPHICS_IMPL_D3D11_SHADERS_VERTEXSHADERIMPL_H
#define XL7_GRAPHICS_IMPL_D3D11_SHADERS_VERTEXSHADERIMPL_H
#include "../../../shaders/VertexShader.h"

#include "../prerequisites.h"

#include <CoreLabs/byte_vector.h>
#include <CoreLabs/byte_view.h>



namespace xl7::graphics::impl::direct3d11 {
    class ResourceFactoryImpl;
namespace shaders {



class VertexShaderImpl final
    : public graphics::shaders::VertexShader
{

public:
    class Attorney
    {
        static VertexShaderImpl* create(const CreateContext& ctx, const graphics::shaders::ShaderDesc& desc) { return new VertexShaderImpl(ctx, desc); }
        friend class direct3d11::ResourceFactoryImpl;
    };



    VertexShaderImpl() = delete;

    VertexShaderImpl(const VertexShaderImpl&) = delete;
    VertexShaderImpl& operator=(const VertexShaderImpl&) = delete;
    VertexShaderImpl(VertexShaderImpl&&) = delete;
    VertexShaderImpl& operator=(VertexShaderImpl&&) = delete;



    /**
     * Returns the Direct3D 11 vertex shader interface.
     */
    ID3D11VertexShader* get_raw_d3d_vertex_shader() const { return _d3d_vertex_shader.Get(); }

    /**
     * Returns the input signature of the vertex shader, against which input layouts
     * are validated.
     */
    cl7::byte_view get_input_signature() const { return _input_signature; }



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
     * Returns the "raw" resource interface/accessor, if applicable, otherwise NULL.
     */
    void* _get_raw_resource_impl() const override { return _d3d_vertex_shader.Get(); }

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
     * Creates the Direct3D 11 vertex shader from the given bytecode, replacing the
     * current one (and its input signature) only on success.
     */
    bool _create_d3d_vertex_shader(cl7::byte_view bytecode);



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The Direct3D 11 vertex shader interface.
     */
    wrl::ComPtr<ID3D11VertexShader> _d3d_vertex_shader;

    /**
     * The input signature of the vertex shader, against which input layouts are
     * validated.
     */
    cl7::byte_vector _input_signature;

}; // class VertexShaderImpl



} // namespace shaders
} // namespace xl7::graphics::impl::direct3d11

#endif // XL7_GRAPHICS_IMPL_D3D11_SHADERS_VERTEXSHADERIMPL_H
