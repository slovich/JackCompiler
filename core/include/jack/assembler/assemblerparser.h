#ifndef JACK_ASSEMBLER_ASSEMBLERPARSER_H
#define JACK_ASSEMBLER_ASSEMBLERPARSER_H

#include <cstddef>
#include <istream>
#include <optional>
#include <string>

namespace jack::assembler {

enum class InstructionType { AInstruction, CInstruction, LInstruction };
enum class ParserAdvanceResult { InstructionAvailable, EndOfInput, Error };

enum class ParserErrorCode { InputReadError, InvalidInstruction, InvalidAInstruction,
                              InvalidCInstruction, InvalidLabel };

struct SourceLocation {
    std::size_t line = 0;
    std::size_t column = 0;
};

struct AssemblyInstruction {
    InstructionType type = InstructionType::AInstruction;
    std::string symbol;
    std::string dest;
    std::string comp;
    std::string jump;
    SourceLocation location;
};

struct ParserError {
    ParserErrorCode code = ParserErrorCode::InvalidInstruction;
    std::string message;
    SourceLocation location;
};

class AssemblerParser {
public:
    explicit AssemblerParser(std::istream& input);
    ParserAdvanceResult advance();
    const AssemblyInstruction* currentInstruction() const noexcept;
    const ParserError* error() const noexcept;

private:
    enum class State { Ready, EndOfInput, Error };
    std::istream& input_;
    std::size_t currentLine_ = 0;
    std::optional<AssemblyInstruction> currentInstruction_;
    std::optional<ParserError> error_;
    State state_ = State::Ready;
};

} // namespace jack::assembler

#endif
