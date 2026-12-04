#include "./ChromeLoader.h"



namespace fl7::gui {



    /**
     * Overlays the given configuration onto the given chrome. Whatever there is to
     * complain about ends up in the diagnostics, which are cleared beforehand.
     */
    void ChromeLoader::load(const NineSliceChromeConfig& config, const TextureRegistry& texture_registry, NineSliceChrome& target)
    {
        _diagnostics.clear();

        if (config.texture_name)
        {
            const auto texture_id = texture_registry.find(*config.texture_name);
            if (texture_id.is_valid())
                target.texture_id = texture_id;
            else
                _warning(u8"Unknown texture name '" + *config.texture_name + u8"'.");
        }

        _overlay_field(target.uv_min, config.uv_min);
        _overlay_field(target.uv_max, config.uv_max);
        _overlay_field(target.sprite_size, config.sprite_size);
        _overlay_field(target.inset_left, config.inset_left);
        _overlay_field(target.inset_top, config.inset_top);
        _overlay_field(target.inset_right, config.inset_right);
        _overlay_field(target.inset_bottom, config.inset_bottom);
    }



    /**
     * Adds a warning diagnostic.
     */
    void ChromeLoader::_warning(cl7::u8string_view message)
    {
        _diagnostics.add(dl7::syntax::Diagnostic::Severity::Warning, message);
    }



} // namespace fl7::gui
