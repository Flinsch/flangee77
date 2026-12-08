#ifndef FL7_GUI_CONFIG_SCROLLPANELCONFIG_H
#define FL7_GUI_CONFIG_SCROLLPANELCONFIG_H
#include "./FaceConfig.h"

#include "../ScrollBarVisibility.h"

#include <MathLabs/Vector2.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::ScrollPanel`. "layout"/"children" apply
 * to its content area , not the panel itself; see `FaceBuilder`'s own doc comment;
 * also see `register_stock_face_types()`.
 */
struct ScrollPanelConfig
    : FaceConfig
{
    std::optional<ml7::Vector2f> content_size;
    std::optional<float> wheel_step;
    std::optional<bool> vertical_scroll_enabled;
    std::optional<bool> horizontal_scroll_enabled;
    std::optional<ScrollBarVisibility> vertical_scroll_bar_visibility;
    std::optional<ScrollBarVisibility> horizontal_scroll_bar_visibility;

}; // struct ScrollPanelConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_SCROLLPANELCONFIG_H
