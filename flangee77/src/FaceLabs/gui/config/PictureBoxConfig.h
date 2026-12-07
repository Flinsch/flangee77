#ifndef FL7_GUI_CONFIG_PICTUREBOXCONFIG_H
#define FL7_GUI_CONFIG_PICTUREBOXCONFIG_H
#include "./FaceConfig.h"

#include "./ImageConfig.h"

#include "../HasImage.h"

#include <optional>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `faces::PictureBox`.
 */
struct PictureBoxConfig
    : FaceConfig
{
    std::optional<ImageConfig> image;
    std::optional<ImageScaleMode> image_scale_mode;

}; // struct PictureBoxConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_PICTUREBOXCONFIG_H
