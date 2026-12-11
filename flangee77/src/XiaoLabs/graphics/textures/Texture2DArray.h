#ifndef XL7_GRAPHICS_TEXTURES_TEXTURE2DARRAY_H
#define XL7_GRAPHICS_TEXTURES_TEXTURE2DARRAY_H
#include "./Texture.h"

#include "./Texture2DArrayDesc.h"
#include "./Texture2DArrayUpdater.h"



namespace xl7::graphics::textures {



class Texture2DArray
    : public resources::ResourceBase<Texture2DArray, Texture>
{

public:
    Texture2DArray() = delete;

    Texture2DArray(const Texture2DArray&) = delete;
    Texture2DArray& operator=(const Texture2DArray&) = delete;
    Texture2DArray(Texture2DArray&&) = delete;
    Texture2DArray& operator=(Texture2DArray&&) = delete;



    /**
     * Returns the specific type of the resource, as a "human-friendly" string.
     */
    cl7::u8string_view get_type_string() const override { return u8"2D array texture"; }

    // NOLINTBEGIN(bugprone-derived-method-shadowing-base-method): Deliberately refines the base class's getters with the more specific types.
    /**
     * Returns the descriptor of the 2D array texture.
     */
    const Texture2DArrayDesc& get_desc() const { return _desc; }

    /**
     * Returns the extent of each texture, in pixels.
     */
    const TextureExtent2D& get_extent() const { return _desc.extent; }
    // NOLINTEND(bugprone-derived-method-shadowing-base-method)



    /**
     * Returns an "image view" of the specified texture layer data.
     */
    images::Image as_image(unsigned layer) const { return _as_image(layer); }

    /**
     * Creates and returns mipmaps of the specified texture layer "image".
     */
    std::vector<images::Image> create_mipmaps(unsigned layer, images::ResamplingMethod resampling_method = images::ResamplingMethod::LinearInterpolation) const { return _create_mipmaps(layer, resampling_method); }



protected:

    Texture2DArray(const CreateContext& ctx, const Texture2DArrayDesc& desc);

    ~Texture2DArray() override = default;



private:
    /**
     * The descriptor of the 2D array texture.
     */
    const Texture2DArrayDesc _desc;

}; // class Texture2DArray



} // namespace xl7::graphics::textures

#endif // XL7_GRAPHICS_TEXTURES_TEXTURE2DARRAY_H
