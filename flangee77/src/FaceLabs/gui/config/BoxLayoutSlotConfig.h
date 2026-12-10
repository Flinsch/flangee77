#ifndef FL7_GUI_CONFIG_BOXLAYOUTSLOTCONFIG_H
#define FL7_GUI_CONFIG_BOXLAYOUTSLOTCONFIG_H

#include <CoreLabs/root.h>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `layout::BoxLayout`'s per-child "layout_slot"
 * (see `FaceBuilder`'s own doc comment); meaningless for any other layout type.
 */
struct BoxLayoutSlotConfig
{
    std::optional<float> stretch;

}; // struct BoxLayoutSlotConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_BOXLAYOUTSLOTCONFIG_H
