#ifndef FL7_GUI_COLLECTION_H
#define FL7_GUI_COLLECTION_H
#include "./Face.h"

#include <vector>



namespace fl7::gui {



/**
 * A face that owns children: adds child ownership and the recursive hit-test
 * traversal on top of face's leaf behavior. Children are exposed read-only for
 * external tree traversal (e.g., by a renderer), but a collection itself knows
 * nothing about drawing/rendering. Child ownership stops here deliberately. See
 * `Container` (arbitrary, publicly addable children) and `Compound` (fixed,
 * internally managed children) for the two ways of actually exposing this.
 */
class Collection
    : public Face
{

public:
    Collection() = default;

    Collection(const Collection&) = delete;
    Collection& operator=(const Collection&) = delete;
    Collection(Collection&&) = delete;
    Collection& operator=(Collection&&) = delete;

    ~Collection() override = default;



    // #############################################################################
    // Properties
    // #############################################################################

    /**
     * Returns this collection's children offset: an additional translation
     * applied to every child's effective (both hit-tested and rendered)
     * position, on top of its own, ordinary parent-relative `get_position()`.
     * Default: {0, 0} (no offset). A scrollable collection (see
     * `faces::ScrollPanel`) overrides this to implement scrolling, without
     * either rendering or hit-testing needing to know anything about
     * scrolling specifically: they just always honor whatever offset a
     * collection reports.
     */
    virtual ml7::Vector2f get_scroll_offset() const { return {}; }

    /**
     * Returns this collection's children, in insertion order. Exposed publicly
     * (read-only) so external code (e.g., a renderer traversing the face tree) can
     * walk into a collection without needing any special access.
     */
    const std::vector<std::unique_ptr<Face>>& get_children() const { return _children; }

    /**
     * Returns whether this collection clips its children to its own bounds when
     * rendering (see `render::AbstractRenderer::push_clip_rect`). Default: true. A child that
     * straddles the clip edge is cut off, not hidden outright. Content that must
     * deliberately escape its logical owner's bounds (a tooltip, a dropdown popup,
     * etc.) should be a separate top-level `Shell` face instead of a nested child
     * here, so opting out via `set_clip_children(false)` should be rare.
     */
    bool clips_children() const { return _clips_children; }

    /**
     * Sets whether this collection clips its children to its own bounds when
     * rendering.
     */
    void set_clip_children(bool clip_children) { _clips_children = clip_children; }



    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Returns this collection itself if its own name matches (see
     * `Face::find_named_face()`), else the first of its children (depth-first, in
     * insertion order) whose own `find_named_face()` finds a match, else `nullptr`.
     */
    Face* find_named_face(cl7::u8string_view name) override;



protected:

    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Constructs a new child Face of the specified type in place, adds it,
     * and returns a reference to it. Protected: whether/how this is exposed
     * publicly is up to the concrete subclass (see `Container` or `Compound`).
     */
    template <class TFace, class... Args>
        requires(std::derived_from<TFace, Face>)
    TFace& add_child(Args&&... args)
    {
        auto child = std::make_unique<TFace>(std::forward<Args>(args)...);
        TFace& ref = *child;
        _add_child(std::move(child));
        return ref;
    }

    /**
     * Removes (and destroys, along with its own descendants, if any) the specified
     * child of this collection, which must actually currently be one. Removal is
     * immediate/synchronous, not deferred to some later, safe point: the caller is
     * responsible for never removing a face from within its own (or one of its
     * descendants') callback (_on_click() etc.), which would destroy it mid-call,
     * while one of its own member functions is still running. Clears whichever of
     * the owning Shell's hovered/pressed/focused face (if any) falls within the
     * removed subtree first, so it's never left dangling.
     */
    void remove_child(Face& child);



    // #############################################################################
    // Prototypes
    // #############################################################################

    /**
     * Called right after a child has been added or removed (see `add_child()`,
     * `remove_child()`). Default: no-op. Override to react to a change of children
     * (e.g., `Container` re-performing its layout).
     */
    virtual void _on_children_changed() {}



    // #############################################################################
    // Face Implementations
    // #############################################################################

    /**
     * Finds the topmost face containing the given absolute (screen) point: children
     * first (most-recently-added/topmost first), falling back to this collection
     * itself if none of them are hit. Children are tested at the scroll offset,
     * away from where they would otherwise be, same as they are drawn:
     * scrolling moves where a child effectively is, for every purpose, not just
     * visually.
     */
    Face* _find_hit_face(ml7::Vector2f screen_point, ml7::Vector2f parent_absolute_position) override;

    /**
     * Appends this collection (if it's itself a reachable Tab stop), then
     * recurses into its children afterwards, in insertion order.
     */
    void _collect_tab_stops(std::vector<Face*>& out) override;



private:

    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Adds the specified face as a child of this collection.
     */
    void _add_child(std::unique_ptr<Face> child);



    // #############################################################################
    // Attributes
    // #############################################################################

    std::vector<std::unique_ptr<Face>> _children;

    bool _clips_children = true;

}; // class Collection



} // namespace fl7::gui

#endif // FL7_GUI_COLLECTION_H
