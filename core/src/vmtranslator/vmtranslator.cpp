#include "jack/vmtranslator/vmtranslator.h"
#include "jack/vmtranslator/translationsymbols.h"

#include <regex>
#include <unordered_map>
#include <vector>
#include <utility>
#include <optional>

namespace jack::vmtranslator {
namespace {

bool validStaticBaseName(const std::string& name)
{
    static const std::regex grammar(R"([A-Za-z_.$:][A-Za-z0-9_.$:]*)");
    static const std::string reserved = "__JACKCOMPILER_INTERNAL$";
    return std::regex_match(name, grammar) && name.rfind(reserved, 0) != 0;
}

struct ParsedFile {
    std::string sourceName;
    std::string baseName;
    std::vector<VMCommand> commands;
    // Índice do comando -> endereço de retorno reservado na pré-análise.
    std::vector<std::optional<std::string>> plannedReturnAddresses;
};

struct SymbolOrigin {
    SourceLocation location;
    std::string description;
    bool staticReference = false;
};

bool registerDefinition(std::unordered_map<std::string, SymbolOrigin>& symbols,
                        const std::string& name,
                        const SourceLocation& location,
                        const std::string& description,
                        VMTranslationResult& error)
{
    const auto found = symbols.find(name);
    if (found != symbols.end()) {
        error = {false,
                 "Colisão de símbolo Assembly '" + name + "' entre "
                     + found->second.description + " e " + description + ".",
                 location};
        return false;
    }
    symbols.emplace(name, SymbolOrigin{location, description, false});
    return true;
}

bool analyzeUnit(std::vector<ParsedFile>& files,
                 const VMTranslationOptions& options,
                 VMTranslationResult& error)
{
    std::unordered_map<std::string, SymbolOrigin> definitions;
    std::unordered_map<std::string, SymbolOrigin> staticReferences;
    std::vector<std::pair<std::string, SourceLocation>> labelReferences;
    std::string currentFunction = "GLOBAL";
    bool hasCurrentFunction = false;
    std::size_t returnCounter = 0;

    auto addStatic = [&](const std::string& symbol, const SourceLocation& location) {
        staticReferences.emplace(symbol, SymbolOrigin{location, "referência static", true});
    };

    if (options.bootstrap) {
        const std::string returnSymbol = makeReturnAddressSymbol(currentFunction, returnCounter++);
        if (!registerDefinition(definitions, returnSymbol, {}, "endereço de retorno do bootstrap", error))
            return false;
    }

    for (ParsedFile& file : files) {
        currentFunction = "GLOBAL";
        hasCurrentFunction = false;
        bool staticBaseValidated = false;
        file.plannedReturnAddresses.resize(file.commands.size());
        for (std::size_t commandIndex = 0; commandIndex < file.commands.size(); ++commandIndex) {
            const VMCommand& command = file.commands[commandIndex];
            if (command.type == VMCommandType::Function && command.symbol) {
                currentFunction = *command.symbol;
                hasCurrentFunction = true;
                if (!registerDefinition(definitions, currentFunction, command.location,
                                        "declaração de função", error)) return false;
            } else if (command.type == VMCommandType::Label && command.symbol) {
                const std::string qualified = qualifyFlowLabel(currentFunction, *command.symbol);
                if (!registerDefinition(definitions, qualified, command.location,
                                        "declaração de rótulo", error)) return false;
            } else if ((command.type == VMCommandType::Goto || command.type == VMCommandType::IfGoto)
                       && command.symbol) {
                labelReferences.emplace_back(qualifyFlowLabel(currentFunction, *command.symbol),
                                             command.location);
            } else if ((command.type == VMCommandType::Push || command.type == VMCommandType::Pop)
                       && command.segment == MemorySegment::Static && command.index) {
                if (!staticBaseValidated) {
                    if (!validStaticBaseName(file.baseName)) {
                        error = {false,
                                 "Nome-base inválido para símbolo static: '" + file.baseName
                                     + "'. Esperado [A-Za-z_.$:][A-Za-z0-9_.$:]* e fora do namespace reservado.",
                                 command.location};
                        return false;
                    }
                    staticBaseValidated = true;
                }
                addStatic(file.baseName + "." + std::to_string(*command.index), command.location);
            } else if (command.type == VMCommandType::Call) {
                std::string returnSymbol;
                do {
                    returnSymbol = makeReturnAddressSymbol(currentFunction, returnCounter++);
                } while (returnSymbol == "GLOBAL$ret.0");
                if (!registerDefinition(definitions, returnSymbol, command.location,
                                        "endereço de retorno gerado", error)) return false;
                file.plannedReturnAddresses[commandIndex] = returnSymbol;
            } else if (command.type == VMCommandType::Return && !hasCurrentFunction) {
                error = {false,
                         "Comando 'return' não é permitido fora de uma função (contexto GLOBAL).",
                         command.location};
                return false;
            }
        }
    }

    // GLOBAL$ret.0 é absolutamente reservado, mesmo quando não há bootstrap.
    const auto reservedDefinition = definitions.find("GLOBAL$ret.0");
    if (reservedDefinition != definitions.end()
        && reservedDefinition->second.description != "endereço de retorno do bootstrap") {
        error = {false,
                 "O símbolo Assembly reservado 'GLOBAL$ret.0' não pode ser definido pelo programa.",
                 reservedDefinition->second.location};
        return false;
    }
    const auto reservedStatic = staticReferences.find("GLOBAL$ret.0");
    if (reservedStatic != staticReferences.end()) {
        error = {false,
                 "O símbolo Assembly reservado 'GLOBAL$ret.0' não pode ser materializado por segmento static.",
                 reservedStatic->second.location};
        return false;
    }

    for (const auto& item : staticReferences) {
        const auto found = definitions.find(item.first);
        if (found != definitions.end()) {
            error = {false,
                     "Colisão de símbolo Assembly '" + item.first + "' entre referência static e "
                         + found->second.description + ".",
                     item.second.location};
            return false;
        }
    }

    for (const auto& reference : labelReferences) {
        const auto found = definitions.find(reference.first);
        if (found == definitions.end() || found->second.description != "declaração de rótulo") {
            error = {false,
                     "Referência a rótulo inexistente '" + reference.first + "'.",
                     reference.second};
            return false;
        }
    }
    return true;
}

} // namespace

VMTranslator::VMTranslator(std::ostream& output) : writer_(output) {}

void VMTranslator::beginTranslation()
{
    writer_.beginTranslation();
}

VMTranslationResult VMTranslator::translateUnit(const std::vector<VMTranslationInput>& files,
                                                const VMTranslationOptions& options)
{
    if (files.empty()) return {false, "A unidade de tradução não contém arquivos VM.", {}};

    std::vector<ParsedFile> parsedFiles;
    parsedFiles.reserve(files.size());

    // Primeira passagem: consome cada fluxo uma única vez e preserva os comandos.
    for (const VMTranslationInput& input : files) {
        ParsedFile file;
        file.sourceName = input.sourceName;
        file.baseName = input.baseName;
        VMParser parser(input.input.get(), input.sourceName);
        while (true) {
            const ParserAdvanceResult result = parser.advance();
            if (result == ParserAdvanceResult::EndOfInput) break;
            if (result == ParserAdvanceResult::Error) {
                const VMParserError* parserError = parser.error();
                return {false,
                        parserError ? parserError->message : "Erro desconhecido no Parser.",
                        parserError ? parserError->location : SourceLocation{input.sourceName}};
            }
            const VMCommand* command = parser.currentCommand();
            if (!command) return {false, "O Parser não forneceu o comando atual.", {input.sourceName}};
            file.commands.push_back(*command);
        }
        parsedFiles.push_back(std::move(file));
    }

    VMTranslationResult analysisError;
    if (!analyzeUnit(parsedFiles, options, analysisError)) return analysisError;

    writer_.beginTranslation();
    if (options.bootstrap) {
        VMTranslationError writerError;
        if (!writer_.writeBootstrap({}, writerError))
            return {false, writerError.message, writerError.location};
    }

    for (const ParsedFile& file : parsedFiles) {
        writer_.beginFile(file.baseName);
        for (std::size_t commandIndex = 0; commandIndex < file.commands.size(); ++commandIndex) {
            const VMCommand& command = file.commands[commandIndex];
            VMTranslationError writerError;
            bool written = false;
            if (command.type == VMCommandType::Arithmetic && command.arithmetic) {
                written = writer_.writeArithmetic(*command.arithmetic, command.location, writerError);
            } else if ((command.type == VMCommandType::Push || command.type == VMCommandType::Pop)
                       && command.segment && command.index) {
                written = writer_.writePushPop(command.type == VMCommandType::Push,
                                               *command.segment, *command.index,
                                               command.location, writerError);
            } else if (command.type == VMCommandType::Label && command.symbol) {
                written = writer_.writeLabel(*command.symbol, command.location, writerError);
            } else if (command.type == VMCommandType::Goto && command.symbol) {
                written = writer_.writeGoto(*command.symbol, command.location, writerError);
            } else if (command.type == VMCommandType::IfGoto && command.symbol) {
                written = writer_.writeIf(*command.symbol, command.location, writerError);
            } else if (command.type == VMCommandType::Function && command.symbol && command.count) {
                written = writer_.writeFunction(*command.symbol, *command.count,
                                                command.location, writerError);
            } else if (command.type == VMCommandType::Call && command.symbol && command.count
                       && file.plannedReturnAddresses[commandIndex]) {
                written = writer_.writeCall(*command.symbol, *command.count,
                                            *file.plannedReturnAddresses[commandIndex],
                                            command.location, writerError);
            } else if (command.type == VMCommandType::Return) {
                written = writer_.writeReturn(command.location, writerError);
            } else {
                return {false, "Comando VM não suportado pelo emissor atual.", command.location};
            }
            if (!written) return {false, writerError.message, writerError.location};
        }
    }
    return {true, {}, {}};
}

VMTranslationResult VMTranslator::translateFile(std::istream& input,
                                                const std::string& sourceName,
                                                const std::string& baseName)
{
    VMParser parser(input, sourceName);
    writer_.beginFile(baseName);
    bool staticBaseValidated = false;

    while (true) {
        const ParserAdvanceResult result = parser.advance();
        if (result == ParserAdvanceResult::EndOfInput) return {true, {}, {}};
        if (result == ParserAdvanceResult::Error) {
            const VMParserError* parserError = parser.error();
            return {false,
                    parserError ? parserError->message : "Erro desconhecido no Parser.",
                    parserError ? parserError->location : SourceLocation{sourceName}};
        }

        const VMCommand* command = parser.currentCommand();
        if (!command) return {false, "O Parser não forneceu o comando atual.", {sourceName}};

        VMTranslationError writerError;
        bool written = false;
        if (command->type == VMCommandType::Arithmetic && command->arithmetic) {
            written = writer_.writeArithmetic(*command->arithmetic, command->location, writerError);
        } else if ((command->type == VMCommandType::Push || command->type == VMCommandType::Pop)
                   && command->segment && command->index) {
            if (*command->segment == MemorySegment::Static && !staticBaseValidated) {
                if (!validStaticBaseName(baseName)) {
                    return {false,
                            "Nome-base inválido para símbolo static: '" + baseName
                                + "'. Esperado [A-Za-z_.$:][A-Za-z0-9_.$:]* e fora do namespace reservado.",
                            command->location};
                }
                staticBaseValidated = true;
            }
            written = writer_.writePushPop(command->type == VMCommandType::Push,
                                           *command->segment, *command->index,
                                           command->location, writerError);
        } else {
            return {false, "Comando válido da Parte 2 reconhecido, mas ainda não implementado no emissor.",
                    command->location};
        }
        if (!written) return {false, writerError.message, writerError.location};
    }
}

} // namespace jack::vmtranslator
