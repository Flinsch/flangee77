#ifndef FL7_GUI_CONFIG_LISTBOXCONFIG_H
#define FL7_GUI_CONFIG_LISTBOXCONFIG_H
#include "./FaceConfig.h"

#include <CoreLabs/string.h>

#include <optional>
#include <vector>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::ListBox`. "items" are text-only (each
 * becomes a `faces::Label` item, same as `DropDownConfig`'s own "items"), not the
 * arbitrary `Face` items `ListBox::add_item<TFace>()` itself actually supports;
 * see `register_stock_face_types()`.
 */
struct ListBoxConfig
    : FaceConfig
{
    std::optional<std::vector<cl7::u32string>> items;
    std::optional<int> selected_index;
    std::optional<float> row_height;

}; // struct ListBoxConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_LISTBOXCONFIG_H
