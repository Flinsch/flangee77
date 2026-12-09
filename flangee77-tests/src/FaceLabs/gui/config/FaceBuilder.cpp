
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/config/FaceBuilder.h>

#include <FaceLabs/gui/config/StockFaceTypes.h>

#include <FaceLabs/gui/Container.h>
#include <FaceLabs/gui/HasImage.h>
#include <FaceLabs/gui/ScrollBarVisibility.h>
#include <FaceLabs/gui/faces/Button.h>
#include <FaceLabs/gui/faces/CheckBox.h>
#include <FaceLabs/gui/faces/DropDown.h>
#include <FaceLabs/gui/faces/Frame.h>
#include <FaceLabs/gui/faces/Label.h>
#include <FaceLabs/gui/faces/ListBox.h>
#include <FaceLabs/gui/faces/Panel.h>
#include <FaceLabs/gui/faces/PictureBox.h>
#include <FaceLabs/gui/faces/RadioButton.h>
#include <FaceLabs/gui/faces/ScrollBar.h>
#include <FaceLabs/gui/faces/ScrollPanel.h>
#include <FaceLabs/gui/faces/Slider.h>
#include <FaceLabs/gui/faces/TextField.h>
#include <FaceLabs/gui/layout/BoxLayout.h>
#include <FaceLabs/gui/layout/DefaultLayout.h>
#include <FaceLabs/gui/layout/GridLayout.h>

#include <DataLabs/config/Value.h>

#include <XiaoLabs/graphics/textures/Texture2D.h>



TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() constructs the registered type and applies both common and type-specific fields" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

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

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() applies \"anchor\", combining every recognized flag name and reporting a diagnostic for one that isn't" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    const Value entry( mapping_t{
        { u8"type", Value( u8"label" ) },
        { u8"anchor", Value( sequence_t{ Value( u8"horizontal" ), Value( u8"top" ) } ) },
    } );

    fl7::gui::Face* face = builder.build_face( entry, root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( face != nullptr );
    if ( face != nullptr )
        TESTLABS_CHECK( face->get_anchor() == ( fl7::gui::Anchor::Horizontal | fl7::gui::Anchor::Top ) );

    builder.clear_diagnostics();

    const Value bad_entry( mapping_t{
        { u8"type", Value( u8"label" ) },
        { u8"anchor", Value( sequence_t{ Value( u8"sideways" ) } ) },
    } );

    builder.build_face( bad_entry, root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_error_count(), size_t(1) );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() returns nullptr and reports an error for a missing or unknown type" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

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
    fl7::gui::config::register_stock_face_types( builder );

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

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() applies type-specific fields for Panel, CheckBox, TextField, and PictureBox" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    const xl7::graphics::textures::Texture2D::Id texture_id( 7, 1 );

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::TextureRegistry texture_registry;
    texture_registry.register_entry( u8"atlas", texture_id );
    fl7::gui::config::register_stock_face_types( builder, nullptr, &texture_registry );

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

    fl7::gui::Face* picture_box_face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"picture_box" ) },
        { u8"image", Value( mapping_t{
            { u8"texture_name", Value( u8"atlas" ) },
            { u8"uv_min", Value( mapping_t{ { u8"x", Value( 0.0 ) }, { u8"y", Value( 0.0 ) } } ) },
            { u8"uv_max", Value( mapping_t{ { u8"x", Value( 0.5 ) }, { u8"y", Value( 0.5 ) } } ) },
        } ) },
        { u8"image_scale_mode", Value( u8"zoom" ) },
    } ), root );
    auto* picture_box = dynamic_cast<fl7::gui::faces::PictureBox*>( picture_box_face );
    TESTLABS_CHECK( picture_box != nullptr );
    if ( picture_box != nullptr )
    {
        const fl7::gui::Image* image = picture_box->get_image();
        TESTLABS_CHECK( image != nullptr );
        if ( image != nullptr )
        {
            TESTLABS_CHECK( image->texture_id == texture_id );
            TESTLABS_CHECK_EQ_FLT( image->uv_max.x, 0.5f );
        }
        TESTLABS_CHECK( picture_box->get_image_scale_mode() == fl7::gui::ImageScaleMode::Zoom );
    }

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() resolves \"group\" into a shared RadioGroup for RadioButton, failing without one" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::RadioGroupRegistry radio_group_registry;
    fl7::gui::config::register_stock_face_types( builder, &radio_group_registry );

    fl7::gui::Face* first_face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"radio_button" ) },
        { u8"group", Value( u8"flavor" ) },
        { u8"checked", Value( true ) },
        { u8"text", Value( u8"Vanilla" ) },
    } ), root );
    auto* first = dynamic_cast<fl7::gui::faces::RadioButton*>( first_face );
    TESTLABS_CHECK( first != nullptr );
    if ( first != nullptr )
    {
        TESTLABS_CHECK( first->is_checked() );
        TESTLABS_CHECK( first->get_text() == U"Vanilla" );
    }

    fl7::gui::Face* second_face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"radio_button" ) },
        { u8"group", Value( u8"flavor" ) },
        { u8"checked", Value( true ) },
        { u8"text", Value( u8"Chocolate" ) },
    } ), root );
    auto* second = dynamic_cast<fl7::gui::faces::RadioButton*>( second_face );
    TESTLABS_CHECK( second != nullptr );
    if ( second != nullptr && first != nullptr )
    {
        TESTLABS_CHECK( second->is_checked() );
        TESTLABS_CHECK( !first->is_checked() ); // same group: checking the second unchecked the first
    }

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    builder.clear_diagnostics();

    // No "group": fails to construct, rather than building an ungrouped one.
    fl7::gui::Face* groupless_face = builder.build_face( Value( mapping_t{ { u8"type", Value( u8"radio_button" ) } } ), root );
    TESTLABS_CHECK( groupless_face == nullptr );
    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_error_count(), size_t(1) );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() applies type-specific fields for DropDown" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    fl7::gui::Face* face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"drop_down" ) },
        { u8"items", Value( sequence_t{
            Value( u8"First" ),
            Value( u8"Second" ),
            Value( u8"Third" ),
        } ) },
        { u8"selected_index", Value( 1 ) },
    } ), root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* drop_down = dynamic_cast<fl7::gui::faces::DropDown*>( face );
    TESTLABS_CHECK( drop_down != nullptr );
    if ( drop_down != nullptr )
    {
        TESTLABS_CHECK_EQ( drop_down->get_item_count(), 3 );
        TESTLABS_CHECK_EQ( drop_down->get_selected_index(), 1 );
        TESTLABS_CHECK( drop_down->get_display_text() == U"Second" );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() applies type-specific fields for ListBox" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    fl7::gui::Face* face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"list_box" ) },
        { u8"items", Value( sequence_t{
            Value( u8"First" ),
            Value( u8"Second" ),
            Value( u8"Third" ),
        } ) },
        { u8"row_height", Value( 32.0 ) },
        { u8"selected_index", Value( 1 ) },
    } ), root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* list_box = dynamic_cast<fl7::gui::faces::ListBox*>( face );
    TESTLABS_CHECK( list_box != nullptr );
    if ( list_box != nullptr )
    {
        TESTLABS_CHECK_EQ( list_box->get_item_count(), 3 );
        TESTLABS_CHECK_EQ_FLT( list_box->get_row_height(), 32.0f );
        TESTLABS_CHECK_EQ( list_box->get_selected_index(), 1 );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() constructs a Slider from \"orientation\"/\"value\"/\"min\"/\"max\" and applies its own type-specific fields" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    fl7::gui::Face* face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"slider" ) },
        { u8"orientation", Value( u8"vertical" ) },
        { u8"value", Value( 25.0 ) },
        { u8"min", Value( 0.0 ) },
        { u8"max", Value( 50.0 ) },
        { u8"step", Value( 5.0 ) },
        { u8"handle_fraction", Value( 0.25 ) },
    } ), root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* slider = dynamic_cast<fl7::gui::faces::Slider*>( face );
    TESTLABS_CHECK( slider != nullptr );
    if ( slider != nullptr )
    {
        TESTLABS_CHECK( slider->get_orientation() == fl7::gui::faces::Slider::Orientation::Vertical );
        TESTLABS_CHECK_EQ_FLT( slider->get_value(), 25.0f );
        TESTLABS_CHECK_EQ_FLT( slider->get_min(), 0.0f );
        TESTLABS_CHECK_EQ_FLT( slider->get_max(), 50.0f );
        TESTLABS_CHECK_EQ_FLT( slider->get_step(), 5.0f );
        TESTLABS_CHECK( slider->get_handle_fraction().has_value() );
        if ( slider->get_handle_fraction().has_value() )
            TESTLABS_CHECK_EQ_FLT( *slider->get_handle_fraction(), 0.25f );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() constructs a ScrollBar from \"orientation\"/\"visible_fraction\"/\"value\"/\"min\"/\"max\"/\"show_buttons\" and applies its own type-specific fields" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    fl7::gui::Face* face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"scroll_bar" ) },
        { u8"orientation", Value( u8"horizontal" ) },
        { u8"visible_fraction", Value( 0.5 ) },
        { u8"value", Value( 10.0 ) },
        { u8"min", Value( 0.0 ) },
        { u8"max", Value( 20.0 ) },
        { u8"show_buttons", Value( false ) },
        { u8"step", Value( 2.0 ) },
    } ), root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* scroll_bar = dynamic_cast<fl7::gui::faces::ScrollBar*>( face );
    TESTLABS_CHECK( scroll_bar != nullptr );
    if ( scroll_bar != nullptr )
    {
        TESTLABS_CHECK( scroll_bar->get_orientation() == fl7::gui::faces::ScrollBar::Orientation::Horizontal );
        TESTLABS_CHECK_EQ_FLT( scroll_bar->get_visible_fraction(), 0.5f );
        TESTLABS_CHECK_EQ_FLT( scroll_bar->get_value(), 10.0f );
        TESTLABS_CHECK_EQ_FLT( scroll_bar->get_min(), 0.0f );
        TESTLABS_CHECK_EQ_FLT( scroll_bar->get_max(), 20.0f );
        TESTLABS_CHECK( !scroll_bar->get_show_buttons() );
        TESTLABS_CHECK_EQ_FLT( scroll_bar->get_step(), 2.0f );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() applies type-specific fields for ScrollPanel" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    fl7::gui::Face* face = builder.build_face( Value( mapping_t{
        { u8"type", Value( u8"scroll_panel" ) },
        { u8"content_size", Value( mapping_t{ { u8"x", Value( 200.0 ) }, { u8"y", Value( 400.0 ) } } ) },
        { u8"wheel_step", Value( 20.0 ) },
        { u8"vertical_scroll_enabled", Value( false ) },
        { u8"horizontal_scroll_bar_visibility", Value( u8"always" ) },
    } ), root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* scroll_panel = dynamic_cast<fl7::gui::faces::ScrollPanel*>( face );
    TESTLABS_CHECK( scroll_panel != nullptr );
    if ( scroll_panel != nullptr )
    {
        TESTLABS_CHECK_EQ_FLT( scroll_panel->get_content_size().x, 200.0f );
        TESTLABS_CHECK_EQ_FLT( scroll_panel->get_content_size().y, 400.0f );
        TESTLABS_CHECK_EQ_FLT( scroll_panel->get_wheel_step(), 20.0f );
        TESTLABS_CHECK( !scroll_panel->get_vertical_scroll_enabled() );
        TESTLABS_CHECK( scroll_panel->get_horizontal_scroll_bar_visibility() == fl7::gui::ScrollBarVisibility::Always );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() targets a ScrollPanel's content area, not the panel itself, with \"layout\"/\"children\"" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    const Value entry( mapping_t{
        { u8"type", Value( u8"scroll_panel" ) },
        { u8"layout", Value( mapping_t{ { u8"type", Value( u8"box" ) } } ) },
        { u8"children", Value( sequence_t{
            Value( mapping_t{ { u8"type", Value( u8"panel" ) }, { u8"name", Value( u8"first" ) } } ),
        } ) },
    } );

    fl7::gui::Face* face = builder.build_face( entry, root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* scroll_panel = dynamic_cast<fl7::gui::faces::ScrollPanel*>( face );
    TESTLABS_CHECK( scroll_panel != nullptr );
    if ( scroll_panel != nullptr )
    {
        // The content area got the layout, not the panel itself (which isn't
        // even a `Container`, so has no `get_layout()` to begin with).
        auto* box_layout = dynamic_cast<fl7::gui::layout::BoxLayout*>( scroll_panel->get_content_area().get_layout() );
        TESTLABS_CHECK( box_layout != nullptr );
    }

    fl7::gui::Face* first = root.find_named_face( u8"first" );
    TESTLABS_CHECK( first != nullptr );
    if ( first != nullptr && scroll_panel != nullptr )
        TESTLABS_CHECK( first->get_parent() == &scroll_panel->get_content_area() );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() attaches a BoxLayout and adopts its children into it" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    const Value entry( mapping_t{
        { u8"type", Value( u8"container" ) },
        { u8"size", Value( mapping_t{ { u8"x", Value( 100.0 ) }, { u8"y", Value( 100.0 ) } } ) },
        { u8"layout", Value( mapping_t{
            { u8"type", Value( u8"box" ) },
            { u8"orientation", Value( u8"vertical" ) },
            { u8"gap", Value( 4.0 ) },
        } ) },
        { u8"children", Value( sequence_t{
            Value( mapping_t{ { u8"type", Value( u8"panel" ) }, { u8"name", Value( u8"first" ) } } ),
            Value( mapping_t{ { u8"type", Value( u8"panel" ) }, { u8"name", Value( u8"second" ) } } ),
        } ) },
    } );

    fl7::gui::Face* face = builder.build_face( entry, root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* container = dynamic_cast<fl7::gui::Container*>( face );
    TESTLABS_CHECK( container != nullptr );
    if ( container != nullptr )
    {
        auto* box_layout = dynamic_cast<fl7::gui::layout::BoxLayout*>( container->get_layout() );
        TESTLABS_CHECK( box_layout != nullptr );
        if ( box_layout != nullptr )
        {
            TESTLABS_CHECK( box_layout->get_orientation() == fl7::gui::layout::BoxLayout::Orientation::Vertical );
            TESTLABS_CHECK_EQ_FLT( box_layout->get_gap(), 4.0f );
        }
    }

    fl7::gui::Face* first = root.find_named_face( u8"first" );
    fl7::gui::Face* second = root.find_named_face( u8"second" );
    TESTLABS_CHECK( first != nullptr );
    TESTLABS_CHECK( second != nullptr );
    if ( first != nullptr && second != nullptr )
    {
        // Adopted into the BoxLayout's own sequence (and actually arranged by
        // it, stacked top to bottom with at least the fixed gap in between),
        // rather than left wherever Container::add_child() put them (both at
        // the same, default position).
        TESTLABS_CHECK( second->get_position().y - first->get_position().y >= 4.0f - 0.001f );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() applies \"layout_slot\" to a BoxLayout child's stretch, warning when the layout type doesn't support it" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    const Value box_entry( mapping_t{
        { u8"type", Value( u8"container" ) },
        { u8"layout", Value( mapping_t{ { u8"type", Value( u8"box" ) } } ) },
        { u8"children", Value( sequence_t{
            Value( mapping_t{ { u8"type", Value( u8"panel" ) }, { u8"name", Value( u8"stretched" ) },
                { u8"layout_slot", Value( mapping_t{ { u8"stretch", Value( 2.0 ) } } ) } } ),
        } ) },
    } );

    fl7::gui::Face* box_face = builder.build_face( box_entry, root );
    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* box_container = dynamic_cast<fl7::gui::Container*>( box_face );
    TESTLABS_CHECK( box_container != nullptr );
    if ( box_container != nullptr )
    {
        auto* box_layout = dynamic_cast<fl7::gui::layout::BoxLayout*>( box_container->get_layout() );
        TESTLABS_CHECK( box_layout != nullptr );

        fl7::gui::Face* stretched = root.find_named_face( u8"stretched" );
        TESTLABS_CHECK( stretched != nullptr );
        if ( box_layout != nullptr && stretched != nullptr )
        {
            TESTLABS_CHECK_EQ_FLT( box_layout->get_stretch( *stretched ), 2.0f );
        }
    }

    builder.clear_diagnostics();

    // A "layout_slot" is meaningless for a `DefaultLayout`: ignored, but with
    // a diagnostic warning rather than silently.
    const Value default_entry( mapping_t{
        { u8"type", Value( u8"container" ) },
        { u8"layout", Value( mapping_t{ { u8"type", Value( u8"default" ) } } ) },
        { u8"children", Value( sequence_t{
            Value( mapping_t{ { u8"type", Value( u8"panel" ) },
                { u8"layout_slot", Value( mapping_t{ { u8"stretch", Value( 2.0 ) } } ) } } ),
        } ) },
    } );

    builder.build_face( default_entry, root );
    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 1 );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() attaches a GridLayout and places its children via \"layout_slot\"" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    const Value entry( mapping_t{
        { u8"type", Value( u8"container" ) },
        { u8"size", Value( mapping_t{ { u8"x", Value( 200.0 ) }, { u8"y", Value( 200.0 ) } } ) },
        { u8"layout", Value( mapping_t{
            { u8"type", Value( u8"grid" ) },
            { u8"row_gap", Value( 4.0 ) },
            { u8"column_gap", Value( 6.0 ) },
        } ) },
        { u8"children", Value( sequence_t{
            Value( mapping_t{ { u8"type", Value( u8"panel" ) }, { u8"name", Value( u8"first" ) },
                { u8"layout_slot", Value( mapping_t{ { u8"row", Value( 0 ) }, { u8"column", Value( 0 ) } } ) } } ),
            Value( mapping_t{ { u8"type", Value( u8"panel" ) }, { u8"name", Value( u8"second" ) },
                { u8"layout_slot", Value( mapping_t{ { u8"row", Value( 1 ) }, { u8"column", Value( 1 ) } } ) } } ),
        } ) },
    } );

    fl7::gui::Face* face = builder.build_face( entry, root );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );

    auto* container = dynamic_cast<fl7::gui::Container*>( face );
    TESTLABS_CHECK( container != nullptr );
    if ( container != nullptr )
    {
        auto* grid_layout = dynamic_cast<fl7::gui::layout::GridLayout*>( container->get_layout() );
        TESTLABS_CHECK( grid_layout != nullptr );
        if ( grid_layout != nullptr )
        {
            TESTLABS_CHECK_EQ_FLT( grid_layout->get_row_gap(), 4.0f );
            TESTLABS_CHECK_EQ_FLT( grid_layout->get_column_gap(), 6.0f );
            TESTLABS_CHECK_EQ( grid_layout->get_row_count(), size_t( 2 ) );
            TESTLABS_CHECK_EQ( grid_layout->get_column_count(), size_t( 2 ) );
        }
    }

    fl7::gui::Face* first = root.find_named_face( u8"first" );
    fl7::gui::Face* second = root.find_named_face( u8"second" );
    TESTLABS_CHECK( first != nullptr );
    TESTLABS_CHECK( second != nullptr );
    if ( first != nullptr && second != nullptr )
    {
        // Placed at (0, 0) and (1, 1): arranged into the second row/column,
        // offset by at least that row's/column's own fixed gap.
        TESTLABS_CHECK( second->get_position().x - first->get_position().x >= 6.0f - 0.001f );
        TESTLABS_CHECK( second->get_position().y - first->get_position().y >= 4.0f - 0.001f );
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  build_face() warns and leaves a GridLayout child unplaced without \"row\"/\"column\"" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    const Value entry( mapping_t{
        { u8"type", Value( u8"container" ) },
        { u8"layout", Value( mapping_t{ { u8"type", Value( u8"grid" ) } } ) },
        { u8"children", Value( sequence_t{
            Value( mapping_t{ { u8"type", Value( u8"panel" ) }, { u8"name", Value( u8"orphan" ) } } ),
        } ) },
    } );

    fl7::gui::Face* face = builder.build_face( entry, root );
    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 1 );

    auto* container = dynamic_cast<fl7::gui::Container*>( face );
    TESTLABS_CHECK( container != nullptr );
    if ( container != nullptr )
    {
        auto* grid_layout = dynamic_cast<fl7::gui::layout::GridLayout*>( container->get_layout() );
        TESTLABS_CHECK( grid_layout != nullptr );
        if ( grid_layout != nullptr )
        {
            // Left unplaced: the grid never grew to accommodate it.
            TESTLABS_CHECK_EQ( grid_layout->get_row_count(), size_t( 0 ) );
        }
    }
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  FaceBuilder:  apply_frame_config() applies \"title\"/\"horizontal_resize_enabled\"/\"vertical_resize_enabled\" and FaceConfig's common fields onto an already-constructed Frame, and builds \"children\" into its content area" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;
    using dl7::config::sequence_t;

    fl7::gui::Container root;
    fl7::gui::config::FaceBuilder builder;
    fl7::gui::config::register_stock_face_types( builder );

    auto& frame = root.add_child<fl7::gui::faces::Frame>();

    const Value entry( mapping_t{
        { u8"title", Value( u8"Hello" ) },
        { u8"position", Value( mapping_t{ { u8"x", Value( 10.0 ) }, { u8"y", Value( 20.0 ) } } ) },
        { u8"horizontal_resize_enabled", Value( false ) },
        { u8"vertical_resize_enabled", Value( false ) },
        { u8"children", Value( sequence_t{
            Value( mapping_t{ { u8"type", Value( u8"panel" ) }, { u8"name", Value( u8"first" ) } } ),
        } ) },
    } );

    fl7::gui::config::apply_frame_config( builder, entry, frame );

    TESTLABS_CHECK_EQ( builder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( frame.get_title() == U"Hello" );
    TESTLABS_CHECK_EQ_FLT( frame.get_position().x, 10.0f );
    TESTLABS_CHECK_EQ_FLT( frame.get_position().y, 20.0f );
    TESTLABS_CHECK( !frame.get_horizontal_resize_enabled() );
    TESTLABS_CHECK( !frame.get_vertical_resize_enabled() );

    // "children" built into the content area, not the frame itself (which
    // isn't even a `Container`, so has no `add_child()` of its own to begin with).
    fl7::gui::Face* first = root.find_named_face( u8"first" );
    TESTLABS_CHECK( first != nullptr );
    if ( first != nullptr )
        TESTLABS_CHECK( first->get_parent() == &frame.get_content_area() );
}
