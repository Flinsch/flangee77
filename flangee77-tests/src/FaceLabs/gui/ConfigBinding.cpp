
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/ConfigBinding.h>

#include <DataLabs/config/Binder.h>
#include <DataLabs/config/Value.h>

#include "../shared.h"



// #############################################################################
// Padding (see `FaceLabs/gui/ConfigBinding.h`).
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  Padding:  load" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::gui::Padding padding( 1.0f, 2.0f, 3.0f, 4.0f );

    binder.load( Value( mapping_t{
        { u8"left", Value( 10.0 ) },
        { u8"top", Value( 20.0 ) },
        { u8"right", Value( 30.0 ) },
        { u8"bottom", Value( 40.0 ) },
    } ), padding );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( padding.left, 10.0f );
    TESTLABS_CHECK_EQ( padding.top, 20.0f );
    TESTLABS_CHECK_EQ( padding.right, 30.0f );
    TESTLABS_CHECK_EQ( padding.bottom, 40.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  Padding:  load (overlay: a key not mentioned keeps its value)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::gui::Padding padding( 1.0f, 2.0f, 3.0f, 4.0f );

    binder.load( Value( mapping_t{
        { u8"top", Value( 20.0 ) },
    } ), padding );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( padding.left, 1.0f );
    TESTLABS_CHECK_EQ( padding.top, 20.0f );
    TESTLABS_CHECK_EQ( padding.right, 3.0f );
    TESTLABS_CHECK_EQ( padding.bottom, 4.0f );
}

// The number shorthand only ever applies to a field *of* a mapping (see
// `Binder::_load_value`): the top-level value passed to `Binder::load()` must
// always be a mapping itself. So, to exercise it, `Padding` needs to be a field
// of some enclosing struct, hence this fixture.
namespace padding_binding_test {

    struct Holder
    {
        fl7::gui::Padding padding;
    };

} // namespace padding_binding_test

namespace dl7::config {

    template <>
    struct Binding<padding_binding_test::Holder>
    {
        static constexpr auto fields = std::make_tuple(
            field( u8"padding", &padding_binding_test::Holder::padding ) );
    };

} // namespace dl7::config

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  Padding:  NumberBinding:  load (a plain number, as a uniform shorthand)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    padding_binding_test::Holder holder;

    binder.load( Value( mapping_t{ { u8"padding", Value( 8.0 ) } } ), holder );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( holder.padding.left, 8.0f );
    TESTLABS_CHECK_EQ( holder.padding.top, 8.0f );
    TESTLABS_CHECK_EQ( holder.padding.right, 8.0f );
    TESTLABS_CHECK_EQ( holder.padding.bottom, 8.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  Padding:  NumberBinding:  load (a numeric string, same leniency as any other number)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    padding_binding_test::Holder holder;

    binder.load( Value( mapping_t{ { u8"padding", Value( u8"8" ) } } ), holder );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( holder.padding.left, 8.0f );
    TESTLABS_CHECK_EQ( holder.padding.top, 8.0f );
    TESTLABS_CHECK_EQ( holder.padding.right, 8.0f );
    TESTLABS_CHECK_EQ( holder.padding.bottom, 8.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  Padding:  NumberBinding:  load (a mapping still goes through the normal fields)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    padding_binding_test::Holder holder;

    binder.load( Value( mapping_t{ { u8"padding", Value( mapping_t{
        { u8"left", Value( 1.0 ) },
        { u8"top", Value( 2.0 ) },
        { u8"right", Value( 3.0 ) },
        { u8"bottom", Value( 4.0 ) },
    } ) } } ), holder );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( holder.padding.left, 1.0f );
    TESTLABS_CHECK_EQ( holder.padding.top, 2.0f );
    TESTLABS_CHECK_EQ( holder.padding.right, 3.0f );
    TESTLABS_CHECK_EQ( holder.padding.bottom, 4.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  Padding:  NumberBinding:  load (neither a mapping nor a number, keeping the field as it was)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    padding_binding_test::Holder holder;
    holder.padding = fl7::gui::Padding( 1.0f, 2.0f, 3.0f, 4.0f );

    binder.load( Value( mapping_t{ { u8"padding", Value( true ) } } ), holder );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_error_count(), 1 );
    if ( !binder.get_diagnostics().get_all().empty() )
        TESTLABS_CHECK_EQ( binder.get_diagnostics().get_all().front().message, u8"padding: A mapping or number is expected here." );
    TESTLABS_CHECK_EQ( holder.padding.left, 1.0f );
    TESTLABS_CHECK_EQ( holder.padding.top, 2.0f );
    TESTLABS_CHECK_EQ( holder.padding.right, 3.0f );
    TESTLABS_CHECK_EQ( holder.padding.bottom, 4.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  Padding:  save" )
{
    const fl7::gui::Padding padding( 1.0f, 2.0f, 3.0f, 4.0f );

    dl7::config::Binder binder;
    const auto value = binder.save( padding );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( value.at( u8"left" ).as_float(), 1.0 );
    TESTLABS_CHECK_EQ( value.at( u8"top" ).as_float(), 2.0 );
    TESTLABS_CHECK_EQ( value.at( u8"right" ).as_float(), 3.0 );
    TESTLABS_CHECK_EQ( value.at( u8"bottom" ).as_float(), 4.0 );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  Padding:  round trip" )
{
    const fl7::gui::Padding source( 1.0f, 2.0f, 3.0f, 4.0f );

    dl7::config::Binder binder;
    const auto value = binder.save( source );

    fl7::gui::Padding target;
    binder.load( value, target );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( target.left, source.left );
    TESTLABS_CHECK_EQ( target.top, source.top );
    TESTLABS_CHECK_EQ( target.right, source.right );
    TESTLABS_CHECK_EQ( target.bottom, source.bottom );
}


// #############################################################################
// ThemeOverlayConfig (see `FaceLabs/gui/ConfigBinding.h`).
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  ThemeOverlayConfig:  load" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::gui::config::ThemeOverlayConfig overlay;

    binder.load( Value( mapping_t{
        { u8"chrome_name", Value( u8"button_chrome" ) },
        { u8"font_name", Value( u8"default_font" ) },
        { u8"text_style", Value( mapping_t{ { u8"font_size", Value( 24.0 ) } } ) },
        { u8"background_color", Value( u8"#ff0000" ) },
        { u8"border_color", Value( u8"#00ff00" ) },
        { u8"border_width", Value( 1.0 ) },
        { u8"selection_color", Value( u8"#0000ff" ) },
        { u8"padding", Value( 4.0 ) }, // the `Padding` number shorthand
        { u8"scroll_bar_thickness", Value( 12.0 ) },
        { u8"title_bar_height", Value( 20.0 ) },
        { u8"resize_handle_size", Value( 10.0 ) },
    } ), overlay );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( overlay.chrome_name, std::optional<cl7::u8string>( u8"button_chrome" ) );
    TESTLABS_CHECK_EQ( overlay.font_name, std::optional<cl7::u8string>( u8"default_font" ) );
    TESTLABS_CHECK( overlay.text_style.has_value() );
    if ( overlay.text_style.has_value() )
    {
        TESTLABS_CHECK_EQ( overlay.text_style->font_size, std::optional<float>( 24.0f ) );
        TESTLABS_CHECK( !overlay.text_style->vertical_align.has_value() ); // not mentioned: still not set
    }
    TESTLABS_CHECK( overlay.background_color.has_value() );
    TESTLABS_CHECK_EQ( *overlay.background_color, xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) ) );
    TESTLABS_CHECK( overlay.border_color.has_value() );
    TESTLABS_CHECK_EQ( *overlay.border_color, xl7::graphics::Color( uint8_t(0x00), uint8_t(0xff), uint8_t(0x00) ) );
    TESTLABS_CHECK_EQ( overlay.border_width, std::optional<float>( 1.0f ) );
    TESTLABS_CHECK( overlay.selection_color.has_value() );
    TESTLABS_CHECK_EQ( *overlay.selection_color, xl7::graphics::Color( uint8_t(0x00), uint8_t(0x00), uint8_t(0xff) ) );
    TESTLABS_CHECK( overlay.padding.has_value() );
    TESTLABS_CHECK_EQ( overlay.padding->left, 4.0f );
    TESTLABS_CHECK_EQ( overlay.padding->top, 4.0f );
    TESTLABS_CHECK_EQ( overlay.padding->right, 4.0f );
    TESTLABS_CHECK_EQ( overlay.padding->bottom, 4.0f );
    TESTLABS_CHECK_EQ( overlay.scroll_bar_thickness, std::optional<float>( 12.0f ) );
    TESTLABS_CHECK_EQ( overlay.title_bar_height, std::optional<float>( 20.0f ) );
    TESTLABS_CHECK_EQ( overlay.resize_handle_size, std::optional<float>( 10.0f ) );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  ThemeOverlayConfig:  save / round trip" )
{
    fl7::gui::config::ThemeOverlayConfig source;
    source.chrome_name = u8"button_chrome";
    source.border_width = 1.0f;
    source.background_color = xl7::graphics::Color( uint8_t(0x11), uint8_t(0x22), uint8_t(0x33) );
    source.padding = fl7::gui::Padding( 2.0f, 3.0f, 4.0f, 5.0f );

    dl7::config::Binder binder;
    const auto value = binder.save( source );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( value.at( u8"chrome_name" ).as_string(), u8"button_chrome" );

    fl7::gui::config::ThemeOverlayConfig target;
    binder.load( value, target );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( target.chrome_name, source.chrome_name );
    TESTLABS_CHECK_EQ( target.border_width, source.border_width );
    TESTLABS_CHECK_EQ( target.background_color.has_value(), source.background_color.has_value() );
    if ( target.background_color.has_value() && source.background_color.has_value() )
        TESTLABS_CHECK_EQ( *target.background_color, *source.background_color );
    TESTLABS_CHECK_EQ( target.padding->left, source.padding->left );
    TESTLABS_CHECK_EQ( target.padding->top, source.padding->top );
    TESTLABS_CHECK_EQ( target.padding->right, source.padding->right );
    TESTLABS_CHECK_EQ( target.padding->bottom, source.padding->bottom );
}


// #############################################################################
// ThemeLevelConfig (see `FaceLabs/gui/ConfigBinding.h`).
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  ThemeLevelConfig:  load (own fields plus a checked/hovered overlay)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::gui::config::ThemeLevelConfig level;

    binder.load( Value( mapping_t{
        { u8"font_name", Value( u8"default_font" ) },
        { u8"checked", Value( mapping_t{ { u8"background_color", Value( u8"#ff0000" ) } } ) },
        { u8"hovered", Value( mapping_t{ { u8"border_width", Value( 2.0 ) } } ) },
    } ), level );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( level.font_name, std::optional<cl7::u8string>( u8"default_font" ) );
    TESTLABS_CHECK( level.checked.has_value() );
    TESTLABS_CHECK( level.checked->background_color.has_value() );
    TESTLABS_CHECK_EQ( *level.checked->background_color, xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) ) );
    TESTLABS_CHECK( level.hovered.has_value() );
    TESTLABS_CHECK_EQ( level.hovered->border_width, std::optional<float>( 2.0f ) );
    TESTLABS_CHECK( !level.pressed.has_value() );
    TESTLABS_CHECK( !level.focused.has_value() );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  ThemeLevelConfig:  load (overlay: a checked overlay already set keeps its own unmentioned fields)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::gui::config::ThemeLevelConfig level;
    level.checked = fl7::gui::config::ThemeOverlayConfig{};
    level.checked->background_color = xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) );

    binder.load( Value( mapping_t{
        { u8"checked", Value( mapping_t{ { u8"border_width", Value( 2.0 ) } } ) },
    } ), level );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( level.checked->background_color.has_value() );
    TESTLABS_CHECK_EQ( *level.checked->background_color, xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) ) ); // kept
    TESTLABS_CHECK_EQ( level.checked->border_width, std::optional<float>( 2.0f ) ); // overlaid
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  ThemeLevelConfig:  save / round trip" )
{
    fl7::gui::config::ThemeLevelConfig source;
    source.font_name = u8"default_font";
    source.checked = fl7::gui::config::ThemeOverlayConfig{};
    source.checked->background_color = xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) );

    dl7::config::Binder binder;
    const auto value = binder.save( source );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( value.at( u8"checked" ).at( u8"background_color" ).as_string(), u8"#ff0000ff" );

    fl7::gui::config::ThemeLevelConfig target;
    binder.load( value, target );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( target.font_name, source.font_name );
    TESTLABS_CHECK( target.checked.has_value() );
    TESTLABS_CHECK( target.checked->background_color.has_value() );
    TESTLABS_CHECK_EQ( *target.checked->background_color, *source.checked->background_color );
}


// #############################################################################
// ThemeConfig (see `FaceLabs/gui/ConfigBinding.h`).
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  ThemeConfig:  load (default level plus named levels, overlaid by key)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::gui::config::ThemeConfig config;
    config.levels[u8"frame"].border_width = 1.0f;

    binder.load( Value( mapping_t{
        { u8"default_level", Value( mapping_t{ { u8"font_name", Value( u8"default_font" ) } } ) },
        { u8"levels", Value( mapping_t{
            { u8"frame", Value( mapping_t{ { u8"background_color", Value( u8"#ff0000" ) } } ) },
            { u8"button", Value( mapping_t{ { u8"font_name", Value( u8"bold_font" ) } } ) },
        } ) },
    } ), config );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( config.default_level.font_name, std::optional<cl7::u8string>( u8"default_font" ) );
    TESTLABS_CHECK_EQ( config.levels.size(), size_t(2) );
    TESTLABS_CHECK_EQ( config.levels.at( u8"frame" ).border_width, std::optional<float>( 1.0f ) ); // kept (not mentioned)
    TESTLABS_CHECK( config.levels.at( u8"frame" ).background_color.has_value() );
    TESTLABS_CHECK_EQ( *config.levels.at( u8"frame" ).background_color, xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) ) ); // overlaid
    TESTLABS_CHECK_EQ( config.levels.at( u8"button" ).font_name, std::optional<cl7::u8string>( u8"bold_font" ) );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ConfigBinding:  ThemeConfig:  save / round trip" )
{
    fl7::gui::config::ThemeConfig source;
    source.default_level.font_name = u8"default_font";
    source.levels[u8"frame"].border_width = 1.0f;

    dl7::config::Binder binder;
    const auto value = binder.save( source );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( value.at( u8"levels" ).at( u8"frame" ).at( u8"border_width" ).as_float(), 1.0 );

    fl7::gui::config::ThemeConfig target;
    binder.load( value, target );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( target.default_level.font_name, source.default_level.font_name );
    TESTLABS_CHECK_EQ( target.levels.at( u8"frame" ).border_width, source.levels.at( u8"frame" ).border_width );
}
