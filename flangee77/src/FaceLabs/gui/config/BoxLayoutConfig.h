#ifndef FL7_GUI_CONFIG_BOXLAYOUTCONFIG_H
#define FL7_GUI_CONFIG_BOXLAYOUTCONFIG_H

#include "../Padding.h"
#include "../layout/BoxLayout.h"

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `layout::BoxLayout`.
 */
struct BoxLayoutConfig
{
    layout::BoxLayout::Orientation orientation = layout::BoxLayout::Orientation::Horizontal;
    std::optional<float> gap;
    std::optional<Padding> padding;

}; // struct BoxLayoutConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_BOXLAYOUTCONFIG_H
