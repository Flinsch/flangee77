#ifndef FL7_GUI_CONFIG_THEMECONFIG_H
#define FL7_GUI_CONFIG_THEMECONFIG_H

#include "../Padding.h"

#include <FaceLabs/fonts/TextStyle.h>

#include <XiaoLabs/graphics/Color.h>

#include <CoreLabs/string.h>

#include <optional>
#include <unordered_map>



namespace fl7::gui::config {



/**
 * The configuration-file shape of a `ThemeOverlay`: the same fields, except
 * `chrome`/`font`, which a configuration can only ever name, not point to
 * directly: resolving those names into the actual `NineSliceChrome`/`Font`
 * instances a `ThemeOverlay` holds is a separate step (see the font/chrome
 * registries), kept out of this plain, non-owning DTO on purpose.
 */
struct ThemeOverlayConfig
{
    std::optional<cl7::u8string> chrome_name;
    std::optional<cl7::u8string> font_name;

    std::optional<fonts::TextStyle> text_style;

    std::optional<xl7::graphics::Color> background_color;
    std::optional<xl7::graphics::Color> border_color;
    std::optional<float> border_width;
    std::optional<xl7::graphics::Color> selection_color;
    std::optional<Padding> padding;
    std::optional<float> scroll_bar_thickness;
    std::optional<float> title_bar_height;
    std::optional<float> resize_handle_size;

}; // struct ThemeOverlayConfig



/**
 * The configuration-file shape of a `ThemeLevel`: `ThemeOverlayConfig`'s own
 * fields, plus its independent checked/hovered/pressed/focused overlays, each
 * a plain `ThemeOverlayConfig` of its own, same as `ThemeLevel` itself.
 */
struct ThemeLevelConfig
    : ThemeOverlayConfig
{
    std::optional<ThemeOverlayConfig> checked;
    std::optional<ThemeOverlayConfig> hovered;
    std::optional<ThemeOverlayConfig> pressed;
    std::optional<ThemeOverlayConfig> focused;

}; // struct ThemeLevelConfig



/**
 * The configuration-file shape of a `Theme`: the theme-wide default level,
 * plus any number of face-type/role levels, keyed exactly as `Theme::_levels`
 * itself is.
 */
struct ThemeConfig
{
    ThemeLevelConfig default_level;

    std::unordered_map<cl7::u8string, ThemeLevelConfig, cl7::string_hash<>, std::equal_to<>> levels;

}; // struct ThemeConfig



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_THEMECONFIG_H
