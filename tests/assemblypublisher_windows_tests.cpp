#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "jack/cli/assemblypublisher.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;
namespace {
int failures = 0;
void check(bool value, const char* message)
{
    if (!value) { std::cerr << "[FALHA] " << message << '\n'; ++failures; }
}
void writeFile(const fs::path& path, const std::string& content)
{
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
}
std::string readFile(const fs::path& path)
{
    std::ifstream in(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), {});
}
fs::path testDirectory()
{
    auto path = fs::temp_directory_path() / L"JackCompiler PUB Windows ç";
    fs::remove_all(path);
    fs::create_directories(path);
    return path;
}
std::wstring quote(const std::wstring& value)
{
    return L"\"" + value + L"\"";
}
bool spawnCreator(const fs::path& executable, const fs::path& destination)
{
    // O processo filho cria o destino e encerra antes da tentativa de MoveFileExW.
    std::wstring command = quote(executable.wstring()) + L" --create-racer "
                           + quote(destination.wstring());
    STARTUPINFOW startup{}; startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process)) return false;
    WaitForSingleObject(process.hProcess, INFINITE);
    DWORD exitCode = 1;
    GetExitCodeProcess(process.hProcess, &exitCode);
    CloseHandle(process.hThread); CloseHandle(process.hProcess);
    return exitCode == 0;
}
void testConcurrentDestination(const fs::path& executable)
{
    const auto dir = testDirectory();
    const auto temp = dir / L"concurrent.asm.tmp";
    const auto dest = dir / L"concurrent.asm";
    writeFile(temp, "ASSEMBLY_NOVO");
    check(spawnCreator(executable, dest), "PUB-10: processo concorrente criou destino");
    auto api = jack::cli::makeNativeAssemblyPublicationApi();
    std::uint32_t code = 0;
    const bool moved = api.move(temp, dest, api.writeThroughFlag, code);
    check(!moved, "PUB-10: MoveFileExW sem REPLACE_EXISTING falhou");
    check(readFile(dest) == "CRIADO_PELO_OUTRO_PROCESSO",
          "PUB-10: conteúdo criado pelo processo concorrente permaneceu intacto");
    check(fs::exists(temp) && readFile(temp) == "ASSEMBLY_NOVO",
          "PUB-10: temporário não foi consumido pela publicação concorrente");
    fs::remove_all(dir);
}
void testLockedDestination()
{
    const auto dir = testDirectory();
    const auto temp = dir / L"locked.asm.tmp";
    const auto dest = dir / L"locked.asm";
    writeFile(dest, "ASSEMBLY_ANTIGO");
    writeFile(temp, "ASSEMBLY_NOVO");
    HANDLE lock = CreateFileW(dest.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    check(lock != INVALID_HANDLE_VALUE, "PUB-11: destino aberto com compartilhamento sem DELETE");
    if (lock != INVALID_HANDLE_VALUE) {
        auto api = jack::cli::makeNativeAssemblyPublicationApi();
        std::string error, warning;
        const bool published = jack::cli::publishPreparedAssembly(temp, dest, api, error, warning);
        check(!published, "PUB-11: substituição de destino bloqueado falhou controladamente");
        check(readFile(dest) == "ASSEMBLY_ANTIGO",
              "PUB-11: Assembly anterior permaneceu intacto");
        check(error.find("ReplaceFileW") != std::string::npos,
              "PUB-11: falha de substituição foi diagnosticada");
        check(!fs::exists(temp), "PUB-11: temporário removido após falha controlada");
        CloseHandle(lock);
    }
    fs::remove_all(dir);
}
}

int wmain(int argc, wchar_t** argv)
{
    if (argc == 3 && std::wstring(argv[1]) == L"--create-racer") {
        writeFile(argv[2], "CRIADO_PELO_OUTRO_PROCESSO");
        return fs::exists(argv[2]) ? 0 : 1;
    }
    const auto executable = fs::path(argv[0]);
    testConcurrentDestination(executable);
    testLockedDestination();
    if (failures) return EXIT_FAILURE;
    std::cout << "PUB-10: criação concorrente por outro processo e MoveFileExW aprovados.\n";
    std::cout << "PUB-11: destino bloqueado por handle incompatível aprovado.\n";
    return EXIT_SUCCESS;
}
#else
int main() { return 0; }
#endif
