#include "./ChromeLoader.h"

#include "../detail/overlay.h"



namespace fl7::gui::config {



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

        detail::assign_if_set(target.uv_min, config.uv_min);
        detail::assign_if_set(target.uv_max, config.uv_max);
        detail::assign_if_set(target.sprite_size, config.sprite_size);
        detail::assign_if_set(target.inset, config.inset);
    }



    /**
     * Adds a warning diagnostic.
     */
    void ChromeLoader::_warning(cl7::u8string_view message)
    {
        _diagnostics.add(dl7::syntax::Diagnostic::Severity::Warning, message);
    }



} // namespace fl7::gui::config
