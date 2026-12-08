#include "jack/cli/assemblypublisher.h"

#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;
namespace {
int failures = 0;
void check(bool value, const char* name)
{
    if (!value) { std::cerr << "[FALHA] " << name << '\n'; ++failures; }
}
void write(const fs::path& path, const std::string& value)
{
    std::ofstream out(path, std::ios::binary | std::ios::trunc); out << value;
}
std::string read(const fs::path& path)
{
    std::ifstream in(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), {});
}
struct Fixture {
    fs::path dir = fs::temp_directory_path() / "jackcompiler_assemblypublisher_tests";
    fs::path temp = dir / "output.asm.tmp";
    fs::path dest = dir / "output.asm";
    Fixture() { fs::remove_all(dir); fs::create_directories(dir); }
    ~Fixture() { fs::remove_all(dir); }
};

jack::cli::AssemblyPublicationApi apiFor(int replaceCode = 0,
                                          bool restoreSucceeds = true,
                                          bool removeBackupSucceeds = true,
                                          bool removeTempSucceeds = true)
{
    using namespace jack::cli;
    AssemblyPublicationApi api;
    api.writeThroughFlag = 0x08;
    api.exists = [](const fs::path& p) { return fs::exists(p); };
    api.remove = [=](const fs::path& p) {
        if (p.extension() == ".tmp" && !removeTempSucceeds) return false;
        if (p.string().find(".bak.vmtranslator") != std::string::npos
            && !removeBackupSucceeds) return false;
        std::error_code ec; fs::remove(p, ec); return !ec;
    };
    api.replace = [=](const fs::path& dest, const fs::path& temp,
                      fs::path& backup, std::uint32_t& code) {
        if (replaceCode != 0) {
            if (replaceCode == 1177) fs::rename(dest, backup);
            code = static_cast<std::uint32_t>(replaceCode);
            return false;
        }
        fs::rename(dest, backup);
        fs::rename(temp, dest);
        return true;
    };
    api.move = [=](const fs::path& source, const fs::path& dest,
                   std::uint32_t, std::uint32_t& code) {
        if (!restoreSucceeds) { code = 5; return false; }
        std::error_code ec; fs::rename(source, dest, ec);
        if (ec) { code = static_cast<std::uint32_t>(ec.value()); return false; }
        return true;
    };
    return api;
}

void testNewDestination()
{
    Fixture f; write(f.temp, "novo");
    auto api = apiFor(); std::string error, warning;
    const bool ok = jack::cli::publishPreparedAssembly(f.temp, f.dest, api, error, warning);
    check(ok && read(f.dest) == "novo", "novo destino publicado via MoveFileEx");
    check(!fs::exists(f.temp), "temporário consumido na publicação");
}
void testReplaceExisting()
{
    Fixture f; write(f.dest, "antigo"); write(f.temp, "novo");
    auto api = apiFor(); std::string error, warning;
    const bool ok = jack::cli::publishPreparedAssembly(f.temp, f.dest, api, error, warning);
    check(ok && read(f.dest) == "novo", "destino existente substituído");
    check(fs::exists(f.dest) && std::distance(fs::directory_iterator(f.dir), fs::directory_iterator{}) == 1, "backup removido após sucesso");
}
void test1175And1176()
{
    for (int code : {1175, 1176}) {
        Fixture f; write(f.dest, "original"); write(f.temp, "replacement");
        auto api = apiFor(code); std::string error, warning;
        const bool ok = jack::cli::publishPreparedAssembly(f.temp, f.dest, api, error, warning);
        check(!ok && read(f.dest) == "original", code == 1175 ? "1175 preserva destino" : "1176 preserva destino");
        check(!fs::exists(f.temp), code == 1175 ? "1175 limpa temporário" : "1176 limpa temporário");
    }
}
void test1177Restore()
{
    Fixture f; write(f.dest, "original"); write(f.temp, "replacement");
    auto api = apiFor(1177); std::string error, warning;
    const bool ok = jack::cli::publishPreparedAssembly(f.temp, f.dest, api, error, warning);
    check(!ok && read(f.dest) == "original", "1177 restaura destino original");
    check(!fs::exists(f.temp), "1177 limpa temporário após restauração");
}
void test1177RestoreFailure()
{
    Fixture f; write(f.dest, "original"); write(f.temp, "replacement");
    bool restoreAttempted = false;
    auto api = apiFor(1177, false);
    const auto nativeMove = api.move;
    api.move = [&](const fs::path& source, const fs::path& destination,
                   std::uint32_t flags, std::uint32_t& code) {
        restoreAttempted = true;
        return nativeMove(source, destination, flags, code);
    };
    std::string error, warning;
    const bool ok = jack::cli::publishPreparedAssembly(f.temp, f.dest, api, error, warning);
    fs::path backup = f.dest; backup += ".bak.vmtranslator";
    check(!ok && !fs::exists(f.dest), "PUB-09: destino ausente após falha de restauração");
    check(restoreAttempted, "PUB-09: restauração explicitamente tentada");
    check(fs::exists(backup) && read(backup) == "original",
          "PUB-09: backup original permanece íntegro");
    check(fs::exists(f.temp) && read(f.temp) == "replacement",
          "PUB-09: temporário permanece íntegro");
    check(error.find("1177") != std::string::npos
          && error.find(backup.string()) != std::string::npos
          && error.find(f.temp.string()) != std::string::npos,
          "PUB-09: diagnóstico identifica falha e caminhos recuperáveis");
}
void testConfigurableBackupSuffix()
{
    Fixture f; write(f.dest, "original"); write(f.temp, "replacement");
    auto api = apiFor();
    api.remove = [](const fs::path& path) {
        if (path.string().find(".bak.assembler") != std::string::npos) return false;
        std::error_code ec; fs::remove(path, ec); return !ec;
    };
    std::string error, warning;
    const bool ok = jack::cli::publishPreparedAssembly(
        f.temp, f.dest, api, error, warning, ".bak.assembler");
    fs::path backup = f.dest; backup += ".bak.assembler";
    check(ok && read(f.dest) == "replacement",
          "sufixo configurável publica o novo conteúdo");
    check(fs::exists(backup) && read(backup) == "original",
          "sufixo configurável preserva backup identificado");
    check(warning.find(backup.string()) != std::string::npos,
          "aviso informa o caminho do backup configurado");
}

void testWriteFailure()
{
    {
        Fixture f; write(f.dest, "original");
        auto api = apiFor(); std::string error, warning;
        const auto failingWriter = [](const fs::path& path, const std::string&,
                                      std::string& message) {
            write(path, "partial");
            message = "falha injetada durante escrita";
            return false;
        };
        const bool ok = jack::cli::writeAndPublishAssembly(
            f.temp, f.dest, "replacement", failingWriter, api, error, warning);
        check(!ok && read(f.dest) == "original", "PUB-05: destino anterior preservado");
        check(!fs::exists(f.temp), "PUB-05: temporário parcial removido");
        check(error.find("falha injetada") != std::string::npos,
              "PUB-05: erro de escrita propagado");
    }
    {
        Fixture f; write(f.dest, "original");
        auto api = apiFor(0, true, true, false); std::string error, warning;
        const auto failingWriter = [](const fs::path& path, const std::string&,
                                      std::string& message) {
            write(path, "partial"); message = "falha injetada"; return false;
        };
        const bool ok = jack::cli::writeAndPublishAssembly(
            f.temp, f.dest, "replacement", failingWriter, api, error, warning);
        check(!ok && read(f.dest) == "original", "PUB-05: falha de limpeza não altera destino");
        check(fs::exists(f.temp) && read(f.temp) == "partial",
              "PUB-05: temporário remanescente preserva bytes parciais");
        check(error.find(f.temp.string()) != std::string::npos,
              "PUB-05: diagnóstico informa temporário remanescente");
    }
}

void testGenericFailureAndWarnings()
{
    {
        Fixture f; write(f.dest, "original"); write(f.temp, "replacement");
        auto api = apiFor(5); std::string error, warning;
        check(!jack::cli::publishPreparedAssembly(f.temp, f.dest, api, error, warning)
              && read(f.dest) == "original", "erro genérico preserva destino");
    }
    {
        Fixture f; write(f.dest, "original"); write(f.temp, "replacement");
        auto api = apiFor(0, true, false); std::string error, warning;
        const bool ok = jack::cli::publishPreparedAssembly(f.temp, f.dest, api, error, warning);
        fs::path backup = f.dest; backup += ".bak.vmtranslator";
        check(ok, "PUB-12: falha de limpeza não reverte sucesso da publicação");
        check(read(f.dest) == "replacement", "PUB-12: destino contém Assembly novo");
        check(fs::exists(backup) && read(backup) == "original",
              "PUB-12: backup anterior permanece íntegro");
        check(warning.find("backup") != std::string::npos
              && warning.find(backup.string()) != std::string::npos,
              "PUB-12: aviso identifica backup remanescente");
    }
    {
        Fixture f; write(f.dest, "original"); write(f.temp, "replacement");
        auto api = apiFor(1175, true, true, false); std::string error, warning;
        check(!jack::cli::publishPreparedAssembly(f.temp, f.dest, api, error, warning)
              && error.find("temporário") != std::string::npos && fs::exists(f.temp),
              "falha de limpeza preserva e informa temporário");
    }
}

#ifndef _WIN32
void testNativePosixSecondRenameFailureRestoresDestination()
{
    Fixture f;
    write(f.dest, "original");
    const fs::path missingReplacement = f.dir / "does-not-exist.tmp";
     fs::path backup = f.dir / "output.asm.bak.vmtranslator";
    auto api = jack::cli::makeNativeAssemblyPublicationApi();
    std::uint32_t code = 0;
    const bool replaced = api.replace(f.dest, missingReplacement, backup, code);
    check(!replaced, "POSIX: segunda renomeação falha quando temporário não existe");
    check(fs::exists(f.dest) && read(f.dest) == "original",
          "POSIX: destino original restaurado após falha da segunda renomeação");
    check(!fs::exists(backup), "POSIX: backup consumido pela restauração bem-sucedida");
    check(code == static_cast<std::uint32_t>(ENOENT),
          "POSIX: código original da falha de publicação preservado");

    write(f.dest, "original-again");
    std::string error, warning;
    const bool published = jack::cli::publishPreparedAssembly(
        missingReplacement, f.dest, api, error, warning);
    check(!published && read(f.dest) == "original-again",
          "POSIX: publisher preserva destino após falha da segunda renomeação");
    check(error.find("renameat2") != std::string::npos,
          "POSIX: diagnóstico não menciona ReplaceFileW");
}

void testNativePosixBackupCollisionIsNotOverwritten()
{
    Fixture f;
    write(f.dest, "original");
    write(f.temp, "replacement");
    fs::path occupiedBackup = f.dest;
    occupiedBackup += ".bak.vmtranslator";
    write(occupiedBackup, "owned-by-another-process");

    auto api = jack::cli::makeNativeAssemblyPublicationApi();
    std::string error, warning;
    const bool ok = jack::cli::publishPreparedAssembly(
        f.temp, f.dest, api, error, warning);

    check(ok && read(f.dest) == "replacement",
          "POSIX: substituição usa nome alternativo quando backup está ocupado");
    check(read(occupiedBackup) == "owned-by-another-process",
          "POSIX: backup preexistente não é sobrescrito");
    check(!fs::exists(fs::path(occupiedBackup.string() + ".1")),
          "POSIX: backup alternativo removido após publicação");
}

void testNativePosixMoveRefusesExistingDestination()
{
    Fixture f;
    write(f.temp, "assembly");
    write(f.dest, "created-by-other-process");
    auto api = jack::cli::makeNativeAssemblyPublicationApi();
    std::uint32_t code = 0;
    const bool moved = api.move(f.temp, f.dest, 0, code);
    check(!moved, "POSIX: movimentação recusa destino já existente");
    check(read(f.dest) == "created-by-other-process",
          "POSIX: conteúdo do destino concorrente permanece íntegro");
    check(read(f.temp) == "assembly", "POSIX: temporário permanece íntegro após colisão");
    check(code == static_cast<std::uint32_t>(EEXIST),
          "POSIX: colisão reportada como EEXIST");
}

void testExclusivePosixTemporaryReservation()
{
    Fixture f;
    const fs::path collision = f.dir / "output.asm.tmp.0";
    write(collision, "owned-by-another-process");
    fs::path reserved;
    std::string error;
    const bool ok = jack::cli::createExclusiveAssemblyTemporary(f.dest, reserved, error);
    check(ok, "POSIX: reserva exclusiva encontra próximo nome disponível");
    check(reserved.filename() == "output.asm.tmp.1",
          "POSIX: colisão preexistente não é reutilizada");
    check(read(collision) == "owned-by-another-process",
          "POSIX: arquivo preexistente não é truncado nem alterado");
    check(fs::exists(reserved), "POSIX: novo temporário reservado");
}
#endif


}

int main()
{
    testNewDestination();
    testReplaceExisting();
    test1175And1176();
    test1177Restore();
    test1177RestoreFailure();
    testWriteFailure();
    testConfigurableBackupSuffix();
    testGenericFailureAndWarnings();
#ifndef _WIN32
    testNativePosixSecondRenameFailureRestoresDestination();
    testNativePosixBackupCollisionIsNotOverwritten();
    testNativePosixMoveRefusesExistingDestination();
    testExclusivePosixTemporaryReservation();
#endif
    if (failures) { std::cerr << failures << " falha(s).\n"; return EXIT_FAILURE; }
    std::cout << "PUB-01/02/06/07/08/09/12/13 + POSIX nativo: testes determinísticos aprovados.\n";
    std::cout << "PUB-05: falha de escrita e limpeza do temporário aprovadas.\n";
    return EXIT_SUCCESS;
}
