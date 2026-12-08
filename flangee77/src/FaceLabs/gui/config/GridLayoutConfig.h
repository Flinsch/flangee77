#ifndef FL7_GUI_CONFIG_GRIDLAYOUTCONFIG_H
#define FL7_GUI_CONFIG_GRIDLAYOUTCONFIG_H

#include "../Padding.h"

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `layout::GridLayout`.
 */
struct GridLayoutConfig
{
    std::optional<float> row_gap;
    std::optional<float> column_gap;
    std::optional<Padding> padding;

}; // struct GridLayoutConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_GRIDLAYOUTCONFIG_H
