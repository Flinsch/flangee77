#ifndef FL7_GUI_CHROMEMANAGER_H
#define FL7_GUI_CHROMEMANAGER_H

#include "./NineSliceChrome.h"
#include "./config/ChromeLoader.h"
#include "./config/NineSliceChromeConfig.h"

#include <CoreLabs/string.h>

#include <unordered_map>



namespace fl7::gui {



/**
 * Owns a named collection of `NineSliceChrome` instances, the owning counterpart to
 * `config::ChromeRegistry`: a `config::ChromeRegistry` only ever holds non-owning
 * pointers, so something still has to actually own the chromes it points to, at a
 * stable address (a face's `Style`, or a `Theme`'s own level, keeps a raw
 * `const NineSliceChrome*` around for as long as it's in use).
 *
 * Deliberately doesn't own a `config::TextureRegistry` of its own: which registry
 * applies is a per-`load_chrome()`-call decision (e.g., two chromes may want the
 * same `texture_name` to resolve to different textures), left to the caller.
 *
 * `load_chrome()` is only one way to populate a chrome: `get_chrome()` works just
 * as well for one built up entirely in C++ (e.g., `manager.get_chrome(u8"custom")
 * .texture_id = ...`, same as building a standalone `NineSliceChrome` directly),
 * since this class doesn't care how a chrome ended up the way it is.
 */
class ChromeManager
{

public:

    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Returns the chrome of the specified name, creating an initially empty
     * (all-default) one if it doesn't exist yet (mutable, for building up a chrome
     * by hand in C++, or for `load_chrome()` to overlay a configuration onto).
     */
    NineSliceChrome& get_chrome(cl7::u8string_view name);

    /**
     * Returns the chrome of the specified name, or `nullptr` if there is none
     * (unlike `get_chrome()`, never creates one).
     */
    const NineSliceChrome* find_chrome(cl7::u8string_view name) const;

    /**
     * Returns the chrome of the specified name, or `nullptr` if there is none
     * (unlike `get_chrome()`, never creates one).
     */
    NineSliceChrome* find_chrome(cl7::u8string_view name);

    /**
     * Loads (or reloads, in place) the chrome of the specified name from the given
     * configuration, creating it first if it doesn't exist yet, and returns it.
     * Whatever there is to complain about ends up in the diagnostics, which are
     * cleared beforehand.
     */
    NineSliceChrome& load_chrome(cl7::u8string_view name, const config::NineSliceChromeConfig& chrome_config, const config::TextureRegistry& texture_registry);

    /**
     * Returns the diagnostics of the most recent `load_chrome()` call.
     */
    const dl7::syntax::Diagnostics& get_diagnostics() const noexcept { return _loader.get_diagnostics(); }



private:

    // #############################################################################
    // Attributes
    // #############################################################################

    std::unordered_map<cl7::u8string, NineSliceChrome, cl7::string_hash<>, std::equal_to<>> _chromes;

    config::ChromeLoader _loader;

}; // class ChromeManager



} // namespace fl7::gui

#endif // FL7_GUI_CHROMEMANAGER_H
