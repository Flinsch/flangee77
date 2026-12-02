#include "Color.h"

#include <MathLabs/functions.h>

#include <CoreLabs/byte_span.h>
#include <CoreLabs/byte_view.h>
#include <CoreLabs/text/format.h>

#include <array>



namespace xl7::graphics {



    const Color Color::ZERO =   {0.0f, 0.0f, 0.0f, 0.0f};
    const Color Color::BLACK =  {0.0f, 0.0f, 0.0f, 1.0f};
    const Color Color::WHITE =  {1.0f, 1.0f, 1.0f, 1.0f};
    const Color Color::RED =    {1.0f, 0.0f, 0.0f, 1.0f};
    const Color Color::GREEN =  {0.0f, 1.0f, 0.0f, 1.0f};
    const Color Color::BLUE =   {0.0f, 0.0f, 1.0f, 1.0f};
    const Color Color::YELLOW = {1.0f, 1.0f, 0.0f, 1.0f};
    const Color Color::MAGENTA ={1.0f, 0.0f, 1.0f, 1.0f};
    const Color Color::CYAN =   {0.0f, 1.0f, 1.0f, 1.0f};



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    void Color::swap(Color& other) noexcept
    {
        std::swap(r, other.r);
        std::swap(g, other.g);
        std::swap(b, other.b);
        std::swap(a, other.a);
    }



    // #############################################################################
    // String Conversion
    // #############################################################################

    /**
     * Converts this color to a hexadecimal string ("rrggbb", or "rrggbbaa" if
     * `with_alpha` is true), without any leading prefix (e.g., no "#"), in either
     * letter case.
     */
    cl7::u8string Color::to_hex_string(bool with_alpha, cl7::text::format::HexCase hex_case) const
    {
        const std::array<std::byte, 4> bytes{
            static_cast<std::byte>(get_r()),
            static_cast<std::byte>(get_g()),
            static_cast<std::byte>(get_b()),
            static_cast<std::byte>(get_a()),
        };

        return cl7::text::format::to_hex(cl7::byte_view{bytes.data(), with_alpha ? bytes.size() : bytes.size() - 1}, hex_case);
    }

    /**
     * Parses a 6- or 8-digit hexadecimal string ("rrggbb" or "rrggbbaa", without
     * any leading prefix) into `target`. A 6-digit string leaves alpha fully opaque.
     * Returns false, leaving `target` untouched, if the string is not one of those
     * two shapes.
     */
    bool Color::from_hex_string(cl7::u8string_view string, Color& target)
    {
        if (string.size() != 6 && string.size() != 8)
            return false;

        std::array<std::byte, 4> bytes{
            std::byte{0x00},
            std::byte{0x00},
            std::byte{0x00},
            std::byte{0xff},
        };

        if (!cl7::text::format::parse_hex(string, cl7::byte_span{bytes.data(), string.size() / 2}))
            return false;

        target = Color{
            static_cast<uint8_t>(bytes[0]),
            static_cast<uint8_t>(bytes[1]),
            static_cast<uint8_t>(bytes[2]),
            static_cast<uint8_t>(bytes[3]),
        };

        return true;
    }



    // #############################################################################
    // Transformations
    // #############################################################################

    /**
     * Returns the hue of this color, with 0 <= H < 360.
     */
    float Color::get_hue() const
    {
        // https://www.rapidtables.com/convert/color/rgb-to-hsl.html
        // https://www.rapidtables.com/convert/color/rgb-to-hsv.html

        float Cmax = ml7::max3(r, g, b);
        float Cmin = ml7::min3(r, g, b);
        float delta = Cmax - Cmin;
        if (delta == 0.0f) return 0;
        float t = 1.0f / delta;
             if (Cmax == b) t *= r - g, t += 4.0f; // NOLINT
        else if (Cmax == g) t *= b - r, t += 2.0f; // NOLINT
        else/*=> Cmax == r*/t *= g - b, t += g < b ? 6.0f : 0.0f; // NOLINT
        return t * 60.0f;
    }

    /**
     * Returns the saturation of this color, with 0 <= S <= 1.
     */
    float Color::get_saturation() const
    {
        // https://www.rapidtables.com/convert/color/rgb-to-hsl.html
        // https://www.rapidtables.com/convert/color/rgb-to-hsv.html

        float Cmax = ml7::max3(r, g, b);
        float Cmin = ml7::min3(r, g, b);
        float delta = Cmax - Cmin;
        return Cmax != 0.0f ? delta / Cmax : 0.0f;
    }

    /**
     * Returns the lightness of this color, with 0 <= L <= 1.
     */
    float Color::get_lightness() const
    {
        // https://www.rapidtables.com/convert/color/rgb-to-hsl.html

        float Cmax = ml7::max3(r, g, b);
        float Cmin = ml7::min3(r, g, b);
        return (Cmax + Cmin) * 0.5f;
    }

    /**
     * Returns the "value" (brightness) of this color, with 0 <= V <= 1.
     */
    float Color::get_brightness() const
    {
        // https://www.rapidtables.com/convert/color/rgb-to-hsv.html

        float Cmax = ml7::max3(r, g, b);
        return Cmax;
    }



    // #############################################################################
    // Manipulations
    // #############################################################################

    /**
     * Returns a copy of this color with the components clamped to the range [0;1].
     */
    Color Color::saturated() const
    {
        return Color(r, g, b, a).saturate();
    }

    /**
     * Clamps the components to the range [0;1].
     */
    Color& Color::saturate()
    {
        r = ml7::clamp(r, 0.0f, 1.0f);
        g = ml7::clamp(g, 0.0f, 1.0f);
        b = ml7::clamp(b, 0.0f, 1.0f);
        a = ml7::clamp(a, 0.0f, 1.0f);
        return *this;
    }



    // #############################################################################
    // Factory Methods
    // #############################################################################

    /**
     * Factory method from hue, saturation, and "value" (brightness),
     * with 0 <= H < 360, 0 <= S <= 1, and 0 <= V <= 1.
     */
    Color Color::from_hsv(float hue, float saturation, float brightness)
    {
        float H = hue < 0.0f ? 360.0f - std::fmod(-hue, 360.0f) : std::fmod(hue, 360.0f);
        float S = ml7::clamp(saturation, 0.0f, 1.0f);
        float V = ml7::clamp(brightness, 0.0f, 1.0f);

        // https://www.rapidtables.com/convert/color/hsv-to-rgb.html

        float C = V * S;
        float X = C * (1.0f - std::abs(std::fmod(H / 60.0f, 2.0f) - 1.0f)); // https://www.codespeedy.com/hsv-to-rgb-in-cpp/
        float m = V - C;

        Color v;
        if (H < 60.0f) {
            v.r = C;
            v.g = X;
        } else if (H < 120.0f) {
            v.r = X;
            v.g = C;
        } else if (H < 180.0f) {
            v.g = C;
            v.b = X;
        } else if (H < 240.0f) {
            v.g = X;
            v.b = C;
        } else if (H < 300.0f) {
            v.r = X;
            v.b = C;
        } else { // => H < 360.0f
            v.r = C;
            v.b = X;
        }

        return v + Color(m, m, m, 1.0f);
    }

    /**
     * Factory method from hue, saturation, and lightness,
     * with 0 <= H < 360, 0 <= S <= 1, and 0 <= L <= 1.
     */
    Color Color::from_hsl(float hue, float saturation, float lightness)
    {
        float H = hue < 0.0f ? 360.0f - std::fmod(-hue, 360.0f) : std::fmod(hue, 360.0f);
        float S = ml7::clamp(saturation, 0.0f, 1.0f);
        float L = ml7::clamp(lightness, 0.0f, 1.0f);

        // https://www.rapidtables.com/convert/color/hsl-to-rgb.html

        float C = (1.0f - std::abs(2.0f * L - 1.0f)) * S;
        float X = C * (1.0f - std::abs(std::fmod(H / 60.0f, 2.0f) - 1.0f)); // https://www.codespeedy.com/hsv-to-rgb-in-cpp/
        float m = L - C * 0.5f;

        Color v;
        if (H < 60.0f) {
            v.r = C;
            v.g = X;
        } else if (H < 120.0f) {
            v.r = X;
            v.g = C;
        } else if (H < 180.0f) {
            v.g = C;
            v.b = X;
        } else if (H < 240.0f) {
            v.g = X;
            v.b = C;
        } else if (H < 300.0f) {
            v.r = X;
            v.b = C;
        } else { // => H < 360.0f
            v.r = C;
            v.b = X;
        }

        return v + Color(m, m, m, 1.0f);
    }



} // namespace xl7::graphics
