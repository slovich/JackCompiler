#include "jack/cli/assemblypublisher.h"

#include <cerrno>
#include <system_error>

#ifndef _WIN32
#include <fcntl.h>
#include <unistd.h>
#if defined(__linux__)
#include <linux/fs.h>
#include <sys/syscall.h>
#endif
#endif

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace jack::cli {
namespace {
constexpr std::uint32_t unableToRemoveReplaced = 1175;
constexpr std::uint32_t unableToMoveReplacement = 1176;
constexpr std::uint32_t unableToMoveReplacement2 = 1177;

bool cleanupTemporary(const std::filesystem::path& temporary,
                      const AssemblyPublicationApi& api,
                      std::string& message)
{
    if (api.remove && api.remove(temporary)) return true;
    message += " O temporário foi preservado em: " + temporary.string() + ".";
    return false;
}

#ifndef _WIN32
int renameNoReplace(const std::filesystem::path& source,
                    const std::filesystem::path& destination)
{
#if defined(__linux__) && defined(SYS_renameat2) && defined(RENAME_NOREPLACE)
    return static_cast<int>(::syscall(SYS_renameat2, AT_FDCWD, source.c_str(),
                                      AT_FDCWD, destination.c_str(),
                                      RENAME_NOREPLACE));
#else
    (void)source;
    (void)destination;
    errno = ENOTSUP;
    return -1;
#endif
}
#endif
}

AssemblyPublicationApi makeNativeAssemblyPublicationApi()
{
    AssemblyPublicationApi api;
    api.exists = [](const std::filesystem::path& path) {
        std::error_code ec;
        return std::filesystem::exists(path, ec) && !ec;
    };
    api.remove = [](const std::filesystem::path& path) {
#ifdef _WIN32
        if (DeleteFileW(path.c_str())) return true;
        return GetLastError() == ERROR_FILE_NOT_FOUND;
#else
        std::error_code ec;
        const bool removed = std::filesystem::remove(path, ec);
        return !ec && (removed || !std::filesystem::exists(path));
#endif
    };
    api.replace = [](const std::filesystem::path& destination,
                     const std::filesystem::path& replacement,
                     std::filesystem::path& backup,
                     std::uint32_t& code) {
#ifdef _WIN32
        if (ReplaceFileW(destination.c_str(), replacement.c_str(), backup.c_str(),
                         0, nullptr, nullptr)) return true;
        code = static_cast<std::uint32_t>(GetLastError());
        return false;
#elif defined(__linux__)
        // Reserve the backup name atomically. Never overwrite a backup created
        // by another process between a check and the move.
        const std::filesystem::path backupBase = backup;
        bool originalMoved = false;
        for (unsigned int i = 0; i < 1000; ++i) {
            backup = backupBase;
            if (i != 0) backup += "." + std::to_string(i);
            if (renameNoReplace(destination, backup) == 0) {
                originalMoved = true;
                break;
            }
            if (errno != EEXIST) {
                code = static_cast<std::uint32_t>(errno);
                return false;
            }
        }
        if (!originalMoved) { code = static_cast<std::uint32_t>(EEXIST); return false; }

        if (renameNoReplace(replacement, destination) == 0) return true;
        const int replacementError = errno;

        // Rollback is also no-replace: a concurrent destination is never lost.
        if (renameNoReplace(backup, destination) != 0) {
            code = UINT32_MAX; // Keep both recoverable files; caller reports paths.
        } else {
            code = static_cast<std::uint32_t>(replacementError);
        }
        return false;
#else
        (void)destination; (void)replacement; (void)backup;
        code = static_cast<std::uint32_t>(ENOTSUP);
        return false;
#endif
    };
    api.move = [](const std::filesystem::path& source,
                  const std::filesystem::path& destination,
                  std::uint32_t flags,
                  std::uint32_t& code) {
#ifdef _WIN32
        if (MoveFileExW(source.c_str(), destination.c_str(), flags)) return true;
        code = static_cast<std::uint32_t>(GetLastError());
        return false;
#elif defined(__linux__)
        (void)flags;
        if (renameNoReplace(source, destination) == 0) return true;
        code = static_cast<std::uint32_t>(errno);
        return false;
#else
        (void)source; (void)destination; (void)flags;
        code = static_cast<std::uint32_t>(ENOTSUP);
        return false;
#endif
    };
#ifdef _WIN32
    api.writeThroughFlag = MOVEFILE_WRITE_THROUGH;
#endif
    return api;
}

bool createExclusiveAssemblyTemporary(const std::filesystem::path& destination,
                                      std::filesystem::path& temporary,
                                      std::string& error,
                                      int* nativeDescriptor)
{
    const auto parent = destination.parent_path().empty()
                            ? std::filesystem::current_path() : destination.parent_path();
    for (unsigned int i = 0; i < 1000; ++i) {
#ifdef _WIN32
        temporary = parent / (destination.filename().wstring() + L".tmp." + std::to_wstring(i));
        HANDLE handle = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr,
                                    CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, nullptr);
        if (handle != INVALID_HANDLE_VALUE) {
            CloseHandle(handle);
            return true;
        }
        const DWORD code = GetLastError();
        if (code != ERROR_FILE_EXISTS && code != ERROR_ALREADY_EXISTS) {
            error = "CreateFileW falhou ao reservar temporário (código "
                    + std::to_string(code) + ").";
            return false;
        }
#else
        temporary = parent / (destination.filename().string() + ".tmp." + std::to_string(i));
        const int fd = ::open(temporary.c_str(), O_CREAT | O_EXCL | O_WRONLY, 0600);
        if (fd >= 0) {
            if (nativeDescriptor) {
                *nativeDescriptor = fd; // Keep the reserved inode open through writing.
            } else if (::close(fd) != 0) {
                const int closeError = errno;
                ::unlink(temporary.c_str());
                error = "close() falhou após reservar temporário POSIX (código "
                        + std::to_string(closeError) + ").";
                return false;
            }
            return true;
        }
        if (errno != EEXIST) {
            error = "open(O_CREAT|O_EXCL) falhou ao reservar temporário POSIX (código "
                    + std::to_string(errno) + ").";
            return false;
        }
#endif
    }
    error = "Não foi possível reservar um nome exclusivo para o arquivo temporário.";
    return false;
}

bool publishPreparedAssembly(const std::filesystem::path& temporary,
                             const std::filesystem::path& destination,
                             const AssemblyPublicationApi& api,
                             std::string& error,
                             std::string& warning,
                             const std::string& backupSuffix)
{
    if (!api.exists || !api.replace || !api.move || !api.remove) {
        error = "Interface de publicação incompleta.";
        return false;
    }

    if (api.exists(destination)) {
        std::filesystem::path backup = destination;
        backup += backupSuffix;

        std::uint32_t code = 0;
        if (api.replace(destination, temporary, backup, code)) {
            if (!api.remove(backup)) {
                warning = "Assembly publicado, mas não foi possível remover o backup: "
                          + backup.string() + ".";
            }
            return true;
        }

        if (code == UINT32_MAX) {
            error = "Falha na substituição e na restauração do Assembly. Preserve os arquivos: destino='"
                    + destination.string() + "', backup='" + backup.string()
                    + "', temporário='" + temporary.string() + "'.";
            return false;
        }

        if (code == unableToMoveReplacement2) {
            std::uint32_t restoreCode = 0;
            if (api.move(backup, destination, api.writeThroughFlag, restoreCode)) {
                error = "ReplaceFileW falhou (1177); destino original restaurado.";
                cleanupTemporary(temporary, api, error);
            } else {
                error = "ReplaceFileW falhou (1177) e a restauração também falhou. Preserve os arquivos: destino='"
                        + destination.string() + "', backup='" + backup.string()
                        + "', temporário='" + temporary.string() + "' (código de restauração "
                        + std::to_string(restoreCode) + ").";
            }
            return false;
        }

        if (code == unableToRemoveReplaced || code == unableToMoveReplacement) {
            error = std::string(
#ifdef _WIN32
                "ReplaceFileW"
#else
                "renameat2(RENAME_NOREPLACE)"
#endif
                ) + " falhou (código " + std::to_string(code)
                    + "); o destino original foi preservado.";
        } else {
            error = std::string(
#ifdef _WIN32
                "ReplaceFileW"
#else
                "renameat2(RENAME_NOREPLACE)"
#endif
                ) + " falhou (código " + std::to_string(code)
                    + "); destino original preservado.";
        }
        cleanupTemporary(temporary, api, error);
        return false;
    }

    std::uint32_t code = 0;
    if (api.move(temporary, destination, api.writeThroughFlag, code)) return true;
    error = std::string(
#ifdef _WIN32
        "MoveFileExW"
#else
        "renameat2(RENAME_NOREPLACE)"
#endif
        ) + " falhou ao publicar novo Assembly (código "
            + std::to_string(code) + "); nenhum destino existente foi sobrescrito.";
    cleanupTemporary(temporary, api, error);
    return false;
}

bool writeAndPublishAssembly(const std::filesystem::path& temporary,
                             const std::filesystem::path& destination,
                             const std::string& contents,
                             const AssemblyTemporaryWriter& writer,
                             const AssemblyPublicationApi& api,
                             std::string& error,
                             std::string& warning,
                             const std::string& backupSuffix)
{
    if (!writer) {
        error = "Writer do Assembly temporário não foi fornecido.";
        cleanupTemporary(temporary, api, error);
        return false;
    }
    if (!writer(temporary, contents, error)) {
        if (error.empty()) error = "Falha durante a gravação do Assembly temporário.";
        cleanupTemporary(temporary, api, error);
        return false;
    }
    return publishPreparedAssembly(temporary, destination, api, error, warning, backupSuffix);
}

} // namespace jack::cli
