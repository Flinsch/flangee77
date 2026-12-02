#ifndef XL7_GRAPHICS_CONFIGBINDING_H
#define XL7_GRAPHICS_CONFIGBINDING_H

#include "./Color.h"

#include <DataLabs/config/Binding.h>



namespace dl7::config {



    /**
     * Describes how `Color` reads from and writes as a single string in a
     * configuration value: a hex string (the way CSS, for example, and most UI
     * toolkits write a color), prefixed with "#" to tell it apart from a plain,
     * unprefixed `Color::to_hex_string()`/`from_hex_string()`. Kept apart from
     * `Color.h`, which knows nothing of any of this.
     */
    template <>
    struct StringBinding<xl7::graphics::Color>
    {
        static cl7::u8string to_string(const xl7::graphics::Color& value)
        {
            return u8"#" + value.to_hex_string();
        }

        static bool from_string(cl7::u8string_view string, xl7::graphics::Color& target)
        {
            if (string.empty() || string[0] != u8'#')
                return false;

            return xl7::graphics::Color::from_hex_string(string.substr(1), target);
        }
    };



} // namespace dl7::config

#endif // XL7_GRAPHICS_CONFIGBINDING_H
