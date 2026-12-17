#ifndef XL7_GRAPHICS_IMPL_OPENGL_TEXTURES_TEXTURE2DIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_TEXTURES_TEXTURE2DIMPL_H
#include "../../../textures/Texture2D.h"

#include "../prerequisites.h"
#include "../mappings.h"



namespace xl7::graphics::impl::opengl {
    class ResourceFactoryImpl;
namespace textures {



class Texture2DImpl final
    : public graphics::textures::Texture2D
{

public:
    class Attorney
    {
        static Texture2DImpl* create(const CreateContext& ctx, const graphics::textures::Texture2DDesc& desc) { return new Texture2DImpl(ctx, desc); }
        friend class opengl::ResourceFactoryImpl;
    };



    Texture2DImpl() = delete;

    Texture2DImpl(const Texture2DImpl&) = delete;
    Texture2DImpl& operator=(const Texture2DImpl&) = delete;
    Texture2DImpl(Texture2DImpl&&) = delete;
    Texture2DImpl& operator=(Texture2DImpl&&) = delete;



    /**
     * Returns the name of the OpenGL texture object.
     */
    GLuint get_gl_texture() const { return _gl_texture; }



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    explicit Texture2DImpl(const CreateContext& ctx, const graphics::textures::Texture2DDesc& desc);
    ~Texture2DImpl() override = default;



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

    /**
     * Flushes recent changes made to the local data copy by transferring them
     * "dirty" parts to the hardware and returns true after a successful transfer.
     */
    bool _flush_data_impl() override;



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Generates the mipmaps from the local data copy and uploads them to the
     * mipmap levels after the first one.
     */
    void _upload_mipmaps(const mappings::GlPixelFormat& gl_pixel_format);



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The OpenGL format of the texture (if supported).
     */
    std::optional<mappings::GlPixelFormat> _gl_pixel_format;

    /**
     * The actual number of mipmap levels.
     */
    unsigned _mip_levels = 1;

    /**
     * The name of the OpenGL texture object.
     */
    GLuint _gl_texture = 0;

}; // class Texture2DImpl



} // namespace textures
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_TEXTURES_TEXTURE2DIMPL_H
