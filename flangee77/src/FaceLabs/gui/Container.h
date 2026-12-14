#ifndef FL7_GUI_CONTAINER_H
#define FL7_GUI_CONTAINER_H
#include "./Collection.h"

#include "./layout/Layout.h"



namespace fl7::gui {



/**
 * A Collection with arbitrary, publicly addable children (e.g., `Panel`, `GroupBox`),
 * optionally arranged by a pluggable layout (see `layout::Layout` or `set_layout()`).
 * With none attached (the default), children just keep whatever position/size they're
 * explicitly given, shifted inward by this container's own effective padding (see
 * `get_scroll_offset()`). Once a layout is attached, this container's own
 * `Style::padding` stops applying altogether instead (see `_applies_own_padding()`):
 * neither that child shift nor its own reported preferred/minimum size (see
 * `Face::get_effective_preferred_size()` or `get_effective_minimum_size()`), the
 * layout itself owns that space instead, if it has its own, separate concept of it
 * (e.g., `layout::BoxLayout::get_padding()`).
 */
class Container
    : public Collection
{

public:
    Container() = default;

    Container(const Container&) = delete;
    Container& operator=(const Container&) = delete;
    Container(Container&&) = delete;
    Container& operator=(Container&&) = delete;

    ~Container() override = default;



    // #############################################################################
    // Properties
    // #############################################################################

    /** Returns this container's layout, or nullptr if none is set; see `set_layout()`. */
    layout::Layout* get_layout() const { return _layout.get(); }

    /**
     * Constructs a new layout of the specified type in place, replacing any
     * previously set one, and performs it once immediately against this
     * container's current children. Thereafter kept in sync automatically:
     * see `add_child()` or `remove_child()` below and `_on_size_changed()`.
     */
    template <class TLayout, class... Args>
        requires(std::derived_from<TLayout, layout::Layout>)
    TLayout& set_layout(Args&&... args)
    {
        auto new_layout = std::make_unique<TLayout>(std::forward<Args>(args)...);
        TLayout& ref = *new_layout;
        ref._container = this;
        _layout = std::move(new_layout);
        _layout->perform(*this);
        return ref;
    }

    /**
     * Clears a previously set layout (see `set_layout()`): children keep
     * whatever position/size they currently have, unmanaged from here on.
     */
    void clear_layout() { _layout.reset(); }



    // #############################################################################
    // Collection Implementations
    // #############################################################################

    /**
     * Shifts every child inward by this container's own effective padding's left/top
     * (see `get_effective_padding()`): a child's own `get_position()` at `{0, 0}`
     * then actually renders/is hit-tested at `{padding.left, padding.top}`, same as
     * any other `Collection::get_scroll_offset()` shift. `{0, 0}` (no shift) while
     * a layout is attached instead, since `get_effective_padding()` itself already
     * reports none then (see `_applies_own_padding()`).
     */
    ml7::Vector2f get_scroll_offset() const override;



    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Constructs a new child Face of the specified type in place, adds it,
     * re-performs this container's layout (if any; see `set_layout()` and
     * `_on_children_changed()`), and returns a reference to the new child. If a
     * layout is attached, prefer adding through its own `add_child()` instead: a
     * child added here bypasses whatever placement bookkeeping that layout does, so
     * it's simply left wherever it already is, unarranged by it.
     */
    using Collection::add_child;

    /**
     * Removes the specified child (see `Collection::remove_child()`), then
     * re-performs this container's layout (if any; see `set_layout()` and
     * `_on_children_changed()`).
     */
    using Collection::remove_child;



protected:

    // #############################################################################
    // Collection Implementations
    // #############################################################################

    /** Re-performs this container's layout (if any; see `set_layout()`). */
    void _on_children_changed() override
    {
        if (_layout)
            _layout->perform(*this);
    }



    // #############################################################################
    // Face Implementations
    // #############################################################################

    /** Re-performs this container's layout (if any; see `set_layout()`). */
    void _on_size_changed(ml7::Vector2f old_size, ml7::Vector2f new_size) override
    {
        if (_layout)
            _layout->perform(*this);
    }

    /**
     * `false` while a layout is attached (see `get_layout()`); `true` otherwise:
     * see this class's own doc comment.
     */
    bool _applies_own_padding() const override { return get_layout() == nullptr; }

    /**
     * With no layout set (children just keep whatever position/size they're
     * explicitly given; see this class's own doc comment), returns the tightest
     * bounding box enclosing every child's own `get_position()` plus its own
     * `get_effective_preferred_size()`, recursively (a child's own effective
     * preferred size may itself come from this same calculation, if it's a
     * `Container` too). With a layout set, defers to its own
     * `layout::Layout::calculate_preferred_size()` instead.
     */
    ml7::Vector2f _calculate_preferred_size() const override;

    /**
     * With no layout set (children just keep whatever position/size they're
     * explicitly given; see this class's own doc comment), returns the tightest
     * bounding box enclosing every child's own `get_position()` plus its own
     * `get_effective_minimum_size()`, recursively (a child's own effective
     * minimum size may itself come from this same calculation, if it's a
     * `Container` too). With a layout set, defers to its own
     * `layout::Layout::calculate_minimum_size()` instead.
     */
    ml7::Vector2f _calculate_minimum_size() const override;



private:

    // #############################################################################
    // Attributes
    // #############################################################################

    std::unique_ptr<layout::Layout> _layout;

}; // class Container



} // namespace fl7::gui

#endif // FL7_GUI_CONTAINER_H
