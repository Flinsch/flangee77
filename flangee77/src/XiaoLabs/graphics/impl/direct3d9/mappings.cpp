#include "mappings.h"



namespace xl7::graphics::impl::direct3d9::mappings {



namespace {

    /**
     * Returns whether the color channels of the specified channel order follow one
     * another in the order R, G, B (rather than B, G, R).
     */
    bool _is_rgb(ChannelOrder channel_order)
    {
        return channel_order == ChannelOrder::RGBA || channel_order == ChannelOrder::ARGB;
    }

    /**
     * Returns the specified Direct3D 9 format if the given condition is met, the
     * "unknown" format otherwise.
     */
    D3DFORMAT _d3d_format_if(bool condition, D3DFORMAT d3d_format)
    {
        return condition ? d3d_format : D3DFMT_UNKNOWN;
    }

} // namespace



    DWORD _d3d_usage_from(graphics::meshes::MeshBufferUsage mesh_buffer_usage)
    {
        // Compare if necessary:
        // https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dusage

        // If we do not specify D3DUSAGE_DYNAMIC, the resource is made static.
        // However, D3DUSAGE_DYNAMIC is only useful when the resource is locked frequently.
        // So "default" should not be interpreted as "dynamic" here,
        // because "static" does not mean "immutable".

        switch (mesh_buffer_usage)
        {
        case graphics::meshes::MeshBufferUsage::Immutable:
            return D3DUSAGE_WRITEONLY;
        case graphics::meshes::MeshBufferUsage::Default:
            return D3DUSAGE_WRITEONLY;
        case graphics::meshes::MeshBufferUsage::Dynamic:
        case graphics::meshes::MeshBufferUsage::Transient:
            return D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC;
        default:
            assert(false);
            return 0;
        }
    }

    DWORD _d3d_usage_from(graphics::textures::TextureUsage texture_usage, unsigned mip_levels)
    {
        DWORD d3d_usage = 0;

        // Have a general look at:
        // https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dusage

        // D3DUSAGE_WRITEONLY is not used for textures,
        // only for vertex and index buffers (see above).

        // And "default" usage should not be interpreted as "dynamic" here (see above again).

        switch (texture_usage)
        {
        case graphics::textures::TextureUsage::Immutable:
            //d3d_usage |= 0;
            break;
        case graphics::textures::TextureUsage::Default:
            //d3d_usage |= 0;
            break;
        case graphics::textures::TextureUsage::Dynamic:
            d3d_usage |= D3DUSAGE_DYNAMIC;
            break;
        default:
            assert(false);
        }

        if (mip_levels != 1)
        {
            // D3DUSAGE_AUTOGENMIPMAP is only a hint and does not cause an error when used,
            // even if the device does not support the automatic generation of mipmaps.
            // See here:
            // https://learn.microsoft.com/en-us/windows/win32/direct3d9/automatic-generation-of-mipmaps
            d3d_usage |= D3DUSAGE_AUTOGENMIPMAP;
        }

        return d3d_usage;
    }

    D3DPOOL _d3d_pool_from(graphics::meshes::MeshBufferUsage mesh_buffer_usage)
    {
        if (mesh_buffer_usage >= graphics::meshes::MeshBufferUsage::Dynamic)
            return D3DPOOL_DEFAULT;

        return D3DPOOL_MANAGED;
    }

    D3DPOOL _d3d_pool_from(graphics::textures::TextureUsage texture_usage)
    {
        if (texture_usage >= graphics::textures::TextureUsage::Dynamic)
            return D3DPOOL_DEFAULT;

        return D3DPOOL_MANAGED;
    }

    D3DFORMAT _d3d_format_from(PixelFormat pixel_format, ChannelOrder channel_order)
    {
        // The channel order is the order of the channels starting at the least
        // significant bits of a pixel, whereas the components of a Direct3D 9
        // format are named starting at the most significant bits: RGBA corresponds
        // to A8B8G8R8, BGRA to A8R8G8B8. Formats without alpha (or with padding
        // instead) do not care about where the alpha channel would be, formats with
        // a single channel do not care about the order at all.
        const bool is_rgb = _is_rgb(channel_order);
        const bool is_rgba = channel_order == ChannelOrder::RGBA;
        const bool is_bgra = channel_order == ChannelOrder::BGRA;

        // Also compare the following overview:
        // https://learn.microsoft.com/en-us/windows/win32/direct3d10/d3d10-graphics-programming-guide-resources-legacy-formats

        switch (pixel_format)
        {
        case PixelFormat::UNKNOWN:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R8_UNORM:
            return D3DFMT_L8;
        case PixelFormat::R8_SNORM:
        case PixelFormat::R8_UINT:
        case PixelFormat::R8_SINT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R16_UNORM:
            return D3DFMT_L16;
        case PixelFormat::R16_SNORM:
        case PixelFormat::R16_UINT:
        case PixelFormat::R16_SINT:
        case PixelFormat::R16_FLOAT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R32_UINT:
        case PixelFormat::R32_SINT:
            return D3DFMT_UNKNOWN;
        case PixelFormat::R32_FLOAT:
            return D3DFMT_R32F;

        case PixelFormat::R8G8_UNORM:
            return D3DFMT_UNKNOWN;
        case PixelFormat::R8G8_SNORM:
            return _d3d_format_if(is_rgb, D3DFMT_V8U8);
        case PixelFormat::R8G8_UINT:
        case PixelFormat::R8G8_SINT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R16G16_UNORM:
            return _d3d_format_if(is_rgb, D3DFMT_G16R16);
        case PixelFormat::R16G16_SNORM:
            return _d3d_format_if(is_rgb, D3DFMT_V16U16);
        case PixelFormat::R16G16_UINT:
        case PixelFormat::R16G16_SINT:
            return D3DFMT_UNKNOWN;
        case PixelFormat::R16G16_FLOAT:
            return _d3d_format_if(is_rgb, D3DFMT_G16R16F);

        case PixelFormat::R32G32_UINT:
        case PixelFormat::R32G32_SINT:
            return D3DFMT_UNKNOWN;
        case PixelFormat::R32G32_FLOAT:
            return _d3d_format_if(is_rgb, D3DFMT_G32R32F);

        case PixelFormat::R4G4B4X4_UNORM:
            return _d3d_format_if(!is_rgb, D3DFMT_X4R4G4B4);
        case PixelFormat::R5G5B5X1_UNORM:
            return _d3d_format_if(!is_rgb, D3DFMT_X1R5G5B5);
        case PixelFormat::R5G6B5_UNORM:
            return _d3d_format_if(!is_rgb, D3DFMT_R5G6B5);

        case PixelFormat::R8G8B8_UNORM:
        case PixelFormat::R8G8B8_SNORM:
        case PixelFormat::R8G8B8_UINT:
        case PixelFormat::R8G8B8_SINT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R8G8B8X8_UNORM:
            return is_rgb ? D3DFMT_X8B8G8R8 : D3DFMT_X8R8G8B8;

        case PixelFormat::R11G11B10_FLOAT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R16G16B16_UNORM:
        case PixelFormat::R16G16B16_FLOAT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R32G32B32_UINT:
        case PixelFormat::R32G32B32_SINT:
        case PixelFormat::R32G32B32_FLOAT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R4G4B4A4_UNORM:
            return _d3d_format_if(is_bgra, D3DFMT_A4R4G4B4);
        case PixelFormat::R5G5B5A1_UNORM:
            return _d3d_format_if(is_bgra, D3DFMT_A1R5G5B5);

        case PixelFormat::R8G8B8A8_UNORM:
            if (is_rgba)
                return D3DFMT_A8B8G8R8;
            return _d3d_format_if(is_bgra, D3DFMT_A8R8G8B8);
        case PixelFormat::R8G8B8A8_SNORM:
            return _d3d_format_if(is_rgba, D3DFMT_Q8W8V8U8);
        case PixelFormat::R8G8B8A8_UINT:
        case PixelFormat::R8G8B8A8_SINT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R10G10B10A2_UNORM:
            if (is_rgba)
                return D3DFMT_A2B10G10R10;
            return _d3d_format_if(is_bgra, D3DFMT_A2R10G10B10);
        case PixelFormat::R10G10B10A2_UINT:
            return D3DFMT_UNKNOWN;

        case PixelFormat::R16G16B16A16_UNORM:
            return _d3d_format_if(is_rgba, D3DFMT_A16B16G16R16);
        case PixelFormat::R16G16B16A16_SNORM:
            return _d3d_format_if(is_rgba, D3DFMT_Q16W16V16U16);
        case PixelFormat::R16G16B16A16_UINT:
        case PixelFormat::R16G16B16A16_SINT:
            return D3DFMT_UNKNOWN;
        case PixelFormat::R16G16B16A16_FLOAT:
            return _d3d_format_if(is_rgba, D3DFMT_A16B16G16R16F);

        case PixelFormat::R32G32B32A32_UINT:
        case PixelFormat::R32G32B32A32_SINT:
            return D3DFMT_UNKNOWN;
        case PixelFormat::R32G32B32A32_FLOAT:
            return _d3d_format_if(is_rgba, D3DFMT_A32B32G32R32F);

        case PixelFormat::A8_UNORM:
            return D3DFMT_A8;

        default:
            assert(false);
            return D3DFMT_UNKNOWN;
        }
    }

    std::pair<PixelFormat, ChannelOrder> _map_d3d_format(D3DFORMAT d3d_format, ChannelOrder preferred_channel_order)
    {
        auto rgb = [](ChannelOrder preferred_channel_order) -> ChannelOrder {
            return preferred_channel_order == ChannelOrder::ARGB ? ChannelOrder::ARGB : ChannelOrder::RGBA;
        };
        auto bgr = [](ChannelOrder preferred_channel_order) -> ChannelOrder {
            return preferred_channel_order == ChannelOrder::BGRA ? ChannelOrder::BGRA : ChannelOrder::ABGR;
        };

        switch (d3d_format)
        {
        case D3DFMT_L8:
            return {PixelFormat::R8_UNORM, preferred_channel_order};

        case D3DFMT_L16:
            return {PixelFormat::R16_UNORM, preferred_channel_order};

        case D3DFMT_R32F:
            return {PixelFormat::R32_FLOAT, preferred_channel_order};

        case D3DFMT_V8U8:
            return {PixelFormat::R8G8_SNORM, rgb(preferred_channel_order)};

        case D3DFMT_G16R16:
            return {PixelFormat::R16G16_UNORM, rgb(preferred_channel_order)};
        case D3DFMT_V16U16:
            return {PixelFormat::R16G16_SNORM, rgb(preferred_channel_order)};
        case D3DFMT_G16R16F:
            return {PixelFormat::R16G16_FLOAT, rgb(preferred_channel_order)};

        case D3DFMT_G32R32F:
            return {PixelFormat::R32G32_FLOAT, rgb(preferred_channel_order)};

        case D3DFMT_X4R4G4B4:
            return {PixelFormat::R4G4B4X4_UNORM, bgr(preferred_channel_order)};
        case D3DFMT_X1R5G5B5:
            return {PixelFormat::R5G5B5X1_UNORM, bgr(preferred_channel_order)};
        case D3DFMT_R5G6B5:
            return {PixelFormat::R5G6B5_UNORM, bgr(preferred_channel_order)};

        case D3DFMT_X8B8G8R8:
            return {PixelFormat::R8G8B8X8_UNORM, rgb(preferred_channel_order)};
        case D3DFMT_X8R8G8B8:
            return {PixelFormat::R8G8B8X8_UNORM, bgr(preferred_channel_order)};

        case D3DFMT_A4R4G4B4:
            return {PixelFormat::R4G4B4A4_UNORM, ChannelOrder::BGRA};
        case D3DFMT_A1R5G5B5:
            return {PixelFormat::R5G5B5A1_UNORM, ChannelOrder::BGRA};

        case D3DFMT_A8B8G8R8:
            return {PixelFormat::R8G8B8A8_UNORM, ChannelOrder::RGBA};
        case D3DFMT_A8R8G8B8:
            return {PixelFormat::R8G8B8A8_UNORM, ChannelOrder::BGRA};
        case D3DFMT_Q8W8V8U8:
            return {PixelFormat::R8G8B8A8_SNORM, ChannelOrder::RGBA};

        case D3DFMT_A2B10G10R10:
            return {PixelFormat::R10G10B10A2_UNORM, ChannelOrder::RGBA};
        case D3DFMT_A2R10G10B10:
            return {PixelFormat::R10G10B10A2_UNORM, ChannelOrder::BGRA};

        case D3DFMT_A16B16G16R16:
            return {PixelFormat::R16G16B16A16_UNORM, ChannelOrder::RGBA};
        case D3DFMT_Q16W16V16U16:
            return {PixelFormat::R16G16B16A16_SNORM, ChannelOrder::RGBA};
        case D3DFMT_A16B16G16R16F:
            return {PixelFormat::R16G16B16A16_FLOAT, ChannelOrder::RGBA};

        case D3DFMT_A32B32G32R32F:
            return {PixelFormat::R32G32B32A32_FLOAT, ChannelOrder::RGBA};

        case D3DFMT_A8:
            return {PixelFormat::A8_UNORM, preferred_channel_order};

        default:
            return {PixelFormat::UNKNOWN, preferred_channel_order};
        }
    }

    D3DCMPFUNC _d3d_cmp_func_from(graphics::states::ComparisonFunction comparison_function)
    {
        static_assert(static_cast<unsigned>(graphics::states::ComparisonFunction::Never) == static_cast<unsigned>(D3DCMP_NEVER));
        static_assert(static_cast<unsigned>(graphics::states::ComparisonFunction::Less) == static_cast<unsigned>(D3DCMP_LESS));
        static_assert(static_cast<unsigned>(graphics::states::ComparisonFunction::Equal) == static_cast<unsigned>(D3DCMP_EQUAL));
        static_assert(static_cast<unsigned>(graphics::states::ComparisonFunction::LessEqual) == static_cast<unsigned>(D3DCMP_LESSEQUAL));
        static_assert(static_cast<unsigned>(graphics::states::ComparisonFunction::Greater) == static_cast<unsigned>(D3DCMP_GREATER));
        static_assert(static_cast<unsigned>(graphics::states::ComparisonFunction::NotEqual) == static_cast<unsigned>(D3DCMP_NOTEQUAL));
        static_assert(static_cast<unsigned>(graphics::states::ComparisonFunction::GreaterEqual) == static_cast<unsigned>(D3DCMP_GREATEREQUAL));
        static_assert(static_cast<unsigned>(graphics::states::ComparisonFunction::Always) == static_cast<unsigned>(D3DCMP_ALWAYS));

        return static_cast<D3DCMPFUNC>(comparison_function);
    }



} // namespace xl7::graphics::impl::direct3d9::mappings
