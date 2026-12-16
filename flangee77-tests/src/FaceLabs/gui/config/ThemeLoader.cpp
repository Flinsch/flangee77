
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/config/ThemeLoader.h>

#include "../../shared.h"



TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ThemeLoader:  load() resolves chrome_name/font_name via the registries and overlays every other field directly" )
{
    const fl7::gui::NineSliceChrome chrome{};
    const xl7::graphics::Color background_color{1.0f, 0.0f, 0.0f, 1.0f};

    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;
    font_registry.register_entry( u8"default", &f77_tests::fonts::get_test_font() );
    chrome_registry.register_entry( u8"panel", &chrome );

    fl7::gui::config::ThemeConfig config;
    config.default_level.chrome_name = u8"panel";
    config.default_level.font_name = u8"default";
    config.default_level.background_color = background_color;
    config.default_level.border_width = 2.0f;

    fl7::gui::Theme theme;
    fl7::gui::config::ThemeLoader loader;
    loader.load( config, font_registry, chrome_registry, theme );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( theme.get_default_level().chrome == &chrome );
    TESTLABS_CHECK( theme.get_default_level().font == &f77_tests::fonts::get_test_font() );
    TESTLABS_CHECK( theme.get_default_level().background_color.has_value() );
    if ( theme.get_default_level().background_color.has_value() )
        TESTLABS_CHECK_EQ( theme.get_default_level().background_color.value(), background_color );
    TESTLABS_CHECK( theme.get_default_level().border_width.has_value() );
    TESTLABS_CHECK_EQ( theme.get_default_level().border_width.value(), 2.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ThemeLoader:  load() leaves a field the configuration doesn't mention untouched, overlaying on top of whatever a theme already has" )
{
    const xl7::graphics::Color background_color{0.0f, 1.0f, 0.0f, 1.0f};

    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;

    fl7::gui::Theme theme;
    theme.get_default_level().border_width = 5.0f;

    fl7::gui::config::ThemeConfig config;
    config.default_level.background_color = background_color;

    fl7::gui::config::ThemeLoader loader;
    loader.load( config, font_registry, chrome_registry, theme );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( theme.get_default_level().border_width.has_value() );
    if ( theme.get_default_level().border_width.has_value() )
        TESTLABS_CHECK_EQ( theme.get_default_level().border_width.value(), 5.0f ); // kept
    TESTLABS_CHECK( theme.get_default_level().background_color.has_value() );
    if ( theme.get_default_level().background_color.has_value() )
        TESTLABS_CHECK_EQ( theme.get_default_level().background_color.value(), background_color ); // overlaid
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ThemeLoader:  load() overlays the text style field by field, keeping the fields the configuration doesn't mention" )
{
    const xl7::graphics::Color text_color{1.0f, 1.0f, 0.0f, 1.0f};

    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;

    fl7::gui::Theme theme;
    theme.get_default_level().text_style.font_size = 24.0f;

    fl7::gui::config::ThemeConfig config;
    config.default_level.text_style = fl7::gui::TextStyleOverlay{};
    config.default_level.text_style->text_color = text_color;

    fl7::gui::config::ThemeLoader loader;
    loader.load( config, font_registry, chrome_registry, theme );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( theme.get_default_level().text_style.font_size, std::optional<float>( 24.0f ) ); // kept
    TESTLABS_CHECK( theme.get_default_level().text_style.text_color.has_value() );
    if ( theme.get_default_level().text_style.text_color.has_value() )
        TESTLABS_CHECK_EQ( theme.get_default_level().text_style.text_color.value(), text_color ); // overlaid
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ThemeLoader:  load() reports an unknown chrome/font name as a warning and leaves that field untouched" )
{
    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;

    fl7::gui::Theme theme;

    fl7::gui::config::ThemeConfig config;
    config.default_level.chrome_name = u8"unknown_chrome";
    config.default_level.font_name = u8"unknown_font";

    fl7::gui::config::ThemeLoader loader;
    loader.load( config, font_registry, chrome_registry, theme );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_warning_count(), size_t(2) );
    TESTLABS_CHECK( theme.get_default_level().chrome == nullptr );
    TESTLABS_CHECK( theme.get_default_level().font == nullptr );

    const auto& all = loader.get_diagnostics().get_all();
    TESTLABS_CHECK_EQ( all.size(), size_t(2) );
    if ( all.size() == 2 )
    {
        TESTLABS_CHECK_EQ( all[0].message, u8"default_level.chrome_name: Unknown chrome name 'unknown_chrome'." );
        TESTLABS_CHECK_EQ( all[1].message, u8"default_level.font_name: Unknown font name 'unknown_font'." );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ThemeLoader:  load() overlays checked/hovered/pressed/focused only when the configuration sets them, creating them on demand" )
{
    const xl7::graphics::Color pressed_background{0.2f, 0.2f, 0.2f, 1.0f};

    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;

    fl7::gui::Theme theme;
    TESTLABS_CHECK( !theme.get_level( u8"button" ).pressed.has_value() );

    fl7::gui::config::ThemeConfig config;
    fl7::gui::config::ThemeLevelConfig button_config;
    button_config.pressed = fl7::gui::config::ThemeOverlayConfig{};
    button_config.pressed->background_color = pressed_background;
    config.levels[ u8"button" ] = button_config;

    fl7::gui::config::ThemeLoader loader;
    loader.load( config, font_registry, chrome_registry, theme );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( theme.get_level( u8"button" ).pressed.has_value() );
    TESTLABS_CHECK( !theme.get_level( u8"button" ).hovered.has_value() ); // not mentioned: untouched
    if ( theme.get_level( u8"button" ).pressed.has_value() )
    {
        TESTLABS_CHECK( theme.get_level( u8"button" ).pressed->background_color.has_value() );
        if ( theme.get_level( u8"button" ).pressed->background_color.has_value() )
            TESTLABS_CHECK_EQ( theme.get_level( u8"button" ).pressed->background_color.value(), pressed_background );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ThemeLoader:  load() overlays the levels map entry by entry, leaving a level the configuration doesn't mention untouched" )
{
    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;

    fl7::gui::Theme theme;
    theme.get_level( u8"checkbox" ).border_width = 1.0f;

    fl7::gui::config::ThemeConfig config;
    config.levels[ u8"button" ].border_width = 3.0f;

    fl7::gui::config::ThemeLoader loader;
    loader.load( config, font_registry, chrome_registry, theme );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( theme.get_level( u8"button" ).border_width.has_value() );
    if ( theme.get_level( u8"button" ).border_width.has_value() )
        TESTLABS_CHECK_EQ( theme.get_level( u8"button" ).border_width.value(), 3.0f );
    TESTLABS_CHECK( theme.get_level( u8"checkbox" ).border_width.has_value() );
    if ( theme.get_level( u8"checkbox" ).border_width.has_value() )
        TESTLABS_CHECK_EQ( theme.get_level( u8"checkbox" ).border_width.value(), 1.0f ); // untouched, not mentioned by config
}
