#include "VertexShaderImpl.h"

#include "../GraphicsSystemImpl.h"
#include "../RenderingDeviceImpl.h"
#include "../errors.h"

#include "../../shared/shaders/D3DShaderCompiler.h"

#include "../../../shaders/FileIncludeHandler.h"

#include "./D3DShaderReflection.h"

#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>



namespace xl7::graphics::impl::direct3d9::shaders {



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    VertexShaderImpl::VertexShaderImpl(const CreateContext& ctx, const graphics::shaders::ShaderDesc& desc)
        : VertexShader(ctx, desc)
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool VertexShaderImpl::_acquire_impl()
    {
        return _create_d3d_vertex_shader(get_bytecode());
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool VertexShaderImpl::_dispose_impl()
    {
        _d3d_vertex_shader.Reset();

        return true;
    }



    // #############################################################################
    // Shader Implementations
    // #############################################################################

    /**
     * (Re)compiles the given high-level shader code and returns the compiled
     * bytecode (or empty data on failure).
     */
    cl7::byte_vector VertexShaderImpl::_compile_impl(cl7::byte_view code_data, const graphics::shaders::CompileOptions& compile_options)
    {
        const cl7::Version& version = GraphicsSystem::instance().get_rendering_device()->get_capabilities().shaders.max_vertex_shader_profile;
        const cl7::astring entry_point = _cascade_entry_point(compile_options);

        graphics::shaders::FileIncludeHandler include_handler;
        shared::shaders::D3DShaderCompiler shader_compiler(get_type(), version, &include_handler);

        return shader_compiler.compile_source_code(cl7::text::codec::to_utf8_unchecked(code_data), u8"", compile_options, entry_point);
    }

    /**
     * Performs a "reflection" on the given (compiled) shader bytecode to determine
     * parameter declarations etc.
     */
    graphics::shaders::ReflectionResult VertexShaderImpl::_reflect_impl(cl7::byte_view bytecode)
    {
        return D3DShaderReflection::reflect(bytecode);
    }

    /**
     * Recreates the shader resource after recompiling the high-level code, or
     * whatever is necessary to effectively incorporate the newly compiled bytecode.
     */
    bool VertexShaderImpl::_on_recompile_impl(cl7::byte_view bytecode)
    {
        // Unlike on acquiring, the new bytecode has not been adopted yet.
        return _create_d3d_vertex_shader(bytecode);
    }



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Creates the Direct3D 9 vertex shader from the given bytecode, replacing the
     * current one only on success.
     */
    bool VertexShaderImpl::_create_d3d_vertex_shader(cl7::byte_view bytecode)
    {
        auto* d3d_device = GraphicsSystem::instance().get_rendering_device_impl<RenderingDeviceImpl>()->get_raw_d3d_device();
        assert(d3d_device);

        wrl::ComPtr<IDirect3DVertexShader9> d3d_vertex_shader;
        HRESULT hresult = d3d_device->CreateVertexShader(
            reinterpret_cast<const DWORD*>(bytecode.data()),
            &d3d_vertex_shader);

        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d9_result(hresult, u8"IDirect3DDevice9::CreateVertexShader"));
            return false;
        }

        _d3d_vertex_shader = std::move(d3d_vertex_shader);
        return true;
    }



} // namespace xl7::graphics::impl::direct3d9::shaders
