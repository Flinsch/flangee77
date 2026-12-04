
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/Container.h>
#include <FaceLabs/gui/Shell.h>
#include <FaceLabs/gui/Theme.h>
#include <FaceLabs/gui/faces/Button.h>
#include <FaceLabs/gui/faces/Panel.h>

#include <XiaoLabs/graphics/Color.h>

#include "../shared.h"
#include "./shared.h"



// #############################################################################
// Style override vs. theme resolution precedence (get_effective_style())
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  a face's own style override is returned directly from get_effective_style(), regardless of theme or shell; clearing it falls back to a default-constructed Style" )
{
    fl7::gui::faces::Panel panel; // no Shell at all

    fl7::gui::Style style_override;
    style_override.background_color = {1.0f, 0.0f, 0.0f, 1.0f};
    panel.set_style_override(style_override);

    TESTLABS_CHECK_EQ( panel.get_effective_style().background_color, style_override.background_color );

    panel.clear_style_override();
    TESTLABS_CHECK_EQ( panel.get_effective_style().background_color, fl7::gui::Style{}.background_color );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  with no theme assigned to the shell, a themed face still falls through to the nearest ancestor's explicit style override, right through an anonymous (role-less) descendant in between" )
{
    f77_tests::gui::NullRenderer renderer;
    f77_tests::gui::SimulatedInput input;
    fl7::gui::Shell shell(&renderer, &input.mouse, &input.keyboard); // get_theme() stays nullptr

    auto& panel = shell.add_face<fl7::gui::faces::Panel>(); // themed ("panel")
    fl7::gui::Style style_override;
    style_override.background_color = {1.0f, 0.0f, 0.0f, 1.0f};
    panel.set_style_override(style_override);

    auto& container = panel.add_child<fl7::gui::Container>(); // no theme role of its own
    auto& button = container.add_child<fl7::gui::faces::Button>(U"Caption"); // themed ("button")

    TESTLABS_CHECK_EQ( container.get_effective_style().background_color, style_override.background_color );
    TESTLABS_CHECK_EQ( button.get_effective_style().background_color, style_override.background_color );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  once the shell has a theme assigned, a themed descendant resolves via the theme instead, no longer inheriting the ancestor's override; an anonymous descendant still inherits it" )
{
    f77_tests::gui::NullRenderer renderer;
    f77_tests::gui::SimulatedInput input;
    fl7::gui::Shell shell(&renderer, &input.mouse, &input.keyboard);

    fl7::gui::Theme theme; // deliberately left empty: no "button" level configured at all
    shell.set_theme(&theme);

    auto& panel = shell.add_face<fl7::gui::faces::Panel>();
    fl7::gui::Style style_override;
    style_override.background_color = {1.0f, 0.0f, 0.0f, 1.0f};
    panel.set_style_override(style_override);

    auto& container = panel.add_child<fl7::gui::Container>();
    auto& button = container.add_child<fl7::gui::faces::Button>(U"Caption");

    TESTLABS_CHECK_EQ( container.get_effective_style().background_color, style_override.background_color ); // still anonymous: still inherits

    // Resolved via the (empty) theme now, not inherited: falls all the way to
    // Style's own hard-coded default, NOT the Panel's override.
    TESTLABS_CHECK_EQ( button.get_effective_style().background_color, fl7::gui::Style{}.background_color );
}



// #############################################################################
// Hovered/pressed theme overlays tracking Shell's live interaction state
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  dragging off a pressed face cancels its visual hovered/pressed overlay (without losing the mouse capture itself); dragging back onto it reinstates it" )
{
    f77_tests::gui::NullRenderer renderer;
    f77_tests::gui::SimulatedInput input;
    fl7::gui::Shell shell(&renderer, &input.mouse, &input.keyboard);

    const xl7::graphics::Color base_background{0.2f, 0.2f, 0.2f, 1.0f};
    const xl7::graphics::Color hovered_background{0.4f, 0.4f, 0.4f, 1.0f};
    const xl7::graphics::Color pressed_background{0.5f, 0.5f, 0.5f, 1.0f};

    fl7::gui::Theme theme;
    fl7::gui::ThemeLevel& level = theme.get_level(u8"button");
    level.background_color = base_background;
    level.hovered = fl7::gui::ThemeOverlay{};
    level.hovered->background_color = hovered_background;
    level.pressed = fl7::gui::ThemeOverlay{};
    level.pressed->background_color = pressed_background;
    shell.set_theme(&theme);

    auto& button = shell.add_face<fl7::gui::faces::Button>(U"Caption");
    button.set_position({0.0f, 0.0f});
    button.set_size({50.0f, 20.0f});

    TESTLABS_CHECK_EQ( button.get_effective_style().background_color, base_background );

    input.move_mouse_to({25.0f, 10.0f}); // hover
    shell.update();
    TESTLABS_CHECK_EQ( button.get_effective_style().background_color, hovered_background );

    input.set_button_down(xl7::input::MouseButton::Left, true); // press: now hovered AND pressed
    shell.update();
    TESTLABS_CHECK_EQ( button.get_effective_style().background_color, pressed_background );

    input.move_mouse_to({500.0f, 500.0f}); // drag off, button still held
    shell.update();
    TESTLABS_CHECK( shell.get_pressed_face() == static_cast<fl7::gui::Face*>(&button) ); // capture persists
    TESTLABS_CHECK_EQ( button.get_effective_style().background_color, base_background ); // visually neither hovered nor pressed anymore

    input.move_mouse_to({25.0f, 10.0f}); // drag back on, still held
    shell.update();
    TESTLABS_CHECK_EQ( button.get_effective_style().background_color, pressed_background ); // reinstated

    input.set_button_down(xl7::input::MouseButton::Left, false); // release, still hovering it
    shell.update();
    TESTLABS_CHECK_EQ( button.get_effective_style().background_color, hovered_background );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  while a press is captured on one face, hovering a different face doesn't visually light that other face up either" )
{
    f77_tests::gui::NullRenderer renderer;
    f77_tests::gui::SimulatedInput input;
    fl7::gui::Shell shell(&renderer, &input.mouse, &input.keyboard);

    const xl7::graphics::Color base_background{0.2f, 0.2f, 0.2f, 1.0f};
    const xl7::graphics::Color hovered_background{0.4f, 0.4f, 0.4f, 1.0f};

    fl7::gui::Theme theme;
    fl7::gui::ThemeLevel& level = theme.get_level(u8"button");
    level.background_color = base_background;
    level.hovered = fl7::gui::ThemeOverlay{};
    level.hovered->background_color = hovered_background;
    shell.set_theme(&theme);

    auto& button_a = shell.add_face<fl7::gui::faces::Button>(U"A");
    button_a.set_position({0.0f, 0.0f});
    button_a.set_size({50.0f, 20.0f});
    auto& button_b = shell.add_face<fl7::gui::faces::Button>(U"B");
    button_b.set_position({100.0f, 0.0f});
    button_b.set_size({50.0f, 20.0f});

    input.move_mouse_to({25.0f, 10.0f}); // hover and press button_a
    shell.update();
    input.set_button_down(xl7::input::MouseButton::Left, true);
    shell.update();
    TESTLABS_CHECK_EQ( button_a.get_effective_style().background_color, hovered_background ); // still hovering it, held in place (delta == 0): no "pressed" overlay configured here

    input.move_mouse_to({125.0f, 10.0f}); // now hovering button_b, while button_a is still captured
    shell.update();

    TESTLABS_CHECK( shell.get_hovered_face() == static_cast<fl7::gui::Face*>(&button_b) );
    TESTLABS_CHECK( shell.get_pressed_face() == static_cast<fl7::gui::Face*>(&button_a) );
    TESTLABS_CHECK_EQ( button_a.get_effective_style().background_color, base_background ); // no longer hovered itself
    TESTLABS_CHECK_EQ( button_b.get_effective_style().background_color, base_background ); // hovered, but a press is captured elsewhere

    input.set_button_down(xl7::input::MouseButton::Left, false);
    shell.update();
}



// #############################################################################
// Preferred/minimum size (get_preferred_size()/get_minimum_size(),
// get_effective_preferred_size()/get_effective_minimum_size())
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  without an explicit override, get_preferred_size()/get_minimum_size() default to {0, 0}; so does get_effective_preferred_size()/get_effective_minimum_size(), absent a calculated size too (e.g. a plain Container has none)" )
{
    fl7::gui::Container container;
    TESTLABS_CHECK_EQ_FLT( container.get_preferred_size().x, 0.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_preferred_size().y, 0.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_minimum_size().x, 0.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_minimum_size().y, 0.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_preferred_size().x, 0.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_minimum_size().x, 0.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  set_preferred_size()/set_minimum_size() set exactly what get_preferred_size()/get_minimum_size() then return, verbatim, no merging; get_effective_preferred_size()/get_effective_minimum_size() merge them with the calculated size (here: {0, 0}, a plain Container has none) instead, independently per component (<= 0 defers to the calculated size there)" )
{
    fl7::gui::Container container;

    container.set_preferred_size({100.0f, 50.0f});
    TESTLABS_CHECK_EQ_FLT( container.get_preferred_size().x, 100.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_preferred_size().y, 50.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_preferred_size().x, 100.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_preferred_size().y, 50.0f );

    container.set_preferred_size({100.0f, 0.0f}); // y <= 0.
    TESTLABS_CHECK_EQ_FLT( container.get_preferred_size().y, 0.0f ); // Exactly what was set...
    TESTLABS_CHECK_EQ_FLT( container.get_effective_preferred_size().y, 0.0f ); // ...deferred to the calculated size here too, which is also 0.

    container.set_minimum_size({10.0f, -5.0f});
    TESTLABS_CHECK_EQ_FLT( container.get_minimum_size().x, 10.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_minimum_size().y, -5.0f ); // Exactly what was set, negative and all.
    TESTLABS_CHECK_EQ_FLT( container.get_effective_minimum_size().x, 10.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_minimum_size().y, 0.0f ); // Negative also counts as deferred.
}



// #############################################################################
// Padding (Style::padding, get_effective_padding())
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  without a style override (or theme), get_effective_padding() defaults to {0, 0, 0, 0}; a style override's own padding is returned verbatim" )
{
    fl7::gui::Container container;
    TESTLABS_CHECK_EQ_FLT( container.get_effective_padding().left, 0.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_padding().top, 0.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_padding().right, 0.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_padding().bottom, 0.0f );

    fl7::gui::Style style_override;
    style_override.padding = fl7::gui::Padding(2.0f, 4.0f, 6.0f, 8.0f);
    container.set_style_override(style_override);

    TESTLABS_CHECK_EQ_FLT( container.get_effective_padding().left, 2.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_padding().top, 4.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_padding().right, 6.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_padding().bottom, 8.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  get_effective_preferred_size()/get_effective_minimum_size() add get_effective_padding() on top of the calculated component (here: {0, 0}, a plain Container has none), but NOT on top of an explicit override (assumed to already have been picked with padding in mind)" )
{
    fl7::gui::Container container;

    fl7::gui::Style style_override;
    style_override.padding = fl7::gui::Padding(10.0f, 5.0f, 10.0f, 5.0f); // left/right 10, top/bottom 5.
    container.set_style_override(style_override);

    // No explicit preferred/minimum size override set: the calculated component
    // (here: {0, 0}) plus padding alone.
    TESTLABS_CHECK_EQ_FLT( container.get_effective_preferred_size().x, 20.0f ); // 10 + 10
    TESTLABS_CHECK_EQ_FLT( container.get_effective_preferred_size().y, 10.0f ); // 5 + 5
    TESTLABS_CHECK_EQ_FLT( container.get_effective_minimum_size().x, 20.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_minimum_size().y, 10.0f );

    // An explicit override, once set, is left untouched: NOT inflated by padding.
    container.set_preferred_size({100.0f, 50.0f});
    TESTLABS_CHECK_EQ_FLT( container.get_effective_preferred_size().x, 100.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_preferred_size().y, 50.0f );

    container.set_minimum_size({30.0f, 15.0f});
    TESTLABS_CHECK_EQ_FLT( container.get_effective_minimum_size().x, 30.0f );
    TESTLABS_CHECK_EQ_FLT( container.get_effective_minimum_size().y, 15.0f );
}



// #############################################################################
// Naming (get_name()/set_name(), find_named_face())
// #############################################################################

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  a face starts out unnamed; set_name()/get_name() round-trip; find_named_face() matches only its own name, not an empty one" )
{
    fl7::gui::Container container;
    TESTLABS_CHECK( container.get_name().empty() );
    TESTLABS_CHECK( container.find_named_face( u8"" ) == nullptr ); // unnamed never matches, not even an empty search

    container.set_name( u8"panel" );
    TESTLABS_CHECK( container.get_name() == u8"panel" );
    TESTLABS_CHECK( container.find_named_face( u8"panel" ) == static_cast<fl7::gui::Face*>(&container) );
    TESTLABS_CHECK( container.find_named_face( u8"other" ) == nullptr );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  Face:  find_named_face() recurses depth-first into a collection's children if the collection itself isn't the match" )
{
    fl7::gui::Container root;
    auto& inner = root.add_child<fl7::gui::Container>();
    auto& button = inner.add_child<fl7::gui::faces::Button>(U"Caption");
    button.set_name( u8"ok_button" );

    TESTLABS_CHECK( root.find_named_face( u8"ok_button" ) == static_cast<fl7::gui::Face*>(&button) );
    TESTLABS_CHECK( inner.find_named_face( u8"ok_button" ) == static_cast<fl7::gui::Face*>(&button) );
    TESTLABS_CHECK( root.find_named_face( u8"unknown" ) == nullptr );
}
