#include "TextStyleOverlay.h"

#include "./detail/overlay.h"



namespace fl7::gui {



    /**
     * Overwrites the given text style's fields with whichever ones this overlay
     * actually has set, leaving the rest of the text style untouched.
     */
    void TextStyleOverlay::apply_to(fonts::TextStyle& text_style) const
    {
        detail::assign_if_set(text_style.weight, weight);
        detail::assign_if_set(text_style.italic_intensity, italic_intensity);
        detail::assign_if_set(text_style.text_color, text_color);
        detail::assign_if_set(text_style.outline_color, outline_color);
        detail::assign_if_set(text_style.outline_width, outline_width);

        detail::assign_if_set(text_style.horizontal_align, horizontal_align);
        detail::assign_if_set(text_style.vertical_align, vertical_align);
        detail::assign_if_set(text_style.wrap_mode, wrap_mode);
        detail::assign_if_set(text_style.preserve_whitespace, preserve_whitespace);
        detail::assign_if_set(text_style.font_size, font_size);
        detail::assign_if_set(text_style.scaling, scaling);
        detail::assign_if_set(text_style.line_spacing, line_spacing);
        detail::assign_if_set(text_style.letter_spacing, letter_spacing);
        detail::assign_if_set(text_style.word_spacing, word_spacing);
        detail::assign_if_set(text_style.background_padding, background_padding);
        detail::assign_if_set(text_style.background_color, background_color);
    }

    /**
     * Overwrites this overlay's fields with whichever ones the given overlay
     * actually has set, leaving the rest of this overlay untouched.
     */
    void TextStyleOverlay::overlay(const TextStyleOverlay& other)
    {
        detail::assign_if_set(weight, other.weight);
        detail::assign_if_set(italic_intensity, other.italic_intensity);
        detail::assign_if_set(text_color, other.text_color);
        detail::assign_if_set(outline_color, other.outline_color);
        detail::assign_if_set(outline_width, other.outline_width);

        detail::assign_if_set(horizontal_align, other.horizontal_align);
        detail::assign_if_set(vertical_align, other.vertical_align);
        detail::assign_if_set(wrap_mode, other.wrap_mode);
        detail::assign_if_set(preserve_whitespace, other.preserve_whitespace);
        detail::assign_if_set(font_size, other.font_size);
        detail::assign_if_set(scaling, other.scaling);
        detail::assign_if_set(line_spacing, other.line_spacing);
        detail::assign_if_set(letter_spacing, other.letter_spacing);
        detail::assign_if_set(word_spacing, other.word_spacing);
        detail::assign_if_set(background_padding, other.background_padding);
        detail::assign_if_set(background_color, other.background_color);
    }



} // namespace fl7::gui
