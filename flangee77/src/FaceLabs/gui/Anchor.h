#ifndef FL7_GUI_ANCHOR_H
#define FL7_GUI_ANCHOR_H

#include <CoreLabs/root.h>



namespace fl7::gui {



/**
 * Which of this face's own parent-relative edges stay anchored as its parent is
 * resized (see `layout::DefaultLayout`), or, reusing the same flags for the
 * perpendicular axis, how it's aligned within the space it's given along that axis
 * (see `layout::BoxLayout`). Combinable (see `operator|`). Meaningless on its own:
 * only consulted by a layout actually attached to this face's parent (see
 * `Container::set_layout()`); with none attached, this face keeps whatever
 * position/size it's explicitly given, regardless of its own anchor.
 */
enum struct Anchor
{
    None        = 0x0,
    Left        = 0x1,
    Right       = 0x2,
    Horizontal  = 0x3,
    Top         = 0x4,
    Bottom      = 0x8,
    Vertical    = 0xc,
    All         = 0xf,
}; // enum struct Anchor



inline Anchor operator|(Anchor a, Anchor b)
{
    return static_cast<Anchor>(static_cast<unsigned>(a) | static_cast<unsigned>(b));
}

inline Anchor operator&(Anchor a, Anchor b)
{
    return static_cast<Anchor>(static_cast<unsigned>(a) & static_cast<unsigned>(b));
}



} // namespace fl7::gui

#endif // FL7_GUI_ANCHOR_H
