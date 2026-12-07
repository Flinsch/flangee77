#ifndef FL7_GUI_CONFIG_RADIOBUTTONCONFIG_H
#define FL7_GUI_CONFIG_RADIOBUTTONCONFIG_H
#include "./FaceConfig.h"

#include <CoreLabs/string.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::RadioButton`. Unlike every other field
 * here, `group` isn't optional: a radio button with no group to be mutually
 * exclusive within isn't a meaningful one, so leaving it out (or giving an empty
 * string) fails this face's construction; see `register_stock_face_types()`.
 */
struct RadioButtonConfig
    : FaceConfig
{
    cl7::u8string group;
    std::optional<bool> checked;
    std::optional<cl7::u32string> text;

}; // struct RadioButtonConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_RADIOBUTTONCONFIG_H
