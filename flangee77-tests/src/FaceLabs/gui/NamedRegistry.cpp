
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/NamedRegistry.h>



TESTLABS_CASE( u8"FaceLabs:  gui:  NamedRegistry:  find() on an unregistered name returns nullptr" )
{
    fl7::gui::NamedRegistry<int> registry;

    TESTLABS_CHECK( registry.find( u8"unknown" ) == nullptr );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  NamedRegistry:  register_entry() makes an entry findable by its exact name" )
{
    fl7::gui::NamedRegistry<int> registry;
    int value = 42;

    registry.register_entry( u8"answer", &value );

    TESTLABS_CHECK( registry.find( u8"answer" ) == &value );
    TESTLABS_CHECK( registry.find( u8"other" ) == nullptr );
}

TESTLABS_CASE( u8"FaceLabs:  gui:  NamedRegistry:  re-registering an existing name overwrites it, without any separate update operation" )
{
    fl7::gui::NamedRegistry<int> registry;
    int first = 1;
    int second = 2;

    registry.register_entry( u8"value", &first );
    TESTLABS_CHECK( registry.find( u8"value" ) == &first );

    registry.register_entry( u8"value", &second );
    TESTLABS_CHECK( registry.find( u8"value" ) == &second );
}
