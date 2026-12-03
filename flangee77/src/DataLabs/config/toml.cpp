#include "toml.h"

#include <utility>



namespace dl7::config {



    namespace {

        Value from_toml_value(const toml::Value& toml)
        {
            switch (toml.get_type())
            {
            case toml::Value::Type::None:
                return {};
            case toml::Value::Type::Boolean:
                return Value{toml.as_boolean()};
            case toml::Value::Type::Integer:
                return Value{toml.as_integer()};
            case toml::Value::Type::Float:
                return Value{toml.as_float()};
            case toml::Value::Type::String:
                return Value{toml.as_string()};

            // No equivalent configuration value type, see `from_toml()`'s own
            // doc comment: carried over as their (lossless) string representation.
            case toml::Value::Type::OffsetDateTime:
            case toml::Value::Type::LocalDateTime:
            case toml::Value::Type::LocalDate:
            case toml::Value::Type::LocalTime:
                return Value{toml.to_string()};

            case toml::Value::Type::Array:
            {
                sequence_t sequence;
                sequence.reserve(toml.as_array().size());

                for (const auto& entry : toml.as_array())
                    sequence.push_back(from_toml_value(entry));

                return Value{std::move(sequence)};
            }

            case toml::Value::Type::Table:
            {
                mapping_t mapping;

                for (const auto& p : toml.as_table())
                    mapping[p.first] = from_toml_value(p.second);

                return Value{std::move(mapping)};
            }
            } // switch type

            assert(false);
            return {};
        }

        toml::Value to_toml_value(const Value& value)
        {
            switch (value.get_type())
            {
            case Value::Type::Null:
                return toml::Value{};
            case Value::Type::Boolean:
                return toml::Value{value.as_boolean()};
            case Value::Type::Integer:
                return toml::Value{value.as_integer()};
            case Value::Type::Float:
                return toml::Value{value.as_float()};
            case Value::Type::String:
                return toml::Value{value.as_string()};

            case Value::Type::Sequence:
            {
                toml::array_t array;
                array.reserve(value.as_sequence().size());

                for (const auto& entry : value.as_sequence())
                    array.push_back(to_toml_value(entry));

                return toml::Value{std::move(array)};
            }

            case Value::Type::Mapping:
            {
                toml::table_t table;

                for (const auto& p : value.as_mapping())
                    table[p.first] = to_toml_value(p.second);

                return toml::Value{std::move(table)};
            }
            } // switch type

            assert(false);
            return toml::Value{};
        }

    } // namespace



    /**
     * Converts a TOML document into a configuration value (always a mapping,
     * since a TOML document is always a table at its root, see `toml::Toml`).
     * TOML's four date/time types (offset/local date-time, local date, local
     * time) have no equivalent here, so they are carried over as their string
     * representation instead: lossless textually, but seen as plain strings from
     * then on (see `to_toml()`). Every other TOML type maps onto a configuration
     * value exactly, so there is nothing else to report.
     */
    Value from_toml(const toml::Toml& document)
    {
        mapping_t mapping;

        for (const auto& p : document.root())
            mapping[p.first] = from_toml_value(p.second);

        return Value{std::move(mapping)};
    }

    /**
     * Converts a configuration value into a TOML document, without any loss for
     * every type a configuration value can hold (none of them is one of TOML's
     * own date/time types, see `from_toml()`). The value must be a mapping, the
     * same constraint a TOML document's own root already has.
     */
    toml::Toml to_toml(const Value& value)
    {
        assert(value.is_mapping());

        toml::table_t table;

        for (const auto& p : value.as_mapping())
            table[p.first] = to_toml_value(p.second);

        return toml::Toml{std::move(table)};
    }



} // namespace dl7::config
