#ifndef FL7_GUI_CONFIG_GRIDLAYOUTSLOTCONFIG_H
#define FL7_GUI_CONFIG_GRIDLAYOUTSLOTCONFIG_H

#include <CoreLabs/root.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `layout::GridLayout`'s per-child "layout_slot"
 * (see `FaceBuilder`'s own doc comment); meaningless for any other layout type.
 * "row"/"column" have no sensible default: a grid cell with neither simply isn't
 * meaningful to place at all (see `FaceBuilder`).
 */
struct GridLayoutSlotConfig
{
    std::optional<size_t> row;
    std::optional<size_t> column;

}; // struct GridLayoutSlotConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_GRIDLAYOUTSLOTCONFIG_H
