#ifndef FL7_GUI_CONFIG_SLIDERCONFIG_H
#define FL7_GUI_CONFIG_SLIDERCONFIG_H
#include "./FaceConfig.h"

#include "../TrackControl.h"

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::Slider`. "orientation"/"value"/
 * "min"/"max" are all constructor arguments (`TrackControl::Orientation` isn't
 * settable after construction at all; see `register_stock_face_types()`'s own
 * custom `construct`), unlike "step"/"handle_fraction", each with their own
 * ordinary setter applied afterwards.
 */
struct SliderConfig
    : FaceConfig
{
    TrackControl::Orientation orientation = TrackControl::Orientation::Horizontal;
    float value = 0.0f;
    float min = 0.0f;
    float max = 1.0f;
    std::optional<float> step;
    std::optional<float> handle_fraction;

}; // struct SliderConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_SLIDERCONFIG_H
