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



} // namespace dl7::config

#endif // FL7_GUI_CONFIGBINDING_H
