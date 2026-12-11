#ifndef XL7_GRAPHICS_TEXTURES_CUBEMAP_H
#define XL7_GRAPHICS_TEXTURES_CUBEMAP_H
#include "./Texture.h"

#include "./CubemapDesc.h"
#include "./CubemapUpdater.h"



namespace xl7::graphics::textures {



class Cubemap
    : public resources::ResourceBase<Cubemap, Texture>
{

public:
    Cubemap() = delete;

    Cubemap(const Cubemap&) = delete;
    Cubemap& operator=(const Cubemap&) = delete;
    Cubemap(Cubemap&&) = delete;
    Cubemap& operator=(Cubemap&&) = delete;



    /**
     * Returns the specific type of the resource, as a "human-friendly" string.
     */
    cl7::u8string_view get_type_string() const override { return u8"cubemap"; }

    // NOLINTBEGIN(bugprone-derived-method-shadowing-base-method): Deliberately refines the base class's getters with the more specific types.
    /**
     * Returns the descriptor of the cubemap.
     */
    const CubemapDesc& get_desc() const { return _desc; }

    /**
     * Returns the extent of each face, in pixels.
     */
    const TextureExtent2D& get_extent() const { return _desc.extent; }
    // NOLINTEND(bugprone-derived-method-shadowing-base-method)

    /**
     * Returns an "image view" of the specified texture face data.
     */
    images::Image as_image(CubemapFace face) const { return _as_image(static_cast<unsigned>(face)); }

    /**
     * Creates and returns mipmaps of the specified texture face "image".
     */
    std::vector<images::Image> create_mipmaps(CubemapFace face, images::ResamplingMethod resampling_method = images::ResamplingMethod::LinearInterpolation) const { return _create_mipmaps(static_cast<unsigned>(face), resampling_method); }



protected:

    Cubemap(const CreateContext& ctx, const CubemapDesc& desc);

    ~Cubemap() override = default;



private:
    /**
     * The descriptor of the cubemap.
     */
    const CubemapDesc _desc;

}; // class Cubemap



} // namespace xl7::graphics::textures

#endif // XL7_GRAPHICS_TEXTURES_CUBEMAP_H
