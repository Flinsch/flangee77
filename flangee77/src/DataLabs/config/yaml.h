#ifndef DL7_CONFIG_YAML_H
#define DL7_CONFIG_YAML_H

#include "./Value.h"

#include <DataLabs/yaml/Yaml.h>



namespace dl7::config {



    /**
     * Converts a YAML value into a configuration value. YAML's types are exactly
     * the ones a configuration value has, so nothing is lost and nothing can go
     * wrong, which is why there is nothing to report either.
     */
    Value from_yaml(const yaml::Yaml& yaml);

    /**
     * Converts a configuration value into a YAML value, without any loss (the two
     * type systems match exactly, same as for `from_yaml()`).
     */
    yaml::Yaml to_yaml(const Value& value);



} // namespace dl7::config

#endif // DL7_CONFIG_YAML_H
