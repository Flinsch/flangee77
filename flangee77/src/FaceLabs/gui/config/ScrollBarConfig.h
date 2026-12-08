#ifndef FL7_GUI_CONFIG_SCROLLBARCONFIG_H
#define FL7_GUI_CONFIG_SCROLLBARCONFIG_H
#include "./FaceConfig.h"

#include "../TrackControl.h"

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::ScrollBar`. "orientation"/
 * "visible_fraction"/"value"/"min"/"max"/"show_buttons" are all constructor
 * arguments (see `register_stock_face_types()`'s own custom `construct`); "step"
 * isn't one of those (unlike `faces::Slider`'s own, see `SliderConfig`), applied
 * via its own ordinary setter instead.
 */
struct ScrollBarConfig
    : FaceConfig
{
    TrackControl::Orientation orientation = TrackControl::Orientation::Vertical;
    float visible_fraction = 1.0f;
    float value = 0.0f;
    float min = 0.0f;
    float max = 1.0f;
    bool show_buttons = true;
    std::optional<float> step;

}; // struct ScrollBarConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_SCROLLBARCONFIG_H
