#ifndef XL7_GRAPHICS_SHADERS_SHADINGLANGUAGE_H
#define XL7_GRAPHICS_SHADERS_SHADINGLANGUAGE_H

#include <CoreLabs/string.h>



namespace xl7::graphics::shaders {



/**
 * The high-level shading language of a rendering backend.
 */
enum struct ShadingLanguage
{
    Unknown,
    /** The High-Level Shading Language of Direct3D. */
    HLSL,
    /** The OpenGL Shading Language. */
    GLSL,
};



    /**
     * Returns the file extension (including the leading dot) of the source files in
     * the specified shading language. Returns an empty string if the language is
     * unknown.
     */
    constexpr cl7::u8string_view get_source_file_extension(ShadingLanguage shading_language)
    {
        switch (shading_language)
        {
        case ShadingLanguage::HLSL: return u8".hlsl";
        case ShadingLanguage::GLSL: return u8".glsl";
        default:
            return u8"";
        }
    }



} // namespace xl7::graphics::shaders

#endif // XL7_GRAPHICS_SHADERS_SHADINGLANGUAGE_H
