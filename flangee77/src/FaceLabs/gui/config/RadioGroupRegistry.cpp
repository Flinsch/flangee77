#include "./RadioGroupRegistry.h"



namespace fl7::gui::config {



    /**
     * Returns the group registered under this name, creating (and registering) a
     * fresh one first if there wasn't one yet.
     */
    RadioGroup& RadioGroupRegistry::get_or_create(cl7::u8string_view name)
    {
        auto it = _groups.find(name);
        if (it == _groups.end())
            it = _groups.emplace(cl7::u8string(name), std::make_unique<RadioGroup>()).first;
        return *it->second;
    }



} // namespace fl7::gui::config
