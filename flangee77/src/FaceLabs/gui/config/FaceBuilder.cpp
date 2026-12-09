#include "./FaceBuilder.h"

#include "../ConfigBinding.h"
#include "../layout/BoxLayout.h"
#include "../layout/DefaultLayout.h"
#include "../layout/GridLayout.h"



namespace fl7::gui::config {



    // #############################################################################
    // Methods
    // #############################################################################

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
    Face* FaceBuilder::build_face(const dl7::config::Value& entry, Container& parent)
    {
        if (!entry.is_mapping())
        {
            _diagnostics.add(dl7::syntax::Diagnostic::Severity::Error, u8"A mapping is expected here.");
            return nullptr;
        }

        const auto& mapping = entry.as_mapping();

        const auto type_it = mapping.find(u8"type");
        if (type_it == mapping.end() || !type_it->second.is_string())
        {
            _diagnostics.add(dl7::syntax::Diagnostic::Severity::Error, u8"Missing or invalid \"type\".");
            return nullptr;
        }

        const auto factory_it = _factories.find(type_it->second.as_string());
        if (factory_it == _factories.end())
        {
            _diagnostics.add(dl7::syntax::Diagnostic::Severity::Error, u8"Unknown face type '" + type_it->second.as_string() + u8"'.");
            return nullptr;
        }

        Face* face = factory_it->second(entry, parent, *this);
        if (!face)
            return nullptr;

        if (layout::Layout* layout = parent.get_layout())
            _place_child(mapping, *layout, *face);

        const auto name_it = mapping.find(u8"name");
        if (name_it != mapping.end() && name_it->second.is_string())
            face->set_name(name_it->second.as_string());

        return face;
    }

    /**
     * Looks for "layout"/"children" in the given (already known to be a mapping)
     * configuration value and applies them to the given container: not necessarily
     * a just-built face's own self, see `register_type()`'s own `build_children`
     * parameter for a type whose "layout"/"children" apply somewhere else instead
     * (e.g., `faces::ScrollPanel`'s own content area).
     */
    void FaceBuilder::build_children(const dl7::config::Value& entry, Container& container)
    {
        const auto& mapping = entry.as_mapping();

        if (const auto it = mapping.find(u8"layout"); it != mapping.end())
        {
            // Only "default"/"box"/"grid" are supported for now (see this
            // class's own doc comment): a proper layout-type registry,
            // mirroring the face-type one, is left for whenever a further
            // layout type actually joins in too.
            cl7::u8string_view layout_type;
            if (it->second.is_mapping())
            {
                const auto& layout_mapping = it->second.as_mapping();
                const auto layout_type_it = layout_mapping.find(u8"type");
                if (layout_type_it != layout_mapping.end() && layout_type_it->second.is_string())
                    layout_type = layout_type_it->second.as_string();
            }

            if (layout_type == u8"default")
            {
                container.set_layout<layout::DefaultLayout>();
            }
            else if (layout_type == u8"box")
            {
                config::BoxLayoutConfig layout_config;
                dl7::config::Binder binder;
                binder.load(without_reserved_keys(it->second), layout_config);
                _diagnostics.add_all(binder.get_diagnostics());

                container.set_layout<layout::BoxLayout>(layout_config.orientation, layout_config.gap.value_or(0.0f), layout_config.padding.value_or(Padding{}));
            }
            else if (layout_type == u8"grid")
            {
                config::GridLayoutConfig layout_config;
                dl7::config::Binder binder;
                binder.load(without_reserved_keys(it->second), layout_config);
                _diagnostics.add_all(binder.get_diagnostics());

                container.set_layout<layout::GridLayout>(layout_config.row_gap.value_or(0.0f), layout_config.column_gap.value_or(0.0f), layout_config.padding.value_or(Padding{}));
            }
            else
            {
                _diagnostics.add(dl7::syntax::Diagnostic::Severity::Warning, u8"layout: Unknown or missing layout type.");
            }
        }

        if (const auto it = mapping.find(u8"children"); it != mapping.end())
        {
            if (it->second.is_sequence())
            {
                for (const auto& child_entry : it->second.as_sequence())
                    build_face(child_entry, container);
            }
            else
            {
                _diagnostics.add(dl7::syntax::Diagnostic::Severity::Warning, u8"children: A sequence is expected here.");
            }
        }
    }

    /**
     * Returns a copy of the given (already known to be a mapping) configuration
     * value with "type"/"name"/"layout"/"children"/"layout_slot" removed:
     * `build_face()`'s own reserved keys, meaningless to `dl7::config::Binder`,
     * which would otherwise report every one of them actually present as an
     * unknown key. Also usable standalone, e.g., by `apply_frame_config()`,
     * for the same reason.
     */
    dl7::config::Value FaceBuilder::without_reserved_keys(const dl7::config::Value& entry)
    {
        dl7::config::Value fields = entry;
        auto& mapping = fields.as_mapping();
        mapping.erase(u8"type");
        mapping.erase(u8"name");
        mapping.erase(u8"layout");
        mapping.erase(u8"children");
        mapping.erase(u8"layout_slot");
        return fields;
    }

    /**
     * Overlays the given configuration's common fields onto the given face.
     * Also usable standalone, e.g., by `apply_frame_config()`, to apply a
     * `FaceConfig`-derived DTO's common fields onto a face that, unlike
     * every stock type, is never actually built via `build_face()` itself.
     */
    void FaceBuilder::apply_common(const FaceConfig& config, Face& face)
    {
        if (config.position)
            face.set_position(*config.position);
        if (config.size)
            face.set_size(*config.size);

        if (config.anchor)
        {
            Anchor combined = Anchor::None;
            for (const auto flag : *config.anchor)
                combined = combined | flag;
            face.set_anchor(combined);
        }

        if (config.visible)
            face.set_visible(*config.visible);
        if (config.enabled)
            face.set_enabled(*config.enabled);
    }



    // #############################################################################
    // Helpers
    // #############################################################################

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
    void FaceBuilder::_place_child(const dl7::config::mapping_t& mapping, layout::Layout& layout, Face& face)
    {
        const auto it = mapping.find(u8"layout_slot");

        if (auto* box_layout = dynamic_cast<layout::BoxLayout*>(&layout))
        {
            box_layout->place_child(face);

            if (it == mapping.end())
                return;

            config::BoxLayoutSlotConfig slot_config;
            dl7::config::Binder binder;
            binder.load(it->second, slot_config);
            _diagnostics.add_all(binder.get_diagnostics());

            if (slot_config.stretch)
                box_layout->set_stretch(face, *slot_config.stretch);
        }
        else if (auto* grid_layout = dynamic_cast<layout::GridLayout*>(&layout))
        {
            config::GridLayoutSlotConfig slot_config;
            if (it != mapping.end())
            {
                dl7::config::Binder binder;
                binder.load(it->second, slot_config);
                _diagnostics.add_all(binder.get_diagnostics());
            }

            if (slot_config.row && slot_config.column)
                grid_layout->place_child(face, *slot_config.row, *slot_config.column);
            else
                _diagnostics.add(dl7::syntax::Diagnostic::Severity::Warning, u8"layout_slot: \"row\"/\"column\" required for a grid layout.");
        }
        else if (it != mapping.end())
        {
            _diagnostics.add(dl7::syntax::Diagnostic::Severity::Warning, u8"layout_slot: Not meaningful for this layout type, ignored.");
        }
    }



} // namespace fl7::gui::config
