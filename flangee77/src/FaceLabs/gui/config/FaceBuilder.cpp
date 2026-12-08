#include "./FaceBuilder.h"

#include "../ConfigBinding.h"
#include "../layout/BoxLayout.h"
#include "../layout/DefaultLayout.h"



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
        {
            layout->adopt_child(*face);
            _apply_layout_slot(mapping, *layout, *face);
        }

        const auto name_it = mapping.find(u8"name");
        if (name_it != mapping.end() && name_it->second.is_string())
            face->set_name(name_it->second.as_string());

        return face;
    }



    // #############################################################################
    // Helpers
    // #############################################################################

    /**
     * Returns a copy of the given (already known to be a mapping) configuration
     * value with "type"/"name"/"layout"/"children"/"layout_slot" removed:
     * `build_face()`'s own reserved keys, meaningless to `dl7::config::Binder`,
     * which would otherwise report every one of them actually present as an
     * unknown key.
     */
    dl7::config::Value FaceBuilder::_without_reserved_keys(const dl7::config::Value& entry)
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
     */
    void FaceBuilder::_apply_common(const FaceConfig& config, Face& face)
    {
        if (config.position)
            face.set_position(*config.position);
        if (config.size)
            face.set_size(*config.size);
        if (config.visible)
            face.set_visible(*config.visible);
        if (config.enabled)
            face.set_enabled(*config.enabled);
    }

    /**
     * Looks for "layout"/"children" in the given (already known to be a mapping)
     * configuration value and applies them to the given, just-built container.
     */
    void FaceBuilder::_build_children(const dl7::config::Value& entry, Container& container)
    {
        const auto& mapping = entry.as_mapping();

        if (const auto it = mapping.find(u8"layout"); it != mapping.end())
        {
            // Only "default"/"box" are supported for now (see this class's own
            // doc comment): a proper layout-type registry, mirroring the
            // face-type one, is left for when GridLayout actually joins in too
            // (its own add_child() keeps a separate internal child order, same
            // as BoxLayout's, unlike DefaultLayout's, which just forwards to
            // Container::add_child()).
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
                binder.load(_without_reserved_keys(it->second), layout_config);
                _diagnostics.add_all(binder.get_diagnostics());

                container.set_layout<layout::BoxLayout>(layout_config.orientation, layout_config.gap.value_or(0.0f), layout_config.padding.value_or(Padding{}));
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
     * Looks for "layout_slot" in the given face configuration mapping and, if
     * present, applies it to the given, already-adopted child within the given
     * layout. Its meaning depends on that layout's own concrete type (e.g.,
     * `layout::BoxLayout`'s own "stretch", see `BoxLayoutSlotConfig`). A layout
     * type with no such per-child configuration to begin with (e.g.,
     * `layout::DefaultLayout`) gets a diagnostic warning instead.
     */
    void FaceBuilder::_apply_layout_slot(const dl7::config::mapping_t& mapping, layout::Layout& layout, Face& face)
    {
        const auto it = mapping.find(u8"layout_slot");
        if (it == mapping.end())
            return;

        // Only `layout::BoxLayout` has per-child configuration of its own so far
        // (see this method's own doc comment): same "no registry yet" situation
        // as `_build_children()`'s own "box"/"default" dispatch above.
        if (auto* box_layout = dynamic_cast<layout::BoxLayout*>(&layout))
        {
            config::BoxLayoutSlotConfig slot_config;
            dl7::config::Binder binder;
            binder.load(it->second, slot_config);
            _diagnostics.add_all(binder.get_diagnostics());

            if (slot_config.stretch)
                box_layout->set_stretch(face, *slot_config.stretch);
        }
        else
        {
            _diagnostics.add(dl7::syntax::Diagnostic::Severity::Warning, u8"layout_slot: Not meaningful for this layout type, ignored.");
        }
    }



} // namespace fl7::gui::config
