#ifndef XL7_GRAPHICS_IMPL_D3D11_RENDERINGDEVICEIMPL_H
#define XL7_GRAPHICS_IMPL_D3D11_RENDERINGDEVICEIMPL_H
#include "../../RenderingDevice.h"

#include "./prerequisites.h"

#include "./meshes/input_layouts.h"
#include "./shaders/D3DConstantBufferWrapper.h"

#include "../shared/meshes/VertexBufferBinding.h"

#include "../../pipeline/AbstractShaderStage.h"

#include <array>
#include <unordered_map>
#include <vector>



namespace xl7::graphics::impl::direct3d11 {



namespace shaders {
    class VertexShaderImpl;
}



class RenderingDeviceImpl final
    : public RenderingDevice
{
    friend class GraphicsSystemImpl;

public:
    RenderingDeviceImpl(const RenderingDeviceImpl&) = delete;
    RenderingDeviceImpl& operator=(const RenderingDeviceImpl&) = delete;
    RenderingDeviceImpl(RenderingDeviceImpl&&) = delete;
    RenderingDeviceImpl& operator=(RenderingDeviceImpl&&) = delete;



    /**
     * Returns the Direct3D 11 device interface.
     */
    ID3D11DeviceN* get_raw_d3d_device() const { return _d3d_device.Get(); }

    /**
     * Returns the Direct3D 11 render target view interface for the swap
     * chain's current (writable) back buffer, creating and caching it on
     * first use. Flip-model swap chains rotate which physical back buffer is
     * writable each frame, so this must be re-queried rather than cached
     * across frames. Views are created lazily (rather than upfront for all
     * back buffers) because DXGI disallows querying a flip-model swap
     * chain's buffers at an index other than 0 before the first Present.
     */
    ID3D11RenderTargetView* get_raw_current_d3d_render_target_view();

    /**
     * Returns the set of features targeted by the Direct3D 11 device.
     */
    const D3D_FEATURE_LEVEL& get_d3d_feature_level() const { return _d3d_feature_level; }



    // #############################################################################
    // "Public" (Internal) Helpers
    // #############################################################################

    /**
     * The Direct3D 11 constant buffers of a shader, indexed by slot (register).
     */
    using ConstantBufferWrappers = std::array<shaders::D3DConstantBufferWrapper*, pipeline::AbstractShaderStage::MAX_CONSTANT_BUFFER_SLOTS>;

    /**
     * Tries to find a suitable Direct3D 11 input layout for the specified vertex
     * buffer(s) and vertex shader, and otherwise creates a new one. Returns NULL
     * on failure.
     */
    ID3D11InputLayout* _find_or_create_d3d_input_layout(const shared::meshes::VertexBufferBinding& vertex_buffer_binding, const shaders::VertexShaderImpl& vertex_shader);

    /**
     * Releases the lookup entries of the Direct3D 11 input layouts for the
     * specified vertex buffer. The input layouts themselves do not depend on
     * specific vertex buffers and are kept.
     */
    void _release_d3d_input_layouts_of_vertex_buffer(resources::ResourceId vertex_buffer_id);

    /**
     * Releases the lookup entries of the Direct3D 11 input layouts for the
     * specified vertex shader. The input layouts themselves can be shared by other
     * vertex shaders and are kept.
     */
    void _release_d3d_input_layouts_of_vertex_shader(resources::ResourceId vertex_shader_id);

    /**
     * Tries to find the specified Direct3D 11 constant buffer to determine whether
     * the given reference is still valid.
     */
    shaders::D3DConstantBufferWrapper* _find_d3d_constant_buffer(const shaders::D3DConstantBufferWrapper* d3d_constant_buffer_wrapper);

    /**
     * Tries to find actual Direct3D 11 constant buffers for the specified shader,
     * and otherwise creates some.
     */
    const ConstantBufferWrappers& _find_or_create_d3d_constant_buffers(resources::ResourceId shader_id);

    /**
     * Releases the actual Direct3D 11 constant buffers associated with the
     * specified shader.
     */
    void _release_d3d_constant_buffers(resources::ResourceId shader_id);



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    RenderingDeviceImpl();
    ~RenderingDeviceImpl() override = default;



private:

    // #############################################################################
    // RenderingDevice Implementations
    // #############################################################################

    /**
     * Initializes the rendering device and determines the capabilities (as far as
     * they can be determined).
     */
    bool _init_impl(Capabilities& capabilities) override;

    /**
     * De-initializes the component.
     */
    bool _shutdown_impl() override;

    /**
     * Creates a new rendering context with the specified index (0: primary context).
     * Returns NULL if the rendering context could not be created.
     */
    RenderingContext* _create_rendering_context_impl(unsigned index) override;

    /**
     * Checks whether the device is lost. If so, true is returned.
     */
    bool _check_device_lost_impl() override;

    /**
     * Tries to reset/reinitialize the device after it has been lost. If the device
     * has been restored to an operational state, true is returned.
     */
    bool _handle_device_lost_impl() override;

    /**
     * Presents the contents of the next buffer in the device's swap chain.
     */
    bool _present_impl() override;

    /**
     * Checks whether the device (generally) supports the specified combination of
     * pixel format and channel order for the specified texture type.
     */
    bool _check_texture_format_impl(graphics::textures::Texture::Type texture_type, PixelFormat pixel_format, ChannelOrder channel_order) override;



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Logs the information about the Direct3D 11 implementation.
     */
    void _log_implementation_info(IDXGIAdapter* dxgi_adapter, const DXGI_ADAPTER_DESC& dxgi_adapter_desc) const;

    /**
     * Tries to find an actual Direct3D 11 constant buffer that matches the
     * specified layout.
     */
    shaders::D3DConstantBufferWrapper* _find_d3d_constant_buffer(const graphics::shaders::ConstantBufferLayout& constant_buffer_layout);

    /**
     * Tries to find an actual Direct3D 11 constant buffer that matches the
     * specified layout, otherwise creates a new one based on said layout.
     */
    shaders::D3DConstantBufferWrapper* _find_or_create_d3d_constant_buffer(const graphics::shaders::ConstantBufferLayout& constant_buffer_layout);



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The Direct3D 11 device interface.
     */
    wrl::ComPtr<ID3D11DeviceN> _d3d_device;

    /**
     * The set of features targeted by the Direct3D 11 device.
     */
#if defined(_MSC_VER)
    D3D_FEATURE_LEVEL _d3d_feature_level{D3D_FEATURE_LEVEL_1_0_CORE};
#else
    D3D_FEATURE_LEVEL _d3d_feature_level{static_cast<D3D_FEATURE_LEVEL>(0x1000)};
#endif

    /**
     * The flag specifying whether the display supports tearing, a requirement of
     * variable refresh rate displays.
     */
    bool _allow_tearing{false};

    /**
     * The DXGI swap chain interface.
     */
    wrl::ComPtr<IDXGISwapChainN> _dxgi_swap_chain;

    /**
     * The Direct3D 11 (immediate) device context interface.
     */
    wrl::ComPtr<ID3D11DeviceContextN> _d3d_immediate_context;

    /**
     * The Direct3D 11 (standard) render target view interfaces, one per swap
     * chain back buffer.
     */
    std::vector<wrl::ComPtr<ID3D11RenderTargetView>> _d3d_back_buffer_render_target_views;

    /**
     * The Direct3D 11 (standard) depth/stencil view interface.
     */
    wrl::ComPtr<ID3D11DepthStencilView> _d3d_depth_stencil_view;


    std::unordered_map<meshes::InputLayoutBindingKey, wrl::ComPtr<ID3D11InputLayout>> _d3d_input_layouts_by_binding;
    std::unordered_map<meshes::InputLayoutKey, wrl::ComPtr<ID3D11InputLayout>> _d3d_input_layouts_by_layout;

    std::vector<std::unique_ptr<shaders::D3DConstantBufferWrapper>> _d3d_constant_buffer_registry;
    std::unordered_map<resources::ResourceId, ConstantBufferWrappers> _d3d_constant_buffers_by_shader_id;

}; // class RenderingDeviceImpl



} // namespace xl7::graphics::impl::direct3d11

#endif // XL7_GRAPHICS_IMPL_D3D11_RENDERINGDEVICEIMPL_H
