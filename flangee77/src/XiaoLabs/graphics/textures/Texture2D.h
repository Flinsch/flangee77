#ifndef XL7_GRAPHICS_TEXTURES_TEXTURE2D_H
#define XL7_GRAPHICS_TEXTURES_TEXTURE2D_H
#include "./Texture.h"

#include "./Texture2DDesc.h"
#include "./Texture2DUpdater.h"



namespace xl7::graphics::textures {



class Texture2D
    : public resources::UpdatableResource<Texture2D, Texture2DUpdater, Texture>
{

public:
    Texture2D() = delete;

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;
    Texture2D(Texture2D&&) = delete;
    Texture2D& operator=(Texture2D&&) = delete;



    /**
     * Returns the specific type of the resource, as a "human-friendly" string.
     */
    cl7::u8string_view get_type_string() const override { return u8"2D texture"; }

    // NOLINTBEGIN(bugprone-derived-method-shadowing-base-method): Deliberately refines the base class's getters with the more specific types.
    /**
     * Returns the descriptor of the 2D texture.
     */
    const Texture2DDesc& get_desc() const { return _desc; }

    /**
     * Returns the extent of the texture, in pixels.
     */
    const TextureExtent2D& get_extent() const { return _desc.extent; }
    // NOLINTEND(bugprone-derived-method-shadowing-base-method)



    /**
     * Returns an "image view" of the texture data.
     */
    images::Image as_image() const { return _as_image(0); }

    /**
     * Creates and returns mipmaps of the texture "image".
     */
    std::vector<images::Image> create_mipmaps(images::ResamplingMethod resampling_method = images::ResamplingMethod::LinearInterpolation) const { return _create_mipmaps(0, resampling_method); }



protected:

    Texture2D(const CreateContext& ctx, const Texture2DDesc& desc);

    ~Texture2D() override = default;



private:
    /**
     * The descriptor of the 2D texture.
     */
    const Texture2DDesc _desc;

}; // class Texture2D



} // namespace xl7::graphics::textures

#endif // XL7_GRAPHICS_TEXTURES_TEXTURE2D_H
