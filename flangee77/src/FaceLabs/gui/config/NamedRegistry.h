#ifndef FL7_GUI_CONFIG_NAMEDREGISTRY_H
#define FL7_GUI_CONFIG_NAMEDREGISTRY_H

#include "../NineSliceChrome.h"

#include <FaceLabs/fonts/Font.h>

#include <CoreLabs/string.h>

#include <unordered_map>



namespace fl7::gui::config {



/**
 * A name-to-value lookup table, typically instantiated at a non-owning pointer type
 * (e.g., `FontRegistry`/`ChromeRegistry` below): whoever registers an entry keeps
 * it (or whatever it points to) alive for as long as it stays registered (and for
 * as long as any lookup result might still be in use). Used to resolve the
 * `chrome_name`/`font_name` strings a `ThemeOverlayConfig` carries into the actual
 * `NineSliceChrome`/`Font` instances a `ThemeOverlay` points to (see `ThemeLoader`),
 * and, at a plain resource-handle type instead of a pointer (see `TextureRegistry`),
 * the `texture_name` a `NineSliceChromeConfig` carries (see `ChromeLoader`).
 * Re-registering a name overwrites its prior entry, so re-loading an asset under
 * its existing name (e.g., for hot-reload) just works, without a separate "update"
 * operation. `T{}` (e.g., `nullptr` for a pointer, or a resource handle's own
 * default-constructed "invalid" state) doubles as the "not found" result, so `T`
 * must be default-constructible.
 */
template <typename T>
class NamedRegistry
{

public:
    /**
     * Registers (or re-registers, overwriting any prior entry) the given value
     * under this name.
     */
    void register_entry(cl7::u8string_view name, T value)
    {
        _entries[cl7::u8string(name)] = value;
    }

    /**
     * Returns the value registered under this name, or `T{}` if there is none.
     */
    T find(cl7::u8string_view name) const
    {
        const auto it = _entries.find(name);
        return it != _entries.end() ? it->second : T{};
    }

private:
    std::unordered_map<cl7::u8string, T, cl7::string_hash<>, std::equal_to<>> _entries;

}; // class NamedRegistry



using FontRegistry = NamedRegistry<fonts::Font*>;
using ChromeRegistry = NamedRegistry<const NineSliceChrome*>;
using TextureRegistry = NamedRegistry<xl7::graphics::textures::Texture2D::Id>;



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_NAMEDREGISTRY_H
