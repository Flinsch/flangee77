
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/TextStyleOverlay.h>

#include <XiaoLabs/graphics/Color.h>

#include "../shared.h"



namespace {

    /** An overlay with every single field set, each to a non-default value. */
    fl7::gui::TextStyleOverlay make_full_overlay()
    {
        fl7::gui::TextStyleOverlay overlay;
        overlay.weight = 1.0f;
        overlay.italic_intensity = 0.5f;
        overlay.text_color = xl7::graphics::Color{1.0f, 0.0f, 0.0f, 1.0f};
        overlay.outline_color = xl7::graphics::Color{0.0f, 1.0f, 0.0f, 1.0f};
        overlay.outline_width = 2.0f;
        overlay.horizontal_align = fl7::fonts::TextStyle::HorizontalAlign::Right;
        overlay.vertical_align = fl7::fonts::TextStyle::VerticalAlign::Bottom;
        overlay.wrap_mode = fl7::fonts::TextStyle::WrapMode::Word;
        overlay.preserve_whitespace = true;
        overlay.font_size = 24.0f;
        overlay.scaling = ml7::Vector2f{2.0f, 3.0f};
        overlay.line_spacing = 1.5f;
        overlay.letter_spacing = 1.0f;
        overlay.word_spacing = 4.0f;
        overlay.background_padding = ml7::Vector2f{5.0f, 6.0f};
        overlay.background_color = xl7::graphics::Color{0.0f, 0.0f, 1.0f, 1.0f};
        return overlay;
    }

} // namespace



TESTLABS_CASE( u8"FaceLabs:  gui:  TextStyleOverlay:  apply_to() of an empty overlay leaves the text style untouched" )
{
    fl7::fonts::TextStyle text_style;
    text_style.vertical_align = fl7::fonts::TextStyle::VerticalAlign::Middle;
    text_style.font_size = 20.0f;

    fl7::gui::TextStyleOverlay{}.apply_to( text_style );

    TESTLABS_CHECK( text_style.vertical_align == fl7::fonts::TextStyle::VerticalAlign::Middle );
    TESTLABS_CHECK_EQ( text_style.font_size, 20.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  TextStyleOverlay:  apply_to() takes over every single field the overlay sets" )
{
    const fl7::gui::TextStyleOverlay overlay = make_full_overlay();

    fl7::fonts::TextStyle text_style;
    overlay.apply_to( text_style );

    TESTLABS_CHECK_EQ( text_style.weight, *overlay.weight );
    TESTLABS_CHECK_EQ( text_style.italic_intensity, *overlay.italic_intensity );
    TESTLABS_CHECK_EQ( text_style.text_color, *overlay.text_color );
    TESTLABS_CHECK_EQ( text_style.outline_color, *overlay.outline_color );
    TESTLABS_CHECK_EQ( text_style.outline_width, *overlay.outline_width );
    TESTLABS_CHECK( text_style.horizontal_align == *overlay.horizontal_align );
    TESTLABS_CHECK( text_style.vertical_align == *overlay.vertical_align );
    TESTLABS_CHECK( text_style.wrap_mode == *overlay.wrap_mode );
    TESTLABS_CHECK_EQ( text_style.preserve_whitespace, *overlay.preserve_whitespace );
    TESTLABS_CHECK_EQ( text_style.font_size, *overlay.font_size );
    TESTLABS_CHECK( text_style.scaling == *overlay.scaling );
    TESTLABS_CHECK_EQ( text_style.line_spacing, *overlay.line_spacing );
    TESTLABS_CHECK_EQ( text_style.letter_spacing, *overlay.letter_spacing );
    TESTLABS_CHECK_EQ( text_style.word_spacing, *overlay.word_spacing );
    TESTLABS_CHECK( text_style.background_padding == *overlay.background_padding );
    TESTLABS_CHECK_EQ( text_style.background_color, *overlay.background_color );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  TextStyleOverlay:  overlay() takes over every single field the other overlay sets, keeping the rest" )
{
    fl7::gui::TextStyleOverlay target;
    target.font_size = 12.0f;
    target.text_color = xl7::graphics::Color{0.5f, 0.5f, 0.5f, 1.0f};

    fl7::gui::TextStyleOverlay other;
    other.text_color = xl7::graphics::Color{1.0f, 1.0f, 0.0f, 1.0f};

    target.overlay( other );

    TESTLABS_CHECK_EQ( target.font_size, std::optional<float>( 12.0f ) ); // kept
    TESTLABS_CHECK( target.text_color.has_value() );
    if ( target.text_color.has_value() )
        TESTLABS_CHECK_EQ( *target.text_color, *other.text_color ); // overlaid
    TESTLABS_CHECK( !target.vertical_align.has_value() ); // still not set

    // Every single field is taken over, not just some.
    const fl7::gui::TextStyleOverlay full = make_full_overlay();
    fl7::gui::TextStyleOverlay empty;
    empty.overlay( full );

    fl7::fonts::TextStyle from_full;
    full.apply_to( from_full );
    fl7::fonts::TextStyle from_overlaid;
    empty.apply_to( from_overlaid );

    TESTLABS_CHECK_EQ( from_overlaid.weight, from_full.weight );
    TESTLABS_CHECK_EQ( from_overlaid.italic_intensity, from_full.italic_intensity );
    TESTLABS_CHECK_EQ( from_overlaid.text_color, from_full.text_color );
    TESTLABS_CHECK_EQ( from_overlaid.outline_color, from_full.outline_color );
    TESTLABS_CHECK_EQ( from_overlaid.outline_width, from_full.outline_width );
    TESTLABS_CHECK( from_overlaid.horizontal_align == from_full.horizontal_align );
    TESTLABS_CHECK( from_overlaid.vertical_align == from_full.vertical_align );
    TESTLABS_CHECK( from_overlaid.wrap_mode == from_full.wrap_mode );
    TESTLABS_CHECK_EQ( from_overlaid.preserve_whitespace, from_full.preserve_whitespace );
    TESTLABS_CHECK_EQ( from_overlaid.font_size, from_full.font_size );
    TESTLABS_CHECK( from_overlaid.scaling == from_full.scaling );
    TESTLABS_CHECK_EQ( from_overlaid.line_spacing, from_full.line_spacing );
    TESTLABS_CHECK_EQ( from_overlaid.letter_spacing, from_full.letter_spacing );
    TESTLABS_CHECK_EQ( from_overlaid.word_spacing, from_full.word_spacing );
    TESTLABS_CHECK( from_overlaid.background_padding == from_full.background_padding );
    TESTLABS_CHECK_EQ( from_overlaid.background_color, from_full.background_color );
}
