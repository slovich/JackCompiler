#include "jack/vmtranslator/vmparser.h"

#include <charconv>
#include <cctype>
#include <limits>
#include <regex>
#include <sstream>
#include <string_view>
#include <utility>
#include <vector>

namespace jack::vmtranslator {
namespace {

bool isSymbol(const std::string& value)
{
    if (value.empty()) return false;
    const auto first = static_cast<unsigned char>(value.front());
    if (!(std::isalpha(first) || value.front() == '_' || value.front() == '.'
          || value.front() == '$' || value.front() == ':')) return false;
    for (char c : value) {
        const auto ch = static_cast<unsigned char>(c);
        if (!(std::isalnum(ch) || c == '_' || c == '.' || c == '$' || c == ':'))
            return false;
    }
    return true;
}

bool isReservedUserSymbol(const std::string& value)
{
    static const std::string internalPrefix = "__JACKCOMPILER_INTERNAL$";
    static const std::regex returnAddressPattern(R"(.*\$ret\.[0-9]+)");
    return value.rfind(internalPrefix, 0) == 0
           || std::regex_match(value, returnAddressPattern);
}

bool parseNumber(const std::string& text, std::uint32_t& value)
{
    if (text.empty()) return false;
    const char* begin = text.data();
    const char* end = begin + text.size();
    const auto result = std::from_chars(begin, end, value, 10);
    return result.ec == std::errc{} && result.ptr == end;
}

std::vector<std::string> split(const std::string& line, std::size_t& firstColumn)
{
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) ++i;
        if (i == line.size() || (line[i] == '/' && i + 1 < line.size() && line[i + 1] == '/'))
            break;
        const std::size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) ++i;
        if (tokens.empty()) firstColumn = start + 1;
        tokens.emplace_back(line.substr(start, i - start));
    }
    return tokens;
}

} // namespace

VMParser::VMParser(std::istream& input, std::string sourceName)
    : input_(input), sourceName_(std::move(sourceName))
{}

ParserAdvanceResult VMParser::advance()
{
    if (state_ == State::EndOfInput) return ParserAdvanceResult::EndOfInput;
    if (state_ == State::Error) return ParserAdvanceResult::Error;
    currentCommand_.reset();

    std::string line;
    while (std::getline(input_, line)) {
        ++currentLine_;
        std::size_t column = 1;
        const auto tokens = split(line, column);
        if (tokens.empty()) continue;

        SourceLocation location{sourceName_, currentLine_, column};
        auto fail = [&](VMParserErrorCode code, const std::string& message) -> ParserAdvanceResult {
            error_ = VMParserError{code, message, location};
            state_ = State::Error;
            currentCommand_.reset();
            return ParserAdvanceResult::Error;
        };
        auto exactCount = [&](std::size_t expected) {
            if (tokens.size() < expected) {
                fail(VMParserErrorCode::MissingArgument, "Quantidade insuficiente de argumentos.");
                return false;
            }
            if (tokens.size() > expected) {
                fail(VMParserErrorCode::ExcessArguments, "Quantidade excessiva de argumentos.");
                return false;
            }
            return true;
        };

        VMCommand command;
        command.location = location;
        const std::string& op = tokens[0];
        const std::pair<const char*, ArithmeticOperation> arithmetic[] = {
            {"add", ArithmeticOperation::Add}, {"sub", ArithmeticOperation::Sub},
            {"neg", ArithmeticOperation::Neg}, {"eq", ArithmeticOperation::Eq},
            {"gt", ArithmeticOperation::Gt}, {"lt", ArithmeticOperation::Lt},
            {"and", ArithmeticOperation::And}, {"or", ArithmeticOperation::Or},
            {"not", ArithmeticOperation::Not}
        };
        bool foundArithmetic = false;
        for (const auto& item : arithmetic) {
            if (op == item.first) {
                if (!exactCount(1)) return ParserAdvanceResult::Error;
                command.type = VMCommandType::Arithmetic;
                command.arithmetic = item.second;
                foundArithmetic = true;
                break;
            }
        }
        if (foundArithmetic) {
            currentCommand_ = std::move(command);
            return ParserAdvanceResult::CommandAvailable;
        }

        if (op == "push" || op == "pop") {
            if (!exactCount(3)) return ParserAdvanceResult::Error;
            command.type = op == "push" ? VMCommandType::Push : VMCommandType::Pop;
            const std::pair<const char*, MemorySegment> segments[] = {
                {"constant", MemorySegment::Constant}, {"local", MemorySegment::Local},
                {"argument", MemorySegment::Argument}, {"this", MemorySegment::This},
                {"that", MemorySegment::That}, {"temp", MemorySegment::Temp},
                {"pointer", MemorySegment::Pointer}, {"static", MemorySegment::Static}
            };
            bool foundSegment = false;
            for (const auto& item : segments) {
                if (tokens[1] == item.first) {
                    command.segment = item.second;
                    foundSegment = true;
                    break;
                }
            }
            if (!foundSegment)
                return fail(VMParserErrorCode::InvalidSegment, "Segmento de memória desconhecido: " + tokens[1]);
            std::uint32_t index = 0;
            if (!parseNumber(tokens[2], index))
                return fail(VMParserErrorCode::InvalidNumber, "Índice deve ser um inteiro decimal não negativo.");
            if (index > 32767)
                return fail(VMParserErrorCode::InvalidIndex, "Índice excede o limite representável pela máquina Hack.");
            if (*command.segment == MemorySegment::Constant && command.type == VMCommandType::Pop)
                return fail(VMParserErrorCode::InvalidSegment, "pop constant não é permitido.");
            if (*command.segment == MemorySegment::Temp && index > 7)
                return fail(VMParserErrorCode::InvalidIndex, "O segmento temp aceita índices de 0 a 7.");
            if (*command.segment == MemorySegment::Pointer && index > 1)
                return fail(VMParserErrorCode::InvalidIndex, "O segmento pointer aceita somente os índices 0 e 1.");
            command.index = index;
            currentCommand_ = std::move(command);
            return ParserAdvanceResult::CommandAvailable;
        }

        if (op == "label" || op == "goto" || op == "if-goto") {
            if (!exactCount(2)) return ParserAdvanceResult::Error;
            if (!isSymbol(tokens[1]))
                return fail(VMParserErrorCode::InvalidSymbol, "Nome de rótulo inválido.");
            if (isReservedUserSymbol(tokens[1]))
                return fail(VMParserErrorCode::InvalidSymbol, "Nome de rótulo invade o namespace reservado do tradutor.");
            command.type = op == "label" ? VMCommandType::Label
                         : op == "goto" ? VMCommandType::Goto : VMCommandType::IfGoto;
            command.symbol = tokens[1];
        } else if (op == "function" || op == "call") {
            if (!exactCount(3)) return ParserAdvanceResult::Error;
            if (!isSymbol(tokens[1]))
                return fail(VMParserErrorCode::InvalidSymbol, "Nome de função inválido.");
            if (isReservedUserSymbol(tokens[1]))
                return fail(VMParserErrorCode::InvalidSymbol, "Nome de função invade o namespace reservado do tradutor.");
            std::uint32_t count = 0;
            if (!parseNumber(tokens[2], count) || count > 32767)
                return fail(VMParserErrorCode::InvalidNumber, "Quantidade deve ser um inteiro decimal entre 0 e 32767.");
            command.type = op == "function" ? VMCommandType::Function : VMCommandType::Call;
            command.symbol = tokens[1];
            command.count = count;
        } else if (op == "return") {
            if (!exactCount(1)) return ParserAdvanceResult::Error;
            command.type = VMCommandType::Return;
        } else {
            return fail(VMParserErrorCode::UnknownCommand, "Comando VM desconhecido: " + op);
        }

        currentCommand_ = std::move(command);
        return ParserAdvanceResult::CommandAvailable;
    }

    if (input_.bad()) {
        error_ = VMParserError{VMParserErrorCode::InputReadError,
                               "Falha durante a leitura do fluxo VM.",
                               SourceLocation{sourceName_, currentLine_ + 1, 1}};
        state_ = State::Error;
        return ParserAdvanceResult::Error;
    }
    state_ = State::EndOfInput;
    return ParserAdvanceResult::EndOfInput;
}

const VMCommand* VMParser::currentCommand() const noexcept
{
    return currentCommand_ ? &*currentCommand_ : nullptr;
}

const VMParserError* VMParser::error() const noexcept
{
    return error_ ? &*error_ : nullptr;
}

} // namespace jack::vmtranslator
