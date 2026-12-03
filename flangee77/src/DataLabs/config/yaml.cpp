#include "yaml.h"

#include <utility>



namespace dl7::config {



    /**
     * Converts a YAML value into a configuration value. YAML's types are exactly
     * the ones a configuration value has, so nothing is lost and nothing can go
     * wrong, which is why there is nothing to report either.
     */
    Value from_yaml(const yaml::Yaml& yaml)
    {
        switch (yaml.get_type())
        {
        case yaml::Yaml::Type::Null:
            return {};
        case yaml::Yaml::Type::Boolean:
            return Value{yaml.as_boolean()};
        case yaml::Yaml::Type::Integer:
            return Value{yaml.as_integer()};
        case yaml::Yaml::Type::Float:
            return Value{yaml.as_float()};
        case yaml::Yaml::Type::String:
            return Value{yaml.as_string()};

        case yaml::Yaml::Type::Sequence:
        {
            sequence_t sequence;
            sequence.reserve(yaml.as_sequence().size());

            for (const auto& entry : yaml.as_sequence())
                sequence.push_back(from_yaml(entry));

            return Value{std::move(sequence)};
        }

        case yaml::Yaml::Type::Mapping:
        {
            mapping_t mapping;

            for (const auto& p : yaml.as_mapping())
                mapping[p.first] = from_yaml(p.second);

            return Value{std::move(mapping)};
        }
        } // switch type

        assert(false);
        return {};
    }

    /**
     * Converts a configuration value into a YAML value, without any loss (the two
     * type systems match exactly, same as for `from_yaml()`).
     */
    yaml::Yaml to_yaml(const Value& value)
    {
        switch (value.get_type())
        {
        case Value::Type::Null:
            return yaml::Yaml{};
        case Value::Type::Boolean:
            return yaml::Yaml{value.as_boolean()};
        case Value::Type::Integer:
            return yaml::Yaml{value.as_integer()};
        case Value::Type::Float:
            return yaml::Yaml{value.as_float()};
        case Value::Type::String:
            return yaml::Yaml{value.as_string()};

        case Value::Type::Sequence:
        {
            yaml::sequence_t sequence;
            sequence.reserve(value.as_sequence().size());

            for (const auto& entry : value.as_sequence())
                sequence.push_back(to_yaml(entry));

            return yaml::Yaml{std::move(sequence)};
        }

        case Value::Type::Mapping:
        {
            yaml::mapping_t mapping;

            for (const auto& p : value.as_mapping())
                mapping[p.first] = to_yaml(p.second);

            return yaml::Yaml{std::move(mapping)};
        }
        } // switch type

        assert(false);
        return yaml::Yaml{};
    }



} // namespace dl7::config
