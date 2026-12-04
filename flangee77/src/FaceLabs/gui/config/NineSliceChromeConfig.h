#ifndef FL7_GUI_CONFIG_NINESLICECHROMECONFIG_H
#define FL7_GUI_CONFIG_NINESLICECHROMECONFIG_H

#include "../Padding.h"

#include <MathLabs/Vector2.h>

#include <CoreLabs/string.h>

#include <optional>
#include <unordered_map>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `NineSliceChrome`: the same fields, except
 * `texture_id`, which a configuration can only ever name, not point to directly:
 * resolving `texture_name` into the actual `Texture2D::Id` a `NineSliceChrome`
 * holds is a separate step (see `TextureRegistry`, `ChromeLoader`), kept out of
 * this plain, non-owning DTO on purpose.
 */
struct NineSliceChromeConfig
{
    std::optional<cl7::u8string> texture_name;

    std::optional<ml7::Vector2f> uv_min;
    std::optional<ml7::Vector2f> uv_max;
    std::optional<ml7::Vector2f> sprite_size;

    std::optional<Padding> inset;

}; // struct NineSliceChromeConfig



/**
 * A named collection of `NineSliceChromeConfig`s, keyed exactly as `ChromeManager`
 * itself is (one entry per chrome name), for a configuration file that defines
 * several named chromes at once (e.g., every sprite of a shared chrome texture
 * atlas).
 */
struct ChromeSetConfig
{
    std::unordered_map<cl7::u8string, NineSliceChromeConfig, cl7::string_hash<>, std::equal_to<>> chromes;

}; // struct ChromeSetConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_NINESLICECHROMECONFIG_H
