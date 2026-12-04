
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/config/ChromeLoader.h>

#include <XiaoLabs/graphics/textures/Texture2D.h>



TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ChromeLoader:  load() resolves texture_name via the registry and overlays every other field directly" )
{
    const xl7::graphics::textures::Texture2D::Id texture_id( 7, 1 );

    fl7::gui::config::TextureRegistry texture_registry;
    texture_registry.register_entry( u8"atlas", texture_id );

    fl7::gui::config::NineSliceChromeConfig config;
    config.texture_name = u8"atlas";
    config.uv_min = ml7::Vector2f{0.0f, 0.0f};
    config.uv_max = ml7::Vector2f{0.5f, 0.5f};
    config.sprite_size = ml7::Vector2f{32.0f, 32.0f};
    config.inset = fl7::gui::Padding(8.0f);

    fl7::gui::NineSliceChrome chrome{};
    fl7::gui::config::ChromeLoader loader;
    loader.load( config, texture_registry, chrome );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK( chrome.texture_id == texture_id );
    TESTLABS_CHECK_EQ( chrome.uv_max.x, 0.5f );
    TESTLABS_CHECK_EQ( chrome.sprite_size.x, 32.0f );
    TESTLABS_CHECK_EQ( chrome.inset.left, 8.0f );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ChromeLoader:  load() leaves a field the configuration doesn't mention untouched, overlaying on top of whatever a chrome already has" )
{
    fl7::gui::config::TextureRegistry texture_registry;

    fl7::gui::NineSliceChrome chrome{};
    chrome.inset = fl7::gui::Padding(5.0f);
    chrome.sprite_size = ml7::Vector2f{10.0f, 10.0f};

    fl7::gui::config::NineSliceChromeConfig config;
    config.inset = fl7::gui::Padding(3.0f);

    fl7::gui::config::ChromeLoader loader;
    loader.load( config, texture_registry, chrome );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( chrome.sprite_size.x, 10.0f ); // kept, not mentioned by config
    TESTLABS_CHECK_EQ( chrome.inset.left, 3.0f ); // overlaid
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  ChromeLoader:  load() reports an unknown texture name as a warning and leaves texture_id untouched" )
{
    fl7::gui::config::TextureRegistry texture_registry;

    const xl7::graphics::textures::Texture2D::Id original_texture_id( 1, 1 );
    fl7::gui::NineSliceChrome chrome{};
    chrome.texture_id = original_texture_id;

    fl7::gui::config::NineSliceChromeConfig config;
    config.texture_name = u8"unknown_texture";

    fl7::gui::config::ChromeLoader loader;
    loader.load( config, texture_registry, chrome );

    TESTLABS_CHECK_EQ( loader.get_diagnostics().get_warning_count(), size_t(1) );
    TESTLABS_CHECK( chrome.texture_id == original_texture_id );

    const auto& all = loader.get_diagnostics().get_all();
    TESTLABS_CHECK_EQ( all.size(), size_t(1) );
    if ( all.size() == 1 )
        TESTLABS_CHECK_EQ( all[0].message, u8"Unknown texture name 'unknown_texture'." );
}
