#ifndef FL7_GUI_CONFIG_CHECKBOXCONFIG_H
#define FL7_GUI_CONFIG_CHECKBOXCONFIG_H
#include "./FaceConfig.h"

#include <CoreLabs/string.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::CheckBox`.
 */
struct CheckBoxConfig
    : FaceConfig
{
    std::optional<bool> checked;
    std::optional<cl7::u32string> text;

}; // struct CheckBoxConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_CHECKBOXCONFIG_H
