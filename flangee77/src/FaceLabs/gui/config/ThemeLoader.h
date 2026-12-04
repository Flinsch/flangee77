#ifndef FL7_GUI_CONFIG_THEMELOADER_H
#define FL7_GUI_CONFIG_THEMELOADER_H

#include "../Theme.h"
#include "./NamedRegistry.h"
#include "./ThemeConfig.h"

#include <DataLabs/syntax/Diagnostics.h>

#include <optional>



namespace fl7::gui::config {



/**
 * Overlays a `ThemeConfig` onto a `Theme`, resolving its `chrome_name`/`font_name`
 * strings into actual `NineSliceChrome`/`Font` instances via the given registries.
 *
 * A level/field the configuration doesn't mention is left exactly as it was,
 * mirroring `dl7::config::Binder`'s own "state only what differs" philosophy one
 * level up: `load()` always overlays onto the given target in place rather than
 * building a fresh `Theme`, since `Theme` is deliberately non-copyable/movable
 * (so that, e.g., reloading one in place keeps every face's `Theme*` valid).
 *
 * An unknown chrome/font name is reported as a warning and leaves that field
 * untouched, the same "leave it as it was" handling `Binder` gives a field whose
 * value doesn't fit.
 */
class ThemeLoader
{

public:

    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Overlays the given configuration onto the given theme. Whatever there is to
     * complain about ends up in the diagnostics, which are cleared beforehand.
     */
    void load(const ThemeConfig& config, const FontRegistry& font_registry, const ChromeRegistry& chrome_registry, Theme& target);

    /**
     * Returns the diagnostics of the most recent `load()` call.
     */
    const dl7::syntax::Diagnostics& get_diagnostics() const noexcept { return _diagnostics; }



private:

    // #############################################################################
    // Helpers
    // #############################################################################

    void _apply_overlay(ThemeOverlay& target, const ThemeOverlayConfig& config, const FontRegistry& font_registry, const ChromeRegistry& chrome_registry, const cl7::u8string& path);
    void _apply_overlay(ThemeLevel& target, const ThemeLevelConfig& config, const FontRegistry& font_registry, const ChromeRegistry& chrome_registry, const cl7::u8string& path);

    /**
     * Overlays the given optional overlay configuration (if set) onto the given
     * optional overlay, creating a default-constructed one first if it wasn't set
     * yet. Left untouched if the configuration doesn't set it at all.
     */
    void _apply_state_overlay(std::optional<ThemeOverlay>& target, const std::optional<ThemeOverlayConfig>& config, const FontRegistry& font_registry, const ChromeRegistry& chrome_registry, const cl7::u8string& path);

    /**
     * Adds a warning diagnostic, prefixed with the given path (if any).
     */
    void _warning(cl7::u8string_view message, const cl7::u8string& path);

    /**
     * Overwrites the target field, but only if the configuration field is set.
     */
    template <typename T>
    static void _overlay_field(std::optional<T>& target, const std::optional<T>& config)
    {
        if (config)
            target = config;
    }

    /**
     * Appends the given key to the given (possibly still empty) path, dot-separated.
     */
    static cl7::u8string _extend(const cl7::u8string& path, cl7::u8string_view key);



    // #############################################################################
    // Attributes
    // #############################################################################

    dl7::syntax::Diagnostics _diagnostics;

}; // class ThemeLoader



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_THEMELOADER_H
