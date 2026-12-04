#ifndef FL7_GUI_CONFIGBINDING_H
#define FL7_GUI_CONFIGBINDING_H

#include "./NineSliceChromeConfig.h"
#include "./Padding.h"
#include "./ThemeConfig.h"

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
    struct Binding<fl7::gui::NineSliceChromeConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"texture_name", &fl7::gui::NineSliceChromeConfig::texture_name),
            field(u8"uv_min", &fl7::gui::NineSliceChromeConfig::uv_min),
            field(u8"uv_max", &fl7::gui::NineSliceChromeConfig::uv_max),
            field(u8"sprite_size", &fl7::gui::NineSliceChromeConfig::sprite_size),
            field(u8"inset_left", &fl7::gui::NineSliceChromeConfig::inset_left),
            field(u8"inset_top", &fl7::gui::NineSliceChromeConfig::inset_top),
            field(u8"inset_right", &fl7::gui::NineSliceChromeConfig::inset_right),
            field(u8"inset_bottom", &fl7::gui::NineSliceChromeConfig::inset_bottom));
    };

    template <>
    struct Binding<fl7::gui::ChromeSetConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"chromes", &fl7::gui::ChromeSetConfig::chromes));
    };



    template <>
    struct Binding<fl7::gui::ThemeOverlayConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"chrome_name", &fl7::gui::ThemeOverlayConfig::chrome_name),
            field(u8"font_name", &fl7::gui::ThemeOverlayConfig::font_name),
            field(u8"text_style", &fl7::gui::ThemeOverlayConfig::text_style),
            field(u8"background_color", &fl7::gui::ThemeOverlayConfig::background_color),
            field(u8"border_color", &fl7::gui::ThemeOverlayConfig::border_color),
            field(u8"border_width", &fl7::gui::ThemeOverlayConfig::border_width),
            field(u8"selection_color", &fl7::gui::ThemeOverlayConfig::selection_color),
            field(u8"padding", &fl7::gui::ThemeOverlayConfig::padding),
            field(u8"scroll_bar_thickness", &fl7::gui::ThemeOverlayConfig::scroll_bar_thickness),
            field(u8"title_bar_height", &fl7::gui::ThemeOverlayConfig::title_bar_height),
            field(u8"resize_handle_size", &fl7::gui::ThemeOverlayConfig::resize_handle_size));
    };

    template <>
    struct Binding<fl7::gui::ThemeLevelConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `ThemeOverlayConfig`.
            field(u8"chrome_name", &fl7::gui::ThemeLevelConfig::chrome_name),
            field(u8"font_name", &fl7::gui::ThemeLevelConfig::font_name),
            field(u8"text_style", &fl7::gui::ThemeLevelConfig::text_style),
            field(u8"background_color", &fl7::gui::ThemeLevelConfig::background_color),
            field(u8"border_color", &fl7::gui::ThemeLevelConfig::border_color),
            field(u8"border_width", &fl7::gui::ThemeLevelConfig::border_width),
            field(u8"selection_color", &fl7::gui::ThemeLevelConfig::selection_color),
            field(u8"padding", &fl7::gui::ThemeLevelConfig::padding),
            field(u8"scroll_bar_thickness", &fl7::gui::ThemeLevelConfig::scroll_bar_thickness),
            field(u8"title_bar_height", &fl7::gui::ThemeLevelConfig::title_bar_height),
            field(u8"resize_handle_size", &fl7::gui::ThemeLevelConfig::resize_handle_size),
            // `ThemeLevelConfig`'s own fields.
            field(u8"checked", &fl7::gui::ThemeLevelConfig::checked),
            field(u8"hovered", &fl7::gui::ThemeLevelConfig::hovered),
            field(u8"pressed", &fl7::gui::ThemeLevelConfig::pressed),
            field(u8"focused", &fl7::gui::ThemeLevelConfig::focused));
    };

    template <>
    struct Binding<fl7::gui::ThemeConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"default_level", &fl7::gui::ThemeConfig::default_level),
            field(u8"levels", &fl7::gui::ThemeConfig::levels));
    };



} // namespace dl7::config

#endif // FL7_GUI_CONFIGBINDING_H
