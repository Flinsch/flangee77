#ifndef FL7_GUI_CONFIGBINDING_H
#define FL7_GUI_CONFIGBINDING_H

#include "./Padding.h"
#include "./config/NineSliceChromeConfig.h"
#include "./config/ThemeConfig.h"

#include <DataLabs/config/Binding.h>

#include <FaceLabs/fonts/ConfigBinding.h>
#include <XiaoLabs/graphics/ConfigBinding.h>

#include <tuple>



namespace dl7::config {



    template <>
    struct Binding<fl7::gui::Padding>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"left", &fl7::gui::Padding::left),
            field(u8"top", &fl7::gui::Padding::top),
            field(u8"right", &fl7::gui::Padding::right),
            field(u8"bottom", &fl7::gui::Padding::bottom));
    };

    /**
     * Lets a plain number stand in for a uniform `Padding` on load (e.g.,
     * `padding: 8` instead of `padding: { left: 8, top: 8, right: 8, bottom: 8 }`),
     * the same shorthand `Padding`'s own single-float constructor offers in C++.
     */
    template <>
    struct NumberBinding<fl7::gui::Padding>
    {
        static bool from_number(float_t number, fl7::gui::Padding& target)
        {
            target = fl7::gui::Padding(static_cast<float>(number));
            return true;
        }
    };



    template <>
    struct Binding<fl7::gui::config::NineSliceChromeConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"texture_name", &fl7::gui::config::NineSliceChromeConfig::texture_name),
            field(u8"uv_min", &fl7::gui::config::NineSliceChromeConfig::uv_min),
            field(u8"uv_max", &fl7::gui::config::NineSliceChromeConfig::uv_max),
            field(u8"sprite_size", &fl7::gui::config::NineSliceChromeConfig::sprite_size),
            field(u8"inset", &fl7::gui::config::NineSliceChromeConfig::inset));
    };

    template <>
    struct Binding<fl7::gui::config::ChromeSetConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"chromes", &fl7::gui::config::ChromeSetConfig::chromes));
    };



    template <>
    struct Binding<fl7::gui::config::ThemeOverlayConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"chrome_name", &fl7::gui::config::ThemeOverlayConfig::chrome_name),
            field(u8"font_name", &fl7::gui::config::ThemeOverlayConfig::font_name),
            field(u8"text_style", &fl7::gui::config::ThemeOverlayConfig::text_style),
            field(u8"background_color", &fl7::gui::config::ThemeOverlayConfig::background_color),
            field(u8"border_color", &fl7::gui::config::ThemeOverlayConfig::border_color),
            field(u8"border_width", &fl7::gui::config::ThemeOverlayConfig::border_width),
            field(u8"selection_color", &fl7::gui::config::ThemeOverlayConfig::selection_color),
            field(u8"padding", &fl7::gui::config::ThemeOverlayConfig::padding),
            field(u8"scroll_bar_thickness", &fl7::gui::config::ThemeOverlayConfig::scroll_bar_thickness),
            field(u8"title_bar_height", &fl7::gui::config::ThemeOverlayConfig::title_bar_height),
            field(u8"resize_handle_size", &fl7::gui::config::ThemeOverlayConfig::resize_handle_size));
    };

    template <>
    struct Binding<fl7::gui::config::ThemeLevelConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `ThemeOverlayConfig`.
            field(u8"chrome_name", &fl7::gui::config::ThemeLevelConfig::chrome_name),
            field(u8"font_name", &fl7::gui::config::ThemeLevelConfig::font_name),
            field(u8"text_style", &fl7::gui::config::ThemeLevelConfig::text_style),
            field(u8"background_color", &fl7::gui::config::ThemeLevelConfig::background_color),
            field(u8"border_color", &fl7::gui::config::ThemeLevelConfig::border_color),
            field(u8"border_width", &fl7::gui::config::ThemeLevelConfig::border_width),
            field(u8"selection_color", &fl7::gui::config::ThemeLevelConfig::selection_color),
            field(u8"padding", &fl7::gui::config::ThemeLevelConfig::padding),
            field(u8"scroll_bar_thickness", &fl7::gui::config::ThemeLevelConfig::scroll_bar_thickness),
            field(u8"title_bar_height", &fl7::gui::config::ThemeLevelConfig::title_bar_height),
            field(u8"resize_handle_size", &fl7::gui::config::ThemeLevelConfig::resize_handle_size),
            // `ThemeLevelConfig`'s own fields.
            field(u8"checked", &fl7::gui::config::ThemeLevelConfig::checked),
            field(u8"hovered", &fl7::gui::config::ThemeLevelConfig::hovered),
            field(u8"pressed", &fl7::gui::config::ThemeLevelConfig::pressed),
            field(u8"focused", &fl7::gui::config::ThemeLevelConfig::focused));
    };

    template <>
    struct Binding<fl7::gui::config::ThemeConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"default_level", &fl7::gui::config::ThemeConfig::default_level),
            field(u8"levels", &fl7::gui::config::ThemeConfig::levels));
    };



} // namespace dl7::config

#endif // FL7_GUI_CONFIGBINDING_H
