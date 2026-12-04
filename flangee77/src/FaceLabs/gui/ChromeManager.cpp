#include "./ChromeManager.h"



namespace fl7::gui {



    /**
     * Returns the chrome of the specified name, creating an initially empty
     * (all-default) one if it doesn't exist yet (mutable, for building up a chrome
     * by hand in C++, or for `load_chrome()` to overlay a configuration onto).
     */
    NineSliceChrome& ChromeManager::get_chrome(cl7::u8string_view name)
    {
        auto it = _chromes.find(name);
        if (it == _chromes.end())
            it = _chromes.try_emplace(cl7::u8string(name)).first;
        return it->second;
    }

    /**
     * Returns the chrome of the specified name, or `nullptr` if there is none
     * (unlike `get_chrome()`, never creates one).
     */
    const NineSliceChrome* ChromeManager::find_chrome(cl7::u8string_view name) const
    {
        const auto it = _chromes.find(name);
        return it != _chromes.end() ? &it->second : nullptr;
    }

    /**
     * Returns the chrome of the specified name, or `nullptr` if there is none
     * (unlike `get_chrome()`, never creates one).
     */
    NineSliceChrome* ChromeManager::find_chrome(cl7::u8string_view name)
    {
        const auto it = _chromes.find(name);
        return it != _chromes.end() ? &it->second : nullptr;
    }

    /**
     * Loads (or reloads, in place) the chrome of the specified name from the given
     * configuration, creating it first if it doesn't exist yet, and returns it.
     * Whatever there is to complain about ends up in the diagnostics, which are
     * cleared beforehand.
     */
    NineSliceChrome& ChromeManager::load_chrome(cl7::u8string_view name, const config::NineSliceChromeConfig& chrome_config, const config::TextureRegistry& texture_registry)
    {
        NineSliceChrome& chrome = get_chrome(name);
        _loader.load(chrome_config, texture_registry, chrome);
        return chrome;
    }



} // namespace fl7::gui
