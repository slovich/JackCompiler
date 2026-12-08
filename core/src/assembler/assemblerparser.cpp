#include "jack/assembler/assemblerparser.h"

#include <cctype>
#include <string>
#include <utility>

namespace jack::assembler {
namespace {

bool isSymbolStart(char value)
{
    return (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z')
        || value == '_' || value == '.' || value == '$' || value == ':';
}

bool isSymbolCharacter(char value)
{
    return isSymbolStart(value) || (value >= '0' && value <= '9');
}

std::string withoutComment(const std::string& line)
{
    const std::size_t comment = line.find("//");
    return line.substr(0, comment);
}

std::string trimWhitespace(const std::string& value)
{
    std::size_t first = 0;
    while (first < value.size()
           && std::isspace(static_cast<unsigned char>(value[first])))
        ++first;

    std::size_t last = value.size();
    while (last > first
           && std::isspace(static_cast<unsigned char>(value[last - 1])))
        --last;

    return value.substr(first, last - first);
}

// A sintaxe de C-instructions admite espaços entre seus componentes; eles
// podem ser normalizados. Identificadores A/L, por outro lado, devem manter
// seus caracteres internos para que whitespace proibido seja rejeitado.
std::string compactWhitespace(const std::string& value)
{
    std::string result;
    result.reserve(value.size());
    for (char c : value) {
        if (!std::isspace(static_cast<unsigned char>(c))) result.push_back(c);
    }
    return result;
}

bool validSymbol(const std::string& value)
{
    if (value.empty() || !isSymbolStart(value.front())) return false;
    for (char c : value) if (!isSymbolCharacter(c)) return false;
    return true;
}

} // namespace

AssemblerParser::AssemblerParser(std::istream& input) : input_(input) {}

ParserAdvanceResult AssemblerParser::advance()
{
    if (state_ == State::EndOfInput) return ParserAdvanceResult::EndOfInput;
    if (state_ == State::Error) return ParserAdvanceResult::Error;
    currentInstruction_.reset();

    std::string line;
    while (std::getline(input_, line)) {
        ++currentLine_;
        const std::string uncommented = withoutComment(line);
        const std::string text = trimWhitespace(uncommented);
        if (text.empty()) continue;

        const std::size_t column = line.find_first_not_of(" \t\r\n\f\v") + 1;

        auto fail = [&](ParserErrorCode code, const std::string& message) {
            error_ = ParserError{code, message, {currentLine_, column}};
            state_ = State::Error;
            currentInstruction_.reset();
            return ParserAdvanceResult::Error;
        };

        AssemblyInstruction instruction;
        instruction.location = {currentLine_, column};
        if (text.front() == '@') {
            instruction.type = InstructionType::AInstruction;
            instruction.symbol = trimWhitespace(text.substr(1));
            if (instruction.symbol.empty())
                return fail(ParserErrorCode::InvalidAInstruction,
                            "A-instruction exige um valor após '@'.");
            const bool numericLike = instruction.symbol.front() == '-' ||
                (instruction.symbol.front() >= '0' && instruction.symbol.front() <= '9');
            if (!numericLike && !validSymbol(instruction.symbol))
                return fail(ParserErrorCode::InvalidAInstruction,
                            "Símbolo inválido em A-instruction.");
            currentInstruction_ = std::move(instruction);
            return ParserAdvanceResult::InstructionAvailable;
        }

        if (text.front() == '(') {
            instruction.type = InstructionType::LInstruction;
            if (text.size() < 3 || text.back() != ')')
                return fail(ParserErrorCode::InvalidLabel,
                            "Declaração de rótulo deve usar o formato (NOME).");
            instruction.symbol = trimWhitespace(text.substr(1, text.size() - 2));
            if (!validSymbol(instruction.symbol))
                return fail(ParserErrorCode::InvalidLabel, "Nome de rótulo inválido.");
            currentInstruction_ = std::move(instruction);
            return ParserAdvanceResult::InstructionAvailable;
        }

        instruction.type = InstructionType::CInstruction;
        const std::string cText = compactWhitespace(text);
        const std::size_t equal = cText.find('=');
        const std::size_t semicolon = cText.find(';');
        if ((equal != std::string::npos && cText.find('=', equal + 1) != std::string::npos)
            || (semicolon != std::string::npos
                && cText.find(';', semicolon + 1) != std::string::npos)
            || (equal != std::string::npos && semicolon != std::string::npos
                && equal > semicolon))
            return fail(ParserErrorCode::InvalidCInstruction,
                        "Estrutura de C-instruction inválida.");

        const std::size_t compStart = equal == std::string::npos ? 0 : equal + 1;
        const std::size_t compEnd = semicolon == std::string::npos ? cText.size() : semicolon;
        if (equal != std::string::npos) instruction.dest = cText.substr(0, equal);
        instruction.comp = cText.substr(compStart, compEnd - compStart);
        if (semicolon != std::string::npos) instruction.jump = cText.substr(semicolon + 1);
        if (instruction.comp.empty()
            || (equal != std::string::npos && instruction.dest.empty())
            || (semicolon != std::string::npos && instruction.jump.empty()))
            return fail(ParserErrorCode::InvalidCInstruction,
                        "C-instruction contém campo obrigatório vazio.");
        currentInstruction_ = std::move(instruction);
        return ParserAdvanceResult::InstructionAvailable;
    }

    if (input_.bad()) {
        error_ = ParserError{ParserErrorCode::InputReadError,
                             "Falha durante a leitura do arquivo Assembly.",
                             {currentLine_, 0}};
        state_ = State::Error;
        return ParserAdvanceResult::Error;
    }
    state_ = State::EndOfInput;
    return ParserAdvanceResult::EndOfInput;
}

const AssemblyInstruction* AssemblerParser::currentInstruction() const noexcept
{
    return currentInstruction_ ? &*currentInstruction_ : nullptr;
}

const ParserError* AssemblerParser::error() const noexcept
{
    return error_ ? &*error_ : nullptr;
}

} // namespace jack::assembler
