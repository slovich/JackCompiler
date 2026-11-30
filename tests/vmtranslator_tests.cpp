#include "jack/vmtranslator/vmparser.h"
#include "jack/vmtranslator/vmtranslator.h"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstdint>

namespace {
int failures = 0;
void check(bool condition, const char* name)
{
    if (!condition) { std::cerr << "[FALHA] " << name << '\n'; ++failures; }
}

void parserValidCommands()
{
    std::istringstream input("  // comentário\n push constant 7 // valor\nadd\nnot\n");
    jack::vmtranslator::VMParser parser(input, "ParserTest.vm");
    using namespace jack::vmtranslator;
    check(parser.advance() == ParserAdvanceResult::CommandAvailable, "parser push disponível");
    check(parser.currentCommand() && parser.currentCommand()->type == VMCommandType::Push
          && parser.currentCommand()->segment == MemorySegment::Constant
          && parser.currentCommand()->index == 7, "parser decompõe push constant");
    check(parser.currentCommand()->location.line == 2, "parser preserva linha de origem");
    check(parser.advance() == ParserAdvanceResult::CommandAvailable
          && parser.currentCommand()->arithmetic == ArithmeticOperation::Add, "parser add");
    check(parser.advance() == ParserAdvanceResult::CommandAvailable
          && parser.currentCommand()->arithmetic == ArithmeticOperation::Not, "parser not");
    check(parser.advance() == ParserAdvanceResult::EndOfInput, "parser EOF");
    check(parser.advance() == ParserAdvanceResult::EndOfInput, "parser EOF terminal persistente");
}

void parserRejectsInvalidAndUnsupported()
{
    using namespace jack::vmtranslator;
    {
        std::istringstream input("pop constant 0\n");
        VMParser parser(input, "Bad.vm");
        check(parser.advance() == ParserAdvanceResult::Error, "pop constant rejeitado");
        check(parser.error() && parser.error()->code == VMParserErrorCode::InvalidSegment,
              "pop constant categoria");
        check(parser.advance() == ParserAdvanceResult::Error, "erro terminal persistente");
    }
    {
        std::istringstream input("push temp 8\n");
        VMParser parser(input);
        check(parser.advance() == ParserAdvanceResult::Error
              && parser.error()->code == VMParserErrorCode::InvalidIndex, "temp fora do limite");
    }
    {
        std::istringstream input("label LOOP\n");
        VMParser parser(input);
        check(parser.advance() == ParserAdvanceResult::CommandAvailable
              && parser.currentCommand()
              && parser.currentCommand()->type == VMCommandType::Label,
              "comando Parte 2 sintaticamente válido disponibilizado ao consumidor");
    }
    {
        std::istringstream input("function __JACKCOMPILER_INTERNAL$bad 0\n");
        VMParser parser(input);
        check(parser.advance() == ParserAdvanceResult::Error
              && parser.error()->code == VMParserErrorCode::InvalidSymbol,
              "namespace interno reservado");
    }
    {
        std::istringstream input("label Main$ret.12\n");
        VMParser parser(input);
        check(parser.advance() == ParserAdvanceResult::Error
              && parser.error()->code == VMParserErrorCode::InvalidSymbol,
              "padrão reservado de endereço de retorno");
    }
}

void translatorArithmeticAndMemory()
{
    using namespace jack::vmtranslator;
    std::istringstream input("push constant 7\npush constant 8\nadd\nsub\nneg\neq\ngt\nlt\nand\nor\nnot\npush local 2\npop argument 1\n");
    std::ostringstream output;
    VMTranslator translator(output);
    translator.beginTranslation();
    const auto result = translator.translateFile(input, "Arithmetic.vm", "Arithmetic");
    const std::string assembly = output.str();
    check(result.success, "translator comandos básicos");
    check(assembly.find("@7\nD=A") != std::string::npos, "push constant");
    check(assembly.find("M=D+M") != std::string::npos, "add usa comp Hack canônica D+M");
    check(assembly.find("M=M+D") == std::string::npos, "add não emite comp Hack inválida M+D");
    check(assembly.find("M=M-D") != std::string::npos, "sub preserva M-D");
    check(assembly.find("M=-M") != std::string::npos, "neg");
    check(assembly.find("D=M-D") != std::string::npos, "eq usa subtração válida");
    check(assembly.find("D;JGT") != std::string::npos, "gt gera salto condicional");
    check(assembly.find("D;JLT") != std::string::npos, "lt gera salto condicional");
    check(assembly.find("M=D&M") != std::string::npos, "and usa comp Hack canônica D&M");
    check(assembly.find("M=M&D") == std::string::npos, "and não emite comp Hack não canônica M&D");
    check(assembly.find("M=D|M") != std::string::npos, "or usa comp Hack canônica D|M");
    check(assembly.find("M=M|D") == std::string::npos, "or não emite comp Hack não canônica M|D");
    check(assembly.find("M=!M") != std::string::npos, "not");
    check(assembly.find("CMP_TRUE.0") != std::string::npos, "rótulo exclusivo de comparação");
    check(assembly.find("@LCL") != std::string::npos, "push local");
    check(assembly.find("@ARG") != std::string::npos && assembly.find("@R13") != std::string::npos,
          "pop argument preserva endereço em R13");
}

void translatorStaticBaseValidation()
{
    using namespace jack::vmtranslator;
    {
        std::istringstream input("push static 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        translator.beginTranslation();
        const auto result = translator.translateFile(input, "Bad-Name.vm", "Bad-Name");
        check(!result.success && result.location.line == 1, "basename static inválido rejeitado com linha");
        check(output.str().empty(), "nenhum Assembly emitido antes de validar static");
    }
    {
        std::istringstream input("push static 3\n");
        std::ostringstream output;
        VMTranslator translator(output);
        translator.beginTranslation();
        const auto result = translator.translateFile(input, "Good.vm", "Good");
        check(result.success && output.str().find("@Good.3") != std::string::npos,
              "símbolo static usa basename literal");
    }
}

void flowCommandsWriter()
{
    using namespace jack::vmtranslator;
    std::ostringstream output;
    AssemblyCodeWriter writer(output);
    VMTranslationError error;
    const SourceLocation location{"Flow.vm", 1, 1};

    writer.beginTranslation();
    writer.beginFile("Flow");
    check(writer.writeLabel("LOOP", location, error), "writer label global");
    check(writer.writeGoto("LOOP", location, error), "writer goto global");
    check(writer.writeIf("LOOP", location, error), "writer if-goto global");
    writer.beginFunction("Main.main");
    check(writer.writeLabel("LOOP", location, error), "writer label em função");
    check(writer.writeGoto("LOOP", location, error), "writer goto em função");

    const std::string assembly = output.str();
    check(assembly.find("(GLOBAL$LOOP)\n") != std::string::npos,
          "label global qualificado");
    check(assembly.find("@GLOBAL$LOOP\n0;JMP\n") != std::string::npos,
          "goto global incondicional");
    check(assembly.find("@SP\nAM=M-1\nD=M\n@GLOBAL$LOOP\nD;JNE\n") != std::string::npos,
          "if-goto desempilha e salta quando diferente de zero");
    check(assembly.find("(Main.main$LOOP)\n") != std::string::npos,
          "label de função qualificado");
    check(assembly.find("@Main.main$LOOP\n0;JMP\n") != std::string::npos,
          "goto de função qualificado");
}

void translationUnitFlowCommands()
{
    using namespace jack::vmtranslator;
    {
        std::istringstream input("label LOOP\ngoto LOOP\npush constant 1\nif-goto LOOP\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const std::vector<VMTranslationInput> files = {{std::ref(input), "Flow.vm", "Flow"}};
        const auto result = translator.translateUnit(files);
        check(result.success, "translateUnit emite label/goto/if-goto");
        check(output.str().find("(GLOBAL$LOOP)\n") != std::string::npos,
              "translateUnit emite label global qualificado");
        check(output.str().find("@GLOBAL$LOOP\n0;JMP\n") != std::string::npos,
              "translateUnit emite goto");
        check(output.str().find("@SP\nAM=M-1\nD=M\n@GLOBAL$LOOP\nD;JNE\n") != std::string::npos,
              "translateUnit emite if-goto consumidor de pilha");
    }
    {
        std::istringstream input("goto MISSING\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "MissingGoto.vm", "MissingGoto"}});
        check(!result.success && result.message.find("Referência a rótulo inexistente 'GLOBAL$MISSING'") != std::string::npos,
              "goto inexistente diagnosticado");
        check(result.location.sourceName == "MissingGoto.vm" && result.location.line == 1,
              "goto inexistente informa origem e linha");
        check(output.str().empty(), "goto inexistente não emite Assembly");
    }
    {
        std::istringstream input("if-goto MISSING\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "MissingIf.vm", "MissingIf"}});
        check(!result.success && result.message.find("GLOBAL$MISSING") != std::string::npos,
              "if-goto inexistente diagnosticado");
        check(output.str().empty(), "if-goto inexistente não emite Assembly");
    }
    {
        std::istringstream input("label DUP\nlabel DUP\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Duplicate.vm", "Duplicate"}});
        check(!result.success && result.message.find("Colisão de símbolo Assembly 'GLOBAL$DUP'") != std::string::npos,
              "rótulo global duplicado rejeitado");
        check(output.str().empty(), "rótulo global duplicado não emite Assembly");
    }
    {
        std::istringstream first("label SHARED\n");
        std::istringstream second("goto SHARED\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(result.success, "referência global pode resolver declaração em outro arquivo");
        check(output.str().find("(GLOBAL$SHARED)") != std::string::npos
              && output.str().find("@GLOBAL$SHARED") != std::string::npos,
              "resolução global entre arquivos");
    }
    {
        std::istringstream input("function Main.main 0\nlabel DUP\nlabel DUP\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "DuplicateFunction.vm", "DuplicateFunction"}});
        check(!result.success && result.message.find("Main.main$DUP") != std::string::npos,
              "rótulo duplicado na mesma função rejeitado antes da emissão");
        check(output.str().empty(), "duplicidade na função não emite Assembly");
    }
    {
        std::istringstream first("label SHARED\n");
        std::istringstream second("label SHARED\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(!result.success && result.message.find("GLOBAL$SHARED") != std::string::npos,
              "duplicidade global entre arquivos detectada");
        check(output.str().empty(), "colisão entre arquivos não emite Assembly");
    }
    {
        std::istringstream input("function Main.main 0\nlabel LOOP\ngoto LOOP\nfunction Util.work 0\nlabel LOOP\ngoto LOOP\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Functions.vm", "Functions"}});
        check(result.success, "function habilita pré-análise de escopos distintos e emissão");
        check(output.str().find("(Main.main$LOOP)") != std::string::npos
              && output.str().find("(Util.work$LOOP)") != std::string::npos,
              "rótulos de funções distintas são emitidos em escopos próprios");
    }
    {
        std::istringstream input("goto TARGET\nfunction GLOBAL$TARGET 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "FunctionOnly.vm", "FunctionOnly"}});
        check(!result.success && result.message.find("Referência a rótulo inexistente 'GLOBAL$TARGET'") != std::string::npos,
              "declaração de função não satisfaz referência a rótulo");
        check(output.str().empty(), "referência resolvida incorretamente não emite Assembly");
    }
    {
        std::istringstream input("function Main.main 0\ngoto LOOP\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Scoped.vm", "Scoped"}});
        check(!result.success && result.message.find("Main.main$LOOP") != std::string::npos,
              "referência dentro de função não resolve rótulo global homônimo ausente");
        check(output.str().empty(), "referência de função inválida não emite Assembly");
    }
    {
        std::istringstream first("push constant 7\n");
        std::istringstream second("label LATE\ngoto ABSENT\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(!result.success && result.location.sourceName == "B.vm",
              "erro de referência em arquivo posterior identificado");
        check(output.str().empty(), "erro de análise em arquivo posterior impede emissão parcial");
    }
}

void translationUnitPreanalysis()
{
    using namespace jack::vmtranslator;
    {
        std::istringstream first("push static 0\n");
        std::istringstream second("function A.0 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const std::vector<VMTranslationInput> files = {
            {std::ref(first), "A.vm", "A"},
            {std::ref(second), "B.vm", "B"}
        };
        const auto result = translator.translateUnit(files);
        check(!result.success && result.message.find("A.0") != std::string::npos,
              "pré-análise detecta colisão static/função entre arquivos");
        check(output.str().empty(), "colisão global impede qualquer emissão");
    }
    {
        std::istringstream first("push constant 1\n");
        std::istringstream second("label LOOP extra\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const std::vector<VMTranslationInput> files = {
            {std::ref(first), "A.vm", "A"},
            {std::ref(second), "B.vm", "B"}
        };
        const auto result = translator.translateUnit(files);
        check(!result.success && result.location.sourceName == "B.vm",
              "pré-leitura de todos os arquivos antes da emissão");
        check(output.str().empty(), "erro tardio de parsing não deixa saída parcial");
    }
    {
        std::istringstream first("function Main.main 0\ncall Target.run 0\nlabel ret.0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const std::vector<VMTranslationInput> files = {
            {std::ref(first), "Main.vm", "Main"}
        };
        const auto result = translator.translateUnit(files);
        check(!result.success && result.message.find("Main.main$ret.0") != std::string::npos,
              "pré-análise detecta colisão de label com endereço de retorno gerado");
        check(output.str().empty(), "colisão com retorno impede emissão");
    }
}


struct HackMachine {
    std::vector<std::string> instructions;
    std::unordered_map<std::string, std::size_t> labels;
    std::vector<std::int32_t> ram = std::vector<std::int32_t>(32768, 0);
    std::int32_t a = 0;
    std::int32_t d = 0;
    std::size_t pc = 0;

    bool load(const std::string& assembly)
    {
        std::istringstream lines(assembly);
        std::string line;
        while (std::getline(lines, line)) {
            if (line.empty()) continue;
            if (line.front() == '(' && line.back() == ')') {
                labels[line.substr(1, line.size() - 2)] = instructions.size();
            } else {
                instructions.push_back(line);
            }
        }
        return !instructions.empty();
    }

    bool runUntil(const std::string& stopLabel)
    {
        const auto stop = labels.find(stopLabel);
        if (stop == labels.end()) return false;
        for (std::size_t steps = 0; steps < 2000000 && pc != stop->second; ++steps) {
            if (pc >= instructions.size()) return false;
            const std::string& instruction = instructions[pc++];
            if (instruction.size() > 1 && instruction.front() == '@') {
                const std::string operand = instruction.substr(1);
                if (operand == "SP") a = 0;
                else if (operand == "R13") a = 13;
                else if (operand == "R14") a = 14;
                else if (operand == "R15") a = 15;
                else if (labels.count(operand)) a = static_cast<std::int32_t>(labels.at(operand));
                else {
                    try { a = std::stoi(operand); }
                    catch (...) { return false; }
                }
                if (a < 0 || a > 32767) return false;
                continue;
            }
            if (instruction == "D=A") d = a;
            else if (instruction == "M=D") ram[static_cast<std::size_t>(a)] = d;
            else if (instruction == "D=M") d = ram[static_cast<std::size_t>(a)];
            else if (instruction == "A=M") a = ram[static_cast<std::size_t>(a)];
            else if (instruction == "M=M+1") ++ram[static_cast<std::size_t>(a)];
            else if (instruction == "M=M-1") --ram[static_cast<std::size_t>(a)];
            else if (instruction == "M=0") ram[static_cast<std::size_t>(a)] = 0;
            else if (instruction == "D;JEQ") { if (d == 0) {
                const auto target = labels.find(instructions[pc - 2].substr(1));
                if (target == labels.end()) return false;
                pc = target->second;
            }}
            else if (instruction == "0;JMP") {
                if (pc < 2 || instructions[pc - 2].empty() || instructions[pc - 2][0] != '@') return false;
                const auto target = labels.find(instructions[pc - 2].substr(1));
                if (target == labels.end()) return false;
                pc = target->second;
            }
            else return false;
        }
        return pc == stop->second;
    }
};

void functionParserValidation()
{
    using namespace jack::vmtranslator;
    const std::vector<std::string> invalid = {
        "function F 32768\n", "function F -1\n", "function F abc\n",
        "function F\n", "function F 1 extra\n", "function bad-name 0\n"
    };
    for (const auto& source : invalid) {
        std::istringstream input(source);
        VMParser parser(input, "InvalidFunction.vm");
        check(parser.advance() == ParserAdvanceResult::Error,
              "function rejeita nVars inválido, ausente ou argumento extra");
        check(parser.error() && parser.error()->location.sourceName == "InvalidFunction.vm"
              && parser.error()->location.line == 1,
              "erro function preserva origem e linha");
    }
    {
        std::istringstream input("function F 32767\n");
        VMParser parser(input);
        check(parser.advance() == ParserAdvanceResult::CommandAvailable
              && parser.currentCommand()->count == 32767,
              "function aceita limite inclusivo 32767");
    }
}

void writerRejectsExcessiveLocalCount()
{
    using namespace jack::vmtranslator;
    std::ostringstream output;
    AssemblyCodeWriter writer(output);
    VMTranslationError error;
    const bool result = writer.writeFunction("Main.main", 32768, {"Writer.vm", 1, 1}, error);
    check(!result && error.location.sourceName == "Writer.vm",
          "writer também rejeita nVars acima de 32767");
    check(output.str().empty(), "writer não emite declaração para nVars inválido");
}

void simulateLocalInitialization(std::uint32_t count)
{
    using namespace jack::vmtranslator;
    std::ostringstream output;
    AssemblyCodeWriter writer(output);
    VMTranslationError error;
    const SourceLocation location{"Function.vm", 1, 1};
    writer.beginTranslation();
    writer.beginFile("Function");
    const bool emitted = writer.writeFunction("Main.main", count, location, error);
    check(emitted, "writer emite declaração e inicialização de função");
    check(writer.context().currentFunction == "Main.main",
          "writer atualiza contexto para a função declarada");

    if (count == 0) {
        check(output.str() == "(Main.main)\n", "nVars zero não emite inicialização");
        return;
    }

    const std::string loop = "__JACKCOMPILER_INTERNAL$LOCAL_INIT_LOOP.0";
    const std::string end = "__JACKCOMPILER_INTERNAL$LOCAL_INIT_END.0";
    HackMachine machine;
    check(machine.load(output.str()), "assembly de inicialização pode ser carregado");
    machine.ram[0] = 256;
    machine.ram[259] = 777;
    machine.ram[255] = 555;
    for (int i = 5; i <= 15; ++i) machine.ram[static_cast<std::size_t>(i)] = 1000 + i;
    const auto preserved = machine.ram;
    check(machine.runUntil(end), "laço de inicialização termina no rótulo final");
    check(machine.ram[0] == 256 + static_cast<std::int32_t>(count),
          "SP avança exatamente nVars posições");
    for (std::uint32_t i = 0; i < count && i < 3; ++i)
        check(machine.ram[256 + i] == 0, "posição local inicializada com zero");
    if (count <= 3)
        check(machine.ram[256 + count] == preserved[256 + count],
              "posição imediatamente após os locais permanece preservada");
    check(machine.ram[255] == preserved[255], "memória anterior ao SP permanece preservada");
    for (int i = 5; i <= 12; ++i)
        check(machine.ram[static_cast<std::size_t>(i)] == preserved[static_cast<std::size_t>(i)],
              "segmento temp permanece preservado");
    check(machine.ram[14] == preserved[14] && machine.ram[15] == preserved[15],
          "registradores RAM R14/R15 permanecem preservados");
    check(machine.ram[13] == 0, "registrador scratch R13 termina sem contador pendente");
    (void)loop;
}

void translationUnitFunctions()
{
    using namespace jack::vmtranslator;
    {
        std::istringstream input("function Main.main 0\nfunction Foo.bar 3\nlabel LOOP\ngoto LOOP\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Functions.vm", "Functions"}});
        check(result.success, "translateUnit emite declarações function e fluxo posterior");
        check(output.str().find("(Main.main)\n") == 0, "declaração de função sem qualificação GLOBAL");
        check(output.str().find("(Foo.bar)\n") != std::string::npos,
              "segunda função declarada com nome original");
        check(output.str().find("(Foo.bar$LOOP)\n") != std::string::npos,
              "function atualiza contexto para qualificação de label");
        check(output.str().find("__JACKCOMPILER_INTERNAL$LOCAL_INIT_LOOP.0") != std::string::npos,
              "inicialização usa rótulo interno reservado");
    }
    {
        std::istringstream first("function Main.main 0\n");
        std::istringstream second("function Main.main 1\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(!result.success && result.message.find("Main.main") != std::string::npos,
              "função duplicada entre arquivos rejeitada");
        check(output.str().empty(), "duplicidade de função não emite Assembly parcial");
    }
    {
        std::istringstream first("push static 0\n");
        std::istringstream second("function A.0 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(!result.success && result.message.find("A.0") != std::string::npos,
              "colisão entre função e símbolo static detectada");
        check(output.str().empty(), "colisão função/static não emite Assembly");
    }
    {
        std::istringstream first("function Main.main 0\n");
        std::istringstream second("function Main.main 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(!result.success && result.location.sourceName == "B.vm",
              "função duplicada em arquivo posterior aponta origem correta");
    }
    {
        std::istringstream first("function Main.main 0\n");
        std::istringstream second("function Broken 0 extra\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(!result.success && result.location.sourceName == "B.vm",
              "erro de parsing posterior à função é diagnosticado");
        check(output.str().empty(), "erro tardio impede emissão parcial da função anterior");
    }
    {
        std::istringstream input("function Main.main 0\ncall Target.run 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Call.vm", "Call"}});
        check(result.success, "call externo é aceito sem definição local do destino");
        check(output.str().find("(Main.main$ret.0)") != std::string::npos,
              "call em função recebe endereço de retorno planejado");
    }
    {
        std::istringstream input("label LOOP\nfunction GLOBAL$LOOP 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "FunctionLabel.vm", "FunctionLabel"}});
        check(!result.success && result.message.find("GLOBAL$LOOP") != std::string::npos,
              "colisão entre símbolo de função e rótulo global detectada");
        check(output.str().empty(), "colisão função/rótulo impede emissão parcial");
    }
    {
        std::istringstream input("function Main.main 32767\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Maximum.vm", "Maximum"}});
        check(result.success && output.str().find("@32767\nD=A\n") != std::string::npos,
              "translateUnit aceita nVars máximo inclusivo sem overflow");
    }
    {
        std::istringstream input("function Main.main 1\nreturn\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Return.vm", "Return"}});
        check(result.success, "return dentro de função é traduzido");
        check(output.str().find("@R14\nA=M\n0;JMP\n") != std::string::npos,
              "return restaura frame e salta pelo endereço preservado");
    }
    {
        std::istringstream input("function Main.main 0\ncall Target.run 0\nlabel ret.0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "ReturnSymbol.vm", "ReturnSymbol"}});
        check(!result.success && result.message.find("Main.main$ret.0") != std::string::npos,
              "convenção de endereço de retorno permanece reservada");
        check(output.str().empty(), "colisão com convenção de retorno não emite saída");
    }
}


void callParserValidation()
{
    using namespace jack::vmtranslator;
    const std::vector<std::string> valid = {"call F 0\n", "call F 32767\n"};
    for (const auto& source : valid) {
        std::istringstream input(source);
        VMParser parser(input, "CallValid.vm");
        check(parser.advance() == ParserAdvanceResult::CommandAvailable
              && parser.currentCommand()->type == VMCommandType::Call,
              "Parser aceita call com nArgs nos limites válidos");
    }
    const std::vector<std::string> invalid = {
        "call F 32768\n", "call F -1\n", "call F abc\n", "call F\n",
        "call F 1 extra\n", "call F 999999999999999999999999999999999999\n",
        "call F 12x\n", "call F +1\n"
    };
    for (const auto& source : invalid) {
        std::istringstream input(source);
        VMParser parser(input, "CallInvalid.vm");
        check(parser.advance() == ParserAdvanceResult::Error,
              "Parser rejeita nArgs inválido, ausente, excedente ou com overflow");
        check(parser.error() && parser.error()->location.sourceName == "CallInvalid.vm"
              && parser.error()->location.line == 1,
              "erro de call preserva origem e linha");
        check(parser.advance() == ParserAdvanceResult::Error,
              "erro de parsing de call permanece terminal");
    }
    {
        std::istringstream input("call F 12x\n");
        VMParser parser(input, "PartialNumber.vm");
        check(parser.advance() == ParserAdvanceResult::Error
              && parser.error()->code == VMParserErrorCode::InvalidNumber,
              "call rejeita consumo numérico parcial");
    }
    {
        std::istringstream input("return extra\n");
        VMParser parser(input, "ReturnExtra.vm");
        check(parser.advance() == ParserAdvanceResult::Error
              && parser.error()->code == VMParserErrorCode::ExcessArguments,
              "return rejeita argumentos excedentes");
    }
}

void translationUnitBootstrap()
{
    using namespace jack::vmtranslator;
    {
        std::istringstream input("function Sys.init 0\nlabel LOOP\ngoto LOOP\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit(
            {{std::ref(input), "Sys.vm", "Sys"}}, VMTranslationOptions{true});
        const std::string assembly = output.str();
        check(result.success, "translateUnit aceita Bootstrap solicitado");
        check(assembly.find("@256\nD=A\n@SP\nM=D\n") == 0,
              "Bootstrap inicializa SP=256 antes da chamada");
        check(assembly.find("@GLOBAL$ret.0\nD=A\n@SP\nA=M\nM=D\n") != std::string::npos,
              "Bootstrap empilha GLOBAL$ret.0 como retorno");
        check(assembly.find("@Sys.init\n0;JMP\n(GLOBAL$ret.0)\n") != std::string::npos,
              "Bootstrap chama Sys.init e declara retorno após o salto");
        check(assembly.find("@5\nD=D-A\n@0\nD=D-A\n@ARG\nM=D\n") != std::string::npos,
              "Bootstrap calcula ARG para zero argumentos");
        check(assembly.find("@SP\nD=M\n@LCL\nM=D\n") != std::string::npos,
              "Bootstrap define LCL a partir de SP");
        check(assembly.find("(Sys.init)\n") != std::string::npos,
              "corpo Sys.init é emitido após o Bootstrap");
        check(assembly.find("(GLOBAL$ret.1)") == std::string::npos,
              "Bootstrap isolado não consome endereço de retorno ordinário");
    }
    {
        std::istringstream input("call External.run 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit(
            {{std::ref(input), "Main.vm", "Main"}}, VMTranslationOptions{true});
        check(result.success, "Bootstrap e chamada ordinária global são aceitos");
        check(output.str().find("(GLOBAL$ret.0)\n") != std::string::npos
              && output.str().find("(GLOBAL$ret.1)\n") != std::string::npos,
              "Bootstrap reserva .0 e chamada ordinária utiliza .1");
    }
    {
        std::istringstream input("call External.run 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit(
            {{std::ref(input), "Main.vm", "Main"}});
        check(result.success, "unidade sem Bootstrap é aceita");
        check(output.str().find("GLOBAL$ret.0") == std::string::npos,
              "sem Bootstrap GLOBAL$ret.0 não é definido ou emitido");
    }
    {
        std::ostringstream output;
        AssemblyCodeWriter writer(output);
        VMTranslationError error;
        writer.beginTranslation();
        check(writer.writeBootstrap({}, error), "writer aceita primeira solicitação de Bootstrap");
        const std::string firstEmission = output.str();
        error = {};
        check(!writer.writeBootstrap({}, error), "writer rejeita segunda solicitação de Bootstrap");
        check(error.message.find("já foi solicitado") != std::string::npos,
              "rejeição de Bootstrap repetido informa a causa");
        check(output.str() == firstEmission,
              "segunda solicitação não duplica símbolo nem produz Assembly parcial");
    }
}

void translationUnitCallsAndReturns()
{
    using namespace jack::vmtranslator;
    {
        std::istringstream input(
            "call External.run 0\n"
            "function Main.main 0\n"
            "call Main.helper 2\n"
            "return\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Calls.vm", "Calls"}});
        check(result.success, "translateUnit aceita chamadas externas e return em função");
        check(output.str().find("(GLOBAL$ret.1)\n") != std::string::npos,
              "call em GLOBAL consome índice zero reservado e usa índice um");
        check(output.str().find("GLOBAL$ret.0") == std::string::npos,
              "endereço GLOBAL$ret.0 nunca é emitido por call do programa");
        check(output.str().find("(Main.main$ret.2)\n") != std::string::npos,
              "contador de retornos é global à unidade entre contextos");
        check(output.str().find("@Main.helper\n0;JMP\n(Main.main$ret.2)\n") != std::string::npos,
              "label de retorno é emitido imediatamente após o salto da chamada");
        check(output.str().find("@5\nD=D-A\n@2\nD=D-A\n@ARG\nM=D\n") != std::string::npos,
              "call calcula ARG = SP - 5 - nArgs");
    }
    {
        std::istringstream first("call External.one 0\n");
        std::istringstream second("call External.two 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(result.success, "calls em arquivos diferentes são aceitos");
        check(output.str().find("(GLOBAL$ret.1)\n") != std::string::npos
              && output.str().find("(GLOBAL$ret.2)\n") != std::string::npos,
              "contador de retorno não reinicia entre arquivos");
    }
    {
        std::istringstream input("return\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "GlobalReturn.vm", "GlobalReturn"}});
        check(!result.success && result.location.sourceName == "GlobalReturn.vm"
              && result.location.line == 1,
              "return em GLOBAL é rejeitado na pré-análise");
        check(output.str().empty(), "return em GLOBAL não produz emissão parcial");
    }
    {
        std::istringstream input(
            "function GLOBAL 0\n"
            "label LOOP\n"
            "call External.run 0\n"
            "goto LOOP\n"
            "return\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "FunctionGlobal.vm", "FunctionGlobal"}});
        check(result.success,
              "função válida chamada GLOBAL aceita return na pré-análise");
        check(output.str().find("(GLOBAL$LOOP)\n") != std::string::npos,
              "labels da função chamada GLOBAL mantêm a qualificação original");
        check(output.str().find("(GLOBAL$ret.1)\n") != std::string::npos,
              "call dentro da função GLOBAL recebe endereço de retorno planejado");
    }
    {
        std::istringstream first("function A.f 0\n");
        std::istringstream second("return\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(!result.success && result.location.sourceName == "B.vm",
              "contexto GLOBAL é reiniciado no início de cada arquivo");
        check(output.str().empty(), "return global em arquivo posterior impede emissão");
    }
    {
        std::istringstream input("label ret.0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Reserved.vm", "Reserved"}});
        check(!result.success && result.message.find("GLOBAL$ret.0") != std::string::npos,
              "GLOBAL$ret.0 é reservado mesmo sem bootstrap ou call");
        check(output.str().empty(), "definição do símbolo reservado impede emissão");
    }
    {
        std::istringstream input("push static 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Static.vm", "GLOBAL$ret"}});
        check(!result.success && result.message.find("GLOBAL$ret.0") != std::string::npos,
              "GLOBAL$ret.0 não pode ser materializado por static");
        check(output.str().empty(), "static reservado impede emissão");
    }
    {
        std::istringstream input("function Main.main 0\ncall F 0\nlabel ret.0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "Collision.vm", "Collision"}});
        check(!result.success && result.message.find("Main.main$ret.0") != std::string::npos,
              "pré-análise detecta colisão entre retorno planejado e label");
        check(output.str().empty(), "colisão com retorno planejado impede emissão");
    }
    {
        std::istringstream first("function Main.main 0\ncall F 0\n");
        std::istringstream second("push static 0\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "Main.vm", "Main"}, {std::ref(second), "Static.vm", "Main.main$ret"}});
        check(!result.success && result.message.find("Main.main$ret.0") != std::string::npos,
              "pré-análise detecta colisão entre retorno planejado e static");
        check(output.str().empty(), "colisão retorno/static impede emissão");
    }
    {
        std::istringstream first("function Main.main 0\ncall F 0\n");
        std::istringstream second("call G 1 extra\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({
            {std::ref(first), "A.vm", "A"}, {std::ref(second), "B.vm", "B"}});
        check(!result.success && result.location.sourceName == "B.vm",
              "erro numérico de call em arquivo posterior preserva origem");
        check(output.str().empty(), "erro de parsing de call tardio impede emissão parcial");
    }
    {
        std::istringstream input("function Main.main 0\ncall F 32767\nreturn\n");
        std::ostringstream output;
        VMTranslator translator(output);
        const auto result = translator.translateUnit({{std::ref(input), "MaxCall.vm", "MaxCall"}});
        check(result.success, "translateUnit aceita nArgs máximo inclusivo");
    }
}

}

int main()
{
    parserValidCommands();
    parserRejectsInvalidAndUnsupported();
    translatorArithmeticAndMemory();
    translatorStaticBaseValidation();
    translationUnitPreanalysis();
    flowCommandsWriter();
    translationUnitFlowCommands();
    functionParserValidation();
    writerRejectsExcessiveLocalCount();
    simulateLocalInitialization(0);
    simulateLocalInitialization(1);
    simulateLocalInitialization(3);
    translationUnitFunctions();
    callParserValidation();
    translationUnitCallsAndReturns();
    translationUnitBootstrap();
    if (failures != 0) {
        std::cerr << failures << " teste(s) falharam.\n";
        return EXIT_FAILURE;
    }
    std::cout << "Todos os testes VMTranslator passaram.\n";
    return EXIT_SUCCESS;
}
