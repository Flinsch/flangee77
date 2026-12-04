#ifndef FL7_GUI_CONFIG_BUTTONCONFIG_H
#define FL7_GUI_CONFIG_BUTTONCONFIG_H
#include "./FaceConfig.h"

#include <CoreLabs/string.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::Button`.
 */
struct ButtonConfig
    : FaceConfig
{
    std::optional<cl7::u32string> text;

}; // struct ButtonConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_BUTTONCONFIG_H
