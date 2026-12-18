#include "mappings.h"

#include "../../PixelLayout.h"



namespace xl7::graphics::impl::opengl::mappings {



namespace {

    struct FormatInfo
    {
        GLenum internal_format;
        unsigned component_count;
        /** The type of a component, or 0 for a packed format. */
        GLenum component_type;
        /** The packed type whose first component lies in the least significant bits. */
        GLenum packed_reverse_type;
        /** The packed type whose first component lies in the most significant bits. */
        GLenum packed_type;
        bool is_integer;
        bool is_alpha_only;
    };

    constexpr FormatInfo _component_format(GLenum internal_format, unsigned component_count, GLenum component_type, bool is_integer = false)
    {
        return {.internal_format = internal_format, .component_count = component_count, .component_type = component_type, .packed_reverse_type = 0, .packed_type = 0, .is_integer = is_integer, .is_alpha_only = false};
    }

    constexpr FormatInfo _packed_format(GLenum internal_format, unsigned component_count, GLenum packed_reverse_type, GLenum packed_type, bool is_integer = false)
    {
        return {.internal_format = internal_format, .component_count = component_count, .component_type = 0, .packed_reverse_type = packed_reverse_type, .packed_type = packed_type, .is_integer = is_integer, .is_alpha_only = false};
    }

    std::optional<FormatInfo> _format_info_from(PixelFormat pixel_format)
    {
        switch (pixel_format)
        {
        case PixelFormat::R8_UNORM:             return _component_format(GL_R8, 1, GL_UNSIGNED_BYTE);
        case PixelFormat::R8_SNORM:             return _component_format(GL_R8_SNORM, 1, GL_BYTE);
        case PixelFormat::R8_UINT:              return _component_format(GL_R8UI, 1, GL_UNSIGNED_BYTE, true);
        case PixelFormat::R8_SINT:              return _component_format(GL_R8I, 1, GL_BYTE, true);
        case PixelFormat::R16_UNORM:            return _component_format(GL_R16, 1, GL_UNSIGNED_SHORT);
        case PixelFormat::R16_SNORM:            return _component_format(GL_R16_SNORM, 1, GL_SHORT);
        case PixelFormat::R16_UINT:             return _component_format(GL_R16UI, 1, GL_UNSIGNED_SHORT, true);
        case PixelFormat::R16_SINT:             return _component_format(GL_R16I, 1, GL_SHORT, true);
        case PixelFormat::R16_FLOAT:            return _component_format(GL_R16F, 1, GL_HALF_FLOAT);
        case PixelFormat::R32_UINT:             return _component_format(GL_R32UI, 1, GL_UNSIGNED_INT, true);
        case PixelFormat::R32_SINT:             return _component_format(GL_R32I, 1, GL_INT, true);
        case PixelFormat::R32_FLOAT:            return _component_format(GL_R32F, 1, GL_FLOAT);

        case PixelFormat::R8G8_UNORM:           return _component_format(GL_RG8, 2, GL_UNSIGNED_BYTE);
        case PixelFormat::R8G8_SNORM:           return _component_format(GL_RG8_SNORM, 2, GL_BYTE);
        case PixelFormat::R8G8_UINT:            return _component_format(GL_RG8UI, 2, GL_UNSIGNED_BYTE, true);
        case PixelFormat::R8G8_SINT:            return _component_format(GL_RG8I, 2, GL_BYTE, true);
        case PixelFormat::R16G16_UNORM:         return _component_format(GL_RG16, 2, GL_UNSIGNED_SHORT);
        case PixelFormat::R16G16_SNORM:         return _component_format(GL_RG16_SNORM, 2, GL_SHORT);
        case PixelFormat::R16G16_UINT:          return _component_format(GL_RG16UI, 2, GL_UNSIGNED_SHORT, true);
        case PixelFormat::R16G16_SINT:          return _component_format(GL_RG16I, 2, GL_SHORT, true);
        case PixelFormat::R16G16_FLOAT:         return _component_format(GL_RG16F, 2, GL_HALF_FLOAT);
        case PixelFormat::R32G32_UINT:          return _component_format(GL_RG32UI, 2, GL_UNSIGNED_INT, true);
        case PixelFormat::R32G32_SINT:          return _component_format(GL_RG32I, 2, GL_INT, true);
        case PixelFormat::R32G32_FLOAT:         return _component_format(GL_RG32F, 2, GL_FLOAT);

        case PixelFormat::R4G4B4X4_UNORM:       return _packed_format(GL_RGB4, 4, GL_UNSIGNED_SHORT_4_4_4_4_REV, GL_UNSIGNED_SHORT_4_4_4_4);
        case PixelFormat::R5G5B5X1_UNORM:       return _packed_format(GL_RGB5, 4, GL_UNSIGNED_SHORT_1_5_5_5_REV, GL_UNSIGNED_SHORT_5_5_5_1);
        case PixelFormat::R5G6B5_UNORM:         return _packed_format(GL_RGB565, 3, GL_UNSIGNED_SHORT_5_6_5_REV, GL_UNSIGNED_SHORT_5_6_5);

        case PixelFormat::R8G8B8_UNORM:         return _component_format(GL_RGB8, 3, GL_UNSIGNED_BYTE);
        case PixelFormat::R8G8B8_SNORM:         return _component_format(GL_RGB8_SNORM, 3, GL_BYTE);
        case PixelFormat::R8G8B8_UINT:          return _component_format(GL_RGB8UI, 3, GL_UNSIGNED_BYTE, true);
        case PixelFormat::R8G8B8_SINT:          return _component_format(GL_RGB8I, 3, GL_BYTE, true);
        case PixelFormat::R8G8B8X8_UNORM:       return _component_format(GL_RGB8, 4, GL_UNSIGNED_BYTE);
        case PixelFormat::R11G11B10_FLOAT:      return _packed_format(GL_R11F_G11F_B10F, 3, GL_UNSIGNED_INT_10F_11F_11F_REV, 0);
        case PixelFormat::R16G16B16_UNORM:      return _component_format(GL_RGB16, 3, GL_UNSIGNED_SHORT);
        case PixelFormat::R16G16B16_FLOAT:      return _component_format(GL_RGB16F, 3, GL_HALF_FLOAT);
        case PixelFormat::R32G32B32_UINT:       return _component_format(GL_RGB32UI, 3, GL_UNSIGNED_INT, true);
        case PixelFormat::R32G32B32_SINT:       return _component_format(GL_RGB32I, 3, GL_INT, true);
        case PixelFormat::R32G32B32_FLOAT:      return _component_format(GL_RGB32F, 3, GL_FLOAT);

        case PixelFormat::R4G4B4A4_UNORM:       return _packed_format(GL_RGBA4, 4, GL_UNSIGNED_SHORT_4_4_4_4_REV, GL_UNSIGNED_SHORT_4_4_4_4);
        case PixelFormat::R5G5B5A1_UNORM:       return _packed_format(GL_RGB5_A1, 4, GL_UNSIGNED_SHORT_1_5_5_5_REV, GL_UNSIGNED_SHORT_5_5_5_1);
        case PixelFormat::R8G8B8A8_UNORM:       return _component_format(GL_RGBA8, 4, GL_UNSIGNED_BYTE);
        case PixelFormat::R8G8B8A8_SNORM:       return _component_format(GL_RGBA8_SNORM, 4, GL_BYTE);
        case PixelFormat::R8G8B8A8_UINT:        return _component_format(GL_RGBA8UI, 4, GL_UNSIGNED_BYTE, true);
        case PixelFormat::R8G8B8A8_SINT:        return _component_format(GL_RGBA8I, 4, GL_BYTE, true);
        case PixelFormat::R10G10B10A2_UNORM:    return _packed_format(GL_RGB10_A2, 4, GL_UNSIGNED_INT_2_10_10_10_REV, GL_UNSIGNED_INT_10_10_10_2);
        case PixelFormat::R10G10B10A2_UINT:     return _packed_format(GL_RGB10_A2UI, 4, GL_UNSIGNED_INT_2_10_10_10_REV, GL_UNSIGNED_INT_10_10_10_2, true);
        case PixelFormat::R16G16B16A16_UNORM:   return _component_format(GL_RGBA16, 4, GL_UNSIGNED_SHORT);
        case PixelFormat::R16G16B16A16_SNORM:   return _component_format(GL_RGBA16_SNORM, 4, GL_SHORT);
        case PixelFormat::R16G16B16A16_UINT:    return _component_format(GL_RGBA16UI, 4, GL_UNSIGNED_SHORT, true);
        case PixelFormat::R16G16B16A16_SINT:    return _component_format(GL_RGBA16I, 4, GL_SHORT, true);
        case PixelFormat::R16G16B16A16_FLOAT:   return _component_format(GL_RGBA16F, 4, GL_HALF_FLOAT);
        case PixelFormat::R32G32B32A32_UINT:    return _component_format(GL_RGBA32UI, 4, GL_UNSIGNED_INT, true);
        case PixelFormat::R32G32B32A32_SINT:    return _component_format(GL_RGBA32I, 4, GL_INT, true);
        case PixelFormat::R32G32B32A32_FLOAT:   return _component_format(GL_RGBA32F, 4, GL_FLOAT);

        case PixelFormat::A8_UNORM:
            {
                FormatInfo format_info = _component_format(GL_R8, 1, GL_UNSIGNED_BYTE);
                format_info.is_alpha_only = true;
                return format_info;
            }

        default:
            return std::nullopt;
        }
    }

    GLenum _integer_format_from(GLenum format)
    {
        switch (format)
        {
        case GL_RED:    return GL_RED_INTEGER;
        case GL_RG:     return GL_RG_INTEGER;
        case GL_RGB:    return GL_RGB_INTEGER;
        case GL_RGBA:   return GL_RGBA_INTEGER;
        case GL_BGR:    return GL_BGR_INTEGER;
        case GL_BGRA:   return GL_BGRA_INTEGER;
        default:
            assert(false);
        }

        return format;
    }

} // namespace



    GLenum _gl_buffer_usage_from(graphics::meshes::MeshBufferUsage usage)
    {
        switch (usage)
        {
        case graphics::meshes::MeshBufferUsage::Immutable:  return GL_STATIC_DRAW; // Actually uses immutable storage.
        case graphics::meshes::MeshBufferUsage::Default:    return GL_STATIC_DRAW;
        case graphics::meshes::MeshBufferUsage::Dynamic:    return GL_DYNAMIC_DRAW;
        case graphics::meshes::MeshBufferUsage::Transient:  return GL_STREAM_DRAW;
        default:
            assert(false);
        }

        return GL_STATIC_DRAW;
    }

    GLenum _gl_index_type_from(graphics::meshes::IndexType index_type)
    {
        switch (index_type)
        {
        case graphics::meshes::IndexType::UINT16:   return GL_UNSIGNED_SHORT;
        case graphics::meshes::IndexType::UINT32:   return GL_UNSIGNED_INT;
        default:
            assert(false);
        }

        return GL_UNSIGNED_SHORT;
    }

    GLenum _gl_primitive_mode_from(graphics::meshes::Topology topology)
    {
        switch (topology)
        {
        case graphics::meshes::Topology::PointList:     return GL_POINTS;
        case graphics::meshes::Topology::LineList:      return GL_LINES;
        case graphics::meshes::Topology::LineStrip:     return GL_LINE_STRIP;
        case graphics::meshes::Topology::TriangleList:  return GL_TRIANGLES;
        case graphics::meshes::Topology::TriangleStrip: return GL_TRIANGLE_STRIP;
        default:
            assert(false);
        }

        return GL_TRIANGLES;
    }

    GLenum _gl_comparison_function_from(graphics::states::ComparisonFunction comparison_function)
    {
        switch (comparison_function)
        {
        case graphics::states::ComparisonFunction::Never:          return GL_NEVER;
        case graphics::states::ComparisonFunction::Less:           return GL_LESS;
        case graphics::states::ComparisonFunction::Equal:          return GL_EQUAL;
        case graphics::states::ComparisonFunction::LessEqual:      return GL_LEQUAL;
        case graphics::states::ComparisonFunction::Greater:        return GL_GREATER;
        case graphics::states::ComparisonFunction::NotEqual:       return GL_NOTEQUAL;
        case graphics::states::ComparisonFunction::GreaterEqual:   return GL_GEQUAL;
        case graphics::states::ComparisonFunction::Always:         return GL_ALWAYS;
        default:
            assert(false);
        }

        return GL_ALWAYS;
    }

    /**
     * Determines the OpenGL format of a texture whose pixel data in memory has the
     * specified pixel format and channel order. Returns an empty value if OpenGL
     * cannot take the pixel data as they are.
     */
    std::optional<GlPixelFormat> _gl_pixel_format_from(PixelFormat pixel_format, ChannelOrder channel_order)
    {
        const auto format_info = _format_info_from(pixel_format);
        if (!format_info)
            return std::nullopt;

        // The channel order is the order of the components in memory (with the
        // first one in the least significant bits of a packed format). Relative to
        // RGBA, the color components may be reversed (BGR), and the alpha component
        // may come first. Padding instead of alpha always comes last.
        const bool has_alpha = PixelLayout::determine_channel_count(pixel_format) == 4;
        const bool is_reversed = channel_order == ChannelOrder::ABGR || channel_order == ChannelOrder::BGRA;
        const bool is_alpha_first = has_alpha && (channel_order == ChannelOrder::ARGB || channel_order == ChannelOrder::ABGR);

        GLenum format = 0;
        GLenum type = 0;

        if (format_info->component_type == 0) // Packed format?
        {
            if (format_info->component_count == 3)
            {
                format = GL_RGB;
                type = is_reversed ? format_info->packed_type : format_info->packed_reverse_type;
            }
            else if (!is_alpha_first)
            {
                format = is_reversed ? GL_BGRA : GL_RGBA;
                type = format_info->packed_reverse_type;
            }
            else
            {
                format = is_reversed ? GL_RGBA : GL_BGRA;
                type = format_info->packed_type;
            }
        }
        else // Component format.
        {
            switch (format_info->component_count)
            {
            case 1:
                format = GL_RED;
                type = format_info->component_type;
                break;
            case 2:
                // There is no "GR" format.
                if (!is_reversed)
                {
                    format = GL_RG;
                    type = format_info->component_type;
                }
                break;
            case 3:
                format = is_reversed ? GL_BGR : GL_RGB;
                type = format_info->component_type;
                break;
            case 4:
                if (!is_alpha_first)
                {
                    format = is_reversed ? GL_BGRA : GL_RGBA;
                    type = format_info->component_type;
                }
                else if (format_info->component_type == GL_UNSIGNED_BYTE && !format_info->is_integer)
                {
                    // With the first component in the most significant byte, the
                    // alpha component ends up in the first byte in memory.
                    format = is_reversed ? GL_RGBA : GL_BGRA;
                    type = GL_UNSIGNED_INT_8_8_8_8;
                }
                break;
            default:
                assert(false);
            }
        }

        if (format == 0 || type == 0)
            return std::nullopt;

        if (format_info->is_integer)
            format = _integer_format_from(format);

        return GlPixelFormat{
            .internal_format = format_info->internal_format,
            .format = format,
            .type = type,
            .is_alpha_only = format_info->is_alpha_only,
        };
    }



} // namespace xl7::graphics::impl::opengl::mappings
