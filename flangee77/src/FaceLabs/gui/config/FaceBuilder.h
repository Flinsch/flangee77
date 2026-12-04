#ifndef FL7_GUI_CONFIG_FACEBUILDER_H
#define FL7_GUI_CONFIG_FACEBUILDER_H

#include "./FaceConfig.h"
#include "./NamedRegistry.h"

#include "../Container.h"
#include "../Face.h"

#include <DataLabs/config/Binder.h>
#include <DataLabs/config/Value.h>
#include <DataLabs/syntax/Diagnostics.h>

#include <CoreLabs/string.h>

#include <concepts>
#include <functional>
#include <unordered_map>



namespace fl7::gui::config {



/**
 * Builds a face tree from a configuration value: a mapping with "type" (the name
 * a face type was registered under, see `register_type()`), optionally "name"
 * (for later lookup via `get_named_faces()`), that type's own fields (bound via
 * `dl7::config::Binder`, same as any other config DTO), and, for a face type
 * derived from `Container`, optionally "layout" and "children" (itself a sequence
 * of further entries, recursively).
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
     * already applied to the face by the time `apply` runs, see `_apply_common()`),
     * and applies this type's own specific fields on top. Re-registering a name
     * overwrites its prior entry.
     */
    template <class TFace, class TConfig>
        requires(std::derived_from<TFace, Face> && std::derived_from<TConfig, FaceConfig>)
    void register_type(cl7::u8string_view type_name, std::function<void(TFace&, const TConfig&)> apply)
    {
        _factories[cl7::u8string(type_name)] = [apply](const dl7::config::Value& entry, Container& parent, FaceBuilder& builder) -> Face*
        {
            TFace& face = parent.add_child<TFace>();

            TConfig config;
            dl7::config::Binder binder;
            binder.load(builder._without_reserved_keys(entry), config);
            builder._diagnostics.add_all(binder.get_diagnostics());

            builder._apply_common(face, config);
            apply(face, config);

            if constexpr (std::derived_from<TFace, Container>)
                builder._build_children(entry, face);

            return &face;
        };
    }

    /**
     * Builds the face described by the given configuration value as a new child of
     * the given container, and returns a pointer to it, or `nullptr` if "type" is
     * missing or wasn't registered (reported as a diagnostic either way).
     * Diagnostics accumulate across calls (building one tree is itself a sequence
     * of recursive `build_face()` calls) rather than being cleared every time. Call
     * `clear_diagnostics()` first if building a fresh, unrelated tree. Every named
     * entry (see "name") becomes findable afterwards via `get_named_faces()`.
     */
    Face* build_face(const dl7::config::Value& entry, Container& parent);

    /**
     * Returns every entry's own face, keyed by its "name" (see `build_face()`).
     */
    const NamedRegistry<Face*>& get_named_faces() const { return _named_faces; }

    /**
     * Returns the diagnostics accumulated across every `build_face()` call since
     * construction (or the last `clear_diagnostics()`).
     */
    const dl7::syntax::Diagnostics& get_diagnostics() const noexcept { return _diagnostics; }

    /**
     * Clears the accumulated diagnostics, e.g., before building a fresh, unrelated tree.
     */
    void clear_diagnostics() { _diagnostics.clear(); }



private:

    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Looks for "layout"/"children" in the given (already known to be a mapping)
     * configuration value and applies them to the given, just-built container.
     */
    void _build_children(const dl7::config::Value& entry, Container& container);

    /**
     * Overlays the given configuration's common fields onto the given face.
     */
    static void _apply_common(Face& face, const FaceConfig& config);

    /**
     * Returns a copy of the given (already known to be a mapping) configuration
     * value with "type"/"name"/"layout"/"children" removed: `build_face()`'s own
     * reserved keys, meaningless to `dl7::config::Binder`, which would otherwise
     * report every one of them actually present as an unknown key.
     */
    static dl7::config::Value _without_reserved_keys(const dl7::config::Value& entry);



    // #############################################################################
    // Attributes
    // #############################################################################

    std::unordered_map<cl7::u8string, std::function<Face*(const dl7::config::Value&, Container&, FaceBuilder&)>, cl7::string_hash<>, std::equal_to<>> _factories;

    NamedRegistry<Face*> _named_faces;

    dl7::syntax::Diagnostics _diagnostics;

}; // class FaceBuilder



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_FACEBUILDER_H
