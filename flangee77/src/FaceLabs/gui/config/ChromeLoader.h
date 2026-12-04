#ifndef FL7_GUI_CONFIG_CHROMELOADER_H
#define FL7_GUI_CONFIG_CHROMELOADER_H

#include "../NineSliceChrome.h"
#include "./NamedRegistry.h"
#include "./NineSliceChromeConfig.h"

#include <DataLabs/syntax/Diagnostics.h>

#include <optional>



namespace fl7::gui::config {



/**
 * Overlays a `NineSliceChromeConfig` onto a `NineSliceChrome`, resolving its
 * `texture_name` string into an actual `Texture2D::Id` via the given registry
 * (see `TextureRegistry`).
 *
 * A field the configuration doesn't mention is left exactly as it was, mirroring
 * `dl7::config::Binder`'s own "state only what differs" philosophy one level up
 * (see `ThemeLoader`, the same idea for a `Theme`). Unlike `Theme`, `NineSliceChrome`
 * is a plain, copyable struct, so overlaying onto an existing instance rather than
 * always building a fresh one is purely a convenience here (e.g., reloading one in
 * place without re-stating every field), not a hard requirement.
 *
 * An unknown texture name is reported as a warning and leaves `texture_id`
 * untouched, the same "leave it as it was" handling `Binder`/`ThemeLoader` give a
 * field whose value doesn't fit/resolve.
 */
class ChromeLoader
{

public:

    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Overlays the given configuration onto the given chrome. Whatever there is to
     * complain about ends up in the diagnostics, which are cleared beforehand.
     */
    void load(const NineSliceChromeConfig& config, const TextureRegistry& texture_registry, NineSliceChrome& target);

    /**
     * Returns the diagnostics of the most recent `load()` call.
     */
    const dl7::syntax::Diagnostics& get_diagnostics() const noexcept { return _diagnostics; }



private:

    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Adds a warning diagnostic.
     */
    void _warning(cl7::u8string_view message);

    /**
     * Overwrites the target field, but only if the configuration field is set.
     */
    template <typename T>
    static void _overlay_field(T& target, const std::optional<T>& config)
    {
        if (config)
            target = *config;
    }



    // #############################################################################
    // Attributes
    // #############################################################################

    dl7::syntax::Diagnostics _diagnostics;

}; // class ChromeLoader



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_CHROMELOADER_H
