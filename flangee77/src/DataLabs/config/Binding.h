#ifndef DL7_CONFIG_BINDING_H
#define DL7_CONFIG_BINDING_H

#include "./types.h"

#include <concepts>
#include <type_traits>



namespace dl7::config {



/**
 * One field of a structure: the key it goes by in a configuration file, and the
 * member it is.
 */
template <typename Tstruct, typename Tmember>
struct Field
{
    cl7::u8string_view key;
    Tmember Tstruct::* member;
};

/**
 * Describes one field of a structure, for a `Binding`'s field tuple.
 */
template <typename Tstruct, typename Tmember>
constexpr Field<Tstruct, Tmember> field(cl7::u8string_view key, Tmember Tstruct::* member)
{
    return {key, member};
}



/**
 * Describes how a structure maps onto a configuration value. Specialize it for the
 * structure in question and give it a `fields` tuple built from `field()`:
 *
 *     namespace dl7::config {
 *         template <>
 *         struct Binding<xl7::Config::Video>
 *         {
 *             static constexpr auto fields = std::make_tuple(
 *                 field(u8"driver_name", &xl7::Config::Video::driver_name),
 *                 field(u8"vsync_enabled", &xl7::Config::Video::vsync_enabled));
 *         };
 *     }
 *
 * Deliberately non-intrusive: the structure itself needs to know nothing about any
 * of this, which keeps it free of the dependency and works for structures that
 * cannot be changed at all. The same description drives reading and writing, so
 * there is only ever one list of fields to keep up to date.
 */
template <typename Tstruct>
struct Binding;



/**
 * One value of an enumeration: the name it goes by in a configuration file, and the
 * value it is.
 */
template <typename Tenum>
struct EnumValue
{
    cl7::u8string_view name;
    Tenum value;
};

/**
 * Describes one value of an enumeration, for an `EnumNames`' name tuple.
 */
template <typename Tenum>
constexpr EnumValue<Tenum> enum_value(cl7::u8string_view name, Tenum value)
{
    return {name, value};
}



/**
 * Maps an enumeration's values onto the names they go by in a configuration file.
 * Specialize it and give it a `names` tuple built from `enum_value()`. Without such
 * a specialization an enumeration cannot be bound at all, there being no sensible
 * way to guess what its values should be called.
 */
template <typename Tenum>
struct EnumNames;



/**
 * Satisfied by structures that have a `Binding` specialization, i.e., the ones that
 * can be read and written as a mapping.
 */
template <typename T>
concept bound_struct = requires { Binding<T>::fields; };

/**
 * Satisfied by enumerations that have an `EnumNames` specialization.
 */
template <typename T>
concept named_enum = std::is_enum_v<T> && requires { EnumNames<T>::names; };



/**
 * Describes how a scalar type that is not a struct of named fields (e.g., a color)
 * reads from and writes as a single string in a configuration value, rather than
 * as a mapping. Specialize it and give it `to_string`/`from_string`:
 *
 *     namespace dl7::config {
 *         template <>
 *         struct StringBinding<xl7::graphics::Color>
 *         {
 *             static cl7::u8string to_string(const xl7::graphics::Color& value);
 *             static bool from_string(cl7::u8string_view string, xl7::graphics::Color& target);
 *         };
 *     }
 *
 * `from_string` returns whether the string was valid, leaving the target untouched
 * if not, same as any other field that fails to read.
 */
template <typename T>
struct StringBinding;

/**
 * Satisfied by a type with a `StringBinding` specialization.
 */
template <typename T>
concept string_convertible = requires(const T& value, T& target, cl7::u8string_view string) {
    { StringBinding<T>::to_string(value) } -> std::convertible_to<cl7::u8string>;
    { StringBinding<T>::from_string(string, target) } -> std::convertible_to<bool>;
};



/**
 * Describes how a plain number reads as a shorthand for a structure that
 * would otherwise only read from a mapping of its own named fields (e.g., a
 * uniform `Padding`, the same way its own C++ constructor already accepts a
 * single float for "the same on every side"). Specialize it and give it
 * `from_number`:
 *
 *     namespace dl7::config {
 *         template <>
 *         struct NumberBinding<fl7::gui::Padding>
 *         {
 *             static bool from_number(float_t number, fl7::gui::Padding& target);
 *         };
 *     }
 *
 * Only ever consulted on load, and only when the value isn't a mapping to
 * begin with: a mapping always goes through the structure's own `Binding`
 * fields as usual, the number being purely a shorthand for the common case
 * where they would all end up the same anyway. `from_number` returns whether
 * the number was valid, leaving the target untouched if not, same as any
 * other field that fails to read. There is no corresponding write side:
 * `Binder::save()` always writes the full mapping, never collapses it back
 * into a number.
 */
template <typename T>
struct NumberBinding;

/**
 * Satisfied by a type with a `NumberBinding` specialization.
 */
template <typename T>
concept number_convertible = requires(float_t number, T& target) {
    { NumberBinding<T>::from_number(number, target) } -> std::convertible_to<bool>;
};



} // namespace dl7::config

#endif // DL7_CONFIG_BINDING_H
