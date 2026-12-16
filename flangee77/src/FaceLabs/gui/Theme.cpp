#include "Theme.h"



namespace fl7::gui {



    // #############################################################################
    // Properties
    // #############################################################################

    /**
     * Returns the level for the specified face-type/role key, creating an initially
     * empty one if it doesn't exist yet (mutable, for building up a theme).
     */
    ThemeLevel& Theme::get_level(cl7::u8string_view key)
    {
        auto it = _levels.find(key);
        if (it == _levels.end())
            it = _levels.emplace(cl7::u8string(key), ThemeLevel{}).first;
        return it->second;
    }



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
    Style Theme::resolve(cl7::u8string_view key, const State& state) const
    {
        Style style;

        const auto it = _levels.find(key);
        const ThemeLevel* level = it != _levels.end() ? &it->second : nullptr;

        _default_level.apply_to(style);
        // A chrome never falls through from the theme-wide default level.
        style.chrome = nullptr;

        if (level)
        {
            level->apply_to(style);

            if (state.checked && level->checked)
                level->checked->apply_to(style);
            if (state.hovered && level->hovered)
                level->hovered->apply_to(style);
            if (state.pressed && level->pressed)
                level->pressed->apply_to(style);
            if (state.focused && level->focused)
                level->focused->apply_to(style);
        }

        return style;
    }



} // namespace fl7::gui
