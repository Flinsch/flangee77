
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/config/FaceBuilder.h>

#include <FaceLabs/gui/config/ButtonConfig.h>
#include <FaceLabs/gui/config/CheckBoxConfig.h>
#include <FaceLabs/gui/config/LabelConfig.h>
#include <FaceLabs/gui/config/TextFieldConfig.h>

#include <FaceLabs/gui/ConfigBinding.h>
#include <FaceLabs/gui/Container.h>
#include <FaceLabs/gui/faces/Button.h>
#include <FaceLabs/gui/faces/CheckBox.h>
#include <FaceLabs/gui/faces/Label.h>
#include <FaceLabs/gui/faces/Panel.h>
#include <FaceLabs/gui/faces/TextField.h>
#include <FaceLabs/gui/layout/DefaultLayout.h>

#include <DataLabs/config/Value.h>



namespace {

    void register_test_types( fl7::gui::config::FaceBuilder& builder )
    {
        builder.register_type<fl7::gui::Container, fl7::gui::config::FaceConfig>( u8"container",
            []( fl7::gui::Container&, const fl7::gui::config::FaceConfig& ) {} );

        builder.register_type<fl7::gui::faces::Label, fl7::gui::config::LabelConfig>( u8"label",
            []( fl7::gui::faces::Label& label, const fl7::gui::config::LabelConfig& config )
            {
                if ( config.text )
                    label.set_text( *config.text );
            } );

        builder.register_type<fl7::gui::faces::Button, fl7::gui::config::ButtonConfig>( u8"button",
            []( fl7::gui::faces::Button& button, const fl7::gui::config::ButtonConfig& config )
            {
                if ( config.text )
                    button.set_text( *config.text );
            } );

        builder.register_type<fl7::gui::faces::Panel, fl7::gui::config::FaceConfig>( u8"panel",
            []( fl7::gui::faces::Panel&, const fl7::gui::config::FaceConfig& ) {} );

        builder.register_type<fl7::gui::faces::CheckBox, fl7::gui::config::CheckBoxConfig>( u8"check_box",
            []( fl7::gui::faces::CheckBox& check_box, const fl7::gui::config::CheckBoxConfig& config )
            {
                if ( config.checked )
                    check_box.set_checked( *config.checked );
                if ( config.text )
                    check_box.set_text( *config.text );
            } );

        builder.register_type<fl7::gui::faces::TextField, fl7::gui::config::TextFieldConfig>( u8"text_field",
            []( fl7::gui::faces::TextField& text_field, const fl7::gui::config::TextFieldConfig& config )
            {
                if ( config.text )
                    text_field.set_text( *config.text );
                if ( config.multiline_enabled )
                    text_field.set_multiline_enabled( *config.multiline_enabled );
                if ( config.scroll_bar_visibility )
                    text_field.set_scroll_bar_visibility( *config.scroll_bar_visibility );
            } );
    }

} // namespace



TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() constructs the registered type and applies both common and type-specific fields" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    register_test_types( builder );

    const Value entry( mapping_t{
        { u8"type", Value( u8"label" ) },
        { u8"text", Value( u8"Hello" ) },
        { u8"position", Value( mapping_t{ { u8"x", Value( 10.0 ) }, { u8"y", Value( 20.0 ) } } ) },
        { u8"visible", Value( false ) },
    } );

    fl7::gui::Face* face = builder.build_face( entry, root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( face != nullptr );
    TESTLABS_CHECK_EQ( root.get_children().size(), size_t(1) );

    auto* label = dynamic_cast<fl7::gui::faces::Label*>( face );
    TESTLABS_CHECK( label != nullptr );
    if ( label != nullptr )
    {
        TESTLABS_CHECK( label->get_text() == U"Hello" );
        TESTLABS_CHECK_EQ_FLT( label->get_position().x, 10.0f );
        TESTLABS_CHECK_EQ_FLT( label->get_position().y, 20.0f );
        TESTLABS_CHECK( !label->is_visible() );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() returns nullptr and reports an error for a missing or unknown type" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    register_test_types( builder );

    TESTLABS_CHECK( builder.build_face( Value( mapping_t{} ), root ) == nullptr );
    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_error_count(), size_t(1) );

    builder.clear_diagnostics();

    TESTLABS_CHECK( builder.build_face( Value( mapping_t{ { u8"type", Value( u8"unknown_type" ) } } ), root ) == nullptr );
    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_error_count(), size_t(1) );

    TESTLABS_CHECK_EQ( root.get_children().size(), size_t(0) ); // neither attempt actually built anything
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() recurses into children and attaches the named layout for a Container-derived type" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    register_test_types( builder );

    const Value entry( mapping_t{
        { u8"type", Value( u8"container" ) },
        { u8"layout", Value( mapping_t{ { u8"type", Value( u8"default" ) } } ) },
        { u8"children", Value( sequence_t{
            Value( mapping_t{
                { u8"type", Value( u8"label" ) },
                { u8"name", Value( u8"greeting" ) },
                { u8"text", Value( u8"Hi" ) },
            } ),
            Value( mapping_t{
                { u8"type", Value( u8"button" ) },
                { u8"name", Value( u8"ok_button" ) },
                { u8"text", Value( u8"OK" ) },
            } ),
        } ) },
    } );

    fl7::gui::Face* face = builder.build_face( entry, root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( face != nullptr );

    auto* container = dynamic_cast<fl7::gui::Container*>( face );
    TESTLABS_CHECK( container != nullptr );
    if ( container != nullptr )
    {
        TESTLABS_CHECK_EQ( container->get_children().size(), size_t(2) );
        TESTLABS_CHECK( dynamic_cast<fl7::gui::layout::DefaultLayout*>( container->get_layout() ) != nullptr );
    }

    fl7::gui::Face* greeting = root.find_named_face( u8"greeting" );
    TESTLABS_CHECK( greeting != nullptr );
    TESTLABS_CHECK( dynamic_cast<fl7::gui::faces::Label*>( greeting ) != nullptr );

    fl7::gui::Face* ok_button = root.find_named_face( u8"ok_button" );
    TESTLABS_CHECK( ok_button != nullptr );
    TESTLABS_CHECK( dynamic_cast<fl7::gui::faces::Button*>( ok_button ) != nullptr );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() applies type-specific fields for Panel, CheckBox, and TextField" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    register_test_types( builder );

    fl7::gui::Face* panel_face = builder.build_face( Value( mapping_t{ { u8"type", Value( u8"panel" ) } } ), root );
    TESTLABS_CHECK( dynamic_cast<fl7::gui::faces::Panel*>( panel_face ) != nullptr );

    fl7::gui::Face* check_box_face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"check_box" ) },
        { u8"checked", Value( true ) },
        { u8"text", Value( u8"Agree" ) },
    } ), root );
    auto* check_box = dynamic_cast<fl7::gui::faces::CheckBox*>( check_box_face );
    TESTLABS_CHECK( check_box != nullptr );
    if ( check_box != nullptr )
    {
        TESTLABS_CHECK( check_box->is_checked() );
        TESTLABS_CHECK( check_box->get_text() == U"Agree" );
    }

    fl7::gui::Face* text_field_face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"text_field" ) },
        { u8"text", Value( u8"Hello" ) },
        { u8"multiline_enabled", Value( true ) },
        { u8"scroll_bar_visibility", Value( u8"always" ) },
    } ), root );
    auto* text_field = dynamic_cast<fl7::gui::faces::TextField*>( text_field_face );
    TESTLABS_CHECK( text_field != nullptr );
    if ( text_field != nullptr )
    {
        TESTLABS_CHECK( text_field->get_text() == U"Hello" );
        TESTLABS_CHECK( text_field->get_multiline_enabled() );
        TESTLABS_CHECK( text_field->get_scroll_bar_visibility() == fl7::gui::ScrollBarVisibility::Always );
    }

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );
}
