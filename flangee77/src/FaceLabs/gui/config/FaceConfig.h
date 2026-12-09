#ifndef FL7_GUI_CONFIG_FACECONFIG_H
#define FL7_GUI_CONFIG_FACECONFIG_H

#include "../Anchor.h"

#include <MathLabs/Vector2.h>

#include <optional>
#include <vector>



namespace fl7::gui::config {



/**
 * The configuration-file shape of every `Face`'s own common properties, meant as a
 * base for every concrete face type's own config (e.g., `LabelConfig`), the same
 * way `ThemeOverlayConfig` is a base for `ThemeLevelConfig`. `FaceBuilder` applies
 * these automatically for every registered face type, on top of whatever that
 * type's own fields are.
 */
struct FaceConfig
{
    std::optional<ml7::Vector2f> position;
    std::optional<ml7::Vector2f> size;
    std::optional<std::vector<Anchor>> anchor;
    std::optional<bool> visible;
    std::optional<bool> enabled;

}; // struct FaceConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_FACECONFIG_H
