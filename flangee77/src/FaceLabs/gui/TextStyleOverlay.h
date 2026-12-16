#ifndef FL7_GUI_TEXTSTYLEOVERLAY_H
#define FL7_GUI_TEXTSTYLEOVERLAY_H

#include <FaceLabs/fonts/TextStyle.h>



namespace fl7::gui {



/**
 * The text style fields a theme level (or one of its state overlays) can set,
 * each independently optional, so that a level only overrides what it actually
 * states and leaves every other field to the levels below it (see
 * `Theme::resolve()`). Mirrors all fields of `fonts::TextStyle`, including those
 * it inherits from `fonts::GlyphStyle`, and must be kept in step with them.
 */
struct TextStyleOverlay
{
    // Mirroring `fonts::GlyphStyle`'s fields.
    std::optional<float> weight;
    std::optional<float> italic_intensity;
    std::optional<xl7::graphics::Color> text_color;
    std::optional<xl7::graphics::Color> outline_color;
    std::optional<float> outline_width;

    // Mirroring `fonts::TextStyle`'s own fields.
    std::optional<fonts::TextStyle::HorizontalAlign> horizontal_align;
    std::optional<fonts::TextStyle::VerticalAlign> vertical_align;
    std::optional<fonts::TextStyle::WrapMode> wrap_mode;
    std::optional<bool> preserve_whitespace;
    std::optional<float> font_size;
    std::optional<ml7::Vector2f> scaling;
    std::optional<float> line_spacing;
    std::optional<float> letter_spacing;
    std::optional<float> word_spacing;
    std::optional<ml7::Vector2f> background_padding;
    std::optional<xl7::graphics::Color> background_color;



    /**
     * Overwrites the given text style's fields with whichever ones this overlay
     * actually has set, leaving the rest of the text style untouched.
     */
    void apply_to(fonts::TextStyle& text_style) const;

    /**
     * Overwrites this overlay's fields with whichever ones the given overlay
     * actually has set, leaving the rest of this overlay untouched.
     */
    void overlay(const TextStyleOverlay& other);

}; // struct TextStyleOverlay



} // namespace fl7::gui

#endif // FL7_GUI_TEXTSTYLEOVERLAY_H
