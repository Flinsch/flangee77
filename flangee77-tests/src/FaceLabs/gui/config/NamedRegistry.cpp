
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/config/NamedRegistry.h>



TESTLABS_CASE( u8"FaceLabs:  gui:  config:  NamedRegistry:  find() on an unregistered name returns nullptr, for a pointer-valued registry" )
{
    fl7::gui::config::NamedRegistry<int*> registry;

    TESTLABS_CHECK( registry.find( u8"unknown" ) == nullptr );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  NamedRegistry:  register_entry() makes an entry findable by its exact name, for a pointer-valued registry" )
{
    fl7::gui::config::NamedRegistry<int*> registry;
    int value = 42;

    registry.register_entry( u8"answer", &value );

    TESTLABS_CHECK( registry.find( u8"answer" ) == &value );
    TESTLABS_CHECK( registry.find( u8"other" ) == nullptr );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  NamedRegistry:  re-registering an existing name overwrites it, without any separate update operation" )
{
    fl7::gui::config::NamedRegistry<int*> registry;
    int first = 1;
    int second = 2;

    registry.register_entry( u8"value", &first );
    TESTLABS_CHECK( registry.find( u8"value" ) == &first );

    registry.register_entry( u8"value", &second );
    TESTLABS_CHECK( registry.find( u8"value" ) == &second );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  config:  NamedRegistry:  also works at a plain value type, not just a pointer, using T{} (rather than nullptr) as the \"not found\" result" )
{
    fl7::gui::config::NamedRegistry<int> registry;

    TESTLABS_CHECK_EQ( registry.find( u8"unknown" ), 0 );

    registry.register_entry( u8"answer", 42 );
    TESTLABS_CHECK_EQ( registry.find( u8"answer" ), 42 );
    TESTLABS_CHECK_EQ( registry.find( u8"other" ), 0 );
}
