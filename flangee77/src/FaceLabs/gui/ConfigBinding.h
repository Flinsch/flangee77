#ifndef FL7_GUI_CONFIGBINDING_H
#define FL7_GUI_CONFIGBINDING_H

#include "./HasImage.h"
#include "./Padding.h"
#include "./ScrollBarVisibility.h"
#include "./TextStyleOverlay.h"
#include "./config/BoxLayoutConfig.h"
#include "./config/BoxLayoutSlotConfig.h"
#include "./config/ButtonConfig.h"
#include "./config/CheckBoxConfig.h"
#include "./config/DropDownConfig.h"
#include "./config/FaceConfig.h"
#include "./config/FrameConfig.h"
#include "./config/GridLayoutConfig.h"
#include "./config/GridLayoutSlotConfig.h"
#include "./config/ImageConfig.h"
#include "./config/LabelConfig.h"
#include "./config/ListBoxConfig.h"
#include "./config/NineSliceChromeConfig.h"
#include "./config/PictureBoxConfig.h"
#include "./config/RadioButtonConfig.h"
#include "./config/ScrollBarConfig.h"
#include "./config/ScrollPanelConfig.h"
#include "./config/SliderConfig.h"
#include "./config/TextFieldConfig.h"
#include "./config/ThemeConfig.h"

#include <DataLabs/config/Binding.h>

#include <FaceLabs/fonts/ConfigBinding.h>
#include <XiaoLabs/graphics/ConfigBinding.h>

#include <CoreLabs/text/codec.h>

#include <tuple>



namespace dl7::config {



    /**
     * Lets a `cl7::u32string` field (every face's own display text, e.g.,
     * `LabelConfig::text`) read from and write as a plain UTF-8 string, same as
     * `cl7::u8string` itself, just transcoded.
     */
    template <>
    struct StringBinding<cl7::u32string>
    {
        static cl7::u8string to_string(const cl7::u32string& value) { return cl7::text::codec::to_utf8(value); }
        static bool from_string(cl7::u8string_view string, cl7::u32string& target)
        {
            target = cl7::text::codec::to_utf32(string);
            return true;
        }
    };



    template <>
    struct Binding<fl7::gui::TextStyleOverlay>
    {
        static constexpr auto fields = std::make_tuple(
            // Mirroring `fl7::fonts::GlyphStyle`'s fields.
            field(u8"weight", &fl7::gui::TextStyleOverlay::weight),
            field(u8"italic_intensity", &fl7::gui::TextStyleOverlay::italic_intensity),
            field(u8"text_color", &fl7::gui::TextStyleOverlay::text_color),
            field(u8"outline_color", &fl7::gui::TextStyleOverlay::outline_color),
            field(u8"outline_width", &fl7::gui::TextStyleOverlay::outline_width),
            // Mirroring `fl7::fonts::TextStyle`'s own fields.
            field(u8"horizontal_align", &fl7::gui::TextStyleOverlay::horizontal_align),
            field(u8"vertical_align", &fl7::gui::TextStyleOverlay::vertical_align),
            field(u8"wrap_mode", &fl7::gui::TextStyleOverlay::wrap_mode),
            field(u8"preserve_whitespace", &fl7::gui::TextStyleOverlay::preserve_whitespace),
            field(u8"font_size", &fl7::gui::TextStyleOverlay::font_size),
            field(u8"scaling", &fl7::gui::TextStyleOverlay::scaling),
            field(u8"line_spacing", &fl7::gui::TextStyleOverlay::line_spacing),
            field(u8"letter_spacing", &fl7::gui::TextStyleOverlay::letter_spacing),
            field(u8"word_spacing", &fl7::gui::TextStyleOverlay::word_spacing),
            field(u8"background_padding", &fl7::gui::TextStyleOverlay::background_padding),
            field(u8"background_color", &fl7::gui::TextStyleOverlay::background_color));
    };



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
    struct EnumNames<fl7::gui::Anchor>
    {
        static constexpr auto names = std::make_tuple(
            enum_value(u8"none", fl7::gui::Anchor::None),
            enum_value(u8"left", fl7::gui::Anchor::Left),
            enum_value(u8"right", fl7::gui::Anchor::Right),
            enum_value(u8"horizontal", fl7::gui::Anchor::Horizontal),
            enum_value(u8"top", fl7::gui::Anchor::Top),
            enum_value(u8"bottom", fl7::gui::Anchor::Bottom),
            enum_value(u8"vertical", fl7::gui::Anchor::Vertical),
            enum_value(u8"all", fl7::gui::Anchor::All));
    };

    template <>
    struct EnumNames<fl7::gui::ImageScaleMode>
    {
        static constexpr auto names = std::make_tuple(
            enum_value(u8"stretch", fl7::gui::ImageScaleMode::Stretch),
            enum_value(u8"zoom", fl7::gui::ImageScaleMode::Zoom),
            enum_value(u8"center", fl7::gui::ImageScaleMode::Center));
    };

    template <>
    struct EnumNames<fl7::gui::ScrollBarVisibility>
    {
        static constexpr auto names = std::make_tuple(
            enum_value(u8"always", fl7::gui::ScrollBarVisibility::Always),
            enum_value(u8"never", fl7::gui::ScrollBarVisibility::Never),
            enum_value(u8"auto", fl7::gui::ScrollBarVisibility::Auto));
    };

    template <>
    struct EnumNames<fl7::gui::TrackControl::Orientation>
    {
        static constexpr auto names = std::make_tuple(
            enum_value(u8"horizontal", fl7::gui::TrackControl::Orientation::Horizontal),
            enum_value(u8"vertical", fl7::gui::TrackControl::Orientation::Vertical));
    };

    template <>
    struct EnumNames<fl7::gui::layout::BoxLayout::Orientation>
    {
        static constexpr auto names = std::make_tuple(
            enum_value(u8"horizontal", fl7::gui::layout::BoxLayout::Orientation::Horizontal),
            enum_value(u8"vertical", fl7::gui::layout::BoxLayout::Orientation::Vertical));
    };



    template <>
    struct Binding<fl7::gui::config::FaceConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"position", &fl7::gui::config::FaceConfig::position),
            field(u8"size", &fl7::gui::config::FaceConfig::size),
            field(u8"visible", &fl7::gui::config::FaceConfig::visible),
            field(u8"enabled", &fl7::gui::config::FaceConfig::enabled),
            field(u8"anchor", &fl7::gui::config::FaceConfig::anchor));
    };



    template <>
    struct Binding<fl7::gui::config::FrameConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::FrameConfig::position),
            field(u8"size", &fl7::gui::config::FrameConfig::size),
            field(u8"visible", &fl7::gui::config::FrameConfig::visible),
            field(u8"enabled", &fl7::gui::config::FrameConfig::enabled),
            field(u8"anchor", &fl7::gui::config::FrameConfig::anchor),
            // `FrameConfig`'s own fields.
            field(u8"title", &fl7::gui::config::FrameConfig::title),
            field(u8"horizontal_resize_enabled", &fl7::gui::config::FrameConfig::horizontal_resize_enabled),
            field(u8"vertical_resize_enabled", &fl7::gui::config::FrameConfig::vertical_resize_enabled));
    };



    template <>
    struct Binding<fl7::gui::config::LabelConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::LabelConfig::position),
            field(u8"size", &fl7::gui::config::LabelConfig::size),
            field(u8"visible", &fl7::gui::config::LabelConfig::visible),
            field(u8"enabled", &fl7::gui::config::LabelConfig::enabled),
            field(u8"anchor", &fl7::gui::config::LabelConfig::anchor),
            // `LabelConfig`'s own fields.
            field(u8"text", &fl7::gui::config::LabelConfig::text));
    };

    template <>
    struct Binding<fl7::gui::config::ButtonConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::ButtonConfig::position),
            field(u8"size", &fl7::gui::config::ButtonConfig::size),
            field(u8"visible", &fl7::gui::config::ButtonConfig::visible),
            field(u8"enabled", &fl7::gui::config::ButtonConfig::enabled),
            field(u8"anchor", &fl7::gui::config::ButtonConfig::anchor),
            // `ButtonConfig`'s own fields.
            field(u8"text", &fl7::gui::config::ButtonConfig::text));
    };

    template <>
    struct Binding<fl7::gui::config::CheckBoxConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::CheckBoxConfig::position),
            field(u8"size", &fl7::gui::config::CheckBoxConfig::size),
            field(u8"visible", &fl7::gui::config::CheckBoxConfig::visible),
            field(u8"enabled", &fl7::gui::config::CheckBoxConfig::enabled),
            field(u8"anchor", &fl7::gui::config::CheckBoxConfig::anchor),
            // `CheckBoxConfig`'s own fields.
            field(u8"checked", &fl7::gui::config::CheckBoxConfig::checked),
            field(u8"text", &fl7::gui::config::CheckBoxConfig::text));
    };

    template <>
    struct Binding<fl7::gui::config::RadioButtonConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::RadioButtonConfig::position),
            field(u8"size", &fl7::gui::config::RadioButtonConfig::size),
            field(u8"visible", &fl7::gui::config::RadioButtonConfig::visible),
            field(u8"enabled", &fl7::gui::config::RadioButtonConfig::enabled),
            field(u8"anchor", &fl7::gui::config::RadioButtonConfig::anchor),
            // `RadioButtonConfig`'s own fields.
            field(u8"group", &fl7::gui::config::RadioButtonConfig::group),
            field(u8"checked", &fl7::gui::config::RadioButtonConfig::checked),
            field(u8"text", &fl7::gui::config::RadioButtonConfig::text));
    };

    template <>
    struct Binding<fl7::gui::config::TextFieldConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::TextFieldConfig::position),
            field(u8"size", &fl7::gui::config::TextFieldConfig::size),
            field(u8"visible", &fl7::gui::config::TextFieldConfig::visible),
            field(u8"enabled", &fl7::gui::config::TextFieldConfig::enabled),
            field(u8"anchor", &fl7::gui::config::TextFieldConfig::anchor),
            // `TextFieldConfig`'s own fields.
            field(u8"text", &fl7::gui::config::TextFieldConfig::text),
            field(u8"multiline_enabled", &fl7::gui::config::TextFieldConfig::multiline_enabled),
            field(u8"scroll_bar_visibility", &fl7::gui::config::TextFieldConfig::scroll_bar_visibility));
    };

    template <>
    struct Binding<fl7::gui::config::PictureBoxConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::PictureBoxConfig::position),
            field(u8"size", &fl7::gui::config::PictureBoxConfig::size),
            field(u8"visible", &fl7::gui::config::PictureBoxConfig::visible),
            field(u8"enabled", &fl7::gui::config::PictureBoxConfig::enabled),
            field(u8"anchor", &fl7::gui::config::PictureBoxConfig::anchor),
            // `PictureBoxConfig`'s own fields.
            field(u8"image", &fl7::gui::config::PictureBoxConfig::image),
            field(u8"image_scale_mode", &fl7::gui::config::PictureBoxConfig::image_scale_mode));
    };

    template <>
    struct Binding<fl7::gui::config::DropDownConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::DropDownConfig::position),
            field(u8"size", &fl7::gui::config::DropDownConfig::size),
            field(u8"visible", &fl7::gui::config::DropDownConfig::visible),
            field(u8"enabled", &fl7::gui::config::DropDownConfig::enabled),
            field(u8"anchor", &fl7::gui::config::DropDownConfig::anchor),
            // `DropDownConfig`'s own fields.
            field(u8"items", &fl7::gui::config::DropDownConfig::items),
            field(u8"selected_index", &fl7::gui::config::DropDownConfig::selected_index));
    };

    template <>
    struct Binding<fl7::gui::config::ListBoxConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::ListBoxConfig::position),
            field(u8"size", &fl7::gui::config::ListBoxConfig::size),
            field(u8"visible", &fl7::gui::config::ListBoxConfig::visible),
            field(u8"enabled", &fl7::gui::config::ListBoxConfig::enabled),
            field(u8"anchor", &fl7::gui::config::ListBoxConfig::anchor),
            // `ListBoxConfig`'s own fields.
            field(u8"items", &fl7::gui::config::ListBoxConfig::items),
            field(u8"selected_index", &fl7::gui::config::ListBoxConfig::selected_index),
            field(u8"row_height", &fl7::gui::config::ListBoxConfig::row_height));
    };

    template <>
    struct Binding<fl7::gui::config::SliderConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::SliderConfig::position),
            field(u8"size", &fl7::gui::config::SliderConfig::size),
            field(u8"visible", &fl7::gui::config::SliderConfig::visible),
            field(u8"enabled", &fl7::gui::config::SliderConfig::enabled),
            field(u8"anchor", &fl7::gui::config::SliderConfig::anchor),
            // `SliderConfig`'s own fields.
            field(u8"orientation", &fl7::gui::config::SliderConfig::orientation),
            field(u8"value", &fl7::gui::config::SliderConfig::value),
            field(u8"min", &fl7::gui::config::SliderConfig::min),
            field(u8"max", &fl7::gui::config::SliderConfig::max),
            field(u8"step", &fl7::gui::config::SliderConfig::step),
            field(u8"handle_fraction", &fl7::gui::config::SliderConfig::handle_fraction));
    };

    template <>
    struct Binding<fl7::gui::config::ScrollBarConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::ScrollBarConfig::position),
            field(u8"size", &fl7::gui::config::ScrollBarConfig::size),
            field(u8"visible", &fl7::gui::config::ScrollBarConfig::visible),
            field(u8"enabled", &fl7::gui::config::ScrollBarConfig::enabled),
            field(u8"anchor", &fl7::gui::config::ScrollBarConfig::anchor),
            // `ScrollBarConfig`'s own fields.
            field(u8"orientation", &fl7::gui::config::ScrollBarConfig::orientation),
            field(u8"visible_fraction", &fl7::gui::config::ScrollBarConfig::visible_fraction),
            field(u8"value", &fl7::gui::config::ScrollBarConfig::value),
            field(u8"min", &fl7::gui::config::ScrollBarConfig::min),
            field(u8"max", &fl7::gui::config::ScrollBarConfig::max),
            field(u8"show_buttons", &fl7::gui::config::ScrollBarConfig::show_buttons),
            field(u8"step", &fl7::gui::config::ScrollBarConfig::step));
    };



    template <>
    struct Binding<fl7::gui::config::ScrollPanelConfig>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `FaceConfig`.
            field(u8"position", &fl7::gui::config::ScrollPanelConfig::position),
            field(u8"size", &fl7::gui::config::ScrollPanelConfig::size),
            field(u8"visible", &fl7::gui::config::ScrollPanelConfig::visible),
            field(u8"enabled", &fl7::gui::config::ScrollPanelConfig::enabled),
            field(u8"anchor", &fl7::gui::config::ScrollPanelConfig::anchor),
            // `ScrollPanelConfig`'s own fields.
            field(u8"content_size", &fl7::gui::config::ScrollPanelConfig::content_size),
            field(u8"wheel_step", &fl7::gui::config::ScrollPanelConfig::wheel_step),
            field(u8"vertical_scroll_enabled", &fl7::gui::config::ScrollPanelConfig::vertical_scroll_enabled),
            field(u8"horizontal_scroll_enabled", &fl7::gui::config::ScrollPanelConfig::horizontal_scroll_enabled),
            field(u8"vertical_scroll_bar_visibility", &fl7::gui::config::ScrollPanelConfig::vertical_scroll_bar_visibility),
            field(u8"horizontal_scroll_bar_visibility", &fl7::gui::config::ScrollPanelConfig::horizontal_scroll_bar_visibility));
    };



    template <>
    struct Binding<fl7::gui::config::ImageConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"texture_name", &fl7::gui::config::ImageConfig::texture_name),
            field(u8"uv_min", &fl7::gui::config::ImageConfig::uv_min),
            field(u8"uv_max", &fl7::gui::config::ImageConfig::uv_max),
            field(u8"native_size", &fl7::gui::config::ImageConfig::native_size));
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



    template <>
    struct Binding<fl7::gui::config::BoxLayoutConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"orientation", &fl7::gui::config::BoxLayoutConfig::orientation),
            field(u8"gap", &fl7::gui::config::BoxLayoutConfig::gap),
            field(u8"padding", &fl7::gui::config::BoxLayoutConfig::padding));
    };

    template <>
    struct Binding<fl7::gui::config::BoxLayoutSlotConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"stretch", &fl7::gui::config::BoxLayoutSlotConfig::stretch));
    };

    template <>
    struct Binding<fl7::gui::config::GridLayoutConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"row_gap", &fl7::gui::config::GridLayoutConfig::row_gap),
            field(u8"column_gap", &fl7::gui::config::GridLayoutConfig::column_gap),
            field(u8"padding", &fl7::gui::config::GridLayoutConfig::padding));
    };

    template <>
    struct Binding<fl7::gui::config::GridLayoutSlotConfig>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"row", &fl7::gui::config::GridLayoutSlotConfig::row),
            field(u8"column", &fl7::gui::config::GridLayoutSlotConfig::column));
    };



} // namespace dl7::config

#endif // FL7_GUI_CONFIGBINDING_H
