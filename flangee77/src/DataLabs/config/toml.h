#ifndef DL7_CONFIG_TOML_H
#define DL7_CONFIG_TOML_H

#include "./Value.h"

#include <DataLabs/toml/Toml.h>



namespace dl7::config {



    /**
     * Converts a TOML document into a configuration value (always a mapping,
     * since a TOML document is always a table at its root, see `toml::Toml`).
     * TOML's four date/time types (offset/local date-time, local date, local
     * time) have no equivalent here, so they are carried over as their string
     * representation instead: lossless textually, but seen as plain strings from
     * then on (see `to_toml()`). Every other TOML type maps onto a configuration
     * value exactly, so there is nothing else to report.
     */
    Value from_toml(const toml::Toml& document);

    /**
     * Converts a configuration value into a TOML document, without any loss for
     * every type a configuration value can hold (none of them is one of TOML's
     * own date/time types, see `from_toml()`). The value must be a mapping, the
     * same constraint a TOML document's own root already has.
     */
    toml::Toml to_toml(const Value& value);



} // namespace dl7::config

#endif // DL7_CONFIG_TOML_H
