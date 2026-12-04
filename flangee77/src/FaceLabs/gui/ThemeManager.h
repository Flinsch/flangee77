#ifndef FL7_GUI_THEMEMANAGER_H
#define FL7_GUI_THEMEMANAGER_H

#include "./Theme.h"
#include "./config/ThemeConfig.h"
#include "./config/ThemeLoader.h"

#include <CoreLabs/string.h>

#include <unordered_map>



namespace fl7::gui {



/**
 * Owns a named collection of `Theme` instances, the owning counterpart to
 * `config::NamedRegistry`: a `Theme` has no other natural owner the way a `Font`
 * or `NineSliceChrome` does (see `config::FontRegistry`/`config::ChromeRegistry`),
 * so something has to hold it at a stable address (a `Theme` can't be returned by
 * value, being deliberately non-copyable/movable).
 *
 * Deliberately doesn't own a `config::FontRegistry`/`config::ChromeRegistry` of
 * its own: which registries apply is a per-`load_theme()`-call decision (e.g.,
 * two themes may want the same `chrome_name` to resolve to different textures),
 * left to the caller.
 *
 * `load_theme()` is only one way to populate a theme: `get_theme()` works just
 * as well for one built up entirely in C++ (e.g., `manager.get_theme(u8"custom")
 * .get_default_level().background_color = ...`, same as building a standalone
 * `Theme` directly), since this class doesn't care how a theme ended up the way
 * it is.
 */
class ThemeManager
{

public:

    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Returns the theme of the specified name, creating an initially empty one if
     * it doesn't exist yet (mutable, for building up a theme by hand in C++, or
     * for `load_theme()` to overlay a configuration onto).
     */
    Theme& get_theme(cl7::u8string_view name);

    /**
     * Returns the theme of the specified name, or `nullptr` if there is none
     * (unlike `get_theme()`, never creates one).
     */
    const Theme* find_theme(cl7::u8string_view name) const;

    /**
     * Returns the theme of the specified name, or `nullptr` if there is none
     * (unlike `get_theme()`, never creates one).
     */
    Theme* find_theme(cl7::u8string_view name);

    /**
     * Loads (or reloads, in place) the theme of the specified name from the given
     * configuration, creating it first if it doesn't exist yet, and returns it.
     * Whatever there is to complain about ends up in the diagnostics, which are
     * cleared beforehand.
     */
    Theme& load_theme(cl7::u8string_view name, const config::ThemeConfig& theme_config, const config::FontRegistry& font_registry, const config::ChromeRegistry& chrome_registry);

    /**
     * Returns the diagnostics of the most recent `load_theme()` call.
     */
    const dl7::syntax::Diagnostics& get_diagnostics() const noexcept { return _loader.get_diagnostics(); }



private:

    // #############################################################################
    // Attributes
    // #############################################################################

    std::unordered_map<cl7::u8string, Theme, cl7::string_hash<>, std::equal_to<>> _themes;

    config::ThemeLoader _loader;

}; // class ThemeManager



} // namespace fl7::gui

#endif // FL7_GUI_THEMEMANAGER_H
