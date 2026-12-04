#ifndef FL7_GUI_CONFIG_STOCKFACETYPES_H
#define FL7_GUI_CONFIG_STOCKFACETYPES_H



namespace fl7::gui::config {



class FaceBuilder;



    /**
     * Registers the stock face types (`Container`, `faces::Panel`, `faces::Label`,
     * `faces::Button`, `faces::CheckBox`, `faces::TextField`) on the given builder,
     * under their own conventional, lowercase/snake_case names ("container",
     * "panel", "label", "button", "check_box", "text_field"); see
     * `FaceBuilder::register_type()`. Covers the common case of a type needing
     * nothing beyond its own config DTO's fields applied as-is, sparing a caller
     * the trouble of registering every one of these by hand. Calling
     * `register_type()` again afterwards for any of these names (same type or a
     * different one) overrides this, same as any other re-registration, so a caller
     * remains free to deviate from the stock set for just a few of them, on top of
     * this, rather than having to register everything from scratch.
     */
    void register_stock_face_types(FaceBuilder& builder);



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_STOCKFACETYPES_H
