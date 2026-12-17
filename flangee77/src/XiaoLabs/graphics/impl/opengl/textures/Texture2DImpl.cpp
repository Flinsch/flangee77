#include "Texture2DImpl.h"

#include "../../shared/textures/TextureDiscardPolicy.h"

#include <CoreLabs/logging.h>

#include <bit>



namespace xl7::graphics::impl::opengl::textures {



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    Texture2DImpl::Texture2DImpl(const CreateContext& ctx, const graphics::textures::Texture2DDesc& desc)
        : Texture2D(ctx, desc)
        , _gl_pixel_format(mappings::_gl_pixel_format_from(desc.pixel_format, get_channel_order()))
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool Texture2DImpl::_acquire_impl()
    {
        if (!_gl_pixel_format)
        {
            LOG_ERROR(u8"The pixel format and channel order of the " + get_qualified_identifier() + u8" are not supported.");
            return false;
        }

        const mappings::GlPixelFormat gl_pixel_format = *_gl_pixel_format;

        // Just like with Direct3D 11, a dynamic texture gets no mipmaps.
        _mip_levels = get_desc().mip_levels;
        if (get_desc().usage >= graphics::textures::TextureUsage::Dynamic && _mip_levels != 1)
        {
            _mip_levels = 1;
            LOG_WARNING(u8"A dynamic texture cannot have mipmaps, so the number of mipmap levels is set to 1.");
        }

        // The immutable storage requires the actual number of levels:
        // 0 means a full set, down to 1 by 1.
        const unsigned max_mip_levels = static_cast<unsigned>(std::bit_width((std::max)(get_width(), get_height())));
        if (_mip_levels == 0 || _mip_levels > max_mip_levels)
            _mip_levels = max_mip_levels;

        glCreateTextures(GL_TEXTURE_2D, 1, &_gl_texture);
        if (!_gl_texture)
        {
            LOG_ERROR(u8"The OpenGL texture object for the " + get_qualified_identifier() + u8" could not be created.");
            return false;
        }

        // An immutable storage also keeps a texture without mipmaps
        // complete under a minification filter that uses mipmaps.
        glTextureStorage2D(_gl_texture, static_cast<GLsizei>(_mip_levels), gl_pixel_format.internal_format, static_cast<GLsizei>(get_width()), static_cast<GLsizei>(get_height()));

        if (gl_pixel_format.is_alpha_only)
        {
            // Sample (0, 0, 0, a), just like Direct3D with DXGI_FORMAT_A8_UNORM.
            static constexpr GLint SWIZZLE[4] = {GL_ZERO, GL_ZERO, GL_ZERO, GL_RED};
            glTextureParameteriv(_gl_texture, GL_TEXTURE_SWIZZLE_RGBA, SWIZZLE);
        }

        if (get_dirty_state().is_dirty())
        {
            glTextureSubImage2D(_gl_texture, 0, 0, 0, static_cast<GLsizei>(get_width()), static_cast<GLsizei>(get_height()), gl_pixel_format.format, gl_pixel_format.type, get_data().data());

            if (_mip_levels != 1)
                _upload_mipmaps(gl_pixel_format);
        }

        return true;
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool Texture2DImpl::_dispose_impl()
    {
        if (_gl_texture)
        {
            glDeleteTextures(1, &_gl_texture);
            _gl_texture = 0;
        }

        return true;
    }

    /**
     * Flushes recent changes made to the local data copy by transferring them
     * "dirty" parts to the hardware and returns true after a successful transfer.
     */
    bool Texture2DImpl::_flush_data_impl()
    {
        static constexpr shared::textures::TextureDiscardPolicy discard_policy;

        if (!_gl_texture || !_gl_pixel_format)
            return false;

        const mappings::GlPixelFormat gl_pixel_format = *_gl_pixel_format;

        const auto& dirty_state = get_dirty_state();

        const auto update = discard_policy.recommend(
            dirty_state.is_all_dirty(),
            dirty_state.region().generalize(),
            get_desc().extent.generalize(),
            get_bytes_per_pixel(),
            get_desc().usage);

        // Discarding the old content spares the driver from preserving it
        // (the counterpart of D3D11_MAP_WRITE_DISCARD and D3D11_COPY_DISCARD).
        if (update.discard && update.region.width == get_width() && update.region.height == get_height())
            glInvalidateTexImage(_gl_texture, 0);

        // The source rows are those of the whole local data copy.
        const std::byte* src = get_data().data() + static_cast<ptrdiff_t>((update.region.y * get_width() + update.region.x) * get_bytes_per_pixel());
        glPixelStorei(GL_UNPACK_ROW_LENGTH, static_cast<GLint>(get_width()));
        glTextureSubImage2D(_gl_texture, 0, static_cast<GLint>(update.region.x), static_cast<GLint>(update.region.y), static_cast<GLsizei>(update.region.width), static_cast<GLsizei>(update.region.height), gl_pixel_format.format, gl_pixel_format.type, src);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        if (_mip_levels != 1)
            _upload_mipmaps(gl_pixel_format);

        return true;
    }



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Generates the mipmaps from the local data copy and uploads them to the
     * mipmap levels after the first one.
     */
    void Texture2DImpl::_upload_mipmaps(const mappings::GlPixelFormat& gl_pixel_format)
    {
        const std::vector<images::Image> mipmaps = create_mipmaps();

        unsigned mip_level = 1;
        for (const auto& mipmap : mipmaps)
        {
            if (mip_level >= _mip_levels)
                break;

            glTextureSubImage2D(_gl_texture, static_cast<GLint>(mip_level), 0, 0, static_cast<GLsizei>(mipmap.get_width()), static_cast<GLsizei>(mipmap.get_height()), gl_pixel_format.format, gl_pixel_format.type, mipmap.get_data().data());

            ++mip_level;
        } // for each mip level
    }



} // namespace xl7::graphics::impl::opengl::textures
