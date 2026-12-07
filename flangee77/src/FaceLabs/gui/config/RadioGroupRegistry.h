#ifndef FL7_GUI_CONFIG_RADIOGROUPREGISTRY_H
#define FL7_GUI_CONFIG_RADIOGROUPREGISTRY_H

#include "../RadioGroup.h"

#include <CoreLabs/string.h>

#include <memory>
#include <unordered_map>



namespace fl7::gui::config {



/**
 * Owns one `RadioGroup` per distinct name, creating it the first time that name is
 * asked for and handing back the same instance every time after, so config entries
 * naming the same "group" end up mutually exclusive without the configuration
 * itself ever constructing a `RadioGroup` directly. Unlike `NamedRegistry` (which
 * only ever hands out values/pointers someone else keeps alive), this registry
 * owns every group it creates: it must outlive every `faces::RadioButton` built
 * against one of its groups.
 */
class RadioGroupRegistry
{

public:
    /**
     * Returns the group registered under this name, creating (and registering) a
     * fresh one first if there wasn't one yet.
     */
    RadioGroup& get_or_create(cl7::u8string_view name);



private:
    std::unordered_map<cl7::u8string, std::unique_ptr<RadioGroup>, cl7::string_hash<>, std::equal_to<>> _groups;

}; // class RadioGroupRegistry



} // namespace fl7::gui::config

#endif // FL7_GUI_CONFIG_RADIOGROUPREGISTRY_H
