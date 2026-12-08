#include "jack/cli/compilador_vm_cli.h"
#include "jack/cli/assemblypublisher.h"
#include "jack/assembler/assembler.h"

#include "jack/lexer/analisadorlexico.h"
#include "jack/parser/analisadorsintatico.h"
#include "jack/vm/vmcodegenerator.h"
#include "jack/vmtranslator/vmtranslator.h"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <system_error>
#include <utility>
#include <variant>
#include <vector>
#include <cstdint>
#include <cwchar>
#ifndef _WIN32
#include <cerrno>
#include <unistd.h>
#endif

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>
#endif

#ifdef _WIN32
std::string wideToUtf8(const wchar_t* value)
{
    if (value == nullptr || *value == L'\0') return {};

    const int length = static_cast<int>(std::wcslen(value));
    const int required = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
                                              value, length, nullptr, 0,
                                              nullptr, nullptr);
    if (required <= 0) return {};

    std::string result(static_cast<std::size_t>(required), '\0');
    const int converted = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
                                               value, length, result.data(),
                                               required, nullptr, nullptr);
    if (converted != required) return {};
    return result;
}
#endif

namespace jack::cli {
namespace {

struct CommandLineOptions {
    std::filesystem::path input;
    std::filesystem::path outputDirectory;
    bool outputDirectorySpecified = false;
};

struct DiagnosticLocation {
    std::size_t line = 0;
    std::size_t column = 0;
};

// Converte caminhos para UTF-8 apenas quando precisam ser apresentados ou
// encaminhados a APIs textuais do tradutor. As operações de filesystem mantêm
// std::filesystem::path em sua representação nativa.
std::string pathToUtf8(const std::filesystem::path& path)
{
#ifdef _WIN32
    const std::wstring native = path.native();
    if (native.empty()) return {};

    const int required = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
                                              native.data(),
                                              static_cast<int>(native.size()),
                                              nullptr, 0, nullptr, nullptr);
    if (required <= 0) return "<caminho Unicode indisponível>";

    std::string result(static_cast<std::size_t>(required), '\0');
    const int converted = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
                                               native.data(),
                                               static_cast<int>(native.size()),
                                               result.data(), required,
                                               nullptr, nullptr);
    if (converted != required) return "<caminho Unicode indisponível>";
    return result;
#else
    return path.u8string();
#endif
}

void printUsage(std::ostream& output)
{
    output
        << "Uso:\n"
        << "  jack_cli --compile <arquivo.jack|diretorio> [--output <diretorio>]\n"
        << "  jack_cli compile <arquivo.jack|diretorio> [-o <diretorio>]\n"
        << "  jack_cli --translate <arquivo.vm|diretorio>\n"
        << "  jack_cli --assemble <arquivo.asm>\n"
        << "  jack_cli --help\n\n"
        << "Quando --output/-o não é informado, os arquivos .vm são gravados\n"
        << "no mesmo diretório do arquivo de entrada ou do diretório processado.\n"
        << "A busca em diretórios é não recursiva.\n";
}

bool parseArguments(int argc, char* argv[], CommandLineOptions& options,
                    bool& showHelp, std::string& error)
{
    showHelp = false;

    if (argc < 2) {
        error = "Modo não interativo requer --compile ou compile.";
        return false;
    }

    const std::string first = argv[1] ? argv[1] : "";
    if (first == "--help" || first == "-h") {
        if (argc != 2) {
            error = "A opção de ajuda não aceita argumentos adicionais.";
            return false;
        }
        showHelp = true;
        return true;
    }

    if (first != "--compile" && first != "compile") {
        error = "Comando desconhecido: " + first;
        return false;
    }

    if (argc < 3 || argv[2] == nullptr || std::string(argv[2]).empty()) {
        error = "Caminho de entrada não informado.";
        return false;
    }

    options.input = std::filesystem::u8path(argv[2]);

    int index = 3;
    while (index < argc) {
        const std::string argument = argv[index] ? argv[index] : "";
        if (argument == "--output" || argument == "-o") {
            if (index + 1 >= argc || argv[index + 1] == nullptr
                || std::string(argv[index + 1]).empty()) {
                error = "Diretório de saída não informado após " + argument + ".";
                return false;
            }
            if (options.outputDirectorySpecified) {
                error = "O diretório de saída foi especificado mais de uma vez.";
                return false;
            }
            options.outputDirectory = std::filesystem::u8path(argv[index + 1]);
            options.outputDirectorySpecified = true;
            index += 2;
        } else {
            error = "Argumento não reconhecido: " + argument;
            return false;
        }
    }

    return true;
}

DiagnosticLocation extractLexicalLocation(const std::string& message)
{
    DiagnosticLocation location;
    std::smatch match;

    static const std::regex lineColumn(
        R"(linha\s+([0-9]+)\s*,\s*coluna\s+([0-9]+))",
        std::regex::icase);
    static const std::regex lineOnly(
        R"(linha\s+([0-9]+))",
        std::regex::icase);

    if (std::regex_search(message, match, lineColumn)) {
        try {
            location.line = static_cast<std::size_t>(std::stoul(match[1].str()));
            location.column = static_cast<std::size_t>(std::stoul(match[2].str()));
        } catch (...) {
            return {};
        }
        return location;
    }

    if (std::regex_search(message, match, lineOnly)) {
        try {
            location.line = static_cast<std::size_t>(std::stoul(match[1].str()));
        } catch (...) {
            return {};
        }
    }
    return location;
}

void printDiagnostic(const char* category,
                     const std::filesystem::path& source,
                     const std::string& message,
                     std::size_t line = 0,
                     std::size_t column = 0)
{
    std::cerr << '[' << category << "] " << pathToUtf8(source);
    if (line != 0) {
        std::cerr << ':' << line;
        if (column != 0) {
            std::cerr << ':' << column;
        }
    }
    std::cerr << ": " << message << '\n';
}

bool readSource(const std::filesystem::path& path, std::string& source,
                std::string& error)
{
    std::ifstream input(path, std::ios::binary);
    if (!input.is_open()) {
        error = "Não foi possível abrir o arquivo para leitura.";
        return false;
    }

    std::ostringstream buffer;
    buffer << input.rdbuf();
    if (input.bad()) {
        error = "Falha durante a leitura do arquivo.";
        return false;
    }

    source = buffer.str();
    return true;
}

bool replaceFileAtomically(const std::filesystem::path& temporary,
                           const std::filesystem::path& destination,
                           std::string& error)
{
#ifdef _WIN32
    if (MoveFileExW(temporary.c_str(), destination.c_str(),
                    MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        return true;
    }

    error = "MoveFileExW falhou (código " +
            std::to_string(static_cast<unsigned long>(GetLastError())) + ").";
    return false;
#else
    std::error_code filesystemError;
    std::filesystem::rename(temporary, destination, filesystemError);
    if (filesystemError) {
        error = filesystemError.message();
        return false;
    }
    return true;
#endif
}

bool publishOutput(const std::filesystem::path& destination,
                   const std::string& contents,
                   std::string& error)
{
    std::error_code filesystemError;
    const std::filesystem::path parent = destination.parent_path().empty()
                                             ? std::filesystem::current_path()
                                             : destination.parent_path();

    if (!std::filesystem::exists(parent, filesystemError) || filesystemError
        || !std::filesystem::is_directory(parent, filesystemError)
        || filesystemError) {
        error = "O diretório de destino não existe ou não é acessível: "
                + pathToUtf8(parent);
        return false;
    }

    std::filesystem::path temporary;
    bool foundTemporaryName = false;
    for (unsigned int attempt = 0; attempt < 1000; ++attempt) {
        std::filesystem::path temporaryName = destination.filename();
        temporaryName += ".tmp." + std::to_string(attempt);
        temporary = parent / temporaryName;
        filesystemError.clear();
        const bool exists = std::filesystem::exists(temporary, filesystemError);
        if (filesystemError) {
            error = "Não foi possível verificar o arquivo temporário: "
                    + filesystemError.message();
            return false;
        }
        if (!exists) {
            foundTemporaryName = true;
            break;
        }
    }

    if (!foundTemporaryName) {
        error = "Não foi possível reservar um nome de arquivo temporário.";
        return false;
    }

    {
        std::ofstream output(temporary, std::ios::binary | std::ios::out);
        if (!output.is_open()) {
            error = "Não foi possível criar o arquivo temporário: "
                    + pathToUtf8(temporary);
            return false;
        }

        output.write(contents.data(),
                     static_cast<std::streamsize>(contents.size()));
        output.flush();

        if (!output) {
            error = "Falha durante a gravação do arquivo temporário.";
            output.close();
            std::filesystem::remove(temporary, filesystemError);
            return false;
        }

        output.close();
        if (output.fail()) {
            error = "Falha ao fechar o arquivo temporário.";
            std::filesystem::remove(temporary, filesystemError);
            return false;
        }
    }

    if (!replaceFileAtomically(temporary, destination, error)) {
        std::filesystem::remove(temporary, filesystemError);
        return false;
    }

    return true;
}

bool collectInputFiles(const std::filesystem::path& input,
                       std::vector<std::filesystem::path>& files,
                       std::string& error)
{
    std::error_code filesystemError;
    if (!std::filesystem::exists(input, filesystemError) || filesystemError) {
        error = "Caminho de entrada inexistente ou inacessível: " + pathToUtf8(input);
        return false;
    }

    if (std::filesystem::is_regular_file(input, filesystemError) && !filesystemError) {
        if (input.extension() != ".jack") {
            error = "O arquivo de entrada deve possuir extensão .jack.";
            return false;
        }
        files.push_back(input);
        return true;
    }

    filesystemError.clear();
    if (!std::filesystem::is_directory(input, filesystemError) || filesystemError) {
        error = "A entrada deve ser um arquivo .jack ou um diretório.";
        return false;
    }

    std::filesystem::directory_iterator iterator(input, filesystemError);
    const std::filesystem::directory_iterator end;
    if (filesystemError) {
        error = "Não foi possível listar o diretório: "
                + filesystemError.message();
        return false;
    }

    while (iterator != end) {
        std::error_code entryError;
        if (iterator->is_regular_file(entryError) && !entryError
            && iterator->path().extension() == ".jack") {
            files.push_back(iterator->path());
        }

        iterator.increment(filesystemError);
        if (filesystemError) {
            error = "Falha durante a enumeração do diretório: "
                    + filesystemError.message();
            return false;
        }
    }

    std::sort(files.begin(), files.end(),
              [](const std::filesystem::path& left,
                 const std::filesystem::path& right) {
                  return left.filename() < right.filename();
              });

    if (files.empty()) {
        error = "Nenhum arquivo .jack foi encontrado no diretório.";
        return false;
    }
    return true;
}

const char* generationCategoryName(VMGenerationErrorCategory category)
{
    switch (category) {
    case VMGenerationErrorCategory::InvalidProgram:
        return "SEMÂNTICO";
    case VMGenerationErrorCategory::UnsupportedNode:
        return "TRADUÇÃO";
    case VMGenerationErrorCategory::OutputFailure:
        return "GRAVAÇÃO";
    }
    return "TRADUÇÃO";
}

bool compileOne(const std::filesystem::path& sourcePath,
                const std::filesystem::path& outputDirectory,
                std::vector<std::filesystem::path>& publishedTargets)
{
    std::string source;
    std::string readError;
    if (!readSource(sourcePath, source, readError)) {
        printDiagnostic("LEITURA", sourcePath, readError);
        return false;
    }

    std::vector<Token> tokens;
    std::string lexicalError;
    AnalisadorLexico lexer(source);
    if (!lexer.analisar(tokens, lexicalError)) {
        const DiagnosticLocation location = extractLexicalLocation(lexicalError);
        printDiagnostic("LÉXICO", sourcePath, lexicalError,
                        location.line, location.column);
        return false;
    }

    AnalisadorSintatico parser(tokens, source);
    SyntaxResult syntaxResult = parser.analisar();
    if (std::holds_alternative<SyntaxFailure>(syntaxResult)) {
        const SyntaxFailure& failure = std::get<SyntaxFailure>(syntaxResult);
        printDiagnostic("SINTÁTICO", sourcePath, failure.message,
                        failure.sourceSpan.startLine,
                        failure.sourceSpan.startColumn);
        return false;
    }

    SyntaxSuccess& syntaxSuccess = std::get<SyntaxSuccess>(syntaxResult);
    if (!syntaxSuccess.program) {
        printDiagnostic("SEMÂNTICO", sourcePath,
                        "O parser retornou um programa nulo.");
        return false;
    }

    const auto& classes = syntaxSuccess.program->obterClasses();
    if (classes.empty()) {
        printDiagnostic("SEMÂNTICO", sourcePath,
                        "O programa não contém declaração de classe.");
        return false;
    }

    bool fileSucceeded = true;
    for (const auto& classNode : classes) {
        if (!classNode) {
            printDiagnostic("SEMÂNTICO", sourcePath,
                            "O programa contém uma declaração de classe nula.");
            fileSucceeded = false;
            continue;
        }

        // A saída acompanha o nome do arquivo-fonte, convenção usada pelo
        // Project 11. Isso também permite processar diretórios de testes que
        // contenham classes homônimas em arquivos-fonte distintos.
        std::filesystem::path outputName = sourcePath.stem();
        outputName += ".vm";
        const std::filesystem::path destination = outputDirectory / outputName;

        if (std::find(publishedTargets.begin(), publishedTargets.end(),
                      destination) != publishedTargets.end()) {
            printDiagnostic("GRAVAÇÃO", sourcePath,
                            "Mais de uma classe produz o mesmo destino: "
                            + pathToUtf8(destination));
            fileSucceeded = false;
            continue;
        }

        std::ostringstream vmBuffer;
        VMCodeGenerator generator;
        const VMGenerationResult generation =
            generator.generate(*classNode, vmBuffer);

        if (!generation.success) {
            for (const VMGenerationDiagnostic& diagnostic : generation.diagnostics) {
                printDiagnostic(generationCategoryName(diagnostic.category),
                                sourcePath, diagnostic.message,
                                diagnostic.line, diagnostic.column);
            }
            fileSucceeded = false;
            continue;
        }

        std::string writeError;
        if (!publishOutput(destination, vmBuffer.str(), writeError)) {
            printDiagnostic("GRAVAÇÃO", destination, writeError);
            fileSucceeded = false;
            continue;
        }

        publishedTargets.push_back(destination);
        std::cout << "[OK] " << pathToUtf8(sourcePath)
                  << " -> " << pathToUtf8(destination) << '\n';
    }

    return fileSucceeded;
}


bool collectVmInputFiles(const std::filesystem::path& input,
                         std::vector<std::filesystem::path>& files,
                         bool& isDirectory, std::string& error)
{
    std::error_code ec;
    if (!std::filesystem::exists(input, ec) || ec) {
        error = "Caminho de entrada inexistente ou inacessível.";
        return false;
    }
    if (std::filesystem::is_regular_file(input, ec) && !ec) {
        isDirectory = false;
        if (input.extension() != ".vm") {
            error = "O arquivo de entrada deve possuir extensão .vm.";
            return false;
        }
        files.push_back(input);
        return true;
    }
    ec.clear();
    if (!std::filesystem::is_directory(input, ec) || ec) {
        error = "A entrada deve ser um arquivo .vm ou um diretório.";
        return false;
    }
    isDirectory = true;
    std::filesystem::directory_iterator it(input, ec), end;
    if (ec) {
        error = "Não foi possível listar o diretório: " + ec.message();
        return false;
    }
    while (it != end) {
        std::error_code entryError;
        if (it->is_regular_file(entryError) && !entryError
            && it->path().extension() == ".vm") {
            files.push_back(it->path());
        }
        it.increment(ec);
        if (ec) {
            error = "Falha durante a enumeração do diretório: " + ec.message();
            return false;
        }
    }
    std::sort(files.begin(), files.end(), [](const auto& a, const auto& b) {
        return a.filename().native() < b.filename().native();
    });
    if (files.empty()) {
        error = "O diretório não contém arquivos .vm diretamente em seu nível raiz.";
        return false;
    }
    return true;
}

bool publishAssembly(const std::filesystem::path& destination,
                     const std::string& contents, std::string& error,
                     const std::string& backupSuffix = ".bak.vmtranslator")
{
    std::error_code ec;
    const auto parent = destination.parent_path().empty()
                            ? std::filesystem::current_path() : destination.parent_path();
    if (!std::filesystem::is_directory(parent, ec) || ec) {
        error = "Diretório de destino inexistente ou inacessível: " + pathToUtf8(parent);
        return false;
    }
    std::filesystem::path temporary;
    int temporaryDescriptor = -1;
    if (!jack::cli::createExclusiveAssemblyTemporary(
            destination, temporary, error,
#ifndef _WIN32
            &temporaryDescriptor
#else
            nullptr
#endif
            )) return false;

    const auto api = jack::cli::makeNativeAssemblyPublicationApi();
    const jack::cli::AssemblyTemporaryWriter writer =
        [&temporaryDescriptor](const std::filesystem::path& path, const std::string& data,
                              std::string& writeError) {
#ifndef _WIN32
            std::size_t written = 0;
            while (written < data.size()) {
                const ssize_t count = ::write(temporaryDescriptor, data.data() + written,
                                              data.size() - written);
                if (count < 0) {
                    if (errno == EINTR) continue;
                    writeError = "write() falhou ao gravar o Assembly temporário (código "
                                 + std::to_string(errno) + ").";
                    ::close(temporaryDescriptor);
                    temporaryDescriptor = -1;
                    return false;
                }
                if (count == 0) {
                    writeError = "write() não avançou durante a gravação do Assembly temporário.";
                    ::close(temporaryDescriptor);
                    temporaryDescriptor = -1;
                    return false;
                }
                written += static_cast<std::size_t>(count);
            }
            if (::fsync(temporaryDescriptor) != 0) {
                const int code = errno;
                ::close(temporaryDescriptor);
                temporaryDescriptor = -1;
                writeError = "fsync() falhou no Assembly temporário (código "
                             + std::to_string(code) + ").";
                return false;
            }
            if (::close(temporaryDescriptor) != 0) {
                const int code = errno;
                temporaryDescriptor = -1;
                writeError = "close() falhou no Assembly temporário (código "
                             + std::to_string(code) + ").";
                return false;
            }
            temporaryDescriptor = -1;
#else
            {
                std::ofstream output(path, std::ios::binary | std::ios::out | std::ios::trunc);
                if (!output.is_open()) {
                    writeError = "Não foi possível abrir o temporário para gravação.";
                    return false;
                }
                output.write(data.data(), static_cast<std::streamsize>(data.size()));
                output.flush();
                if (!output) {
                    writeError = "Falha durante a gravação/flush do Assembly temporário.";
                    output.close();
                    return false;
                }
                output.close();
                if (output.fail()) {
                    writeError = "Falha ao fechar o Assembly temporário.";
                    return false;
                }
            }
#ifdef _WIN32
            HANDLE tempHandle = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ,
                                            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (tempHandle == INVALID_HANDLE_VALUE) {
                writeError = "Não foi possível reabrir o temporário para FlushFileBuffers (código "
                             + std::to_string(GetLastError()) + ").";
                return false;
            }
            if (!FlushFileBuffers(tempHandle)) {
                const DWORD code = GetLastError();
                CloseHandle(tempHandle);
                writeError = "FlushFileBuffers falhou (código " + std::to_string(code) + ").";
                return false;
            }
            if (!CloseHandle(tempHandle)) {
                const DWORD code = GetLastError();
                writeError = "CloseHandle falhou após FlushFileBuffers (código "
                             + std::to_string(code) + ").";
                return false;
            }
#endif
#endif
            return true;
        };

    std::string warning;
    if (!jack::cli::writeAndPublishAssembly(temporary, destination, contents,
                                             writer, api, error, warning, backupSuffix))
        return false;
    if (!warning.empty()) std::cerr << "[AVISO] " << warning << '\n';
    return true;
}

int assembleInput(const std::filesystem::path& input)
{
    std::error_code filesystemError;
    if (!std::filesystem::exists(input, filesystemError) || filesystemError) {
        printDiagnostic("ENTRADA", input,
                        "Arquivo de entrada inexistente ou inacessível.");
        return 2;
    }
    if (!std::filesystem::is_regular_file(input, filesystemError) || filesystemError) {
        printDiagnostic("ENTRADA", input, "A entrada deve ser um arquivo .asm.");
        return 2;
    }
    if (input.extension() != ".asm") {
        printDiagnostic("ARGUMENTO", input, "O arquivo de entrada deve possuir extensão .asm.");
        return 2;
    }

    std::string source;
    std::string error;
    if (!readSource(input, source, error)) {
        printDiagnostic("LEITURA", input, error);
        return 3;
    }

    std::istringstream assemblyInput(source);
    std::ostringstream machineCode;
    const jack::assembler::Assembler assembler;
    const auto result = assembler.assemble(assemblyInput, machineCode);
    if (!result.success) {
        printDiagnostic("ASSEMBLER", input, result.message, result.line, result.column);
        return 4;
    }

    std::filesystem::path destination = input;
    destination.replace_extension(".hack");
    if (!publishAssembly(destination, machineCode.str(), error, ".bak.assembler")) {
        printDiagnostic("PUBLICAÇÃO", destination, error);
        return 5;
    }

    std::cout << "[OK] Montagem Hack concluída: " << pathToUtf8(destination) << '\n';
    return 0;
}

int translateVmInput(const std::filesystem::path& input)
{
    std::vector<std::filesystem::path> files;
    bool directory = false;
    std::string error;
    if (!collectVmInputFiles(input, files, directory, error)) {
        printDiagnostic("ENTRADA", input, error);
        return 2;
    }

    const std::filesystem::path directoryName = input.lexically_normal().filename().empty()
        ? input.lexically_normal().parent_path().filename()
        : input.lexically_normal().filename();
    std::filesystem::path outputName = directory ? directoryName : input.stem();
    outputName += ".asm";
    const std::filesystem::path destination = directory
        ? input / outputName
        : input.parent_path() / outputName;

    // Mantém os buffers e streams vivos até translateUnit() concluir, pois
    // VMTranslationInput guarda referências aos streams de entrada.
    std::vector<std::string> sources;
    std::vector<std::istringstream> streams;
    std::vector<jack::vmtranslator::VMTranslationInput> translationInputs;
    sources.reserve(files.size());
    streams.reserve(files.size());
    translationInputs.reserve(files.size());

    for (const auto& file : files) {
        sources.emplace_back();
        if (!readSource(file, sources.back(), error)) {
            printDiagnostic("LEITURA", file, error);
            return 3;
        }
        streams.emplace_back(sources.back());
        translationInputs.push_back({
            std::ref(streams.back()),
            pathToUtf8(file),
            pathToUtf8(file.stem())
        });
    }

    jack::vmtranslator::VMTranslationOptions options;
    options.bootstrap = directory && std::any_of(
        files.begin(), files.end(), [](const std::filesystem::path& file) {
            return file.filename() == std::filesystem::path("Sys.vm");
        });

    std::ostringstream assembly;
    jack::vmtranslator::VMTranslator translator(assembly);
    const auto result = translator.translateUnit(translationInputs, options);
    if (!result.success) {
        const std::filesystem::path source = result.location.sourceName.empty()
            ? input : std::filesystem::u8path(result.location.sourceName);
        printDiagnostic("VM", source, result.message,
                        result.location.line, result.location.column);
        return 4;
    }

    const std::string contents = assembly.str();
    if (contents.empty()) {
        printDiagnostic("TRADUÇÃO", input,
                        "A unidade não produziu Assembly; saída vazia não será publicada.");
        return 4;
    }
    if (!publishAssembly(destination, contents, error)) {
        printDiagnostic("PUBLICAÇÃO", destination, error);
        return 5;
    }
    std::cout << "[OK] Tradução VM → Assembly concluída: "
              << pathToUtf8(destination) << '\n';
    return 0;
}

} // namespace

int CompiladorVMCLI::executar(int argc, char* argv[]) const
{
    if (argc >= 2 && argv[1] != nullptr && std::string(argv[1]) == "--assemble") {
#ifdef _WIN32
        int wideArgc = 0;
        LPWSTR* wideArgv = CommandLineToArgvW(GetCommandLineW(), &wideArgc);
        if (wideArgv == nullptr) {
            std::cerr << "[USO] Não foi possível interpretar a linha de comando Unicode.\n";
            return 2;
        }
        int result = 2;
        if (wideArgc == 3 && wideArgv[1] != nullptr
            && std::wstring(wideArgv[1]) == L"--assemble"
            && wideArgv[2] != nullptr && wideArgv[2][0] != L'\0') {
            result = assembleInput(std::filesystem::path(wideArgv[2]));
        } else {
            std::cerr << "[USO] Utilize: jack_cli --assemble <arquivo.asm>\n";
        }
        LocalFree(wideArgv);
        return result;
#else
        if (argc != 3 || argv[2] == nullptr || std::string(argv[2]).empty()) {
            std::cerr << "[USO] Utilize: jack_cli --assemble <arquivo.asm>\n";
            return 2;
        }
        return assembleInput(std::filesystem::u8path(argv[2]));
#endif
    }
    if (argc >= 2 && argv[1] != nullptr && std::string(argv[1]) == "--translate") {
#ifdef _WIN32
        // argv[] estreito pode usar uma página de código incompatível com
        // caminhos Unicode. Recupera os argumentos originais em UTF-16.
        int wideArgc = 0;
        LPWSTR* wideArgv = CommandLineToArgvW(GetCommandLineW(), &wideArgc);
        if (wideArgv == nullptr) {
            std::cerr << "[USO] Não foi possível interpretar a linha de comando Unicode.\n";
            return 2;
        }

        int result = 2;
        if (wideArgc == 3 && wideArgv[1] != nullptr
            && std::wstring(wideArgv[1]) == L"--translate"
            && wideArgv[2] != nullptr && wideArgv[2][0] != L'\0') {
            result = translateVmInput(std::filesystem::path(wideArgv[2]));
        } else {
            std::cerr << "[USO] Utilize: jack_cli --translate <arquivo.vm|diretorio>\n";
        }
        LocalFree(wideArgv);
        return result;
#else
        if (argc != 3 || argv[2] == nullptr || std::string(argv[2]).empty()) {
            std::cerr << "[USO] Utilize: jack_cli --translate <arquivo.vm|diretorio>\n";
            return 2;
        }
        return translateVmInput(std::filesystem::u8path(argv[2]));
#endif
    }
    CommandLineOptions options;
    bool showHelp = false;
    std::string argumentError;
#ifdef _WIN32
    // O runtime MinGW entrega argv estreito conforme a página de código ativa.
    // Reconstrói os argumentos a partir da linha original UTF-16 e converte
    // para UTF-8 antes de criar std::filesystem::path com u8path().
    int wideArgc = 0;
    LPWSTR* wideArgv = CommandLineToArgvW(GetCommandLineW(), &wideArgc);
    if (wideArgv == nullptr) {
        std::cerr << "[USO] Não foi possível interpretar a linha de comando Unicode.\n";
        return 2;
    }

    std::vector<std::string> utf8Arguments;
    std::vector<char*> utf8Argv;
    utf8Arguments.reserve(static_cast<std::size_t>(wideArgc));
    utf8Argv.reserve(static_cast<std::size_t>(wideArgc));
    bool conversionSucceeded = true;
    for (int i = 0; i < wideArgc; ++i) {
        const std::string converted = wideToUtf8(wideArgv[i]);
        if (wideArgv[i] != nullptr && wideArgv[i][0] != L'\0'
            && converted.empty()) {
            conversionSucceeded = false;
            break;
        }
        utf8Arguments.push_back(converted);
    }
    if (conversionSucceeded) {
        for (std::string& argument : utf8Arguments) {
            utf8Argv.push_back(argument.data());
        }
        argc = wideArgc;
        argv = utf8Argv.data();
    }

    const bool parsed = conversionSucceeded
        && parseArguments(argc, argv, options, showHelp, argumentError);
    LocalFree(wideArgv);
    if (!conversionSucceeded) {
        std::cerr << "[USO] Não foi possível converter os argumentos para UTF-8.\n";
        return 2;
    }
    if (!parsed) {
        std::cerr << "[USO] " << argumentError << '\n';
        printUsage(std::cerr);
        return 2;
    }
#else
    if (!parseArguments(argc, argv, options, showHelp, argumentError)) {
        std::cerr << "[USO] " << argumentError << '\n';
        printUsage(std::cerr);
        return 2;
    }
#endif

    if (showHelp) {
        printUsage(std::cout);
        return 0;
    }

    std::vector<std::filesystem::path> inputFiles;
    std::string inputError;
    if (!collectInputFiles(options.input, inputFiles, inputError)) {
        printDiagnostic("ENTRADA", options.input, inputError);
        return 2;
    }

    std::filesystem::path outputDirectory;
    if (options.outputDirectorySpecified) {
        outputDirectory = options.outputDirectory;
    } else if (inputFiles.size() == 1
               && std::filesystem::is_regular_file(options.input)) {
        outputDirectory = options.input.parent_path();
        if (outputDirectory.empty()) {
            outputDirectory = std::filesystem::current_path();
        }
    } else {
        outputDirectory = options.input;
    }

    std::error_code filesystemError;
    std::filesystem::create_directories(outputDirectory, filesystemError);
    if (filesystemError
        || !std::filesystem::is_directory(outputDirectory, filesystemError)
        || filesystemError) {
        printDiagnostic("GRAVAÇÃO", outputDirectory,
                        "Não foi possível preparar o diretório de saída."
                        + (filesystemError ? " " + filesystemError.message() : ""));
        return 3;
    }

    std::size_t succeeded = 0;
    std::size_t failed = 0;
    std::vector<std::filesystem::path> publishedTargets;

    for (const auto& inputFile : inputFiles) {
        if (compileOne(inputFile, outputDirectory, publishedTargets)) {
            ++succeeded;
        } else {
            ++failed;
        }
    }

    std::cout << "Resumo: " << succeeded << " arquivo(s) compilado(s), "
              << failed << " com falha.\n";

    return failed == 0 ? 0 : 1;
}

} // namespace jack::cli
