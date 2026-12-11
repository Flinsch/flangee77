#include "Toml.h"



namespace dl7::toml {



    void Toml::swap(Toml& other) noexcept(false) // NOLINT(bugprone-unsafe-to-allow-exceptions): See declaration.
    {
        _root.swap(other._root);
    }



} // namespace dl7::toml
