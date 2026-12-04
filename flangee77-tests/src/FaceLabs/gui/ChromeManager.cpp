
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/ChromeManager.h>

#include <XiaoLabs/graphics/textures/Texture2D.h>



TESTLABS_CASE( u8"FaceLabs:  gui:  ChromeManager:  get_chrome() creates an initially empty chrome on first access, and returns the same instance afterwards" )
{
    fl7::gui::ChromeManager manager;

    fl7::gui::NineSliceChrome& first = manager.get_chrome( u8"frame" );
    fl7::gui::NineSliceChrome& second = manager.get_chrome( u8"frame" );

    TESTLABS_CHECK( &first == &second );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ChromeManager:  get_chrome() works just as well for a chrome built up entirely in C++, never going through load_chrome() at all" )
{
    fl7::gui::ChromeManager manager;
    manager.get_chrome( u8"custom" ).inset.left = 4.0f;

    fl7::gui::NineSliceChrome* chrome = manager.find_chrome( u8"custom" );
    TESTLABS_CHECK( chrome != nullptr );
    if ( chrome != nullptr )
        TESTLABS_CHECK_EQ( chrome->inset.left, 4.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ChromeManager:  find_chrome() returns nullptr for an unknown name, without creating one" )
{
    fl7::gui::ChromeManager manager;

    TESTLABS_CHECK( manager.find_chrome( u8"unknown" ) == nullptr );

    fl7::gui::NineSliceChrome& created = manager.get_chrome( u8"frame" );
    TESTLABS_CHECK( manager.find_chrome( u8"frame" ) == &created );
    TESTLABS_CHECK( manager.find_chrome( u8"unknown" ) == nullptr ); // still, unaffected by the other name
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ChromeManager:  load_chrome() creates the chrome first if it doesn't exist yet, and returns it" )
{
    const xl7::graphics::textures::Texture2D::Id texture_id( 7, 1 );

    fl7::gui::ChromeManager manager;
    fl7::gui::config::TextureRegistry texture_registry;
    texture_registry.register_entry( u8"atlas", texture_id );

    TESTLABS_CHECK( manager.find_chrome( u8"frame" ) == nullptr );

    fl7::gui::config::NineSliceChromeConfig config;
    config.texture_name = u8"atlas";
    config.inset = fl7::gui::Padding(8.0f);
    fl7::gui::NineSliceChrome& chrome = manager.load_chrome( u8"frame", config, texture_registry );

    TESTLABS_CHECK_EQ( manager.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( manager.find_chrome( u8"frame" ) == &chrome );
    TESTLABS_CHECK( chrome.texture_id == texture_id );
    TESTLABS_CHECK_EQ( chrome.inset.left, 8.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ChromeManager:  load_chrome() called again overlays the same (already loaded) chrome in place, leaving a field it doesn't mention untouched" )
{
    fl7::gui::ChromeManager manager;
    fl7::gui::config::TextureRegistry texture_registry;

    fl7::gui::config::NineSliceChromeConfig first_config;
    first_config.sprite_size = ml7::Vector2f{16.0f, 16.0f};
    first_config.inset = fl7::gui::Padding(4.0f);
    fl7::gui::NineSliceChrome& first = manager.load_chrome( u8"frame", first_config, texture_registry );

    fl7::gui::config::NineSliceChromeConfig second_config;
    second_config.inset = fl7::gui::Padding(6.0f);
    fl7::gui::NineSliceChrome& second = manager.load_chrome( u8"frame", second_config, texture_registry );

    TESTLABS_CHECK( &first == &second ); // the same instance, reloaded in place

    TESTLABS_CHECK_EQ( second.sprite_size.x, 16.0f ); // kept
    TESTLABS_CHECK_EQ( second.inset.left, 6.0f ); // overlaid
}

TESTLABS_CASE( u8"FaceLabs:  gui:  ChromeManager:  get_diagnostics() reflects the most recent load_chrome() call" )
{
    fl7::gui::ChromeManager manager;
    fl7::gui::config::TextureRegistry texture_registry;

    fl7::gui::config::NineSliceChromeConfig config;
    config.texture_name = u8"unknown_texture";
    manager.load_chrome( u8"frame", config, texture_registry );

    TESTLABS_CHECK_EQ( manager.get_diagnostics().get_warning_count(), size_t(1) );
}
