#ifndef JACK_CLI_ASSEMBLYPUBLISHER_H
#define JACK_CLI_ASSEMBLYPUBLISHER_H

#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>

namespace jack::cli {

struct AssemblyPublicationApi {
    std::function<bool(const std::filesystem::path&)> exists;
    std::function<bool(const std::filesystem::path& destination,
                       const std::filesystem::path& replacement,
                       std::filesystem::path& backup,
                       std::uint32_t& errorCode)> replace;
    std::function<bool(const std::filesystem::path& source,
                       const std::filesystem::path& destination,
                       std::uint32_t flags,
                       std::uint32_t& errorCode)> move;
    std::function<bool(const std::filesystem::path&)> remove;
    std::uint32_t writeThroughFlag = 0;
};

using AssemblyTemporaryWriter = std::function<bool(
    const std::filesystem::path& temporary,
    const std::string& contents,
    std::string& error)>;

// Operações nativas usadas pela CLI e pelos testes de integração do Windows.
AssemblyPublicationApi makeNativeAssemblyPublicationApi();

// Reserva atomicamente um nome de temporário no mesmo diretório do destino.
// Em Linux, nativeDescriptor opcional mantém aberto o descritor reservado.
bool createExclusiveAssemblyTemporary(const std::filesystem::path& destination,
                                      std::filesystem::path& temporary,
                                      std::string& error,
                                      int* nativeDescriptor = nullptr);

// Grava o temporário e, somente após gravação bem-sucedida, publica o Assembly.
// O writer é injetável para simular falhas de escrita de forma determinística.
bool writeAndPublishAssembly(const std::filesystem::path& temporary,
                             const std::filesystem::path& destination,
                             const std::string& contents,
                             const AssemblyTemporaryWriter& writer,
                             const AssemblyPublicationApi& api,
                             std::string& error,
                             std::string& warning,
                             const std::string& backupSuffix = ".bak.vmtranslator");

// Publicado somente depois que o temporário foi integralmente gravado e fechado.
bool publishPreparedAssembly(const std::filesystem::path& temporary,
                             const std::filesystem::path& destination,
                             const AssemblyPublicationApi& api,
                             std::string& error,
                             std::string& warning,
                             const std::string& backupSuffix = ".bak.vmtranslator");

} // namespace jack::cli

#endif
