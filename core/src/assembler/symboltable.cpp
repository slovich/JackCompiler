#include "jack/assembler/symboltable.h"

namespace jack::assembler {

SymbolTable::SymbolTable()
{
    const auto add = [this](const char* name, std::uint32_t address) {
        symbols_.emplace(name, address);
        predefined_.emplace(name, true);
    };

    add("SP", 0); add("LCL", 1); add("ARG", 2); add("THIS", 3); add("THAT", 4);
    for (std::uint32_t i = 0; i <= 15; ++i)
        add(("R" + std::to_string(i)).c_str(), i);
    add("SCREEN", 16384);
    add("KBD", 24576);
}

bool SymbolTable::contains(const std::string& symbol) const
{
    return symbols_.find(symbol) != symbols_.end();
}

bool SymbolTable::isPredefined(const std::string& symbol) const
{
    return predefined_.find(symbol) != predefined_.end();
}

bool SymbolTable::addLabel(const std::string& symbol, std::uint32_t address)
{
    if (contains(symbol)) return false;
    return symbols_.emplace(symbol, address).second;
}

bool SymbolTable::addVariable(const std::string& symbol, std::uint32_t address)
{
    if (contains(symbol)) return false;
    return symbols_.emplace(symbol, address).second;
}

bool SymbolTable::addressOf(const std::string& symbol, std::uint32_t& address) const
{
    const auto found = symbols_.find(symbol);
    if (found == symbols_.end()) return false;
    address = found->second;
    return true;
}

} // namespace jack::assembler
