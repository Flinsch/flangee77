#ifndef FL7_GUI_CONFIG_DROPDOWNCONFIG_H
#define FL7_GUI_CONFIG_DROPDOWNCONFIG_H
#include "./FaceConfig.h"

#include <CoreLabs/string.h>

#include <optional>
#include <vector>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::DropDown`.
 */
struct DropDownConfig
    : FaceConfig
{
    std::optional<std::vector<cl7::u32string>> items;
    std::optional<int> selected_index;

}; // struct DropDownConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_DROPDOWNCONFIG_H
