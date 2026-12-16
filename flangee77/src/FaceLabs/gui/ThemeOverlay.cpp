#include "ThemeOverlay.h"

#include "./detail/overlay.h"



namespace fl7::gui {



    /**
     * Overwrites the given style's fields with whichever ones this overlay actually
     * has set, leaving the rest of the style untouched.
     */
    void ThemeOverlay::apply_to(Style& style) const
    {
        if (chrome)
            style.chrome = chrome;
        if (font)
            style.font = font;

        text_style.apply_to(style.text_style);

        detail::assign_if_set(style.background_color, background_color);
        detail::assign_if_set(style.border_color, border_color);
        detail::assign_if_set(style.border_width, border_width);
        detail::assign_if_set(style.selection_color, selection_color);
        detail::assign_if_set(style.padding, padding);
        detail::assign_if_set(style.scroll_bar_thickness, scroll_bar_thickness);
        detail::assign_if_set(style.title_bar_height, title_bar_height);
        detail::assign_if_set(style.resize_handle_size, resize_handle_size);
    }



} // namespace fl7::gui
