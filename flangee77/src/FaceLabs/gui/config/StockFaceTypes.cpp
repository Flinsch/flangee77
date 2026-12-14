#include "./StockFaceTypes.h"

#include "./FaceBuilder.h"
#include "./FrameConfig.h"

#include "../ConfigBinding.h"
#include "../Container.h"
#include "../faces/Button.h"
#include "../faces/CheckBox.h"
#include "../faces/DropDown.h"
#include "../faces/Frame.h"
#include "../faces/Label.h"
#include "../faces/ListBox.h"
#include "../faces/Panel.h"
#include "../faces/PictureBox.h"
#include "../faces/RadioButton.h"
#include "../faces/ScrollBar.h"
#include "../faces/ScrollPanel.h"
#include "../faces/Slider.h"
#include "../faces/TextField.h"



namespace fl7::gui::config {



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
    void register_stock_face_types(FaceBuilder& builder, RadioGroupRegistry* radio_group_registry, const TextureRegistry* texture_registry)
    {
        builder.register_type<Container, FaceConfig>(
            u8"container",
            [](Container&, const FaceConfig&) {});

        builder.register_type<faces::Panel, FaceConfig>(
            u8"panel",
            [](faces::Panel&, const FaceConfig&) {});

        builder.register_type<faces::Label, LabelConfig>(
            u8"label",
            [](faces::Label& label, const LabelConfig& config) {
                if (config.text)
                    label.set_text(*config.text);
            });

        builder.register_type<faces::Button, ButtonConfig>(
            u8"button",
            [](faces::Button& button, const ButtonConfig& config) {
                if (config.text)
                    button.set_text(*config.text);
            });

        builder.register_type<faces::CheckBox, CheckBoxConfig>(
            u8"check_box",
            [](faces::CheckBox& check_box, const CheckBoxConfig& config) {
                if (config.checked)
                    check_box.set_checked(*config.checked);
                if (config.text)
                    check_box.set_text(*config.text);
            });

        builder.register_type<faces::RadioButton, RadioButtonConfig>(
            u8"radio_button",
            [](faces::RadioButton& radio_button, const RadioButtonConfig& config) {
                if (config.checked)
                    radio_button.set_checked(*config.checked);
                if (config.text)
                    radio_button.set_text(*config.text);
            },
            [radio_group_registry](Container& parent, const RadioButtonConfig& config) -> faces::RadioButton* {
                if (config.group.empty() || !radio_group_registry)
                    return nullptr;
                return &parent.add_child<faces::RadioButton>(&radio_group_registry->get_or_create(config.group));
            });

        builder.register_type<faces::TextField, TextFieldConfig>(
            u8"text_field",
            [](faces::TextField& text_field, const TextFieldConfig& config) {
                if (config.text)
                    text_field.set_text(*config.text);
                if (config.multiline_enabled)
                    text_field.set_multiline_enabled(*config.multiline_enabled);
                if (config.scroll_bar_visibility)
                    text_field.set_scroll_bar_visibility(*config.scroll_bar_visibility);
            });

        builder.register_type<faces::PictureBox, PictureBoxConfig>(
            u8"picture_box",
            [texture_registry](faces::PictureBox& picture_box, const PictureBoxConfig& config) {
                if (config.image)
                {
                    Image image;
                    if (config.image->texture_name && texture_registry)
                        image.texture_id = texture_registry->find(*config.image->texture_name);
                    if (config.image->uv_min)
                        image.uv_min = *config.image->uv_min;
                    if (config.image->uv_max)
                        image.uv_max = *config.image->uv_max;
                    if (config.image->native_size)
                        image.native_size = *config.image->native_size;
                    picture_box.set_image(image);
                }
                if (config.image_scale_mode)
                    picture_box.set_image_scale_mode(*config.image_scale_mode);
            });

        builder.register_type<faces::DropDown, DropDownConfig>(
            u8"drop_down",
            [](faces::DropDown& drop_down, const DropDownConfig& config) {
                if (config.items)
                    for (const auto& item : *config.items)
                        drop_down.add_item(item);
                if (config.selected_index)
                    drop_down.set_selected_index(*config.selected_index);
            });

        builder.register_type<faces::ListBox, ListBoxConfig>(
            u8"list_box",
            [](faces::ListBox& list_box, const ListBoxConfig& config) {
                if (config.items)
                    for (const auto& item : *config.items)
                        list_box.add_item<faces::Label>(item);
                if (config.row_height)
                    list_box.set_row_height(*config.row_height);
                if (config.selected_index)
                    list_box.set_selected_index(*config.selected_index);
            });

        builder.register_type<faces::Slider, SliderConfig>(
            u8"slider",
            [](faces::Slider& slider, const SliderConfig& config) {
                if (config.step)
                    slider.set_step(*config.step);
                if (config.handle_fraction)
                    slider.set_handle_fraction(*config.handle_fraction);
            },
            [](Container& parent, const SliderConfig& config) -> faces::Slider* {
                return &parent.add_child<faces::Slider>(config.orientation, config.value, config.min, config.max);
            });

        builder.register_type<faces::ScrollBar, ScrollBarConfig>(
            u8"scroll_bar",
            [](faces::ScrollBar& scroll_bar, const ScrollBarConfig& config) {
                if (config.step)
                    scroll_bar.set_step(*config.step);
            },
            [](Container& parent, const ScrollBarConfig& config) -> faces::ScrollBar* {
                return &parent.add_child<faces::ScrollBar>(config.orientation, config.visible_fraction, config.value, config.min, config.max, config.show_buttons);
            });

        builder.register_type<faces::ScrollPanel, ScrollPanelConfig>(
            u8"scroll_panel",
            [](faces::ScrollPanel& scroll_panel, const ScrollPanelConfig& config) {
                if (config.content_size)
                    scroll_panel.set_content_size(*config.content_size);
                if (config.wheel_step)
                    scroll_panel.set_wheel_step(*config.wheel_step);
                if (config.vertical_scroll_enabled)
                    scroll_panel.set_vertical_scroll_enabled(*config.vertical_scroll_enabled);
                if (config.horizontal_scroll_enabled)
                    scroll_panel.set_horizontal_scroll_enabled(*config.horizontal_scroll_enabled);
                if (config.vertical_scroll_bar_visibility)
                    scroll_panel.set_vertical_scroll_bar_visibility(*config.vertical_scroll_bar_visibility);
                if (config.horizontal_scroll_bar_visibility)
                    scroll_panel.set_horizontal_scroll_bar_visibility(*config.horizontal_scroll_bar_visibility);
            },
            [](Container& parent, const ScrollPanelConfig&) -> faces::ScrollPanel* { return &parent.add_child<faces::ScrollPanel>(); },
            [](faces::ScrollPanel& scroll_panel, const dl7::config::Value& entry, FaceBuilder& builder) {
                builder.build_children(entry, scroll_panel.get_content_area());
            });
    }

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
    void apply_frame_config(FaceBuilder& builder, const dl7::config::Value& entry, faces::Frame& frame)
    {
        FrameConfig config;
        dl7::config::Binder binder;
        binder.load(FaceBuilder::without_reserved_keys(entry), config);
        builder.merge_diagnostics(binder.get_diagnostics());

        FaceBuilder::apply_common(config, frame);
        if (config.title)
            frame.set_title(*config.title);
        if (config.horizontal_resize_enabled)
            frame.set_horizontal_resize_enabled(*config.horizontal_resize_enabled);
        if (config.vertical_resize_enabled)
            frame.set_vertical_resize_enabled(*config.vertical_resize_enabled);

        builder.build_children(entry, frame.get_content_area());
    }



} // namespace fl7::gui::config
