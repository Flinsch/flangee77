#ifndef FL7_GUI_DETAIL_OVERLAY_H
#define FL7_GUI_DETAIL_OVERLAY_H

#include <CoreLabs/root.h>



namespace fl7::gui::detail {



    /**
     * Overwrites the target with the source's value, but only if the source is set.
     * The target can be either a plain value (when applying an overlay to a resolved
     * style) or an optional one itself (when overlaying one overlay onto another).
     */
    template <typename Ttarget, typename Tsource>
    void assign_if_set(Ttarget& target, const std::optional<Tsource>& source)
    {
        if (source)
            target = *source;
    }



} // namespace fl7::gui::detail

#endif // FL7_GUI_DETAIL_OVERLAY_H
