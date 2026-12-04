
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/ConfigBinding.h>
#include <FaceLabs/gui/config/ThemeLoader.h>

#include <DataLabs/config/Binder.h>
#include <DataLabs/config/yaml.h>
#include <DataLabs/yaml/YamlReader.h>

#include "../shared.h"



// #############################################################################
// A full theme, authored as YAML, loaded all the way through to a resolved
// Style: YAML string -> dl7::yaml::Yaml -> dl7::config::Value (from_yaml()) ->
// fl7::gui::config::ThemeConfig (Binder::load()) -> fl7::gui::Theme
// (config::ThemeLoader::load(), resolving chrome_name/font_name via the
// registries) -> fl7::gui::Style (Theme::resolve()). Exercises every layer this
// far at once, including the `padding: 8` number shorthand, a theme-wide default
// a level falls through to, and a pressed-state overlay.
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  ThemeIntegration:  a YAML theme survives the whole pipeline down to a resolved Style" )
{
    const cl7::u8string yaml_source =
        u8"default_level:\n"
        u8"  background_color: \"#202020ff\"\n"
        u8"  padding: 8\n"
        u8"\n"
        u8"levels:\n"
        u8"  button:\n"
        u8"    chrome_name: button_chrome\n"
        u8"    font_name: default_font\n"
        u8"    background_color: \"#ff0000ff\"\n"
        u8"    pressed:\n"
        u8"      background_color: \"#aa0000ff\"\n";

    dl7::yaml::YamlReader yaml_reader;
    const auto yaml = yaml_reader.parse( yaml_source );
    TESTLABS_CHECK_EQ( yaml_reader.get_diagnostics().get_count(), 0 );

    const auto value = dl7::config::from_yaml( yaml );

    dl7::config::Binder binder;
    fl7::gui::config::ThemeConfig config;
    binder.load( value, config );
    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );

    const fl7::gui::NineSliceChrome button_chrome{};
    fl7::gui::config::FontRegistry font_registry;
    fl7::gui::config::ChromeRegistry chrome_registry;
    font_registry.register_entry( u8"default_font", &f77_tests::fonts::get_test_font() );
    chrome_registry.register_entry( u8"button_chrome", &button_chrome );

    fl7::gui::Theme theme;
    fl7::gui::config::ThemeLoader loader;
    loader.load( config, font_registry, chrome_registry, theme );
    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_count(), 0 );

    // An unknown key falls through to the theme-wide default level.
    const fl7::gui::Style default_resolved = theme.resolve( u8"unknown", {} );
    TESTLABS_CHECK_EQ( default_resolved.background_color, xl7::graphics::Color( uint8_t(0x20), uint8_t(0x20), uint8_t(0x20) ) );
    TESTLABS_CHECK_EQ_FLT( default_resolved.padding.left, 8.0f ); // the `padding: 8` shorthand

    // The button level overrides background_color/chrome/font, but not padding,
    // which falls through to the theme-wide default level's.
    const fl7::gui::Style button_resolved = theme.resolve( u8"button", {} );
    TESTLABS_CHECK( button_resolved.chrome == &button_chrome );
    TESTLABS_CHECK( button_resolved.font == &f77_tests::fonts::get_test_font() );
    TESTLABS_CHECK_EQ( button_resolved.background_color, xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) ) );
    TESTLABS_CHECK_EQ_FLT( button_resolved.padding.left, 8.0f );

    // The pressed-state overlay wins over the button level's own background_color.
    const fl7::gui::Style button_pressed_resolved = theme.resolve( u8"button", { .pressed = true } );
    TESTLABS_CHECK_EQ( button_pressed_resolved.background_color, xl7::graphics::Color( uint8_t(0xaa), uint8_t(0x00), uint8_t(0x00) ) );
}
