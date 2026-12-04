
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/ThemeManager.h>

#include "../shared.h"



TESTLABS_CASE( u8"FaceLabs:  gui:  ThemeManager:  get_theme() creates an initially empty theme on first access, and returns the same instance afterwards" )
{
    fl7::gui::ThemeManager manager;

    fl7::gui::Theme& first = manager.get_theme( u8"dark" );
    fl7::gui::Theme& second = manager.get_theme( u8"dark" );

    TESTLABS_CHECK( &first == &second );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ThemeManager:  get_theme() works just as well for a theme built up entirely in C++, never going through load_theme() at all" )
{
    const xl7::graphics::Color background_color{0.0f, 0.0f, 1.0f, 1.0f};

    fl7::gui::ThemeManager manager;
    manager.get_theme( u8"custom" ).get_default_level().background_color = background_color;
    manager.get_theme( u8"custom" ).get_level( u8"button" ).border_width = 2.0f;

    fl7::gui::Theme* theme = manager.find_theme( u8"custom" );
    TESTLABS_CHECK( theme != nullptr );
    if ( theme != nullptr )
    {
        TESTLABS_CHECK( theme->get_default_level().background_color.has_value() );
        if ( theme->get_default_level().background_color.has_value() )
            TESTLABS_CHECK_EQ( theme->get_default_level().background_color.value(), background_color );

        TESTLABS_CHECK( theme->get_level( u8"button" ).border_width.has_value() );
        if ( theme->get_level( u8"button" ).border_width.has_value() )
            TESTLABS_CHECK_EQ( theme->get_level( u8"button" ).border_width.value(), 2.0f );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ThemeManager:  find_theme() returns nullptr for an unknown name, without creating one" )
{
    fl7::gui::ThemeManager manager;

    TESTLABS_CHECK( manager.find_theme( u8"unknown" ) == nullptr );

    fl7::gui::Theme& created = manager.get_theme( u8"dark" );
    TESTLABS_CHECK( manager.find_theme( u8"dark" ) == &created );
    TESTLABS_CHECK( manager.find_theme( u8"unknown" ) == nullptr ); // still, unaffected by the other name
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ThemeManager:  load_theme() creates the theme first if it doesn't exist yet" )
{
    const xl7::graphics::Color background_color{1.0f, 0.0f, 0.0f, 1.0f};

    fl7::gui::ThemeManager manager;
    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;

    TESTLABS_CHECK( manager.find_theme( u8"dark" ) == nullptr );

    fl7::gui::config::ThemeConfig config;
    config.default_level.background_color = background_color;
    fl7::gui::Theme& theme = manager.load_theme( u8"dark", config, font_registry, chrome_registry );

    TESTLABS_CHECK_EQ( manager.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( manager.find_theme( u8"dark" ) == &theme );

    TESTLABS_CHECK( theme.get_default_level().background_color.has_value() );
    if ( theme.get_default_level().background_color.has_value() )
        TESTLABS_CHECK_EQ( theme.get_default_level().background_color.value(), background_color );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ThemeManager:  load_theme() called again overlays the same (already loaded) theme in place, leaving a field it doesn't mention untouched" )
{
    const xl7::graphics::Color background_color{0.0f, 1.0f, 0.0f, 1.0f};

    fl7::gui::ThemeManager manager;
    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;

    fl7::gui::config::ThemeConfig first_config;
    first_config.default_level.background_color = background_color;
    first_config.default_level.border_width = 3.0f;
    fl7::gui::Theme& first = manager.load_theme( u8"dark", first_config, font_registry, chrome_registry );

    fl7::gui::config::ThemeConfig second_config;
    second_config.default_level.border_width = 5.0f;
    fl7::gui::Theme& second = manager.load_theme( u8"dark", second_config, font_registry, chrome_registry );

    TESTLABS_CHECK( &first == &second ); // the same instance, reloaded in place

    TESTLABS_CHECK( second.get_default_level().background_color.has_value() );
    if ( second.get_default_level().background_color.has_value() )
        TESTLABS_CHECK_EQ( second.get_default_level().background_color.value(), background_color ); // kept

    TESTLABS_CHECK( second.get_default_level().border_width.has_value() );
    if ( second.get_default_level().border_width.has_value() )
        TESTLABS_CHECK_EQ( second.get_default_level().border_width.value(), 5.0f ); // overlaid
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ThemeManager:  get_diagnostics() reflects the most recent load_theme() call" )
{
    fl7::gui::ThemeManager manager;
    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;

    fl7::gui::config::ThemeConfig config;
    config.default_level.chrome_name = u8"unknown_chrome";
    manager.load_theme( u8"dark", config, font_registry, chrome_registry );

    TESTLABS_CHECK_EQ( manager.get_diagnostics().get_warning_count(), size_t(1) );
}
