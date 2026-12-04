#ifndef FL7_GUI_CONFIG_TEXTFIELDCONFIG_H
#define FL7_GUI_CONFIG_TEXTFIELDCONFIG_H
#include "./FaceConfig.h"

#include "../ScrollBarVisibility.h"

#include <CoreLabs/string.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::TextField`.
 */
struct TextFieldConfig
    : FaceConfig
{
    std::optional<cl7::u32string> text;
    std::optional<bool> multiline_enabled;
    std::optional<ScrollBarVisibility> scroll_bar_visibility;

}; // struct TextFieldConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_TEXTFIELDCONFIG_H
