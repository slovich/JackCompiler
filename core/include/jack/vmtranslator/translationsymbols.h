#ifndef JACK_VMTRANSLATOR_TRANSLATIONSYMBOLS_H
#define JACK_VMTRANSLATOR_TRANSLATIONSYMBOLS_H

#include <cstddef>
#include <string>

namespace jack::vmtranslator {

// Regras únicas de formação dos símbolos compartilhadas pelo planejamento
// da unidade e pela emissão do Assembly.
inline std::string qualifyFlowLabel(const std::string& functionName,
                                    const std::string& labelName)
{
    return functionName + "$" + labelName;
}

inline std::string makeReturnAddressSymbol(const std::string& callerFunction,
                                           std::size_t sequence)
{
    return callerFunction + "$ret." + std::to_string(sequence);
}

} // namespace jack::vmtranslator

#endif
