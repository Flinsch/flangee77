#include "BlendStateImpl.h"



namespace xl7::graphics::impl::opengl::states {



namespace {

    GLenum _gl_blend_factor_from(graphics::states::BlendFactor blend_factor)
    {
        switch (blend_factor)
        {
        case graphics::states::BlendFactor::Zero:           return GL_ZERO;
        case graphics::states::BlendFactor::One:            return GL_ONE;
        case graphics::states::BlendFactor::SrcColor:       return GL_SRC_COLOR;
        case graphics::states::BlendFactor::InvSrcColor:    return GL_ONE_MINUS_SRC_COLOR;
        case graphics::states::BlendFactor::SrcAlpha:       return GL_SRC_ALPHA;
        case graphics::states::BlendFactor::InvSrcAlpha:    return GL_ONE_MINUS_SRC_ALPHA;
        case graphics::states::BlendFactor::DestAlpha:      return GL_DST_ALPHA;
        case graphics::states::BlendFactor::InvDestAlpha:   return GL_ONE_MINUS_DST_ALPHA;
        case graphics::states::BlendFactor::DestColor:      return GL_DST_COLOR;
        case graphics::states::BlendFactor::InvDestColor:   return GL_ONE_MINUS_DST_COLOR;
        case graphics::states::BlendFactor::SrcAlphaSat:    return GL_SRC_ALPHA_SATURATE;
        case graphics::states::BlendFactor::BlendFactor:    return GL_CONSTANT_COLOR;
        case graphics::states::BlendFactor::InvBlendFactor: return GL_ONE_MINUS_CONSTANT_COLOR;
        default:
            assert(false);
        }

        return GL_ONE;
    }

    GLenum _gl_blend_equation_from(graphics::states::BlendOperation blend_operation)
    {
        switch (blend_operation)
        {
        case graphics::states::BlendOperation::Add:         return GL_FUNC_ADD;
        case graphics::states::BlendOperation::Subtract:    return GL_FUNC_SUBTRACT;
        case graphics::states::BlendOperation::RevSubtract: return GL_FUNC_REVERSE_SUBTRACT;
        case graphics::states::BlendOperation::Min:         return GL_MIN;
        case graphics::states::BlendOperation::Max:         return GL_MAX;
        default:
            assert(false);
        }

        return GL_FUNC_ADD;
    }

    GLboolean _has_channel(ChannelFlags channel_flags, ChannelFlags channel)
    {
        return (channel_flags & channel) == channel ? GL_TRUE : GL_FALSE;
    }

} // namespace



    /**
     * Maps the specified blend state descriptor to corresponding OpenGL values.
     */
    BlendStateImpl::GlValues BlendStateImpl::map_gl_values(const graphics::states::BlendStateDesc& desc)
    {
        return {
            .is_blending_enabled = desc.is_blending_enabled,
            .src_color_factor = _gl_blend_factor_from(desc.src_color_factor),
            .dest_color_factor = _gl_blend_factor_from(desc.dest_color_factor),
            .color_operation = _gl_blend_equation_from(desc.color_operation),
            .src_alpha_factor = _gl_blend_factor_from(desc.src_alpha_factor),
            .dest_alpha_factor = _gl_blend_factor_from(desc.dest_alpha_factor),
            .alpha_operation = _gl_blend_equation_from(desc.alpha_operation),
            .color_mask = {
                _has_channel(desc.channel_write_flags, ChannelFlags::Red),
                _has_channel(desc.channel_write_flags, ChannelFlags::Green),
                _has_channel(desc.channel_write_flags, ChannelFlags::Blue),
                _has_channel(desc.channel_write_flags, ChannelFlags::Alpha),
            },
        };
    }



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    BlendStateImpl::BlendStateImpl(const CreateContext& ctx, const graphics::states::BlendStateDesc& desc)
        : BlendState(ctx, desc)
        , _gl_values(map_gl_values(desc))
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool BlendStateImpl::_acquire_impl()
    {
        return true;
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool BlendStateImpl::_dispose_impl()
    {
        return true;
    }



} // namespace xl7::graphics::impl::opengl::states
