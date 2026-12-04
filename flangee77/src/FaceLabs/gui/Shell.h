#ifndef FL7_GUI_SHELL_H
#define FL7_GUI_SHELL_H

#include "./Face.h"

#include "./render/AbstractRenderer.h"

#include <XiaoLabs/input.h>
#include <XiaoLabs/input/Keyboard.h>
#include <XiaoLabs/input/Mouse.h>

#include <array>
#include <chrono>
#include <concepts>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>



namespace fl7::gui {



class Theme;



/**
 * The root/driver of a GUI tree: owns top-level faces, routes input, and drives
 * drawing. Deliberately not tied to any OS window: a shell just needs an input
 * source and a renderer, both handed to it by the caller, so it can equally serve
 * as an in-game HUD, a debug overlay, or (each bound to a different player's
 * individual device) a couch-co-op per-player menu.
 */
class Shell
{

public:
    /**
     * Grants `Face` access to notify this shell when it has just gone invisible
     * (see `Face::set_visible()`), keeping that (backend-facing) capability out
     * of the public query API.
     */
    class FaceAttorney
    {
        static void handle_face_hidden(Shell& shell, Face* hidden) { shell._handle_face_hidden(hidden); }
        friend class Face;
    };

    /**
     * Grants `Collection` access to notify this shell when one of its children is
     * about to be removed (see `Collection::remove_child()`), keeping that
     * (backend-facing) capability out of the public query API.
     */
    class CollectionAttorney
    {
        static void handle_face_removed(Shell& shell, Face* removed) { shell._handle_face_removed(removed); }
        friend class Collection;
    };



    /**
     * Constructs a shell bound to the specified renderer and input source.
     * Defaults to the aggregate keyboard/mouse for the common single-player case.
     * Pass a specific individual device (e.g., for couch co-op) so multiple shells
     * don't fight over the same aggregate.
     */
    explicit Shell(render::AbstractRenderer* renderer, xl7::input::Mouse* mouse = &xl7::input::mouse(), xl7::input::Keyboard* keyboard = &xl7::input::keyboard());

    Shell(const Shell&) = delete;
    Shell& operator=(const Shell&) = delete;
    Shell(Shell&&) = delete;
    Shell& operator=(Shell&&) = delete;

    ~Shell();



    // #############################################################################
    // Properties
    // #############################################################################

    /**
     * Returns the keyboard this shell routes input from, e.g., so a focused
     * face can query modifier key state (Shift, Ctrl, ...) while handling its
     * own input (see `TextField`'s Shift-extended selection and drag-select)
     * instead of every such interaction needing its own dedicated parameter.
     */
    const xl7::input::Keyboard* get_keyboard() const { return _keyboard; }

    /**
     * Returns the (optional) theme faces resolve their style against unless
     * overridden.
     */
    const Theme* get_theme() const { return _theme; }

    /**
     * Sets the (optional) theme faces resolve their style against unless
     * overridden.
     * Non-owning: the caller keeps the theme alive.
     */
    void set_theme(const Theme* theme) { _theme = theme; }

    /**
     * Returns the currently hovered face (the topmost hit under the mouse cursor),
     * or `nullptr`.
     */
    Face* get_hovered_face() const { return _hovered_face; }

    /**
     * Returns the currently pressed (mouse-captured) face, or `nullptr`.
     */
    Face* get_pressed_face() const { return _pressed_face; }

    /**
     * Returns the currently focused face, or `nullptr`.
     */
    Face* get_focused_face() const { return _focused_face; }

    /**
     * Returns the mouse's current absolute (screen) position, as of the most
     * recent `update()`. Meant for a face that needs to check the pointer against
     * its own bounds itself, rather than relying on whatever it's proxying its
     * hovered state from (see `Face::get_effective_style()`); most faces need
     * `get_hovered_face()` instead, not this.
     */
    ml7::Vector2f get_mouse_position() const { return _mouse_position; }



    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Refreshes hover/press/focus state from the bound input source's current-frame
     * state. Must be called once per frame, before drawing. Also routes this
     * frame's keyboard text input/key-downs to the focused face, if any: a held key
     * (any of them, not just the ones a particular face happens to care about)
     * auto-repeats after an initial delay, same as text input already does thanks
     * to the OS. Tab/Shift+Tab and arrow-key navigation (see `focus_toward()`)
     * work even with nothing currently focused yet, landing on an initial
     * candidate instead. While any modal is open (see `open_modal()`), mouse
     * input never reaches anything behind the frontmost one, hit or not.
     */
    void update();

    /**
     * Moves focus to the nearest focusable face in the given direction
     * within the current top-level face (the focused face's own top-level
     * ancestor, or, with nothing currently focused, the topmost one), by
     * on-screen geometry, unlike the linear Tab/Shift+Tab (see `update()`).
     * With `force` false, a focused face that wants the arrow for itself
     * (e.g., a text caret) keeps it; with `force` true, only a "hard" consumer
     * (e.g., a list with somewhere left to go) still keeps it. Does nothing if
     * the current top-level face has arrow navigation disabled (see
     * `Face::get_arrow_navigation_enabled()`), or has no focusable face at
     * all. Called automatically for a plain arrow key press (see `update()`);
     * exposed publicly so other input (a gamepad's D-pad, say) can drive the
     * same navigation manually.
     */
    void focus_toward(ArrowDirection dir, bool force = false);

    /**
     * Returns whether `click_focus()` would currently trigger anything: a face is
     * focused, it's clickable, and still enabled/visible (either might have changed
     * since it gained focus, without it losing focus over that alone). Exposed so a
     * caller (a gamepad's "confirm" button, say) can tell in advance whether
     * pressing it would do something.
     */
    bool can_click_focus() const;

    /**
     * Triggers the currently focused face as if it had just been clicked, if
     * `can_click_focus()`; returns whether it actually did. Called automatically for
     * Enter/Space (see `update()`). Exposed publicly so other input (a gamepad's
     * "confirm" button, say) can trigger the same activation manually.
     */
    bool click_focus();

    /**
     * Moves focus directly to the specified face (or, with `nullptr`, clears it),
     * the same way a click or Tab/arrow navigation would, notifying the old and
     * new face as usual; a no-op if `face` is already the focused face. Exposed
     * for a face that needs to hand focus back to itself (or elsewhere) of its
     * own accord, outside of any direct click on it (e.g., `faces::DropDown`,
     * once its popup list closes: actually clicking into the popup unavoidably
     * focuses it first instead, see `update()`'s mouse handling).
     */
    void set_focus(Face* face);

    /**
     * Constructs a new top-level face of the specified type in place, adds it,
     * and returns a reference to it, at the front of the Z-order (see
     * `update()`), unless one or more modals (see `open_modal()`) are currently
     * open, in which case it's placed just behind all of them instead, never in
     * front. There's no counterpart to remove one again, only `set_visible()`
     * (or a higher-level close, e.g. `close_popup()` or `close_modal()`) to hide
     * it instead; see `close_popup()`'s own doc comment for why.
     */
    template <class TFace, class... Args>
        requires(std::derived_from<TFace, Face>)
    TFace& add_face(Args&&... args)
    {
        auto face = std::make_unique<TFace>(std::forward<Args>(args)...);
        TFace& ref = *face;
        face->_shell = this;
        _top_level_faces.insert(_front_insertion_point(), std::move(face));
        return ref;
    }

    /**
     * Registers `popup` (which must already be one of this shell's own top-level
     * faces, see `add_face()`) as a popup owned by `owner`, bringing it to the front
     * of the Z-order (see `update()`) and keeping it there every time this is called
     * again, e.g., on every re-open: without this, a popup that was only ever
     * created once and hidden/shown again afterwards (this shell has no way to
     * remove a top-level face at all, see `close_popup()`) would stay wherever it
     * first ended up in the Z-order, even once some unrelated face has since been
     * brought to front ahead of it.
     *
     * Also makes this shell close the popup again on its own (see `close_popup()`),
     * the moment focus moves to a face that is neither the popup nor `owner`, nor
     * a descendant of either (a plain click elsewhere, Tab/arrow navigation moving
     * on, ...): the common "clicking/tabbing away closes the open dropdown/menu/
     * ..." behavior, implemented once here instead of by every individual popup-
     * opening face. A click into the popup's own content, or back onto `owner`
     * itself (e.g., to toggle it closed again), is deliberately NOT treated as
     * "elsewhere", so it doesn't get auto-closed out from under that interaction.
     */
    void open_popup(Face* popup, Face* owner);

    /**
     * Unregisters and hides (`set_visible(false)`) the given popup, if currently
     * registered (see `open_popup()`); a no-op otherwise. Called automatically once
     * focus moves away (see `open_popup()`), but just as well callable directly for
     * an explicit close (e.g., Escape, or the opening face toggling it closed again).
     */
    void close_popup(Face* popup);

    /**
     * Registers `modal` (which must already be one of this shell's own top-level
     * faces, see `add_face()`) as a currently open modal, raising it to the front
     * of the Z-order (see `update()`) and keeping it there every time this is
     * called again, e.g., on every re-open (same as `open_popup()`). While
     * registered, `update()`'s own hit-testing blocks mouse input to everything
     * behind it: a click that misses `modal` itself (and whatever's in front of
     * it, e.g., a popup opened from within it) hits nothing at all, rather than
     * falling through to whatever's behind. Stacks correctly: with more than one
     * modal open, only the frontmost one (and whatever's in front of it) is ever
     * reachable.
     *
     * Also moves focus onto `modal` itself, resuming wherever it was last left
     * there (or clearing it instead, on a first-ever open).
     */
    void open_modal(Face* modal);

    /**
     * Unregisters and hides (`set_visible(false)`) the given modal, if currently
     * registered (see `open_modal()`); a no-op otherwise. Focus then moves on its
     * own to whichever face was last focused on the next visible top-level face
     * beneath it, if any (and still visible/enabled), same as closing any other
     * top-most top-level face would.
     */
    void close_modal(Face* modal);

    /**
     * Renders all top-level faces (and their children) via the bound renderer.
     * Purely a delegation: this shell knows nothing about how drawing actually
     * happens (or in what order, or whatever), that's entirely up to the renderer.
     */
    void draw() const;

    /**
     * Searches every top-level face's own subtree for the specified name
     * (depth-first, in insertion order; see `Face::find_named_face()`) and returns
     * the first match, or `nullptr` if no face matches.
     */
    Face* find_named_face(cl7::u8string_view name) const;



private:

    // #############################################################################
    // Backend Interface (Face / Collection)
    // #############################################################################

    /**
     * Called by `Face::set_visible()` just after it actually goes invisible: same
     * dangling-state cleanup as `_handle_face_removed()` (minus the
     * `_last_focused_by_top_level` bookkeeping, since `hidden` itself hasn't gone
     * anywhere, merely invisible, and could still become a remembered last-focused
     * face again once re-shown and focused anew), plus, if `hidden` was itself this
     * shell's current top-most top-level face and not a registered popup (see
     * `open_popup()`: a popup's own closing is never "a window closing", and often
     * itself just a side effect of a focus change already in progress, which this
     * must never override with a restore of its own), moves focus to whichever
     * face was last focused on the next visible one beneath it, if any (and still
     * visible and enabled).
     */
    void _handle_face_hidden(Face* hidden);

    /**
     * Called by `Collection::remove_child()` just before it actually erases/destroys
     * the specified face (and, transitively, its own descendants, if any): clears
     * whichever of `_hovered_face`/`_pressed_face`/`_focused_face` (if any) falls
     * within that subtree, so none of them is ever left dangling once it's actually
     * gone, and forgets it as any top-level face's own remembered last-focused face
     * (see `_last_focused_by_top_level`), if it was that.
     */
    void _handle_face_removed(Face* removed);



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Moves focus to the next (or, if `backward`, previous) Tab stop (see
     * `Face::_is_focusable()`/`get_tab_order()`), scoped to the current
     * top-level face's own subtree (see `_current_top_level_face()`), wrapping
     * around at either end. Lands on the first (or, if `backward`, last) Tab
     * stop instead if nothing is currently focused yet, or the current focus
     * isn't itself a Tab stop. A no-op if there's no current top-level face at
     * all, or it has no Tab stop.
     */
    void _focus_adjacent_tab_stop(bool backward);

    /**
     * Changes `_focused_face` to the specified face (or `nullptr`), firing
     * `_on_focus_lost()`/`_on_focus_gained()` as needed, and resetting the key-repeat
     * timers so a key already held before the new face gained focus doesn't
     * immediately fire a spurious repeat on it. A no-op if `face` is already the
     * focused face. The shared implementation behind `update()`'s mouse-press
     * handling, `focus_toward()`, `_focus_adjacent_tab_stop()`, and `set_focus()`.
     * Also remembers a non-null `face` as its own top-level face's current entry
     * in `_last_focused_by_top_level`, for `_handle_face_hidden()` to restore
     * later.
     */
    void _change_focus(Face* face);

    /**
     * Returns where a newly added top-level face belongs in `_top_level_faces`:
     * right behind every currently open (and visible) modal, so a brand new
     * face never starts out in front of whichever one is blocking input (see
     * `update()`'s own hit-testing); `_top_level_faces.end()` (the usual front
     * of the Z-order) if none are currently open.
     */
    std::vector<std::unique_ptr<Face>>::const_iterator _front_insertion_point() const;

    /**
     * Moves the specified top-level face (which must actually currently be one) to
     * the back of `_top_level_faces`, i.e., the front of the Z-order (see
     * `update()`, hit-tested/drawn last, same as a newly added one would be): the
     * usual "bring the clicked-into window to the front" behavior. A no-op if it's
     * already there.
     *
     * Also raises, the same way, any registered popup (see `open_popup()`) whose
     * owner lies within `top_level`'s own subtree: without this, raising a face
     * whose own popup happens to currently sit further back (e.g., some other face
     * having been raised in between) would leave that popup stranded visually
     * behind it, for however long it still takes to actually get closed (its
     * owner's own click handling, e.g., toggling it closed again, only takes
     * effect once that press is released, see `update()`'s mouse handling): purely
     * a Z-order correction, never closing or otherwise touching the popup itself.
     * Raising the popup itself needs no such chase the other way around.
     *
     * With `restore_focus`, additionally moves focus onto `top_level` itself,
     * resuming wherever it was last left there (or clearing it instead): needed
     * wherever raising doesn't already come with a more specific focus target of
     * its own (see `open_modal()`; a direct click already knows exactly what to
     * focus instead, see `update()`'s mouse handling, which leaves this `false`).
     */
    void _bring_to_front(Face* top_level, bool restore_focus = false);

    /**
     * Returns the current top-level face: the focused face's own top-level
     * ancestor if something is currently focused, else the topmost
     * (last-added) top-level face, or `nullptr` if there are none at all.
     */
    Face* _current_top_level_face() const;

    /**
     * Returns the nearest focusable face in the given direction from the
     * currently focused face, among `top_level`'s own Tab stops (see
     * `Face::_collect_tab_stops()`), by on-screen geometry, or `nullptr` if
     * there's no usable candidate. Without a usable starting point (no
     * current focus, or an invisible one), picks the outermost candidate in
     * that direction instead (topmost for Up, bottommost for Down, and so
     * on), so entering a top-level face for the first time lands on an
     * intuitive face.
     */
    Face* _find_face_toward(Face* top_level, ArrowDirection dir, bool force) const;

    /**
     * Returns whichever face was last focused on `top_level` (see
     * `_last_focused_by_top_level`), if any and still eligible (visible and
     * enabled), else `nullptr`. Shared by `open_modal()` and
     * `_handle_face_hidden()`'s own restore of a newly revealed top-most face.
     */
    Face* _last_eligible_focus_for(Face* top_level) const;

    /**
     * Returns whether `face` (or any of its ancestors) is `ancestor` itself,
     * i.e., whether `face` lies within `ancestor`'s own subtree (always true if
     * `face == ancestor`; always false if `face` is `nullptr`, regardless of
     * `ancestor`). Shared by `_handle_face_removed()`, `_handle_face_hidden()`,
     * and `_change_focus()`'s own popup-closing check.
     */
    static bool _is_within(Face* ancestor, Face* face);



    // #############################################################################
    // Helper Types
    // #############################################################################

    /** One registered popup/owner pair, see `open_popup()`. */
    struct PopupEntry
    {
        /** Non-owning: one of `_top_level_faces`. */
        Face* popup;
        /** Non-owning: whatever face opened it. */
        Face* owner;
    };



    // #############################################################################
    // Attributes
    // #############################################################################

    /** Non-owning. */
    render::AbstractRenderer* _renderer;
    /** Non-owning. */
    xl7::input::Mouse* _mouse;
    /** Non-owning. */
    xl7::input::Keyboard* _keyboard;

    /** Non-owning. */
    const Theme* _theme = nullptr;

    std::vector<std::unique_ptr<Face>> _top_level_faces;

    /** Currently registered popups, see `open_popup()`/`close_popup()`. */
    std::vector<PopupEntry> _popups;

    /**
     * Currently open modals, see `open_modal()`/`close_modal()`. Non-owning:
     * each one of `_top_level_faces`. Consulted by `update()`'s own hit-testing
     * to block mouse input to anything behind the topmost one still visible.
     */
    std::vector<Face*> _modals;

    /** Non-owning: the topmost face currently under the mouse cursor. */
    Face* _hovered_face = nullptr;
    /** Non-owning: the face that received mouse-down, until mouse-up. */
    Face* _pressed_face = nullptr;
    /** Non-owning: the face that is the focus target. */
    Face* _focused_face = nullptr;

    /**
     * Each top-level face's own most recently focused descendant (or itself),
     * updated by `_change_focus()` and consulted by `_handle_face_hidden()` once
     * a top-most top-level face goes invisible, to restore focus to whichever
     * one was last focused on the next visible one beneath it. Both sides
     * non-owning; an entry is removed once its own face (the value) is actually
     * destroyed (see `_handle_face_removed()`), not merely hidden.
     */
    std::unordered_map<Face*, Face*> _last_focused_by_top_level;

    /** The mouse's current absolute (screen) position, as of the most recent `update()`. */
    ml7::Vector2f _mouse_position;

    /** The mouse position as of the previous `update()`, for computing the delta for mouse drags. */
    ml7::Vector2f _previous_mouse_position;
    /** Whether the previous mouse position has actually been set yet (guards first `update()`'s delta against a spurious jump). */
    bool _has_previous_mouse_position = false;

    /**
     * Per-key next scheduled auto-repeat fire time for `_on_key_down()` (see
     * `update()`), while that key is being held and repeated; unset otherwise.
     * Indexed the same way as `Keyboard`'s own per-key state. Cleared whenever
     * `_focused_face` changes, so a key already held before a face gained focus
     * never fires a spurious immediate repeat on it.
     */
    std::array<std::optional<std::chrono::steady_clock::time_point>, static_cast<size_t>(xl7::input::Key::COUNT)> _key_repeat_next_fire_times;

}; // class Shell



} // namespace fl7::gui

#endif // FL7_GUI_SHELL_H
