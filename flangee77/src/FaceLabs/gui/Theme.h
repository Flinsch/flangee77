#ifndef FL7_GUI_THEME_H
#define FL7_GUI_THEME_H

#include "./Style.h"
#include "./ThemeLevel.h"
#include "./ThemeOverlay.h"

#include <CoreLabs/string.h>

#include <unordered_map>



namespace fl7::gui {



/**
 * A named, cascading bundle of visual defaults: one theme-wide default level, plus
 * any number of face-type/role levels, keyed by the faces' own theme keys (e.g.,
 * "frame", "button", etc.), each with its own optional checked/hovered/pressed/
 * focused overlays (see `ThemeLevel`, `resolve()`).
 */
class Theme
{

public:
    /**
     * Which of a face's independent, not mutually exclusive states are currently
     * active, for `resolve()` to apply the matching overlays (if any). See
     * `ThemeLevel` for how they combine.
     */
    struct State
    {
        /** See `HasCheckedState`. */
        bool checked = false;
        bool hovered = false;
        bool pressed = false;
        bool focused = false;
    };



    Theme() = default;

    Theme(const Theme&) = delete;
    Theme& operator=(const Theme&) = delete;
    Theme(Theme&&) = delete;
    Theme& operator=(Theme&&) = delete;

    ~Theme() = default;



    // #############################################################################
    // Properties
    // #############################################################################

    /** Returns the theme-wide default level (mutable, for building up a theme). */
    ThemeLevel& get_default_level() { return _default_level; }
    /** Returns the theme-wide default level. */
    const ThemeLevel& get_default_level() const { return _default_level; }

    /**
     * Returns the level for the specified face-type/role key, creating an initially
     * empty one if it doesn't exist yet (mutable, for building up a theme).
     */
    ThemeLevel& get_level(cl7::u8string_view key);



    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Resolves the specified face-type/role key into a complete style: each field
     * individually falls back from that key's own level to the theme-wide default
     * level, then to style's own hard-coded default, except chrome, which only ever
     * comes from the key's own level. The text style counts as many fields here,
     * not one: each of its own fields cascades individually. Unknown keys resolve
     * as if their level were empty (falling through to the theme-wide default or
     * the style's own defaults for everything but chrome). The key's own level's
     * checked/hovered/pressed/focused overlays (if any) whose state is currently
     * active in `state` are then applied on top, in that fixed order: checked, then
     * hovered, then pressed, then focused (each later one's set fields winning over
     * the earlier ones'): checked comes first, rather than alongside the transient
     * hovered/pressed/focused trio, because it's a persistent, semantic value (see
     * `HasCheckedState`), not a passing interaction: momentary feedback should tint
     * whichever (checked or unchecked) look is currently in effect, not replace it.
     */
    Style resolve(cl7::u8string_view key, const State& state) const;



private:

    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Overwrites the given style's fields with whichever ones the specified
     * overlay actually has set, leaving the rest of the style untouched.
     */
    static void _apply_overlay(Style& style, const ThemeOverlay& overlay);



    // #############################################################################
    // Attributes
    // #############################################################################

    ThemeLevel _default_level;

    std::unordered_map<cl7::u8string, ThemeLevel, cl7::string_hash<>, std::equal_to<>> _levels;

}; // class Theme



} // namespace fl7::gui

#endif // FL7_GUI_THEME_H
