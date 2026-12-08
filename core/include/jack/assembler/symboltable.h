#ifndef JACK_ASSEMBLER_SYMBOLTABLE_H
#define JACK_ASSEMBLER_SYMBOLTABLE_H

#include <cstdint>
#include <string>
#include <unordered_map>

namespace jack::assembler {

class SymbolTable {
public:
    SymbolTable();

    bool contains(const std::string& symbol) const;
    bool isPredefined(const std::string& symbol) const;
    bool addLabel(const std::string& symbol, std::uint32_t address);
    bool addVariable(const std::string& symbol, std::uint32_t address);
    bool addressOf(const std::string& symbol, std::uint32_t& address) const;

private:
    std::unordered_map<std::string, std::uint32_t> symbols_;
    std::unordered_map<std::string, bool> predefined_;
};

} // namespace jack::assembler

#endif
