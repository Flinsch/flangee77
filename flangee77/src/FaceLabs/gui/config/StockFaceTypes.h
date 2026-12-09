#ifndef FL7_GUI_CONFIG_STOCKFACETYPES_H
#define FL7_GUI_CONFIG_STOCKFACETYPES_H

#include "./NamedRegistry.h"
#include "./RadioGroupRegistry.h"



namespace dl7::config { class Value; }

namespace fl7::gui::faces { class Frame; }



namespace fl7::gui::config {



class FaceBuilder;



    /**
     * Registers the stock face types (`Container`, `faces::Panel`, `faces::Label`,
     * `faces::Button`, `faces::CheckBox`, `faces::TextField`, `faces::PictureBox`,
     * `faces::RadioButton`, `faces::DropDown`, `faces::ScrollPanel`,
     * `faces::ListBox`, `faces::Slider`, `faces::ScrollBar`) on the given
     * builder, under their own conventional, lowercase/snake_case names
     * ("container", "panel", "label", "button", "check_box", "text_field",
     * "picture_box", "radio_button", "drop_down", "scroll_panel", "list_box",
     * "slider", "scroll_bar"); see `FaceBuilder::register_type()`. Covers the
     * common case of a type needing nothing beyond its own config DTO's fields
     * applied as-is, sparing a caller the trouble of registering every one of
     * these by hand. Calling `register_type()` again afterwards for any of these
     * names (same type or a different one) overrides this, same as any other
     * re-registration, so a caller remains free to deviate from the stock set for
     * just a few of them, on top of this, rather than having to register
     * everything from scratch.
     *
     * `faces::ScrollPanel`'s own "layout"/"children" apply to its content area
     * (see `FaceBuilder::register_type()`'s own `build_children` parameter),
     * not the panel itself.
     *
     * `faces::ListBox`'s own "items" are text-only (each becomes a `faces::Label`
     * item, same as `faces::DropDown`'s own "items"), not the arbitrary `Face`
     * items `ListBox::add_item<TFace>()` itself actually supports; see
     * `ListBoxConfig`.
     *
     * `faces::Slider`'s own "orientation"/"value"/"min"/"max" are constructor
     * arguments (see `SliderConfig`), applied via its own custom `construct`;
     * same for `faces::ScrollBar`'s own "orientation"/"visible_fraction"/
     * "value"/"min"/"max"/"show_buttons" (see `ScrollBarConfig`).
     *
     * `radio_group_registry` resolves `RadioButtonConfig::group` into the actual
     * `RadioGroup` a `faces::RadioButton` joins; leaving it `nullptr`, or "group"
     * missing/empty, fails that entry's construction (reported as a diagnostic)
     * rather than building an ungrouped one.
     *
     * `texture_registry` may be left `nullptr` if `faces::PictureBox` (or any other
     * image-based face type) won't be built; its own `texture_id` is then simply
     * left unresolved. Captured by reference/pointer, so whatever it points to must
     * outlive `builder`'s use for building one.
     */
    void register_stock_face_types(FaceBuilder& builder, RadioGroupRegistry* radio_group_registry = nullptr, const TextureRegistry* texture_registry = nullptr);

    /**
     * Overlays the given configuration value's fields ("title"/
     * "horizontal_resize_enabled"/"vertical_resize_enabled", plus `FaceConfig`'s
     * common fields: see `FaceBuilder::apply_common()`) onto the given,
     * already-constructed frame, and builds its own "layout"/"children" into its
     * content area (see `FaceBuilder::build_children()`), the same way
     * `faces::ScrollPanel`'s own registration above redirects them to its content
     * area instead of the panel itself.
     *
     * Unlike every stock type registered above, there's no
     * `register_type<Frame, FrameConfig>()` for `faces::Frame`: a top-level window
     * needs deliberate placement/wiring in its own app code, not a spot in some
     * other face's "children" list. This is the explicit, opt-in equivalent for the
     * properties still worth driving from config regardless. `entry` is assumed to
     * already be a mapping, same precondition `build_children()` itself already has.
     * Diagnostics accumulate into `builder`'s own, same as any other build.
     */
    void apply_frame_config(FaceBuilder& builder, const dl7::config::Value& entry, faces::Frame& frame);



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_STOCKFACETYPES_H
