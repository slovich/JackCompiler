#include "jack/assembler/assembler.h"
#include "jack/assembler/assemblerparser.h"
#include "jack/assembler/code.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <utility>

#ifndef JACK_TEST_SOURCE_DIR
#define JACK_TEST_SOURCE_DIR "."
#endif

namespace {
int failures = 0;
void check(bool condition, const std::string& name)
{
    if (!condition) { std::cerr << "[FALHA] " << name << '\n'; ++failures; }
}

void checkCodeTables()
{
    using jack::assembler::Code;
    const std::vector<std::pair<std::string, std::string>> comp = {
        {"0","0101010"},{"1","0111111"},{"-1","0111010"},{"D","0001100"},
        {"A","0110000"},{"M","1110000"},{"!D","0001101"},{"!A","0110001"},
        {"!M","1110001"},{"-D","0001111"},{"-A","0110011"},{"-M","1110011"},
        {"D+1","0011111"},{"A+1","0110111"},{"M+1","1110111"},{"D-1","0001110"},
        {"A-1","0110010"},{"M-1","1110010"},{"D+A","0000010"},{"D+M","1000010"},
        {"D-A","0010011"},{"D-M","1010011"},{"A-D","0000111"},{"M-D","1000111"},
        {"D&A","0000000"},{"D&M","1000000"},{"D|A","0010101"},{"D|M","1010101"}
    };
    for (const auto& item : comp) {
        std::string bits;
        check(Code::comp(item.first, bits) && bits == item.second,
              "Code comp " + item.first);
    }
    const std::vector<std::pair<std::string, std::string>> dest = {
        {"","000"},{"M","001"},{"D","010"},{"MD","011"},{"DM","011"},
        {"A","100"},{"AM","101"},{"AD","110"},{"AMD","111"},{"ADM","111"}
    };
    for (const auto& item : dest) {
        std::string bits;
        check(Code::dest(item.first, bits) && bits == item.second,
              "Code dest " + item.first);
    }
    const std::vector<std::pair<std::string, std::string>> jump = {
        {"","000"},{"JGT","001"},{"JEQ","010"},{"JGE","011"},
        {"JLT","100"},{"JNE","101"},{"JLE","110"},{"JMP","111"}
    };
    for (const auto& item : jump) {
        std::string bits;
        check(Code::jump(item.first, bits) && bits == item.second,
              "Code jump " + item.first);
    }
    std::string ignored;
    check(!Code::comp("M+D", ignored), "comp não aceita mnemônico fora da tabela");
    check(!Code::dest("X", ignored), "dest desconhecido rejeitado");
    check(!Code::jump("JXX", ignored), "jump desconhecido rejeitado");
}

void parserRecognizesInstructionKinds()
{
    std::istringstream input("// comentário\n  @21 // A\nMD = M + 1; JGT\n(LOOP_1)\n\n");
    jack::assembler::AssemblerParser parser(input);
    using namespace jack::assembler;
    check(parser.advance() == ParserAdvanceResult::InstructionAvailable,
          "Parser disponibiliza A-instruction");
    check(parser.currentInstruction() && parser.currentInstruction()->type == InstructionType::AInstruction
          && parser.currentInstruction()->symbol == "21", "Parser extrai A numérica");
    check(parser.currentInstruction()->location.line == 2, "Parser preserva linha da A");
    check(parser.advance() == ParserAdvanceResult::InstructionAvailable,
          "Parser disponibiliza C-instruction");
    const auto* c = parser.currentInstruction();
    check(c && c->type == InstructionType::CInstruction && c->dest == "MD"
          && c->comp == "M+1" && c->jump == "JGT", "Parser separa campos C");
    check(parser.advance() == ParserAdvanceResult::InstructionAvailable,
          "Parser reconhece L-instruction");
    check(parser.currentInstruction() && parser.currentInstruction()->type == InstructionType::LInstruction
          && parser.currentInstruction()->symbol == "LOOP_1", "Parser extrai rótulo");
    check(parser.advance() == ParserAdvanceResult::EndOfInput, "Parser ignora linhas vazias e chega ao EOF");
}

void parserRejectsWhitespaceInsideSymbols()
{
    using namespace jack::assembler;
    const std::vector<std::pair<std::string, ParserErrorCode>> invalid = {
        {"@FOO BAR\n", ParserErrorCode::InvalidAInstruction},
        {"@FOO\tBAR\n", ParserErrorCode::InvalidAInstruction},
        {"(FOO BAR)\n", ParserErrorCode::InvalidLabel},
        {"(FOO\tBAR)\n", ParserErrorCode::InvalidLabel},
        {"@FOO BAR // comentário\n", ParserErrorCode::InvalidAInstruction},
        {"(FOO BAR) // comentário\n", ParserErrorCode::InvalidLabel}
    };

    for (const auto& item : invalid) {
        std::istringstream input(item.first);
        AssemblerParser parser(input);
        check(parser.advance() == ParserAdvanceResult::Error,
              "Parser rejeita whitespace interno em símbolo: " + item.first);
        check(parser.error() && parser.error()->code == item.second,
              "Parser classifica corretamente erro de símbolo: " + item.first);
        check(parser.error() && parser.error()->location.line == 1,
              "Parser preserva linha do erro de símbolo: " + item.first);
    }

    const std::vector<std::string> valid = {
        "  @  FOO  // comentário\n",
        "  ( FOO )  // comentário\n",
        "  MD = M + 1 ; JGT  // comentário\n"
    };
    for (const auto& source : valid) {
        std::istringstream input(source);
        AssemblerParser parser(input);
        check(parser.advance() == ParserAdvanceResult::InstructionAvailable,
              "Parser preserva whitespace externo/estrutural válido: " + source);
    }
}

void assemblerRejectsWhitespaceInsideSymbols()
{
    const std::vector<std::string> invalid = {
        "@FOO BAR\n", "@FOO\tBAR\n", "(FOO BAR)\n", "(FOO\tBAR)\n",
        "@FOO BAR // comentário\n", "(FOO BAR) // comentário\n"
    };
    for (const auto& source : invalid) {
        std::istringstream input(source);
        std::ostringstream output;
        const auto result = jack::assembler::Assembler{}.assemble(input, output);
        check(!result.success, "Assembler rejeita identificador com whitespace interno: " + source);
        check(result.line == 1, "Assembler informa linha do whitespace interno: " + source);
    }
}

void assemblerEncodesInstructions()
{
    std::istringstream input("@0\n@21\n@32767\nD=A\nMD=M+1\n0;JMP\n(IGNORADO)\n");
    std::ostringstream output;
    const auto result = jack::assembler::Assembler{}.assemble(input, output);
    const std::string expected =
        "0000000000000000\n"
        "0000000000010101\n"
        "0111111111111111\n"
        "1110110000010000\n"
        "1111110111011000\n"
        "1110101010000111\n";
    check(result.success, "Assembler codifica instruções válidas");
    check(output.str() == expected, "Assembler gera códigos binários esperados");
}

void assemblerRejectsUnsupportedOrInvalidInput()
{
    const std::vector<std::pair<std::string, std::string>> cases = {
        {"@32768\n", "A-instruction acima do limite rejeitada"},
        {"@-1\n", "A-instruction negativa rejeitada"},
        {"D=M+D\n", "comp não suportado rejeitado"},
        {"Q=M\n", "dest inválido rejeitado"},
        {"D;JXX\n", "jump inválido rejeitado"},
        {"(LOOP\n", "rótulo malformado rejeitado"},
        {"D==M\n", "C-instruction malformada rejeitada"}
    };
    for (const auto& item : cases) {
        std::istringstream input(item.first);
        std::ostringstream output;
        const auto result = jack::assembler::Assembler{}.assemble(input, output);
        check(!result.success, item.second);
    }
}

std::string readFile(const std::string& path)
{
    std::ifstream input(path, std::ios::binary);
    std::ostringstream contents;
    contents << input.rdbuf();
    return contents.str();
}

void assembleNand2TetrisFixture(const std::string& relativePath,
                                std::size_t expectedInstructions)
{
    const std::string sourcePath = std::string(JACK_TEST_SOURCE_DIR) + "/" + relativePath;
    std::ifstream input(sourcePath, std::ios::binary);
    check(input.is_open(), "fixture abre: " + relativePath);
    if (!input.is_open()) return;
    std::ostringstream output;
    const auto result = jack::assembler::Assembler{}.assemble(input, output);
    check(result.success, "fixture monta: " + relativePath + (result.success ? "" : " - " + result.message));
    std::istringstream lines(output.str());
    std::string line;
    std::size_t count = 0;
    while (std::getline(lines, line)) {
        ++count;
        bool valid = line.size() == 16;
        for (char bit : line) valid = valid && (bit == '0' || bit == '1');
        check(valid, "linha possui 16 bits em " + relativePath + " linha " + std::to_string(count));
    }
    check(count == expectedInstructions,
          "quantidade de instruções em " + relativePath + " (obtido " + std::to_string(count) + ")");
}


void assemblerResolvesSymbolsAndVariables()
{
    using jack::assembler::Assembler;
    const std::vector<std::pair<std::string, std::string>> cases = {
        {"@SP\n@LCL\n@ARG\n@THIS\n@THAT\n@R15\n@SCREEN\n@KBD\n",
         "0000000000000000\n0000000000000001\n0000000000000010\n0000000000000011\n0000000000000100\n0000000000001111\n0100000000000000\n0110000000000000\n"},
        {"@LOOP\n0;JMP\n(LOOP)\n@LOOP\n",
         "0000000000000010\n1110101010000111\n0000000000000010\n"},
        {"@var\n@other\n@var\n",
         "0000000000010000\n0000000000010001\n0000000000010000\n"},
        {"(A)\n(B)\n@B\n@A\n",
         "0000000000000000\n0000000000000000\n"},
        {"@FORWARD\nD=A\n(FORWARD)\n@FORWARD\n",
         "0000000000000010\n1110110000010000\n0000000000000010\n"}
    };
    for (const auto& item : cases) {
        std::istringstream input(item.first);
        std::ostringstream output;
        const auto result = Assembler{}.assemble(input, output);
        check(result.success, "Assembler resolve símbolos: " + result.message);
        check(output.str() == item.second, "codificação simbólica esperada");
    }
}


void assemblerCoversAllPredefinedSymbols()
{
    std::vector<std::pair<std::string, unsigned int>> symbols = {
        {"SP",0}, {"LCL",1}, {"ARG",2}, {"THIS",3}, {"THAT",4},
        {"SCREEN",16384}, {"KBD",24576}
    };
    for (unsigned int i = 0; i <= 15; ++i)
        symbols.emplace_back("R" + std::to_string(i), i);

    std::string source, expected;
    for (const auto& symbol : symbols) {
        source += "@" + symbol.first + "\n";
        std::string bits(16, '0');
        for (unsigned int bit = 0; bit < 15; ++bit)
            if ((symbol.second & (1u << bit)) != 0) bits[15 - bit] = '1';
        expected += bits + "\n";
    }
    std::istringstream input(source);
    std::ostringstream output;
    const auto result = jack::assembler::Assembler{}.assemble(input, output);
    check(result.success, "todos os símbolos predefinidos são resolvidos");
    check(output.str() == expected, "endereços de todos os símbolos predefinidos estão corretos");
}

void assemblerRejectsSymbolConflicts()
{
    const std::vector<std::string> cases = {
        "(LOOP)\n(LOOP)\n", "(R0)\n", "(BAD-NAME)\n", "@9NAME\n", "@name?\n"
    };
    for (const auto& source : cases) {
        std::istringstream input(source);
        std::ostringstream output;
        const auto result = jack::assembler::Assembler{}.assemble(input, output);
        check(!result.success, "símbolo inválido ou conflito rejeitado: " + source);
        check(result.line > 0, "erro de símbolo informa linha física");
    }
}

void assemblerMatchesOfficialSymbolicPrograms()
{
    const std::vector<std::pair<std::string, std::string>> fixtures = {
        {"nand2tetris/projects/6/max/Max.asm", "nand2tetris/projects/5/Max.hack"},
        {"nand2tetris/projects/6/rect/Rect.asm", "nand2tetris/projects/5/Rect.hack"}
    };
    for (const auto& fixture : fixtures) {
        std::ifstream input(std::string(JACK_TEST_SOURCE_DIR) + "/" + fixture.first,
                            std::ios::binary);
        std::ostringstream output;
        const auto result = jack::assembler::Assembler{}.assemble(input, output);
        check(result.success, "programa oficial com símbolos monta: " + fixture.first +
              (result.success ? "" : " - " + result.message));
        const auto expected = readFile(std::string(JACK_TEST_SOURCE_DIR) + "/" + fixture.second);
        auto normalizeNewlines = [](std::string value) {
            std::string normalized;
            normalized.reserve(value.size());
            for (std::size_t i = 0; i < value.size(); ++i) {
                if (value[i] == '\r' && i + 1 < value.size() && value[i + 1] == '\n')
                    continue;
                normalized.push_back(value[i]);
            }
            return normalized;
        };
        check(normalizeNewlines(output.str()) == normalizeNewlines(expected),
              "saída idêntica à referência oficial (normalizando CRLF/LF): " + fixture.first);
    }
}

void addMatchesBundledReference()
{
    const std::string root = JACK_TEST_SOURCE_DIR;
    std::ifstream input(root + "/nand2tetris/projects/6/add/Add.asm", std::ios::binary);
    std::ostringstream output;
    const auto result = jack::assembler::Assembler{}.assemble(input, output);
    check(result.success, "Add.asm monta");
    std::string reference = readFile(root + "/nand2tetris/projects/5/Add.hack");
    std::string generated = output.str();
    auto normalizeNewlines = [](std::string value) {
        std::string normalized;
        normalized.reserve(value.size());
        for (std::size_t i = 0; i < value.size(); ++i) {
            if (value[i] == '\r' && i + 1 < value.size() && value[i + 1] == '\n')
                continue;
            normalized.push_back(value[i]);
        }
        return normalized;
    };
    check(normalizeNewlines(generated) == normalizeNewlines(reference),
          "Add.asm coincide com Add.hack de referência distribuído (normalizando CRLF/LF)");
}

} // namespace

int main()
{
    checkCodeTables();
    parserRecognizesInstructionKinds();
    parserRejectsWhitespaceInsideSymbols();
    assemblerEncodesInstructions();
    assemblerRejectsWhitespaceInsideSymbols();
    assemblerRejectsUnsupportedOrInvalidInput();
    assemblerResolvesSymbolsAndVariables();
    assemblerCoversAllPredefinedSymbols();
    assemblerRejectsSymbolConflicts();
    assemblerMatchesOfficialSymbolicPrograms();
    addMatchesBundledReference();
    assembleNand2TetrisFixture("nand2tetris/projects/6/max/MaxL.asm", 16);
    assembleNand2TetrisFixture("nand2tetris/projects/6/rect/RectL.asm", 25);
    assembleNand2TetrisFixture("nand2tetris/projects/6/pong/PongL.asm", 27483);
    if (failures != 0) {
        std::cerr << failures << " teste(s) falharam.\n";
        return 1;
    }
    std::cout << "Todos os testes do Assembler passaram.\n";
    return 0;
}
