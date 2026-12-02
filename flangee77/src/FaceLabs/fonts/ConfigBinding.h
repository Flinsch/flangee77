#ifndef FL7_FONTS_CONFIGBINDING_H
#define FL7_FONTS_CONFIGBINDING_H

#include "./TextStyle.h"

#include <DataLabs/config/Binding.h>

#include <MathLabs/ConfigBinding.h>
#include <XiaoLabs/graphics/ConfigBinding.h>

#include <tuple>



namespace dl7::config {



    template <>
    struct EnumNames<fl7::fonts::TextStyle::HorizontalAlign>
    {
        static constexpr auto names = std::make_tuple(
            enum_value(u8"left", fl7::fonts::TextStyle::HorizontalAlign::Left),
            enum_value(u8"center", fl7::fonts::TextStyle::HorizontalAlign::Center),
            enum_value(u8"right", fl7::fonts::TextStyle::HorizontalAlign::Right),
            enum_value(u8"justify", fl7::fonts::TextStyle::HorizontalAlign::Justify));
    };

    template <>
    struct EnumNames<fl7::fonts::TextStyle::VerticalAlign>
    {
        static constexpr auto names = std::make_tuple(
            enum_value(u8"top", fl7::fonts::TextStyle::VerticalAlign::Top),
            enum_value(u8"middle", fl7::fonts::TextStyle::VerticalAlign::Middle),
            enum_value(u8"bottom", fl7::fonts::TextStyle::VerticalAlign::Bottom),
            enum_value(u8"baseline", fl7::fonts::TextStyle::VerticalAlign::Baseline));
    };

    template <>
    struct EnumNames<fl7::fonts::TextStyle::WrapMode>
    {
        static constexpr auto names = std::make_tuple(
            enum_value(u8"none", fl7::fonts::TextStyle::WrapMode::None),
            enum_value(u8"word", fl7::fonts::TextStyle::WrapMode::Word));
    };

    template <>
    struct Binding<fl7::fonts::TextStyle>
    {
        static constexpr auto fields = std::make_tuple(
            // Inherited from `GlyphStyle`.
            field(u8"weight", &fl7::fonts::TextStyle::weight),
            field(u8"italic_intensity", &fl7::fonts::TextStyle::italic_intensity),
            field(u8"text_color", &fl7::fonts::TextStyle::text_color),
            field(u8"outline_color", &fl7::fonts::TextStyle::outline_color),
            field(u8"outline_width", &fl7::fonts::TextStyle::outline_width),
            // `TextStyle`'s own fields.
            field(u8"horizontal_align", &fl7::fonts::TextStyle::horizontal_align),
            field(u8"vertical_align", &fl7::fonts::TextStyle::vertical_align),
            field(u8"wrap_mode", &fl7::fonts::TextStyle::wrap_mode),
            field(u8"preserve_whitespace", &fl7::fonts::TextStyle::preserve_whitespace),
            field(u8"font_size", &fl7::fonts::TextStyle::font_size),
            field(u8"scaling", &fl7::fonts::TextStyle::scaling),
            field(u8"line_spacing", &fl7::fonts::TextStyle::line_spacing),
            field(u8"letter_spacing", &fl7::fonts::TextStyle::letter_spacing),
            field(u8"word_spacing", &fl7::fonts::TextStyle::word_spacing),
            field(u8"background_padding", &fl7::fonts::TextStyle::background_padding),
            field(u8"background_color", &fl7::fonts::TextStyle::background_color));
    };



} // namespace dl7::config

#endif // FL7_FONTS_CONFIGBINDING_H
