
#include <TestLabs/TestSuite.h>

#include <MathLabs/ConfigBinding.h>

#include <DataLabs/config/Binder.h>
#include <DataLabs/config/Value.h>



// #############################################################################
// Vector2 (see `MathLabs/ConfigBinding.h`).
// #############################################################################

TESTLABS_CASE( u8"MathLabs:  ConfigBinding:  Vector2:  load" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    ml7::Vector2f vector( 1.0f, 2.0f );

    binder.load( Value( mapping_t{
        { u8"x", Value( 10.0 ) },
        { u8"y", Value( 20.0 ) },
    } ), vector );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( vector.x, 10.0f );
    TESTLABS_CHECK_EQ( vector.y, 20.0f );
}

TESTLABS_CASE( u8"MathLabs:  ConfigBinding:  Vector2:  load (overlay: a key not mentioned keeps its value)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    ml7::Vector2f vector( 1.0f, 2.0f );

    binder.load( Value( mapping_t{
        { u8"y", Value( 20.0 ) },
    } ), vector );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( vector.x, 1.0f );
    TESTLABS_CHECK_EQ( vector.y, 20.0f );
}

TESTLABS_CASE( u8"MathLabs:  ConfigBinding:  Vector2:  save" )
{
    const ml7::Vector2f vector( 1.0f, 2.0f );

    dl7::config::Binder binder;
    const auto value = binder.save( vector );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( value.at( u8"x" ).as_float(), 1.0 );
    TESTLABS_CHECK_EQ( value.at( u8"y" ).as_float(), 2.0 );
}

TESTLABS_CASE( u8"MathLabs:  ConfigBinding:  Vector2:  round trip" )
{
    const ml7::Vector2f source( 1.0f, 2.0f );

    dl7::config::Binder binder;
    const auto value = binder.save( source );

    ml7::Vector2f target;
    binder.load( value, target );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( target.x, source.x );
    TESTLABS_CHECK_EQ( target.y, source.y );
}


// The number shorthand only ever applies to a field *of* a mapping (see
// `Binder::_load_value`): the top-level value passed to `Binder::load()` must
// always be a mapping itself. So, to exercise it, `Vector2` needs to be a field
// of some enclosing struct, hence this fixture.
namespace vector2_binding_test {

    struct Holder
    {
        ml7::Vector2f scaling;
    };

} // namespace vector2_binding_test

namespace dl7::config {

    template <>
    struct Binding<vector2_binding_test::Holder>
    {
        static constexpr auto fields = std::make_tuple(
            field( u8"scaling", &vector2_binding_test::Holder::scaling ) );
    };

} // namespace dl7::config

TESTLABS_CASE( u8"MathLabs:  ConfigBinding:  Vector2:  NumberBinding:  load (a plain number, as a uniform shorthand)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    vector2_binding_test::Holder holder;

    binder.load( Value( mapping_t{ { u8"scaling", Value( 2.0 ) } } ), holder );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( holder.scaling.x, 2.0f );
    TESTLABS_CHECK_EQ( holder.scaling.y, 2.0f );
}

TESTLABS_CASE( u8"MathLabs:  ConfigBinding:  Vector2:  NumberBinding:  load (a numeric string, same leniency as any other number)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    vector2_binding_test::Holder holder;

    binder.load( Value( mapping_t{ { u8"scaling", Value( u8"2" ) } } ), holder );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( holder.scaling.x, 2.0f );
    TESTLABS_CHECK_EQ( holder.scaling.y, 2.0f );
}

TESTLABS_CASE( u8"MathLabs:  ConfigBinding:  Vector2:  NumberBinding:  load (a mapping still goes through the normal fields)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    vector2_binding_test::Holder holder;

    binder.load( Value( mapping_t{ { u8"scaling", Value( mapping_t{
        { u8"x", Value( 3.0 ) },
        { u8"y", Value( 4.0 ) },
    } ) } } ), holder );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_count(), 0 );
    TESTLABS_CHECK_EQ( holder.scaling.x, 3.0f );
    TESTLABS_CHECK_EQ( holder.scaling.y, 4.0f );
}

TESTLABS_CASE( u8"MathLabs:  ConfigBinding:  Vector2:  NumberBinding:  load (neither a mapping nor a number, keeping the field as it was)" )
{
    using dl7::config::Value;
    using dl7::config::mapping_t;

    dl7::config::Binder binder;
    vector2_binding_test::Holder holder;
    holder.scaling = ml7::Vector2f( 1.0f, 2.0f );

    binder.load( Value( mapping_t{ { u8"scaling", Value( true ) } } ), holder );

    TESTLABS_CHECK_EQ( binder.get_diagnostics().get_error_count(), 1 );
    if ( !binder.get_diagnostics().get_all().empty() )
        TESTLABS_CHECK_EQ( binder.get_diagnostics().get_all().front().message, u8"scaling: A mapping or number is expected here." );
    TESTLABS_CHECK_EQ( holder.scaling.x, 1.0f );
    TESTLABS_CHECK_EQ( holder.scaling.y, 2.0f );
}
