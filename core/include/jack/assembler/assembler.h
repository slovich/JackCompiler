#ifndef JACK_ASSEMBLER_ASSEMBLER_H
#define JACK_ASSEMBLER_ASSEMBLER_H

#include <cstddef>
#include <istream>
#include <ostream>
#include <string>

namespace jack::assembler {

enum class AssemblyErrorCode { ParserError, SymbolicAInstruction, InvalidNumber,
                                NumberOutOfRange, InvalidMnemonic, OutputError };

struct AssemblyResult {
    bool success = false;
    std::string message;
    std::size_t line = 0;
    std::size_t column = 0;
};

class Assembler {
public:
    AssemblyResult assemble(std::istream& input, std::ostream& output) const;
};

} // namespace jack::assembler

#endif
