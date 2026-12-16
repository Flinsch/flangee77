#include "TextStyleOverlay.h"



namespace fl7::gui {



    namespace {

        template <typename T>
        void _apply_field(T& target, const std::optional<T>& source)
        {
            if (source)
                target = *source;
        }

        template <typename T>
        void _overlay_field(std::optional<T>& target, const std::optional<T>& source)
        {
            if (source)
                target = source;
        }

    } // namespace



    /**
     * Overwrites the given text style's fields with whichever ones this overlay
     * actually has set, leaving the rest of the text style untouched.
     */
    void TextStyleOverlay::apply_to(fonts::TextStyle& text_style) const
    {
        _apply_field(text_style.weight, weight);
        _apply_field(text_style.italic_intensity, italic_intensity);
        _apply_field(text_style.text_color, text_color);
        _apply_field(text_style.outline_color, outline_color);
        _apply_field(text_style.outline_width, outline_width);

        _apply_field(text_style.horizontal_align, horizontal_align);
        _apply_field(text_style.vertical_align, vertical_align);
        _apply_field(text_style.wrap_mode, wrap_mode);
        _apply_field(text_style.preserve_whitespace, preserve_whitespace);
        _apply_field(text_style.font_size, font_size);
        _apply_field(text_style.scaling, scaling);
        _apply_field(text_style.line_spacing, line_spacing);
        _apply_field(text_style.letter_spacing, letter_spacing);
        _apply_field(text_style.word_spacing, word_spacing);
        _apply_field(text_style.background_padding, background_padding);
        _apply_field(text_style.background_color, background_color);
    }

    /**
     * Overwrites this overlay's fields with whichever ones the given overlay
     * actually has set, leaving the rest of this overlay untouched.
     */
    void TextStyleOverlay::overlay(const TextStyleOverlay& other)
    {
        _overlay_field(weight, other.weight);
        _overlay_field(italic_intensity, other.italic_intensity);
        _overlay_field(text_color, other.text_color);
        _overlay_field(outline_color, other.outline_color);
        _overlay_field(outline_width, other.outline_width);

        _overlay_field(horizontal_align, other.horizontal_align);
        _overlay_field(vertical_align, other.vertical_align);
        _overlay_field(wrap_mode, other.wrap_mode);
        _overlay_field(preserve_whitespace, other.preserve_whitespace);
        _overlay_field(font_size, other.font_size);
        _overlay_field(scaling, other.scaling);
        _overlay_field(line_spacing, other.line_spacing);
        _overlay_field(letter_spacing, other.letter_spacing);
        _overlay_field(word_spacing, other.word_spacing);
        _overlay_field(background_padding, other.background_padding);
        _overlay_field(background_color, other.background_color);
    }



} // namespace fl7::gui
