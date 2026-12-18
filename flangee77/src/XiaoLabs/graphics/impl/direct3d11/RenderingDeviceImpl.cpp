#include "RenderingDeviceImpl.h"

#include "./GraphicsSystemImpl.h"
#include "./RenderingContextImpl.h"
#include "./ResourceFactoryImpl.h"
#include "./mappings.h"
#include "./errors.h"
#include "./shaders/VertexShaderImpl.h"

#include <XiaoLabs/MainWindow.h>
#include <XiaoLabs/graphics.h>

#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>
#include <CoreLabs/text/format.h>



namespace xl7::graphics::impl::direct3d11 {



namespace {

    // The driver version consists of four 16-bit parts (product, version,
    // subversion, and build), the most significant first.
    cl7::u8string _format_driver_version(LARGE_INTEGER driver_version)
    {
        const auto high = static_cast<unsigned>(driver_version.HighPart);
        const auto low = static_cast<unsigned>(driver_version.LowPart);
        return cl7::to_string(high >> 16) + u8"." + cl7::to_string(high & 0xffff) + u8"." + cl7::to_string(low >> 16) + u8"." + cl7::to_string(low & 0xffff);
    }

} // namespace



    // #############################################################################
    // "Public" (Internal) Helpers
    // #############################################################################

    /**
     * Tries to find a suitable Direct3D 11 input layout for the specified vertex
     * buffer(s) and vertex shader, and otherwise creates a new one. Returns NULL
     * on failure.
     */
    ID3D11InputLayout* RenderingDeviceImpl::_find_or_create_d3d_input_layout(const shared::meshes::VertexBufferBinding& vertex_buffer_binding, const shaders::VertexShaderImpl& vertex_shader)
    {
        meshes::InputLayoutBindingKey binding_key{.vertex_buffer_binding = vertex_buffer_binding, .vertex_shader_id = vertex_shader.get_id()};

        auto it = _d3d_input_layouts_by_binding.find(binding_key);
        if (it != _d3d_input_layouts_by_binding.end())
            return it->second.Get();

        const cl7::byte_view input_signature = vertex_shader.get_input_signature();
        meshes::InputLayoutKey layout_key{.composed_vertex_layout = shared::meshes::ComposedVertexLayout{vertex_buffer_binding}, .input_signature = cl7::byte_vector{input_signature.begin(), input_signature.end()}};

        wrl::ComPtr<ID3D11InputLayout> d3d_input_layout;
        auto it2 = _d3d_input_layouts_by_layout.find(layout_key);
        if (it2 != _d3d_input_layouts_by_layout.end())
        {
            d3d_input_layout = it2->second;
        }
        else
        {
            d3d_input_layout = meshes::create_d3d_input_layout(_d3d_device.Get(), layout_key.composed_vertex_layout, layout_key.input_signature);
            if (!d3d_input_layout)
                return nullptr;
            _d3d_input_layouts_by_layout.emplace(std::move(layout_key), d3d_input_layout);
        }

        _d3d_input_layouts_by_binding.emplace(std::move(binding_key), d3d_input_layout);
        return d3d_input_layout.Get();
    }

    /**
     * Releases the lookup entries of the Direct3D 11 input layouts for the
     * specified vertex buffer. The input layouts themselves do not depend on
     * specific vertex buffers and are kept.
     */
    void RenderingDeviceImpl::_release_d3d_input_layouts_of_vertex_buffer(resources::ResourceId vertex_buffer_id)
    {
        std::erase_if(_d3d_input_layouts_by_binding, [vertex_buffer_id](const auto& entry) {
            return entry.first.vertex_buffer_binding.contains(vertex_buffer_id);
        });
    }

    /**
     * Releases the lookup entries of the Direct3D 11 input layouts for the
     * specified vertex shader. The input layouts themselves can be shared by other
     * vertex shaders and are kept.
     */
    void RenderingDeviceImpl::_release_d3d_input_layouts_of_vertex_shader(resources::ResourceId vertex_shader_id)
    {
        std::erase_if(_d3d_input_layouts_by_binding, [vertex_shader_id](const auto& entry) {
            return entry.first.vertex_shader_id == vertex_shader_id;
        });
    }

    /**
     * Tries to find the specified Direct3D 11 constant buffer to determine whether
     * the reference is still valid.
     */
    shaders::D3DConstantBufferWrapper* RenderingDeviceImpl::_find_d3d_constant_buffer(const shaders::D3DConstantBufferWrapper* d3d_constant_buffer_wrapper)
    {
        for (const auto& entry_ptr : _d3d_constant_buffer_registry)
            if (entry_ptr.get() == d3d_constant_buffer_wrapper)
                return entry_ptr.get();

        return nullptr;
    }

    /**
     * Tries to find actual Direct3D 11 constant buffers for the specified shader,
     * and otherwise creates some.
     */
    const RenderingDeviceImpl::ConstantBufferWrappers& RenderingDeviceImpl::_find_or_create_d3d_constant_buffers(resources::ResourceId shader_id)
    {
        auto it = _d3d_constant_buffers_by_shader_id.find(shader_id);
        if (it != _d3d_constant_buffers_by_shader_id.end())
            return it->second;

        auto* shader = get_shader_manager()->find_resource<graphics::shaders::Shader>(shader_id);
        assert(shader);
        if (!shader)
        {
            static constexpr ConstantBufferWrappers no_constant_buffer_wrappers = {};
            return no_constant_buffer_wrappers;
        }

        ConstantBufferWrappers& d3d_constant_buffer_wrappers = _d3d_constant_buffers_by_shader_id[shader_id];
        d3d_constant_buffer_wrappers.fill(nullptr);

        for (const auto& constant_buffer_declaration : shader->get_reflection_result().constant_buffer_declarations)
        {
            assert(constant_buffer_declaration.index < d3d_constant_buffer_wrappers.size());
            if (constant_buffer_declaration.index >= d3d_constant_buffer_wrappers.size())
                continue;

            shaders::D3DConstantBufferWrapper* d3d_constant_buffer_wrapper = _find_or_create_d3d_constant_buffer(constant_buffer_declaration.layout);
            assert(d3d_constant_buffer_wrapper);
            if (!d3d_constant_buffer_wrapper)
                continue;

            d3d_constant_buffer_wrapper->add_reference();
            d3d_constant_buffer_wrappers[constant_buffer_declaration.index] = d3d_constant_buffer_wrapper;
        } // for each constant buffer declaration

        return d3d_constant_buffer_wrappers;
    }

    /**
     * Releases the actual Direct3D 11 constant buffers associated with the
     * specified shader.
     */
    void RenderingDeviceImpl::_release_d3d_constant_buffers(resources::ResourceId shader_id)
    {
        auto it = _d3d_constant_buffers_by_shader_id.find(shader_id);
        if (it == _d3d_constant_buffers_by_shader_id.end())
            return;

        for (shaders::D3DConstantBufferWrapper* d3d_constant_buffer_wrapper : it->second)
        {
            if (!d3d_constant_buffer_wrapper)
                continue;

            for (auto it = _d3d_constant_buffer_registry.begin(); it != _d3d_constant_buffer_registry.end(); )
            {
                auto& entry_ptr = *it;

                if (entry_ptr.get() == d3d_constant_buffer_wrapper && entry_ptr->release() == 0)
                    it = _d3d_constant_buffer_registry.erase(it);
                else
                    ++it;
            }
        }

        _d3d_constant_buffers_by_shader_id.erase(it);
    }

    /**
     * Returns the Direct3D 11 render target view interface for the swap
     * chain's current (writable) back buffer, creating and caching it on
     * first use.
     */
    ID3D11RenderTargetView* RenderingDeviceImpl::get_raw_current_d3d_render_target_view()
    {
        const unsigned buffer_index = _dxgi_swap_chain->GetCurrentBackBufferIndex();
        assert(buffer_index < _d3d_back_buffer_render_target_views.size());

        wrl::ComPtr<ID3D11RenderTargetView>& d3d_render_target_view = _d3d_back_buffer_render_target_views[buffer_index];

        if (!d3d_render_target_view)
        {
            wrl::ComPtr<ID3D11Texture2D> d3d_back_buffer;
            HRESULT hresult = _dxgi_swap_chain->GetBuffer(buffer_index, IID_PPV_ARGS(&d3d_back_buffer));
            if (FAILED(hresult))
            {
                LOG_ERROR(errors::dxgi_result(hresult, u8"IDXGISwapChain::GetBuffer"));
                LOG_ERROR(u8"One of the DXGI swap chain's back buffers could not be accessed.");
                return nullptr;
            }

            hresult = _d3d_device->CreateRenderTargetView(d3d_back_buffer.Get(), nullptr, &d3d_render_target_view);
            if (FAILED(hresult))
            {
                LOG_ERROR(errors::d3d11_result(hresult, u8"ID3D11Device::CreateRenderTargetView"));
                LOG_ERROR(u8"One of the Direct3D 11 (standard) render target view interfaces could not be created.");
                return nullptr;
            }
        }

        return d3d_render_target_view.Get();
    }



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    RenderingDeviceImpl::RenderingDeviceImpl()
        : RenderingDevice(std::unique_ptr<IResourceFactory>(ResourceFactoryImpl::Attorney::create()))
    {
    }



    // #############################################################################
    // RenderingDevice Implementations
    // #############################################################################

    /**
     * Initializes the rendering device and determines the capabilities (as far as
     * they can be determined).
     */
    bool RenderingDeviceImpl::_init_impl(Capabilities& capabilities)
    {
        unsigned flags = 0;
#ifdef _DEBUG
        flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

        D3D_FEATURE_LEVEL feature_levels[] = {
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1,
            D3D_FEATURE_LEVEL_10_0,
            D3D_FEATURE_LEVEL_9_3,
            D3D_FEATURE_LEVEL_9_2,
            D3D_FEATURE_LEVEL_9_1,
        };

        // (Try to) create the hardware-based
        // Direct3D 11 device interface and the
        // (immediate) device context interface.
        wrl::ComPtr<ID3D11Device> d3d_device;
        wrl::ComPtr<ID3D11DeviceContext> d3d_immediate_context;
        HRESULT hresult = ::D3D11CreateDevice(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            flags,
            feature_levels,
            sizeof(feature_levels) / sizeof(D3D_FEATURE_LEVEL),
            D3D11_SDK_VERSION,
            &d3d_device,
            &_d3d_feature_level,
            &d3d_immediate_context);

        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d11_result(hresult, u8"::D3D11CreateDevice"));
            LOG_ERROR(u8"The Direct3D 11 device interface could not be created.");
            return false;
        }

        // Check whether Direct3D 11 is even supported!
        if (_d3d_feature_level < D3D_FEATURE_LEVEL_11_0)
            LOG_WARNING(u8"Direct3D 11 is not supported.");

        // Try to access extended interface versions.
        d3d_device.As(&_d3d_device);
        d3d_immediate_context.As(&_d3d_immediate_context);

        capabilities.shaders.language = graphics::shaders::ShadingLanguage::HLSL;

        // Determine the supported shader profiles
        // based on a hard-coded feature level mapping.
        // NOLINTBEGIN(*-use-designated-initializers)
        switch (_d3d_feature_level)
        {
#if defined(_MSC_VER)
        case D3D_FEATURE_LEVEL_1_0_CORE:
#else
        case static_cast<D3D_FEATURE_LEVEL>(0x1000):
#endif
            capabilities.shaders.max_vertex_shader_profile = {0, 0};
            capabilities.shaders.max_pixel_shader_profile = {0, 0};
            break;
        case D3D_FEATURE_LEVEL_9_1:
            capabilities.shaders.max_vertex_shader_profile = {2, 0, 1};
            capabilities.shaders.max_pixel_shader_profile = {2, 0, 1};
            break;
        case D3D_FEATURE_LEVEL_9_2:
            capabilities.shaders.max_vertex_shader_profile = {2, 0, 2};
            capabilities.shaders.max_pixel_shader_profile = {2, 0, 2};
            break;
        case D3D_FEATURE_LEVEL_9_3:
            capabilities.shaders.max_vertex_shader_profile = {3, 0};
            capabilities.shaders.max_pixel_shader_profile = {3, 0};
            break;
        case D3D_FEATURE_LEVEL_10_0:
            capabilities.shaders.max_vertex_shader_profile = {4, 0};
            capabilities.shaders.max_pixel_shader_profile = {4, 0};
            break;
        case D3D_FEATURE_LEVEL_10_1:
            capabilities.shaders.max_vertex_shader_profile = {4, 1};
            capabilities.shaders.max_pixel_shader_profile = {4, 1};
            break;
        case D3D_FEATURE_LEVEL_11_0:
            capabilities.shaders.max_vertex_shader_profile = {5, 0};
            capabilities.shaders.max_pixel_shader_profile = {5, 0};
            break;
        case D3D_FEATURE_LEVEL_11_1:
            capabilities.shaders.max_vertex_shader_profile = {5, 0};
            capabilities.shaders.max_pixel_shader_profile = {5, 0};
            break;
        default:
            assert(false);
        }
        // NOLINTEND(*-use-designated-initializers)

        // Adopt buffer capabilities.
        capabilities.buffers.max_constant_buffer_size = D3D11_REQ_CONSTANT_BUFFER_ELEMENT_COUNT * 16; // Each element is a 16-byte constant register (float4).
        capabilities.buffers.max_vertex_buffer_size = 0x7fffffff;
        capabilities.buffers.max_index_buffer_size = 0x7fffffff;

        // Adopt the supported texture capabilities.
        capabilities.textures.max_texture_2d_width = D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION;
        capabilities.textures.max_texture_2d_height = D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION;
        capabilities.textures.max_texture_3d_size = D3D11_REQ_TEXTURE3D_U_V_OR_W_DIMENSION;
        capabilities.textures.max_cubemap_size = D3D11_REQ_TEXTURECUBE_DIMENSION;
        capabilities.textures.max_texture_array_size = D3D11_REQ_TEXTURE2D_ARRAY_AXIS_DIMENSION;
        // Direct3D 11 supports non-power-of-two (NPOT) textures,
        // does not require textures to be square, and does not
        // impose any aspect ratio limits on textures.
        capabilities.textures.texture_2d_pow2_only = false;
        capabilities.textures.texture_3d_pow2_only = false;
        capabilities.textures.cubemap_pow2_only = false;
        capabilities.textures.square_only = false;
        capabilities.textures.max_aspect_ratio = 0;

        // Adopt other capabilities.
        capabilities.max_anisotropy = D3D11_REQ_MAXANISOTROPY;

        // And more.
        capabilities.max_simultaneous_render_target_count = D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT;
        capabilities.max_concurrent_vertex_stream_count = D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT;
        capabilities.max_constant_buffer_slot_count = D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT;
        capabilities.max_texture_sampler_slot_count = D3D11_COMMONSHADER_SAMPLER_SLOT_COUNT;

        // Query the DXGI device interface.
        wrl::ComPtr<IDXGIDeviceN> dxgi_device;
        hresult = _d3d_device.As(&dxgi_device);
        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d11_result(hresult, u8"ID3D11Device::QueryInterface"));
            LOG_ERROR(u8"The DXGI device interface could not be requested.");
            return false;
        }

        // Get the DXGI adapter interface.
        wrl::ComPtr<IDXGIAdapter> dxgi_adapter;
        hresult = dxgi_device->GetAdapter(&dxgi_adapter);
        if (FAILED(hresult))
        {
            LOG_ERROR(errors::dxgi_result(hresult, u8"IDXGIDevice::GetAdapter"));
            LOG_ERROR(u8"The DXGI adapter interface could not be requested.");
            return false;
        }

        // Get the DXGI factory interface.
        wrl::ComPtr<IDXGIFactoryN> dxgi_factory;
        hresult = dxgi_adapter->GetParent(IID_PPV_ARGS(&dxgi_factory));
        if (FAILED(hresult))
        {
            LOG_ERROR(errors::dxgi_result(hresult, u8"IDXGIAdapter::GetParent"));
            LOG_ERROR(u8"The DXGI factory interface could not be requested.");
            return false;
        }

        // Cache the main window's display mode.
        const DisplayMode window_display_mode = MainWindow::instance().get_display_mode();
        const bool fullscreen = window_display_mode == DisplayMode::Fullscreen;
        const bool borderless = window_display_mode == DisplayMode::Borderless;
        const bool flip_model = !fullscreen;

        // Fill the swap chain description structure.
        DXGI_SWAP_CHAIN_DESCn dxgi_swap_chain_desc = {};
        dxgi_swap_chain_desc.Width = get_back_buffer_width();
        dxgi_swap_chain_desc.Height = get_back_buffer_height();
        dxgi_swap_chain_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        dxgi_swap_chain_desc.Stereo = FALSE;
        dxgi_swap_chain_desc.SampleDesc.Count = 1;
        dxgi_swap_chain_desc.SampleDesc.Quality = 0;
        dxgi_swap_chain_desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        dxgi_swap_chain_desc.BufferCount = (std::max)(static_cast<unsigned>(flip_model ? 2 : 1), GraphicsSystem::instance().get_config().video.back_buffer_count);
        dxgi_swap_chain_desc.Scaling = DXGI_SCALING_STRETCH;
        dxgi_swap_chain_desc.SwapEffect = flip_model ? DXGI_SWAP_EFFECT_FLIP_DISCARD : DXGI_SWAP_EFFECT_DISCARD;
        dxgi_swap_chain_desc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
        dxgi_swap_chain_desc.Flags = fullscreen ? DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH : 0;

        _allow_tearing = false;
        if (borderless && GraphicsSystem::instance().get_config().video.allow_tearing && !GraphicsSystem::instance().get_config().video.vsync_enabled)
        {
            BOOL allow_tearing = FALSE;
            dxgi_factory->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &allow_tearing, sizeof(allow_tearing));
            _allow_tearing = static_cast<bool>(allow_tearing);
            if (!_allow_tearing)
                LOG_WARNING(u8"The display does not support tearing.");
        }

        if (_allow_tearing)
            dxgi_swap_chain_desc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;

        // Fill the swap chain fullscreen description structure
        // (may not be needed, see creating the swap chain below).
        DXGI_SWAP_CHAIN_FULLSCREEN_DESC dxgi_swap_chain_fullscreen_desc = {};
        dxgi_swap_chain_fullscreen_desc.RefreshRate.Numerator = fullscreen ? GraphicsSystem::instance().get_config().video.refresh_rate : 0;
        dxgi_swap_chain_fullscreen_desc.RefreshRate.Denominator = 1;
        dxgi_swap_chain_fullscreen_desc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
        dxgi_swap_chain_fullscreen_desc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
        dxgi_swap_chain_fullscreen_desc.Windowed = fullscreen ? FALSE : TRUE;

        // Create the swap chain.
        wrl::ComPtr<IDXGISwapChain1> dxgi_swap_chain;
        hresult = dxgi_factory->CreateSwapChainForHwnd(
            _d3d_device.Get(),
            static_cast<HWND>(MainWindow::instance().get_handle()),
            &dxgi_swap_chain_desc,
            flip_model && borderless ? nullptr : &dxgi_swap_chain_fullscreen_desc,
            nullptr,
            &dxgi_swap_chain);

        if (FAILED(hresult))
        {
            LOG_ERROR(errors::dxgi_result(hresult, u8"IDXGIFactory::CreateSwapChainForHwnd"));
            LOG_ERROR(u8"The DXGI swap chain could not be created.");
            return false;
        }

        // Try to access extended interface version.
        dxgi_swap_chain.As(&_dxgi_swap_chain);

        // Optional: disable Alt+Enter.
        dxgi_factory->MakeWindowAssociation(static_cast<HWND>(MainWindow::instance().get_handle()), DXGI_MWA_NO_ALT_ENTER);

        // Ask for the adapter description.
        DXGI_ADAPTER_DESC dxgi_adapter_desc = {};
        hresult = dxgi_adapter->GetDesc(&dxgi_adapter_desc);
        if (FAILED(hresult))
            LOG_WARNING(errors::dxgi_result(hresult, u8"IDXGIAdapter::GetDesc"));
        else
            _log_implementation_info(dxgi_adapter.Get(), dxgi_adapter_desc);

        // Adopt the available
        // video memory composition.
        capabilities.memory.dedicated_video_memory = dxgi_adapter_desc.DedicatedVideoMemory;
        capabilities.memory.dedicated_system_memory = dxgi_adapter_desc.DedicatedSystemMemory;
        capabilities.memory.shared_system_memory = dxgi_adapter_desc.SharedSystemMemory;

        // Render target views for the swap chain's back buffers are created
        // lazily, on demand, in get_raw_current_d3d_render_target_view().
        // DXGI disallows querying a flip-model swap chain's buffers at an
        // index other than 0 before the first Present. Just reserve the slots.
        _d3d_back_buffer_render_target_views.clear();
        _d3d_back_buffer_render_target_views.resize(dxgi_swap_chain_desc.BufferCount);

        // ... fill the (standard) depth/stencil buffer description structure ...
        D3D11_TEXTURE2D_DESC d3d_z_buffer_desc = {};
        d3d_z_buffer_desc.Width = get_back_buffer_width();
        d3d_z_buffer_desc.Height = get_back_buffer_height();
        d3d_z_buffer_desc.MipLevels = 1;
        d3d_z_buffer_desc.ArraySize = 1;
        d3d_z_buffer_desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
        d3d_z_buffer_desc.SampleDesc = dxgi_swap_chain_desc.SampleDesc;
        d3d_z_buffer_desc.Usage = D3D11_USAGE_DEFAULT;
        d3d_z_buffer_desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        d3d_z_buffer_desc.CPUAccessFlags = 0;
        d3d_z_buffer_desc.MiscFlags = 0;

        // ... create the (standard) depth/stencil buffer, ...
        wrl::ComPtr<ID3D11Texture2D> d3d_z_buffer;
        hresult = _d3d_device->CreateTexture2D(&d3d_z_buffer_desc, nullptr, &d3d_z_buffer);
        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d11_result(hresult, u8"ID3D11Device::CreateTexture2D"));
            LOG_ERROR(u8"The Direct3D 11 (standard) depth/stencil buffer could not be created.");
            return false;
        }

        // ... and create the (standard) depth/stencil view interface.
        hresult = _d3d_device->CreateDepthStencilView(d3d_z_buffer.Get(), nullptr, &_d3d_depth_stencil_view);
        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d11_result(hresult, u8"ID3D11Device::CreateDepthStencilView"));
            LOG_ERROR(u8"The Direct3D 11 (standard) depth/stencil view interface could not be created.");
            return false;
        }

        // Set the (standard) render targets ...
        auto* d3d_render_target_view = get_raw_current_d3d_render_target_view();
        if (!d3d_render_target_view)
        {
            LOG_ERROR(u8"The Direct3D 11 (standard) render target view interface could not be created.");
            return false;
        }
        _d3d_immediate_context->OMSetRenderTargets(1, &d3d_render_target_view, _d3d_depth_stencil_view.Get());

        // ... and the (standard) viewport.
        D3D11_VIEWPORT d3d_viewport = {};
        d3d_viewport.TopLeftX = 0.0f;
        d3d_viewport.TopLeftY = 0.0f;
        d3d_viewport.Width = static_cast<float>(get_back_buffer_width());
        d3d_viewport.Height = static_cast<float>(get_back_buffer_height());
        d3d_viewport.MinDepth = 0.0f;
        d3d_viewport.MaxDepth = 1.0f;
        _d3d_immediate_context->RSSetViewports(1, &d3d_viewport);

        return true;
    }

    /**
     * De-initializes the component.
     */
    bool RenderingDeviceImpl::_shutdown_impl()
    {
        // Release the actual constant buffers.
        _d3d_constant_buffers_by_shader_id.clear();
        _d3d_constant_buffer_registry.clear();

        // Release the input layout interfaces.
        _d3d_input_layouts_by_binding.clear();
        _d3d_input_layouts_by_layout.clear();

        // Release the (standard) render target view interfaces.
        _d3d_back_buffer_render_target_views.clear();
        _d3d_depth_stencil_view.Reset();

        // Release the (immediate) device context interface.
        _d3d_immediate_context.Reset();

        // Release the Direct3D 11 device interface.
        _d3d_device.Reset();

        return true;
    }

    /**
     * Creates a new rendering context with the specified index (0: primary context).
     * Returns NULL if the rendering context could not be created.
     */
    RenderingContext* RenderingDeviceImpl::_create_rendering_context_impl(unsigned index)
    {
        if (index == 0)
            return new RenderingContextImpl(this, index, _d3d_immediate_context, _d3d_depth_stencil_view);

        wrl::ComPtr<ID3D11DeviceContextN> d3d_deferred_context;
        HRESULT hresult = _d3d_device->CreateDeferredContext1(0 , &d3d_deferred_context);
        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d11_result(hresult, u8"ID3D11Device::CreateDeferredContext"));
            return nullptr;
        }

        return new RenderingContextImpl(this, index, d3d_deferred_context, _d3d_depth_stencil_view);
    }

    /**
     * Checks whether the device is lost. If so, true is returned.
     */
    bool RenderingDeviceImpl::_check_device_lost_impl()
    {


        return false;
    }

    /**
     * Tries to reset/reinitialize the device after it has been lost. If the device
     * has been restored to an operational state, true is returned.
     */
    bool RenderingDeviceImpl::_handle_device_lost_impl()
    {


        return true;
    }

    /**
     * Presents the contents of the next buffer in the device's swap chain.
     */
    bool RenderingDeviceImpl::_present_impl()
    {
        HRESULT hresult;
        if (GraphicsSystem::instance().get_config().video.vsync_enabled)
            hresult = _dxgi_swap_chain->Present(1, 0);
        else if (_allow_tearing)
            hresult = _dxgi_swap_chain->Present(0, DXGI_PRESENT_ALLOW_TEARING);
        else
            hresult = _dxgi_swap_chain->Present(0, 0);

        if (hresult == DXGI_ERROR_DEVICE_REMOVED || hresult == DXGI_ERROR_DEVICE_RESET)
        {
            _notify_device_lost();
            return false;
        }

        if (FAILED(hresult))
        {
            LOG_ERROR(errors::dxgi_result(hresult, u8"IDXGISwapChain::Present"));
            return false;
        }

        return true;
    }

    /**
     * Checks whether the device (generally) supports the specified combination of
     * pixel format and channel order for the specified texture type.
     */
    bool RenderingDeviceImpl::_check_texture_format_impl(textures::Texture::Type texture_type, PixelFormat pixel_format, ChannelOrder channel_order)
    {
        DXGI_FORMAT dxgi_format = mappings::_dxgi_format_from(pixel_format, channel_order);

        // There is no DXGI format for the combination of pixel format and channel
        // order, but maybe for another channel order.
        if (dxgi_format == DXGI_FORMAT_UNKNOWN)
            return false;

        unsigned d3d_format_support = 0;
        HRESULT hresult = _d3d_device->CheckFormatSupport(
            dxgi_format,
            &d3d_format_support);

        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d11_result(hresult, u8"ID3D11Device::CheckFormatSupport"));
            return false;
        }

        switch (texture_type)
        {
        case textures::Texture::Type::Texture2D:        d3d_format_support &= D3D11_FORMAT_SUPPORT_TEXTURE2D;   break;
        case textures::Texture::Type::Texture3D:        d3d_format_support &= D3D11_FORMAT_SUPPORT_TEXTURE3D;   break;
        case textures::Texture::Type::Texture2DArray:   d3d_format_support &= D3D11_FORMAT_SUPPORT_TEXTURE2D;   break;
        case textures::Texture::Type::Cubemap:          d3d_format_support &= D3D11_FORMAT_SUPPORT_TEXTURECUBE; break;
        default:
            assert(false);
        }

        return d3d_format_support != 0;
    }



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Logs the information about the Direct3D 11 implementation.
     */
    void RenderingDeviceImpl::_log_implementation_info(IDXGIAdapter* dxgi_adapter, const DXGI_ADAPTER_DESC& dxgi_adapter_desc) const
    {
        LOG_TYPE(u8"Direct3D 11 implementation:", cl7::logging::LogType::Caption);
        LOG_TYPE(u8"Adapter\t" + cl7::text::codec::to_utf8(cl7::text::codec::reinterpret_utf16(std::wstring_view{dxgi_adapter_desc.Description})), cl7::logging::LogType::Item);
        LOG_TYPE(u8"Vendor ID\t" + cl7::text::format::to_0x_hex<cl7::u8string>(dxgi_adapter_desc.VendorId, 4), cl7::logging::LogType::Item);
        LOG_TYPE(u8"Device ID\t" + cl7::text::format::to_0x_hex<cl7::u8string>(dxgi_adapter_desc.DeviceId, 4), cl7::logging::LogType::Item);

        // The adapter only reports the version of its user-mode driver when asked
        // whether it supports a device interface (which works for the one of DXGI,
        // unlike for the one of Direct3D 11).
        LARGE_INTEGER driver_version = {};
        if (SUCCEEDED(dxgi_adapter->CheckInterfaceSupport(__uuidof(IDXGIDevice), &driver_version)))
            LOG_TYPE(u8"Driver version\t" + _format_driver_version(driver_version), cl7::logging::LogType::Item);

        const auto feature_level = static_cast<unsigned>(_d3d_feature_level);
        LOG_TYPE(u8"Feature level\t" + cl7::to_string(feature_level >> 12) + u8"_" + cl7::to_string((feature_level >> 8) & 0xf), cl7::logging::LogType::Item);
    }

    /**
     * Tries to find an actual Direct3D 11 constant buffer that matches the
     * specified layout.
     */
    shaders::D3DConstantBufferWrapper* RenderingDeviceImpl::_find_d3d_constant_buffer(const graphics::shaders::ConstantBufferLayout& constant_buffer_layout)
    {
        for (const auto& entry_ptr : _d3d_constant_buffer_registry)
        {
            if (entry_ptr->matches(constant_buffer_layout))
                return entry_ptr.get();
        }

        return nullptr;
    }

    /**
     * Tries to find an actual Direct3D 11 constant buffer that matches the
     * specified layout, otherwise creates a new one based on said layout.
     */
    shaders::D3DConstantBufferWrapper* RenderingDeviceImpl::_find_or_create_d3d_constant_buffer(const graphics::shaders::ConstantBufferLayout& constant_buffer_layout)
    {
        shaders::D3DConstantBufferWrapper* d3d_constant_buffer_wrapper = _find_d3d_constant_buffer(constant_buffer_layout);
        if (d3d_constant_buffer_wrapper)
            return d3d_constant_buffer_wrapper;

        auto entry_ptr = std::make_unique<shaders::D3DConstantBufferWrapper>(constant_buffer_layout);
        if (!entry_ptr->get_raw_d3d_constant_buffer())
            return nullptr;

        _d3d_constant_buffer_registry.emplace_back(std::move(entry_ptr));

        return _d3d_constant_buffer_registry.back().get();
    }



} // namespace xl7::graphics::impl::direct3d11
