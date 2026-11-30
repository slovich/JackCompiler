#ifndef JACK_VMTRANSLATOR_VMPARSER_H
#define JACK_VMTRANSLATOR_VMPARSER_H

#include <cstddef>
#include <cstdint>
#include <istream>
#include <optional>
#include <string>

namespace jack::vmtranslator {

enum class ParserAdvanceResult { CommandAvailable, EndOfInput, Error };
enum class VMCommandType { Arithmetic, Push, Pop, Label, Goto, IfGoto, Function, Call, Return };
enum class ArithmeticOperation { Add, Sub, Neg, Eq, Gt, Lt, And, Or, Not };
enum class MemorySegment { Constant, Local, Argument, This, That, Temp, Pointer, Static };

enum class VMParserErrorCode {
    InputReadError, UnknownCommand, MissingArgument, ExcessArguments,
    InvalidNumber, InvalidSegment, InvalidIndex, InvalidSymbol,
    UnsupportedCommand, InternalError
};

struct SourceLocation {
    std::string sourceName;
    std::size_t line = 0;
    std::size_t column = 0;
};

struct VMCommand {
    VMCommandType type = VMCommandType::Arithmetic;
    std::optional<ArithmeticOperation> arithmetic;
    std::optional<MemorySegment> segment;
    std::optional<std::uint32_t> index;
    std::optional<std::string> symbol;
    std::optional<std::uint32_t> count;
    SourceLocation location;
};

struct VMParserError {
    VMParserErrorCode code = VMParserErrorCode::InternalError;
    std::string message;
    SourceLocation location;
};

class VMParser {
public:
    explicit VMParser(std::istream& input, std::string sourceName = {});
    ParserAdvanceResult advance();
    const VMCommand* currentCommand() const noexcept;
    const VMParserError* error() const noexcept;

private:
    enum class State { Ready, EndOfInput, Error };
    std::istream& input_;
    std::string sourceName_;
    std::size_t currentLine_ = 0;
    std::optional<VMCommand> currentCommand_;
    std::optional<VMParserError> error_;
    State state_ = State::Ready;
};

} // namespace jack::vmtranslator

#endif
