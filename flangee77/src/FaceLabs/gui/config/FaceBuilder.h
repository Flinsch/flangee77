#ifndef FL7_GUI_CONFIG_FACEBUILDER_H
#define FL7_GUI_CONFIG_FACEBUILDER_H

#include "./FaceConfig.h"

#include "../Container.h"
#include "../Face.h"

#include <DataLabs/config/Binder.h>
#include <DataLabs/config/Value.h>
#include <DataLabs/syntax/Diagnostics.h>

#include <CoreLabs/string.h>

#include <functional>
#include <unordered_map>



namespace fl7::gui::config {



/**
 * Builds a face tree from a configuration value: a mapping with "type" (the name
 * a face type was registered under, see `register_type()`), optionally "name"
 * (set on the built face itself via `Face::set_name()`, for later lookup via
 * `Face::find_named_face()`/`Shell::find_named_face()`), that type's own fields
 * (bound via `dl7::config::Binder`, same as any other config DTO), and, for a face
 * type derived from `Container`, optionally "layout" and "children" (itself a
 * sequence of further entries, recursively). Any entry whose parent container has a
 * layout attached may (or, depending on that layout's own concrete type, must) also
 * carry "layout_slot" (e.g., `layout::BoxLayout`'s own, optional "stretch", or
 * `layout::GridLayout`'s own, mandatory "row"/"column"). Meaningless for any other
 * layout type, with a diagnostic warning, or if required but missing.
 *
 * There's no pre-existing target to overlay onto: `build_face()` always constructs
 * a brand new face, so a mapping with a missing or unregistered "type" simply
 * builds nothing (`nullptr`), reported as a diagnostic, rather than leaving some
 * existing value untouched.
 *
 * Starts out with no face types registered at all: which types are available (and
 * under which names) is entirely up to the caller.
 */
class FaceBuilder
{

public:

    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Registers the given face type under the given name, so a "type: <name>" entry
     * resolves to it. `apply` receives the freshly constructed face and its freshly
     * bound configuration (including whatever `FaceConfig` fields it inherited;
     * already applied to the face by the time `apply` runs, see `apply_common()`),
     * and applies this type's own specific fields on top. Re-registering a name
     * overwrites its prior entry.
     *
     * `construct` lets a type whose constructor needs more than that (e.g.,
     * `faces::RadioButton`'s `RadioGroup*`) build itself from the already-bound
     * configuration. It defaults to plain `parent.add_child<TFace>()`, covering
     * every type that doesn't. Returning `nullptr` from it (e.g., because some
     * config field it relies on turned out missing or invalid) fails this entry's
     * construction, reported as a diagnostic, the same as a missing/unknown "type".
     *
     * `build_children` lets a type whose "layout"/"children" (see `build_face()`'s
     * own doc comment) apply somewhere other than the face itself (e.g.,
     * `faces::ScrollPanel`'s own content area, not the panel) redirect
     * `build_children()` accordingly, given the freshly constructed face, the raw
     * (still unbound) configuration value, and this builder itself (needed since
     * `build_children()` is a member). Defaults to the unconditional behavior:
     * `build_children(entry, face)` for a `TFace` derived from `Container`, nothing
     * otherwise.
     */
    template <class TFace, class TConfig>
        requires(std::derived_from<TFace, Face> && std::derived_from<TConfig, FaceConfig>)
    void register_type(
        cl7::u8string_view type_name,
        std::function<void(TFace&, const TConfig&)> apply,
        std::function<TFace*(Container&, const TConfig&)> construct = [](Container& parent, const TConfig&) -> TFace* { return &parent.add_child<TFace>(); },
        std::function<void(TFace&, const dl7::config::Value&, FaceBuilder&)> build_children = &_default_build_children<TFace>)
    {
        _factories[cl7::u8string(type_name)] = [apply = std::move(apply), construct = std::move(construct), build_children = std::move(build_children)](const dl7::config::Value& entry, Container& parent, FaceBuilder& builder) -> Face*
        {
            TConfig config;
            dl7::config::Binder binder;
            binder.load(FaceBuilder::without_reserved_keys(entry), config);
            builder._diagnostics.add_all(binder.get_diagnostics());

            TFace* face = construct(parent, config);
            if (!face)
            {
                builder._diagnostics.add(dl7::syntax::Diagnostic::Severity::Error, u8"Could not construct this face.");
                return nullptr;
            }

            FaceBuilder::apply_common(config, *face);
            apply(*face, config);

            build_children(*face, entry, builder);

            return face;
        };
    }

    /**
     * Builds the face described by the given configuration value as a new child of
     * the given container, and returns a pointer to it, or `nullptr` if "type" is
     * missing or wasn't registered (reported as a diagnostic either way).
     * Diagnostics accumulate across calls (building one tree is itself a sequence
     * of recursive `build_face()` calls) rather than being cleared every time. Call
     * `clear_diagnostics()` first if building a fresh, unrelated tree. Every named
     * entry (see "name") becomes findable afterwards via `Face::find_named_face()`/
     * `Shell::find_named_face()`, having had its name set via `Face::set_name()`.
     */
    Face* build_face(const dl7::config::Value& entry, Container& parent);

    /**
     * Looks for "layout"/"children" in the given (already known to be a mapping)
     * configuration value and applies them to the given container: not necessarily
     * a just-built face's own self, see `register_type()`'s own `build_children`
     * parameter for a type whose "layout"/"children" apply somewhere else instead
     * (e.g., `faces::ScrollPanel`'s own content area).
     */
    void build_children(const dl7::config::Value& entry, Container& container);

    /**
     * Returns the diagnostics accumulated across every `build_face()` call since
     * construction (or the last `clear_diagnostics()`).
     */
    const dl7::syntax::Diagnostics& get_diagnostics() const noexcept { return _diagnostics; }

    /**
     * Clears the accumulated diagnostics, e.g., before building a fresh, unrelated tree.
     */
    void clear_diagnostics() { _diagnostics.clear(); }

    /**
     * Merges the given diagnostics into this builder's own accumulated ones (see
     * `get_diagnostics()`). Lets code outside this class report into the same,
     * single accumulator every other build already does (`apply_frame_config()`,
     * for example, applying a `FrameConfig` onto a face that, unlike every stock
     * type, is never actually built via `build_face()` itself).
     */
    void merge_diagnostics(const dl7::syntax::Diagnostics& diagnostics) { _diagnostics.add_all(diagnostics); }

    /**
     * Returns a copy of the given (already known to be a mapping) configuration
     * value with "type"/"name"/"layout"/"children"/"layout_slot" removed:
     * `build_face()`'s own reserved keys, meaningless to `dl7::config::Binder`,
     * which would otherwise report every one of them actually present as an
     * unknown key. Also usable standalone, e.g., by `apply_frame_config()`,
     * for the same reason.
     */
    static dl7::config::Value without_reserved_keys(const dl7::config::Value& entry);

    /**
     * Overlays the given configuration's common fields onto the given face.
     * Also usable standalone, e.g., by `apply_frame_config()`, to apply a
     * `FaceConfig`-derived DTO's common fields onto a face that, unlike
     * every stock type, is never actually built via `build_face()` itself.
     */
    static void apply_common(const FaceConfig& config, Face& face);



private:

    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * `register_type()`'s own default for its `build_children` parameter:
     * `build_children(entry, face)` for a `TFace` derived from `Container`,
     * nothing otherwise; see both their own doc comments.
     */
    template <class TFace>
    static void _default_build_children(TFace& face, const dl7::config::Value& entry, FaceBuilder& builder)
    {
        if constexpr (std::derived_from<TFace, Container>)
            builder.build_children(entry, face);
    }

    /**
     * Gives the given, just-built face its place within the given, already attached
     * layout (if any): e.g., `layout::BoxLayout`'s own "append to the end", or
     * `layout::GridLayout`'s own "at this row/column" (mandatory, read from
     * "layout_slot", see `GridLayoutSlotConfig`). Also applies "layout_slot"'s
     * further, optional per-child configuration on top, where that layout's own
     * concrete type additionally supports it (e.g., `BoxLayout`'s own "stretch",
     * see `BoxLayoutSlotConfig`). A layout type with no such placement concept to
     * begin with (e.g., `layout::DefaultLayout`) is simply left alone, with a
     * diagnostic warning if "layout_slot" was present regardless; same if it was
     * required (e.g., `GridLayout`'s own "row"/"column") but missing or invalid.
     */
    void _place_child(const dl7::config::mapping_t& mapping, layout::Layout& layout, Face& face);



    // #############################################################################
    // Attributes
    // #############################################################################

    std::unordered_map<cl7::u8string, std::function<Face*(const dl7::config::Value&, Container&, FaceBuilder&)>, cl7::string_hash<>, std::equal_to<>> _factories;

    dl7::syntax::Diagnostics _diagnostics;

}; // class FaceBuilder



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_FACEBUILDER_H
