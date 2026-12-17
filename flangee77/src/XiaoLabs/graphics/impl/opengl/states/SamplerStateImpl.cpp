#include "SamplerStateImpl.h"

#include "../../../GraphicsSystem.h"

#include <CoreLabs/logging.h>

#include <algorithm>



namespace xl7::graphics::impl::opengl::states {



namespace {

    GLint _gl_min_filter_from(graphics::states::MinMagFilterType min_filter_type, graphics::states::MipFilterType mip_filter_type)
    {
        const bool is_point = min_filter_type == graphics::states::MinMagFilterType::Point;

        switch (mip_filter_type)
        {
        case graphics::states::MipFilterType::None:     return static_cast<GLint>(is_point ? GL_NEAREST : GL_LINEAR);
        case graphics::states::MipFilterType::Point:    return static_cast<GLint>(is_point ? GL_NEAREST_MIPMAP_NEAREST : GL_LINEAR_MIPMAP_NEAREST);
        default:                                        return static_cast<GLint>(is_point ? GL_NEAREST_MIPMAP_LINEAR : GL_LINEAR_MIPMAP_LINEAR);
        }
    }

    GLint _gl_wrap_mode_from(graphics::states::AddressMode address_mode)
    {
        switch (address_mode)
        {
        case graphics::states::AddressMode::Wrap:       return GL_REPEAT;
        case graphics::states::AddressMode::Mirror:     return GL_MIRRORED_REPEAT;
        case graphics::states::AddressMode::Clamp:      return GL_CLAMP_TO_EDGE;
        case graphics::states::AddressMode::Border:     return GL_CLAMP_TO_BORDER;
        case graphics::states::AddressMode::MirrorOnce: return GL_MIRROR_CLAMP_TO_EDGE;
        default:
            assert(false);
        }

        return GL_CLAMP_TO_EDGE;
    }

} // namespace



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    SamplerStateImpl::SamplerStateImpl(const CreateContext& ctx, const graphics::states::SamplerStateDesc& desc)
        : SamplerState(ctx, desc)
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool SamplerStateImpl::_acquire_impl()
    {
        glCreateSamplers(1, &_gl_sampler);
        if (!_gl_sampler)
        {
            LOG_ERROR(u8"The OpenGL sampler object for the " + get_qualified_identifier() + u8" could not be created.");
            return false;
        }

        const auto& desc = get_desc();

        // Just like Direct3D 11, use anisotropic filtering only if it is requested
        // for all of minification, magnification, and mipmapping. Otherwise, any
        // anisotropic filtering falls back to linear filtering.
        const bool is_anisotropic =
            desc.min_filter_type == graphics::states::MinMagFilterType::Anisotropic &&
            desc.mag_filter_type == graphics::states::MinMagFilterType::Anisotropic &&
            desc.mip_filter_type == graphics::states::MipFilterType::Anisotropic;

        const auto min_filter_type = desc.min_filter_type == graphics::states::MinMagFilterType::Anisotropic ? graphics::states::MinMagFilterType::Linear : desc.min_filter_type;
        const auto mag_filter_type = desc.mag_filter_type == graphics::states::MinMagFilterType::Anisotropic ? graphics::states::MinMagFilterType::Linear : desc.mag_filter_type;
        const auto mip_filter_type = desc.mip_filter_type == graphics::states::MipFilterType::Anisotropic ? graphics::states::MipFilterType::Linear : desc.mip_filter_type;

        // Without mipmapping ("None"), only the base level is sampled.
        glSamplerParameteri(_gl_sampler, GL_TEXTURE_MIN_FILTER, _gl_min_filter_from(min_filter_type, mip_filter_type));
        glSamplerParameteri(_gl_sampler, GL_TEXTURE_MAG_FILTER, static_cast<GLint>(mag_filter_type == graphics::states::MinMagFilterType::Point ? GL_NEAREST : GL_LINEAR));

        glSamplerParameteri(_gl_sampler, GL_TEXTURE_WRAP_S, _gl_wrap_mode_from(desc.address_u));
        glSamplerParameteri(_gl_sampler, GL_TEXTURE_WRAP_T, _gl_wrap_mode_from(desc.address_v));
        glSamplerParameteri(_gl_sampler, GL_TEXTURE_WRAP_R, _gl_wrap_mode_from(desc.address_w));

        glSamplerParameterfv(_gl_sampler, GL_TEXTURE_BORDER_COLOR, desc.border_color.get_rgba().data());

        glSamplerParameterf(_gl_sampler, GL_TEXTURE_LOD_BIAS, desc.lod_bias);
        glSamplerParameterf(_gl_sampler, GL_TEXTURE_MIN_LOD, desc.min_lod);
        glSamplerParameterf(_gl_sampler, GL_TEXTURE_MAX_LOD, desc.max_lod);

        // The parameter is only known if anisotropic filtering is supported at all.
        const unsigned max_anisotropy = GraphicsSystem::instance().get_rendering_device()->get_capabilities().max_anisotropy;
        if (is_anisotropic && max_anisotropy > 1)
            glSamplerParameterf(_gl_sampler, GL_TEXTURE_MAX_ANISOTROPY, static_cast<GLfloat>(std::clamp(desc.max_anisotropy, 1u, max_anisotropy)));

        return true;
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool SamplerStateImpl::_dispose_impl()
    {
        if (_gl_sampler)
        {
            glDeleteSamplers(1, &_gl_sampler);
            _gl_sampler = 0;
        }

        return true;
    }



} // namespace xl7::graphics::impl::opengl::states
