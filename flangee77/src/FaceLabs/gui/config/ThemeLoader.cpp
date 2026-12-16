#include "./ThemeLoader.h"

#include "../detail/overlay.h"



namespace fl7::gui::config {



    /**
     * Overlays the given configuration onto the given theme. Whatever there is to
     * complain about ends up in the diagnostics, which are cleared beforehand.
     */
    void ThemeLoader::load(const ThemeConfig& config, const FontRegistry& font_registry, const ChromeRegistry& chrome_registry, Theme& target)
    {
        _diagnostics.clear();

        _apply_overlay(target.get_default_level(), config.default_level, font_registry, chrome_registry, u8"default_level");

        for (const auto& [key, level_config] : config.levels)
            _apply_overlay(target.get_level(key), level_config, font_registry, chrome_registry, _extend(u8"levels", key));
    }



    void ThemeLoader::_apply_overlay(ThemeOverlay& target, const ThemeOverlayConfig& config, const FontRegistry& font_registry, const ChromeRegistry& chrome_registry, const cl7::u8string& path)
    {
        if (config.chrome_name)
        {
            if (const NineSliceChrome* chrome = chrome_registry.find(*config.chrome_name))
                target.chrome = chrome;
            else
                _warning(u8"Unknown chrome name '" + *config.chrome_name + u8"'.", _extend(path, u8"chrome_name"));
        }

        if (config.font_name)
        {
            if (fonts::Font* font = font_registry.find(*config.font_name))
                target.font = font;
            else
                _warning(u8"Unknown font name '" + *config.font_name + u8"'.", _extend(path, u8"font_name"));
        }

        if (config.text_style)
            target.text_style.overlay(*config.text_style);
        detail::assign_if_set(target.background_color, config.background_color);
        detail::assign_if_set(target.border_color, config.border_color);
        detail::assign_if_set(target.border_width, config.border_width);
        detail::assign_if_set(target.selection_color, config.selection_color);
        detail::assign_if_set(target.padding, config.padding);
        detail::assign_if_set(target.scroll_bar_thickness, config.scroll_bar_thickness);
        detail::assign_if_set(target.title_bar_height, config.title_bar_height);
        detail::assign_if_set(target.resize_handle_size, config.resize_handle_size);
    }

    void ThemeLoader::_apply_overlay(ThemeLevel& target, const ThemeLevelConfig& config, const FontRegistry& font_registry, const ChromeRegistry& chrome_registry, const cl7::u8string& path)
    {
        _apply_overlay(static_cast<ThemeOverlay&>(target), static_cast<const ThemeOverlayConfig&>(config), font_registry, chrome_registry, path);

        _apply_state_overlay(target.checked, config.checked, font_registry, chrome_registry, _extend(path, u8"checked"));
        _apply_state_overlay(target.hovered, config.hovered, font_registry, chrome_registry, _extend(path, u8"hovered"));
        _apply_state_overlay(target.pressed, config.pressed, font_registry, chrome_registry, _extend(path, u8"pressed"));
        _apply_state_overlay(target.focused, config.focused, font_registry, chrome_registry, _extend(path, u8"focused"));
    }

    /**
     * Overlays the given optional overlay configuration (if set) onto the given
     * optional overlay, creating a default-constructed one first if it wasn't set
     * yet. Left untouched if the configuration doesn't set it at all.
     */
    void ThemeLoader::_apply_state_overlay(std::optional<ThemeOverlay>& target, const std::optional<ThemeOverlayConfig>& config, const FontRegistry& font_registry, const ChromeRegistry& chrome_registry, const cl7::u8string& path)
    {
        if (!config)
            return;

        if (!target)
            target = ThemeOverlay{};

        _apply_overlay(*target, *config, font_registry, chrome_registry, path);
    }

    /**
     * Adds a warning diagnostic, prefixed with the given path (if any).
     */
    void ThemeLoader::_warning(cl7::u8string_view message, const cl7::u8string& path)
    {
        _diagnostics.add(dl7::syntax::Diagnostic::Severity::Warning, path.empty() ? cl7::u8string{message} : path + u8": " + cl7::u8string{message});
    }

    /**
     * Appends the given key to the given (possibly still empty) path, dot-separated.
     */
    cl7::u8string ThemeLoader::_extend(const cl7::u8string& path, cl7::u8string_view key)
    {
        if (path.empty())
            return cl7::u8string{key};

        return path + u8"." + cl7::u8string{key};
    }



} // namespace fl7::gui::config
