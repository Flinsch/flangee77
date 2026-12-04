#ifndef FL7_GUI_CONFIG_LABELCONFIG_H
#define FL7_GUI_CONFIG_LABELCONFIG_H
#include "./FaceConfig.h"

#include <CoreLabs/string.h>

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::Label`.
 */
struct LabelConfig
    : FaceConfig
{
    std::optional<cl7::u32string> text;

}; // struct LabelConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_LABELCONFIG_H
