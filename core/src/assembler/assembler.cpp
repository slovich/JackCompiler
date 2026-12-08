#include "jack/assembler/assembler.h"

#include "jack/assembler/assemblerparser.h"
#include "jack/assembler/code.h"
#include "jack/assembler/symboltable.h"

#include <charconv>
#include <cstdint>
#include <sstream>
#include <string>
#include <vector>

namespace jack::assembler {
namespace {

std::string toBinary(std::uint32_t value, unsigned int width)
{
    std::string bits(width, '0');
    for (unsigned int i = 0; i < width; ++i) {
        if ((value & (1u << i)) != 0) bits[width - 1u - i] = '1';
    }
    return bits;
}

AssemblyResult encodeCInstruction(const AssemblyInstruction& instruction,
                                  std::string& machineCode)
{
    std::string destBits, compBits, jumpBits;
    if (!Code::dest(instruction.dest, destBits))
        return {false, "Mnemônico dest desconhecido: '" + instruction.dest + "'.",
                instruction.location.line, instruction.location.column};
    if (!Code::comp(instruction.comp, compBits))
        return {false, "Mnemônico comp desconhecido: '" + instruction.comp + "'.",
                instruction.location.line, instruction.location.column};
    if (!Code::jump(instruction.jump, jumpBits))
        return {false, "Mnemônico jump desconhecido: '" + instruction.jump + "'.",
                instruction.location.line, instruction.location.column};
    machineCode = "111" + compBits + destBits + jumpBits;
    return {true, {}, 0, 0};
}

AssemblyResult parseNumericA(const AssemblyInstruction& instruction,
                             std::uint32_t& value)
{
    const std::string& text = instruction.symbol;
    const auto parsed = std::from_chars(text.data(), text.data() + text.size(), value, 10);
    if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size())
        return {false, "Valor numérico inválido em A-instruction: @" + text,
                instruction.location.line, instruction.location.column};
    if (value > 32767)
        return {false, "Valor da A-instruction fora do intervalo permitido (0 a 32767).",
                instruction.location.line, instruction.location.column};
    return {true, {}, 0, 0};
}

bool isNumericLike(const std::string& text)
{
    return !text.empty() && (text.front() == '-' ||
        (text.front() >= '0' && text.front() <= '9'));
}

} // namespace

AssemblyResult Assembler::assemble(std::istream& input, std::ostream& output) const
{
    // Bufferiza a entrada para que as duas passagens também funcionem com streams
    // que não oferecem seekg(). A localização física das linhas é preservada pelo Parser.
    std::ostringstream sourceBuffer;
    sourceBuffer << input.rdbuf();
    if (input.bad())
        return {false, "Falha durante a leitura do arquivo Assembly.", 0, 0};
    const std::string source = sourceBuffer.str();

    std::istringstream firstPassInput(source);
    AssemblerParser parser(firstPassInput);
    std::vector<AssemblyInstruction> instructions;
    SymbolTable symbols;
    std::uint32_t romAddress = 0;

    // Primeira passagem: valida a entrada e registra todos os labels antes
    // de qualquer alocação automática de variável.
    while (true) {
        const auto advance = parser.advance();
        if (advance == ParserAdvanceResult::EndOfInput) break;
        if (advance == ParserAdvanceResult::Error) {
            const auto* error = parser.error();
            return {false, error ? error->message : "Falha desconhecida no Parser.",
                    error ? error->location.line : 0,
                    error ? error->location.column : 0};
        }

        const auto* current = parser.currentInstruction();
        if (!current)
            return {false, "Parser não disponibilizou a instrução atual.", 0, 0};
        instructions.push_back(*current);
        const auto& instruction = instructions.back();

        if (instruction.type == InstructionType::LInstruction) {
            if (symbols.isPredefined(instruction.symbol))
                return {false, "Label '" + instruction.symbol +
                        "' conflita com um símbolo predefinido.",
                        instruction.location.line, instruction.location.column};
            if (!symbols.addLabel(instruction.symbol, romAddress))
                return {false, "Label duplicado: '" + instruction.symbol + "'.",
                        instruction.location.line, instruction.location.column};
            continue;
        }

        if (instruction.type == InstructionType::AInstruction) {
            if (isNumericLike(instruction.symbol)) {
                std::uint32_t ignored = 0;
                const auto result = parseNumericA(instruction, ignored);
                if (!result.success) return result;
            }
        } else {
            std::string ignored;
            const auto result = encodeCInstruction(instruction, ignored);
            if (!result.success) return result;
        }
        ++romAddress;
    }

    // Segunda passagem: resolve A-instructions e gera A/C na ordem original.
    std::uint32_t nextVariableAddress = 16;
    for (const auto& instruction : instructions) {
        if (instruction.type == InstructionType::LInstruction) continue;

        std::string machineCode;
        if (instruction.type == InstructionType::AInstruction) {
            std::uint32_t value = 0;
            if (isNumericLike(instruction.symbol)) {
                const auto result = parseNumericA(instruction, value);
                if (!result.success) return result;
            } else if (!symbols.addressOf(instruction.symbol, value)) {
                if (nextVariableAddress > 16383)
                    return {false, "Faixa de endereços para variáveis esgotada (16 a 16383).",
                            instruction.location.line, instruction.location.column};
                value = nextVariableAddress++;
                symbols.addVariable(instruction.symbol, value);
            }
            if (value > 32767)
                return {false, "Endereço resolvido fora do intervalo permitido da A-instruction (0 a 32767).",
                        instruction.location.line, instruction.location.column};
            machineCode = "0" + toBinary(value, 15);
        } else {
            const auto result = encodeCInstruction(instruction, machineCode);
            if (!result.success) return result;
        }

        output << machineCode << '\n';
        if (!output)
            return {false, "Falha durante a gravação do código de máquina.",
                    instruction.location.line, instruction.location.column};
    }

    return {true, {}, 0, 0};
}

} // namespace jack::assembler
