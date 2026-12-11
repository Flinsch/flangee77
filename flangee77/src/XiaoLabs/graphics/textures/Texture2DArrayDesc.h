#ifndef XL7_GRAPHICS_TEXTURES_TEXTURE2DARRAYDESC_H
#define XL7_GRAPHICS_TEXTURES_TEXTURE2DARRAYDESC_H
#include "./TextureDesc.h"

#include "./TextureExtent2D.h"



namespace xl7::graphics::textures {



struct Texture2DArrayDesc
{

    /** Identifies how the texture is expected to be updated. */
    TextureUsage usage;

    /** The pixel format. */
    PixelFormat pixel_format;
    /** The preferred channel order. (The actual channel order may vary depending on hardware capabilities.) */
    ChannelOrder preferred_channel_order;

    /** The maximum number of mipmap levels. (Use 1 for a multisampled texture; or 0 to generate a full set of subtextures, down to 1 by 1). */
    unsigned mip_levels;

    /** The extent of each texture, in pixels. */
    TextureExtent2D extent;

    /** The number of texture layers in the texture array. */
    unsigned layer_count;



    bool operator==(const Texture2DArrayDesc& other) const = default;

}; // struct Texture2DArrayDesc



} // namespace xl7::graphics::textures

#endif // XL7_GRAPHICS_TEXTURES_TEXTURE2DARRAYDESC_H
