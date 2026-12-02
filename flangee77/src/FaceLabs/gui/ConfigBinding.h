#ifndef FL7_GUI_CONFIGBINDING_H
#define FL7_GUI_CONFIGBINDING_H

#include "./Padding.h"

#include <DataLabs/config/Binding.h>

#include <tuple>



namespace dl7::config {



    template <>
    struct Binding<fl7::gui::Padding>
    {
        static constexpr auto fields = std::make_tuple(
            field(u8"left", &fl7::gui::Padding::left),
            field(u8"top", &fl7::gui::Padding::top),
            field(u8"right", &fl7::gui::Padding::right),
            field(u8"bottom", &fl7::gui::Padding::bottom));
    };

    /**
     * Lets a plain number stand in for a uniform `Padding` on load (e.g.,
     * `padding: 8` instead of `padding: { left: 8, top: 8, right: 8, bottom: 8 }`),
     * the same shorthand `Padding`'s own single-float constructor offers in C++.
     */
    template <>
    struct NumberBinding<fl7::gui::Padding>
    {
        static bool from_number(float_t number, fl7::gui::Padding& target)
        {
            target = fl7::gui::Padding(static_cast<float>(number));
            return true;
        }
    };



} // namespace dl7::config

#endif // FL7_GUI_CONFIGBINDING_H
