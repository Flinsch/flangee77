#ifndef ML7_CONFIGBINDING_H
#define ML7_CONFIGBINDING_H

#include "./Vector2.h"

#include <DataLabs/config/Binding.h>

#include <concepts>
#include <tuple>



namespace dl7::config {



    template <std::floating_point T>
    struct Binding<ml7::Vector2<T>>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"x", &ml7::Vector2<T>::x),
            field(u8"y", &ml7::Vector2<T>::y));
    };

    /**
     * Lets a plain number stand in for a uniform `Vector2` on load (e.g.,
     * `scaling: 2` instead of `scaling: { x: 2, y: 2 }`), the same shorthand
     * `Vector2`'s own single-value constructor offers in C++.
     */
    template <std::floating_point T>
    struct NumberBinding<ml7::Vector2<T>>
    {
        static bool from_number(float_t number, ml7::Vector2<T>& target)
        {
            target = ml7::Vector2<T>(static_cast<T>(number));
            return true;
        }
    };



} // namespace dl7::config

#endif // ML7_CONFIGBINDING_H
