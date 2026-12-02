
#include <TestLabs/TestSuite.h>

#include <FaceLabs/gui/ConfigBinding.h>

#include <DataLabs/config/Binder.h>
#include <DataLabs/config/Value.h>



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
