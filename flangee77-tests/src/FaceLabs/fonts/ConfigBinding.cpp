
#include <TestLabs/TestSuite.h>

#include <FaceLabs/fonts/ConfigBinding.h>

#include <DataLabs/config/Binder.h>
#include <DataLabs/config/Value.h>



namespace tl7::internals {
    inline
    cl7::u8string to_string(const xl7::graphics::Color& color) { return u8"rgba(" + cl7::to_string(color.get_r()) + u8", " + cl7::to_string(color.get_g()) + u8", " + cl7::to_string(color.get_b()) + u8", " + cl7::to_string(color.get_a()) + u8")"; }
}



// #############################################################################
// TextStyle (see `FaceLabs/fonts/ConfigBinding.h`).
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  fonts:  ConfigBinding:  TextStyle:  load" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::fonts::TextStyle style;

    binder.load( Value( mapping_t{
        // Inherited from `GlyphStyle`.
        { u8"weight", Value( 1.0 ) },
        { u8"italic_intensity", Value( 0.5 ) },
        { u8"text_color", Value( u8"#ff0000" ) },
        { u8"outline_color", Value( u8"#00ff00" ) },
        { u8"outline_width", Value( 2.0 ) },
        // `TextStyle`'s own fields.
        { u8"horizontal_align", Value( u8"center" ) },
        { u8"vertical_align", Value( u8"middle" ) },
        { u8"wrap_mode", Value( u8"word" ) },
        { u8"preserve_whitespace", Value( true ) },
        { u8"font_size", Value( 24.0 ) },
        { u8"scaling", Value( mapping_t{ { u8"x", Value( 1.5 ) }, { u8"y", Value( 2.5 ) } } ) },
        { u8"line_spacing", Value( 1.2 ) },
        { u8"letter_spacing", Value( 1.0 ) },
        { u8"word_spacing", Value( 3.0 ) },
        { u8"background_padding", Value( mapping_t{ { u8"x", Value( 4.0 ) }, { u8"y", Value( 5.0 ) } } ) },
        { u8"background_color", Value( u8"#0000ff80" ) },
    } ), style );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );

    TESTLABS_CHECK_EQ( style.weight, 1.0f );
    TESTLABS_CHECK_EQ( style.italic_intensity, 0.5f );
    TESTLABS_CHECK_EQ( style.text_color, xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) ) );
    TESTLABS_CHECK_EQ( style.outline_color, xl7::graphics::Color( uint8_t(0x00), uint8_t(0xff), uint8_t(0x00) ) );
    TESTLABS_CHECK_EQ( style.outline_width, 2.0f );

    TESTLABS_CHECK( style.horizontal_align == fl7::fonts::TextStyle::HorizontalAlign::Center );
    TESTLABS_CHECK( style.vertical_align == fl7::fonts::TextStyle::VerticalAlign::Middle );
    TESTLABS_CHECK( style.wrap_mode == fl7::fonts::TextStyle::WrapMode::Word );
    TESTLABS_CHECK_EQ( style.preserve_whitespace, true );
    TESTLABS_CHECK_EQ( style.font_size, 24.0f );
    TESTLABS_CHECK_EQ( style.scaling.x, 1.5f );
    TESTLABS_CHECK_EQ( style.scaling.y, 2.5f );
    TESTLABS_CHECK_EQ( style.line_spacing, 1.2f );
    TESTLABS_CHECK_EQ( style.letter_spacing, 1.0f );
    TESTLABS_CHECK_EQ( style.word_spacing, 3.0f );
    TESTLABS_CHECK_EQ( style.background_padding.x, 4.0f );
    TESTLABS_CHECK_EQ( style.background_padding.y, 5.0f );
    TESTLABS_CHECK_EQ( style.background_color, xl7::graphics::Color( uint8_t(0x00), uint8_t(0x00), uint8_t(0xff), uint8_t(0x80) ) );
}

TESTLABS_CASE( u8"FaceLabs:  fonts:  ConfigBinding:  TextStyle:  load (overlay: a key not mentioned keeps its value)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::fonts::TextStyle style;
    style.font_size = 24.0f;
    style.horizontal_align = fl7::fonts::TextStyle::HorizontalAlign::Right;

    binder.load( Value( mapping_t{
        { u8"letter_spacing", Value( 2.0 ) },
    } ), style );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( style.font_size, 24.0f ); // kept
    TESTLABS_CHECK( style.horizontal_align == fl7::fonts::TextStyle::HorizontalAlign::Right ); // kept
    TESTLABS_CHECK_EQ( style.letter_spacing, 2.0f ); // overlaid
}

TESTLABS_CASE( u8"FaceLabs:  fonts:  ConfigBinding:  TextStyle:  load (scaling/background_padding accept the Vector2 number shorthand)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::fonts::TextStyle style;

    binder.load( Value( mapping_t{
        { u8"scaling", Value( 2.0 ) },
        { u8"background_padding", Value( 3.0 ) },
    } ), style );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( style.scaling.x, 2.0f );
    TESTLABS_CHECK_EQ( style.scaling.y, 2.0f );
    TESTLABS_CHECK_EQ( style.background_padding.x, 3.0f );
    TESTLABS_CHECK_EQ( style.background_padding.y, 3.0f );
}

TESTLABS_CASE( u8"FaceLabs:  fonts:  ConfigBinding:  TextStyle:  load (an unknown enumeration name, keeping the field as it was)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    fl7::fonts::TextStyle style;
    style.wrap_mode = fl7::fonts::TextStyle::WrapMode::Word;

    binder.load( Value( mapping_t{
        { u8"wrap_mode", Value( u8"wrong" ) },
    } ), style );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_error_count(), 1 );
    if ( !binder.get_diagnostics().get_all().empty() )
        TESTLABS_CHECK_EQ( binder.get_diagnostics().get_all().front().message, u8"wrap_mode: Unknown name." );
    TESTLABS_CHECK( style.wrap_mode == fl7::fonts::TextStyle::WrapMode::Word );
}

TESTLABS_CASE( u8"FaceLabs:  fonts:  ConfigBinding:  TextStyle:  save" )
{
    fl7::fonts::TextStyle style;
    style.weight = 1.0f;
    style.text_color = xl7::graphics::Color( uint8_t(0xff), uint8_t(0x00), uint8_t(0x00) );
    style.horizontal_align = fl7::fonts::TextStyle::HorizontalAlign::Justify;
    style.wrap_mode = fl7::fonts::TextStyle::WrapMode::None;
    style.scaling = ml7::Vector2f( 1.5f, 2.5f );

    dl7::config::Binder binder;
    const auto value = binder.save( style );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( value.at( u8"weight" ).as_float(), 1.0 );
    TESTLABS_CHECK_EQ( value.at( u8"text_color" ).as_string(), u8"#ff0000ff" );
    TESTLABS_CHECK_EQ( value.at( u8"horizontal_align" ).as_string(), u8"justify" );
    TESTLABS_CHECK_EQ( value.at( u8"wrap_mode" ).as_string(), u8"none" );
    TESTLABS_CHECK_EQ( value.at( u8"scaling" ).at( u8"x" ).as_float(), 1.5 );
    TESTLABS_CHECK_EQ( value.at( u8"scaling" ).at( u8"y" ).as_float(), 2.5 );
}

TESTLABS_CASE( u8"FaceLabs:  fonts:  ConfigBinding:  TextStyle:  round trip" )
{
    fl7::fonts::TextStyle source;
    source.weight = 1.0f;
    source.italic_intensity = 0.25f;
    source.text_color = xl7::graphics::Color( uint8_t(0x11), uint8_t(0x22), uint8_t(0x33) );
    source.outline_color = xl7::graphics::Color( uint8_t(0x44), uint8_t(0x55), uint8_t(0x66) );
    source.outline_width = 1.0f;
    source.horizontal_align = fl7::fonts::TextStyle::HorizontalAlign::Justify;
    source.vertical_align = fl7::fonts::TextStyle::VerticalAlign::Top;
    source.wrap_mode = fl7::fonts::TextStyle::WrapMode::Word;
    source.preserve_whitespace = true;
    source.font_size = 20.0f;
    source.scaling = ml7::Vector2f( 1.1f, 1.2f );
    source.line_spacing = 1.3f;
    source.letter_spacing = 0.1f;
    source.word_spacing = 0.2f;
    source.background_padding = ml7::Vector2f( 2.0f, 3.0f );
    source.background_color = xl7::graphics::Color( uint8_t(0x77), uint8_t(0x88), uint8_t(0x99), uint8_t(0xaa) );

    dl7::config::Binder binder;
    const auto value = binder.save( source );

    fl7::fonts::TextStyle target;
    binder.load( value, target );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( target.weight, source.weight );
    TESTLABS_CHECK_EQ( target.italic_intensity, source.italic_intensity );
    TESTLABS_CHECK_EQ( target.text_color, source.text_color );
    TESTLABS_CHECK_EQ( target.outline_color, source.outline_color );
    TESTLABS_CHECK_EQ( target.outline_width, source.outline_width );
    TESTLABS_CHECK( target.horizontal_align == source.horizontal_align );
    TESTLABS_CHECK( target.vertical_align == source.vertical_align );
    TESTLABS_CHECK( target.wrap_mode == source.wrap_mode );
    TESTLABS_CHECK_EQ( target.preserve_whitespace, source.preserve_whitespace );
    TESTLABS_CHECK_EQ( target.font_size, source.font_size );
    TESTLABS_CHECK_EQ( target.scaling.x, source.scaling.x );
    TESTLABS_CHECK_EQ( target.scaling.y, source.scaling.y );
    TESTLABS_CHECK_EQ( target.line_spacing, source.line_spacing );
    TESTLABS_CHECK_EQ( target.letter_spacing, source.letter_spacing );
    TESTLABS_CHECK_EQ( target.word_spacing, source.word_spacing );
    TESTLABS_CHECK_EQ( target.background_padding.x, source.background_padding.x );
    TESTLABS_CHECK_EQ( target.background_padding.y, source.background_padding.y );
    TESTLABS_CHECK_EQ( target.background_color, source.background_color );
}
