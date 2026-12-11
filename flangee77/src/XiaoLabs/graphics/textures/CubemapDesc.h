#ifndef XL7_GRAPHICS_TEXTURES_CUBEMAPDESC_H
#define XL7_GRAPHICS_TEXTURES_CUBEMAPDESC_H
#include "./TextureDesc.h"

#include "./TextureExtent2D.h"



namespace xl7::graphics::textures {



struct CubemapDesc
{

    /** Identifies how the texture is expected to be updated. */
    TextureUsage usage;

    /** The pixel format. */
    PixelFormat pixel_format;
    /** The preferred channel order. (The actual channel order may vary depending on hardware capabilities.) */
    ChannelOrder preferred_channel_order;

    /** The maximum number of mipmap levels. (Use 1 for a multisampled texture; or 0 to generate a full set of subtextures, down to 1 by 1). */
    unsigned mip_levels;

    /** The extent of each face, in pixels. */
    TextureExtent2D extent;



    bool operator==(const CubemapDesc& other) const = default;

}; // struct CubemapDesc



} // namespace xl7::graphics::textures

#endif // XL7_GRAPHICS_TEXTURES_CUBEMAPDESC_H
