#include "./ThemeManager.h"



namespace fl7::gui {



    /**
     * Returns the theme of the specified name, creating an initially empty one if
     * it doesn't exist yet (mutable, for building up a theme by hand in C++, or
     * for `load_theme()` to overlay a configuration onto).
     */
    Theme& ThemeManager::get_theme(cl7::u8string_view name)
    {
        auto it = _themes.find(name);
        if (it == _themes.end())
            it = _themes.try_emplace(cl7::u8string(name)).first;
        return it->second;
    }

    /**
     * Returns the theme of the specified name, or `nullptr` if there is none
     * (unlike `get_theme()`, never creates one).
     */
    const Theme* ThemeManager::find_theme(cl7::u8string_view name) const
    {
        const auto it = _themes.find(name);
        return it != _themes.end() ? &it->second : nullptr;
    }

    /**
     * Returns the theme of the specified name, or `nullptr` if there is none
     * (unlike `get_theme()`, never creates one).
     */
    Theme* ThemeManager::find_theme(cl7::u8string_view name)
    {
        const auto it = _themes.find(name);
        return it != _themes.end() ? &it->second : nullptr;
    }

    /**
     * Loads (or reloads, in place) the theme of the specified name from the given
     * configuration, creating it first if it doesn't exist yet, and returns it.
     * Whatever there is to complain about ends up in the diagnostics, which are
     * cleared beforehand.
     */
    Theme& ThemeManager::load_theme(cl7::u8string_view name, const config::ThemeConfig& theme_config, const config::FontRegistry& font_registry, const config::ChromeRegistry& chrome_registry)
    {
        Theme& theme = get_theme(name);
        _loader.load(theme_config, font_registry, chrome_registry, theme);
        return theme;
    }



} // namespace fl7::gui
