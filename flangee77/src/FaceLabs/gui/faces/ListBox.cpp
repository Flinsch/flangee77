#include "ListBox.h"

#include "../Shell.h"

#include <XiaoLabs/input/Keyboard.h>

#include <cstddef>



namespace fl7::gui::faces {



    // #############################################################################
    // ListBox::Panel
    // #############################################################################

    /**
     * A plain `ScrollPanel` themed "list_box" instead of "scroll_panel", so a list
     * box's chrome can be styled independently of a plain `ScrollPanel`'s.
     */
    class ListBox::Panel
        : public ScrollPanel
    {
    protected:
        cl7::u8string_view _get_theme_key() const override { return u8"list_box"; }
    };



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    ListBox::ListBox()
        : _panel(add_child<Panel>())
        , _row_area(_panel.get_content_area().add_child<RowArea>(*this))
    {
        _panel.set_horizontal_scroll_enabled(false);
        _panel.set_horizontal_scroll_bar_visibility(ScrollBarVisibility::Never);
    }



    // #############################################################################
    // Properties
    // #############################################################################

    /**
     * Removes (and destroys, along with its content `Face`) the item at the
     * specified index; an out-of-range index is ignored. Every later item's own
     * index shifts down by one to match. If the removed item was the currently
     * selected one, the selection is cleared (-1) rather than jumping to whatever
     * item now happens to occupy its old position; a selected item at a later
     * index just keeps tracking the same (still selected) item, re-numbered down
     * by one. Either way, the "selection changed" signal only fires if the index
     * this list reports actually changes as a result.
     */
    void ListBox::remove_item(int index)
    {
        if (index < 0 || index >= get_item_count())
            return;

        _row_area.remove_child(*_rows[index]);
        _rows.erase(_rows.begin() + index);

        for (std::size_t i = index; i < _rows.size(); ++i)
            _rows[i]->_set_index(static_cast<int>(i));

        int new_selected_index = _selected_index;
        if (_selected_index == index)
            new_selected_index = -1;
        else if (_selected_index > index)
            new_selected_index -= 1;

        _relayout_rows();

        if (new_selected_index != _selected_index)
        {
            _selected_index = new_selected_index;
            _selection_changed.emit(_selected_index);
        }
    }

    /**
     * Sets the currently selected item by index, or -1 to select none, unless
     * already at that index. An out-of-range index (besides -1) is ignored. Emits
     * the "selection changed" signal (with the new index) when actually changed.
     */
    void ListBox::set_selected_index(int index)
    {
        if (index < -1 || index >= get_item_count())
            return;

        if (index == _selected_index)
            return;

        _selected_index = index;
        _selection_changed.emit(_selected_index);
    }

    /**
     * Sets the height of a single row (must be positive), re-stacking every row to it.
     */
    void ListBox::set_row_height(float row_height)
    {
        assert(row_height > 0.0f);

        if (row_height == _row_height)
            return;

        _row_height = row_height;
        _relayout_rows();
    }



    // #############################################################################
    // Face Implementations
    // #############################################################################

    /**
     * Keeps the internal panel's size, and every row's width, in sync with this
     * list's own size.
     */
    void ListBox::_on_size_changed(ml7::Vector2f old_size, ml7::Vector2f new_size)
    {
        _panel.set_size(new_size);
        _relayout_rows();
    }

    /**
     * Returns this list's own minimum representable size; see `_calculate_minimum_size()`.
     */
    ml7::Vector2f ListBox::_calculate_preferred_size() const
    {
        return _calculate_minimum_size();
    }

    /**
     * Returns the internal panel's own effective minimum size (room for its scroll
     * bar chrome, see `ScrollPanel::_calculate_minimum_size()`), with its height
     * floored at one row: even at its smallest, a list should still be able to show
     * its scroll bar and/or a single item, not collapse to nothing.
     */
    ml7::Vector2f ListBox::_calculate_minimum_size() const
    {
        const ml7::Vector2f panel_minimum = _panel.get_effective_minimum_size();
        return {panel_minimum.x, std::max(panel_minimum.y, _row_height)};
    }



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Re-stacks every row (position/size) and re-syncs the internal panel's content
     * size and this list's row area to its (possibly scroll-bar-narrowed) current
     * viewport width. Needed whenever this list's own size, its row height, or its
     * item count changes.
     */
    void ListBox::_relayout_rows()
    {
        const float total_height = static_cast<float>(_rows.size()) * _row_height;

        // The panel's content width is irrelevant to it (horizontal scrolling is
        // permanently disabled/hidden, see the constructor): reuses whatever the
        // content area's current (possibly stale) width happens to be, purely as
        // an inert placeholder.
        _panel.set_content_size({_panel.get_content_area().get_size().x, total_height});

        // Only now, after set_content_size() above has possibly changed the
        // vertical scroll bar's shown/hidden state (and, with it, the content
        // area's own viewport width), is that width actually final for this pass.
        const float width = _panel.get_content_area().get_size().x;

        _row_area.set_size({width, total_height});

        for (std::size_t i = 0; i < _rows.size(); ++i)
        {
            _rows[i]->set_position({0.0f, static_cast<float>(i) * _row_height});
            _rows[i]->set_size({width, _row_height});
        }
    }



    // #############################################################################
    // ListBox::RowArea
    // #############################################################################

    /**
     * Selects whichever row the click's (local) vertical position falls into, if
     * any (an out-of-range index, e.g. a click below the last row, is silently
     * ignored, see `set_selected_index()`). Ctrl-clicking the already-selected row
     * clears the selection instead (see `_is_ctrl_down()`).
     */
    void ListBox::RowArea::_on_mouse_down(xl7::input::MouseButton button, ml7::Vector2f local_position)
    {
        const int index = static_cast<int>(local_position.y / _owner.get_row_height());

        if (_is_ctrl_down() && index == _owner.get_selected_index())
        {
            _owner.set_selected_index(-1);
            return;
        }

        _owner.set_selected_index(index);
    }

    /**
     * Up/Down move the selection by one row; Home/End jump to the first/last row.
     */
    void ListBox::RowArea::_on_key_down(xl7::input::Key key)
    {
        using xl7::input::Key;

        const int count = _owner.get_item_count();
        if (count == 0)
            return;

        switch (key)
        {
        case Key::Up:
            _owner.set_selected_index(std::max(0, _owner.get_selected_index() - 1));
            break;

        case Key::Down:
            _owner.set_selected_index(std::min(count - 1, _owner.get_selected_index() + 1));
            break;

        case Key::Home:
            _owner.set_selected_index(0);
            break;

        case Key::End:
            _owner.set_selected_index(count - 1);
            break;

        default:
            break;
        }
    }

    /**
     * Consumes Up/Down (hard) while the selection still has somewhere to go
     * in that direction (from no selection, either arrow enters the list),
     * so plain arrow-key focus navigation yields to `_on_key_down()` moving
     * the selection instead; yields back once at either end. The horizontal
     * arrows always stay free.
     */
    ArrowResponse ListBox::RowArea::_consumes_arrow(ArrowDirection dir) const
    {
        if (dir == ArrowDirection::Left || dir == ArrowDirection::Right)
            return ArrowResponse::Ignore;

        const int count = _owner.get_item_count();
        if (count == 0)
            return ArrowResponse::Ignore;

        const int current = _owner.get_selected_index();
        if (dir == ArrowDirection::Up)
            return current != 0 ? ArrowResponse::Hard : ArrowResponse::Ignore;

        return current != count - 1 ? ArrowResponse::Hard : ArrowResponse::Ignore; // dir == ArrowDirection::Down
    }

    /**
     * Returns whether either Control key is currently held.
     */
    bool ListBox::RowArea::_is_ctrl_down() const
    {
        const Shell* shell = get_shell();
        const xl7::input::Keyboard* keyboard = shell ? shell->get_keyboard() : nullptr;
        if (!keyboard)
            return false;

        return keyboard->is_key_down(xl7::input::Key::LeftControl) || keyboard->is_key_down(xl7::input::Key::RightControl);
    }



} // namespace fl7::gui::faces
