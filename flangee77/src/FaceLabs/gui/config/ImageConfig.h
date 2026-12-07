#ifndef FL7_GUI_CONFIG_IMAGECONFIG_H
#define FL7_GUI_CONFIG_IMAGECONFIG_H

#include <MathLabs/Vector2.h>

#include <CoreLabs/string.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of an `Image`: the same fields, except `texture_id`,
 * which a configuration can only ever name, not point to directly: resolving
 * `texture_name` into the actual `Texture2D::Id` an `Image` holds (see
 * `TextureRegistry`) is left to whoever applies this (e.g., `faces::PictureBox`'s
 * own stock registration; see `register_stock_face_types()`), kept out of this
 * plain, non-owning DTO on purpose.
 */
struct ImageConfig
{
    std::optional<cl7::u8string> texture_name;

    std::optional<ml7::Vector2f> uv_min;
    std::optional<ml7::Vector2f> uv_max;
    std::optional<ml7::Vector2f> native_size;

}; // struct ImageConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_IMAGECONFIG_H
