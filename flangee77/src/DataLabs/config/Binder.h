#ifndef DL7_CONFIG_BINDER_H
#define DL7_CONFIG_BINDER_H

#include "./Value.h"
#include "./Binding.h"

#include <DataLabs/syntax/Diagnostics.h>

#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>



namespace dl7::config {



namespace detail {

    template <typename T>
    constexpr bool always_false = false;


    template <typename T>
    struct is_bound_sequence : std::false_type {};

    template <typename T, typename Tallocator>
    struct is_bound_sequence<std::vector<T, Tallocator>> : std::true_type {};

    /**
     * Satisfied by the containers a sequence is read into and written from. A
     * string is one too, technically, which is why it is dealt with first.
     */
    template <typename T>
    concept bound_sequence = is_bound_sequence<T>::value;


    template <typename T>
    struct is_bound_optional : std::false_type {};

    template <typename T>
    struct is_bound_optional<std::optional<T>> : std::true_type {};

    /**
     * Satisfied by `std::optional<T>`, for a field that may or may not be set at
     * its own level, independently of whatever its inner `T` is (a struct, an enum,
     * a string, a number, a boolean).
     */
    template <typename T>
    concept bound_optional = is_bound_optional<T>::value;


    template <typename T>
    struct is_bound_map : std::false_type {};

    template <typename Tvalue, typename Thash, typename Tkeyeq, typename Tallocator>
    struct is_bound_map<std::unordered_map<string_t, Tvalue, Thash, Tkeyeq, Tallocator>> : std::true_type {};

    /**
     * Satisfied by an `std::unordered_map` keyed by `string_t`, for a field whose
     * keys are themselves part of what the configuration states (e.g., one entry
     * per face-type/role), rather than a fixed, named set of fields a `Binding`
     * could enumerate.
     */
    template <typename T>
    concept bound_map = is_bound_map<T>::value;

} // namespace detail



/**
 * Reads configuration values into native structures and writes them back out, both
 * driven by the same `Binding` description.
 *
 * Reading lays a configuration over what the structure already holds, which is what
 * makes a structure's own defaults the defaults of the configuration: a field the
 * value does not mention keeps what it had, silently, that being the normal case
 * for a configuration file that only states what differs. What does get reported is
 * a key no field answers to (a typo, most likely) and a value a field cannot take
 * (an error, the field keeping its default).
 *
 * Scalars are read leniently where a format leaves no choice: INI and XML have no
 * types to speak of and hand everything over as a string, so a string that reads as
 * a number or a boolean is accepted for a field of that type.
 *
 * A field can also be `std::optional<T>`, for any bindable `T`: absence still means
 * what it always means for that field (left as it was), while an explicit null
 * resets it to not-set, letting one configuration layer deliberately undo what an
 * earlier layer set rather than merely leaving it be. Saving an unset optional
 * field leaves it out of the mapping entirely rather than writing it as an explicit
 * null, the same "state only what differs" idea applied to writing.
 *
 * A field can also be an `std::unordered_map<string_t, T>`, for entries whose keys
 * are themselves part of what the configuration states rather than a fixed set a
 * `Binding` could enumerate. Unlike a sequence (replaced wholesale, since stating a
 * list means that list), a map is overlaid entry by entry, keyed by name: a key the
 * value does not mention keeps whatever entry the map already had under it, and a
 * key it does mention is loaded onto that entry (or a freshly default-constructed
 * one, if there wasn't one yet) rather than replacing it outright, the same
 * overlay the rest of this class gives struct fields.
 *
 * A field can also be any type with a `StringBinding` specialization, for a scalar
 * that is not a struct of named fields but still reads from and writes as a single
 * string (e.g., a color as a hex string) rather than a mapping.
 *
 * A struct that also has a `NumberBinding` specialization additionally accepts a
 * plain number as a shorthand on load (e.g., a uniform `Padding`), for the common
 * case where its fields would all end up the same anyway; this only ever applies
 * to reading, `save()` always writing the full mapping.
 */
class Binder
{

public:
    /**
     * Reads the given configuration value into the given structure, leaving every
     * field the value does not mention as it was. Whatever there is to complain
     * about ends up in the diagnostics, which are cleared beforehand.
     */
    template <bound_struct Tstruct>
    void load(const Value& value, Tstruct& target)
    {
        _diagnostics.clear();
        _load_struct(value, target, {});
    }

    /**
     * Builds a configuration value from the given structure. Whatever there is to
     * complain about ends up in the diagnostics, which are cleared beforehand.
     */
    template <bound_struct Tstruct>
    Value save(const Tstruct& source)
    {
        _diagnostics.clear();
        return _save_struct(source);
    }

    /**
     * Returns the diagnostics of the most recent `load` or `save` call.
     */
    const syntax::Diagnostics& get_diagnostics() const noexcept { return _diagnostics; }



private:

    // #############################################################################
    // Reading
    // #############################################################################

    template <bound_struct Tstruct>
    void _load_struct(const Value& value, Tstruct& target, const string_t& path)
    {
        if (!value.is_mapping())
        {
            _error(u8"A mapping is expected here.", path);
            return;
        }

        const mapping_t& mapping = value.as_mapping();

        std::apply([&](const auto&... fields)
        {
            (_load_field(mapping, target, fields, path), ...);
        }, Binding<Tstruct>::fields);

        _report_unknown_keys<Tstruct>(mapping, path);
    }

    template <typename Tstruct, typename Tfield>
    void _load_field(const mapping_t& mapping, Tstruct& target, const Tfield& field, const string_t& path)
    {
        const auto it = mapping.find(field.key);

        // A field the value does not mention keeps what it had.
        if (it == mapping.end())
            return;

        _load_value(it->second, target.*(field.member), _extend(path, field.key)); // NOLINT(readability-redundant-parentheses): For readability.
    }

    template <typename Tstruct>
    void _report_unknown_keys(const mapping_t& mapping, const string_t& path)
    {
        for (const auto& p : mapping)
        {
            bool known = false;

            std::apply([&](const auto&... fields)
            {
                ((known = known || fields.key == p.first), ...);
            }, Binding<Tstruct>::fields);

            if (!known)
                _warning(u8"Unknown key.", _extend(path, p.first));
        }
    }

    template <typename T>
    void _load_value(const Value& value, T& target, const string_t& path)
    {
        if constexpr (detail::bound_optional<T>)
            _load_optional(value, target, path);
        else if constexpr (bound_struct<T>)
        {
            // A structure that also has a `NumberBinding` accepts a plain number as
            // a shorthand, but only when the value isn't a mapping to begin with.
            // A mapping always goes through the structure's own fields as usual.
            if constexpr (number_convertible<T>)
            {
                if (!value.is_mapping())
                {
                    _load_number_convertible(value, target, path);
                    return;
                }
            }
            _load_struct(value, target, path);
        }
        else if constexpr (named_enum<T>)
            _load_enum(value, target, path);
        else if constexpr (std::same_as<T, string_t>)
            _load_string(value, target, path);
        else if constexpr (detail::bound_sequence<T>)
            _load_sequence(value, target, path);
        else if constexpr (detail::bound_map<T>)
            _load_map(value, target, path);
        else if constexpr (string_convertible<T>)
            _load_string_convertible(value, target, path);
        else if constexpr (std::same_as<T, bool>)
            _load_boolean(value, target, path);
        else if constexpr (std::integral<T>)
            _load_integer(value, target, path);
        else if constexpr (std::floating_point<T>)
            _load_float(value, target, path);
        else
            static_assert(detail::always_false<T>, "This type cannot be bound: give it a `Binding` or an `EnumNames` specialization.");
    }

    /**
     * Reads an optional field: an explicit null resets it to not-set; otherwise its
     * inner value is loaded, overlaid onto whatever the optional already held (same
     * field-by-field overlay as a required struct field) or, if it wasn't set yet,
     * onto a freshly default-constructed one.
     */
    template <detail::bound_optional Toptional>
    void _load_optional(const Value& value, Toptional& target, const string_t& path)
    {
        if (value.is_null())
        {
            target.reset();
            return;
        }

        typename Toptional::value_type inner = target.has_value() ? *target : typename Toptional::value_type{};
        _load_value(value, inner, path);
        target = std::move(inner);
    }

    template <named_enum Tenum>
    void _load_enum(const Value& value, Tenum& target, const string_t& path)
    {
        if (!value.is_string())
        {
            _error(u8"A name is expected here.", path);
            return;
        }

        bool found = false;

        const auto try_match = [&](const auto& names) {
            if (found || names.name != value.as_string())
                return;
            target = names.value;
            found = true;
        };

        std::apply([&](const auto&... names) { (try_match(names), ...); }, EnumNames<Tenum>::names);

        if (!found)
            _error(u8"Unknown name.", path);
    }

    void _load_string(const Value& value, string_t& target, const string_t& path);
    void _load_boolean(const Value& value, bool& target, const string_t& path);

    template <std::integral Tinteger>
    void _load_integer(const Value& value, Tinteger& target, const string_t& path)
    {
        integer_t integer = 0;
        if (!_read_integer(value, integer, path))
            return;

        if (!std::in_range<Tinteger>(integer))
        {
            _error(u8"This number is out of the field's range.", path);
            return;
        }

        target = static_cast<Tinteger>(integer);
    }

    template <std::floating_point Tfloat>
    void _load_float(const Value& value, Tfloat& target, const string_t& path)
    {
        float_t number = 0.0;
        if (_read_float(value, number, path))
            target = static_cast<Tfloat>(number);
    }

    template <detail::bound_sequence Tsequence>
    void _load_sequence(const Value& value, Tsequence& target, const string_t& path)
    {
        if (!value.is_sequence())
        {
            _error(u8"A sequence is expected here.", path);
            return;
        }

        // A sequence is replaced rather than added to: a configuration stating a
        // list means that list, not that list on top of the default one.
        target.clear();

        const sequence_t& sequence = value.as_sequence();

        for (size_t i = 0; i < sequence.size(); ++i)
        {
            typename Tsequence::value_type entry{};
            _load_value(sequence[i], entry, _index(path, i));
            target.push_back(std::move(entry));
        }
    }

    /**
     * Reads a map field: each key the value mentions is loaded onto whatever entry
     * the map already has under it, or a freshly default-constructed one if there
     * wasn't one yet; a key the value does not mention keeps its entry untouched.
     * Unlike a sequence, the map as a whole is never cleared first: its keys are
     * themselves named things, not positions in a list the configuration restates
     * wholesale.
     */
    template <detail::bound_map Tmap>
    void _load_map(const Value& value, Tmap& target, const string_t& path)
    {
        if (!value.is_mapping())
        {
            _error(u8"A mapping is expected here.", path);
            return;
        }

        for (const auto& p : value.as_mapping())
        {
            auto it = target.find(p.first);
            if (it == target.end())
                it = target.emplace(p.first, typename Tmap::mapped_type{}).first;

            _load_value(p.second, it->second, _extend(path, p.first));
        }
    }

    /**
     * Reads a `string_convertible` field: its `StringBinding::from_string` decides
     * whether the string is valid, the field keeping whatever it already had if not.
     */
    template <string_convertible T>
    void _load_string_convertible(const Value& value, T& target, const string_t& path)
    {
        if (!value.is_string())
        {
            _error(u8"A string is expected here.", path);
            return;
        }

        if (!StringBinding<T>::from_string(value.as_string(), target))
            _error(u8"This string is not valid here.", path);
    }

    /**
     * Reads a `number_convertible` structure's shorthand number, reached only when
     * the value wasn't a mapping to begin with (see `_load_value`): its
     * `NumberBinding::from_number` decides whether the number is valid, the field
     * keeping whatever it already had if not.
     */
    template <number_convertible T>
    void _load_number_convertible(const Value& value, T& target, const string_t& path)
    {
        float_t number = 0.0;
        if (!_try_read_float(value, number))
        {
            _error(u8"A mapping or number is expected here.", path);
            return;
        }

        if (!NumberBinding<T>::from_number(number, target))
            _error(u8"This number is not valid here.", path);
    }

    /**
     * Reads a scalar as an integer, accepting a string that reads as one. Returns
     * false (having reported) if the value is neither.
     */
    bool _read_integer(const Value& value, integer_t& target, const string_t& path);

    /**
     * Reads a scalar as a floating-point number, accepting a whole number as well
     * as a string that reads as one. Returns false (having reported) if the value is
     * none of those.
     */
    bool _read_float(const Value& value, float_t& target, const string_t& path);

    /**
     * Same number reading as `_read_float`, but without reporting on failure: used
     * where the caller still has another shape to fall back on (a mapping) and
     * wants to word the error itself.
     */
    bool _try_read_float(const Value& value, float_t& target);



    // #############################################################################
    // Writing
    // #############################################################################

    template <bound_struct Tstruct>
    Value _save_struct(const Tstruct& source)
    {
        mapping_t mapping;

        std::apply([&](const auto&... fields)
        {
            (_save_field(mapping, source, fields), ...);
        }, Binding<Tstruct>::fields);

        return Value{std::move(mapping)};
    }

    template <typename Tstruct, typename Tfield>
    void _save_field(mapping_t& mapping, const Tstruct& source, const Tfield& field)
    {
        const auto& member = source.*(field.member); // NOLINT(readability-redundant-parentheses): For readability.

        // Left out entirely rather than written as an explicit null:
        // a field not set at this level is the normal case, and a
        // hand-authored file should only ever have to state what differs.
        if constexpr (detail::bound_optional<std::remove_cvref_t<decltype(member)>>)
        {
            if (!member.has_value())
                return;
        }

        mapping[string_t{field.key}] = _save_value(member);
    }

    template <typename T>
    Value _save_value(const T& source)
    {
        if constexpr (detail::bound_optional<T>)
            return _save_optional(source);
        else if constexpr (bound_struct<T>)
            return _save_struct(source);
        else if constexpr (named_enum<T>)
            return _save_enum(source);
        else if constexpr (std::same_as<T, string_t>)
            return Value{source};
        else if constexpr (detail::bound_sequence<T>)
            return _save_sequence(source);
        else if constexpr (detail::bound_map<T>)
            return _save_map(source);
        else if constexpr (string_convertible<T>)
            return _save_string_convertible(source);
        else if constexpr (std::same_as<T, bool>)
            return Value{source};
        else if constexpr (std::integral<T>)
            return Value{static_cast<integer_t>(source)};
        else if constexpr (std::floating_point<T>)
            return Value{static_cast<float_t>(source)};
        else
            static_assert(detail::always_false<T>, "This type cannot be bound: give it a `Binding` or an `EnumNames` specialization.");
        return {};
    }

    template <named_enum Tenum>
    Value _save_enum(const Tenum& source)
    {
        bool found = false;
        cl7::u8string_view name;

        const auto try_match = [&](const auto& names) {
            if (found || names.value != source)
                return;
            name = names.name;
            found = true;
        };

        std::apply([&](const auto&... names) { (try_match(names), ...); }, EnumNames<Tenum>::names);

        if (!found)
        {
            _error(u8"This enumeration value has no name to write.", {});
            return {};
        }

        return Value{name};
    }

    template <detail::bound_sequence Tsequence>
    Value _save_sequence(const Tsequence& source)
    {
        sequence_t sequence;
        sequence.reserve(source.size());

        for (const auto& entry : source)
            sequence.push_back(_save_value(entry));

        return Value{std::move(sequence)};
    }

    /**
     * Saves a map field: one mapping entry per key, each written as its own value.
     */
    template <detail::bound_map Tmap>
    Value _save_map(const Tmap& source)
    {
        mapping_t mapping;

        for (const auto& p : source)
            mapping[string_t{p.first}] = _save_value(p.second);

        return Value{std::move(mapping)};
    }

    /**
     * Saves a `string_convertible` field via its `StringBinding::to_string`.
     */
    template <string_convertible T>
    Value _save_string_convertible(const T& source)
    {
        return Value{StringBinding<T>::to_string(source)};
    }

    /**
     * Saves an optional field's inner value, or null if it isn't set. `_save_field`
     * already leaves a struct's own unset optional fields out of the mapping
     * entirely instead of going through this, so this path is only ever reached
     * for an optional nested somewhere a missing key isn't an option, e.g., inside
     * a sequence.
     */
    template <detail::bound_optional Toptional>
    Value _save_optional(const Toptional& source)
    {
        if (!source.has_value())
            return Value{null_t{}};

        return _save_value(*source);
    }



    // #############################################################################
    // Diagnostics
    // #############################################################################

    /**
     * Extends a field path by one key, which is what the diagnostics point at: the
     * readers' trees hold no source positions, so there is no line to point at
     * instead.
     */
    static string_t _extend(const string_t& path, cl7::u8string_view key);

    /**
     * Extends a field path by one sequence index.
     */
    static string_t _index(const string_t& path, size_t index);

    void _error(cl7::u8string_view message, const string_t& path);
    void _warning(cl7::u8string_view message, const string_t& path);



    syntax::Diagnostics _diagnostics;

}; // class Binder



} // namespace dl7::config

#endif // DL7_CONFIG_BINDER_H
