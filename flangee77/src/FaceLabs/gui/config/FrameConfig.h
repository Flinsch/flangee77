#ifndef FL7_GUI_CONFIG_FRAMECONFIG_H
#define FL7_GUI_CONFIG_FRAMECONFIG_H
#include "./FaceConfig.h"

#include <CoreLabs/string.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::Frame`'s own instance properties (its
 * "title"/"horizontal_resize_enabled"/"vertical_resize_enabled", plus `FaceConfig`'s
 * common fields), applied onto an already-constructed frame via
 * `apply_frame_config()`, not through `FaceBuilder::register_type()`/`build_face()`
 * like every other stock face type: a top-level window needs deliberate
 * placement/wiring in its own app code, not a spot in some other face's "children"
 * list. See `apply_frame_config()`'s own doc comment.
 */
struct FrameConfig
    : FaceConfig
{
    std::optional<cl7::u32string> title;
    std::optional<bool> horizontal_resize_enabled;
    std::optional<bool> vertical_resize_enabled;

}; // struct FrameConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_FRAMECONFIG_H
