#pragma once

#include <functional>
#include <string>
#include <map>
#include <memory>
#include "EncryptionStreamKey.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace Encryption { namespace impl {


    void SetImportKeyNotificationCallback(std::function<void()> const&);

    void SetRemoteDebugNotificationCallback(std::function<void(bool)> const& callback);
    void SetRemoteDebugTimingOutCallback(std::function<bool(std::string const&)> const&, std::function<void()> const&);
    void SetLicenseCheckoutCallback(std::function<bool(bool)> const& callback);

    // Generates a trusted private key for remote debug
    std::string GenerateTrusted();

    // Imports the base64 blurb required for encryption
    void ImportTrusted(std::string const& data);

    // Generates a program key and exports the base64 blurb required for encryption
    // Will fail if a trusted key hasn't been imported first
    std::string Generate(std::string const& password);

    // Imports the base64 blurb required for encryption
    void Import(std::string const& data);

    // Resets all the encryption keys
    void ResetKeys();

    bool EnableRemoteDebugWithPassword(std::string const& password);
    void EndRemoteDebugSession();

    // Get an object that knows how to open a file and return an iostream.
    // If encryption is enabled, this will handle decrypting the file
    // This can be used to implement fileapi and also passed into the ascii_io library.
    std::unique_ptr<std::iostream> CreateIOStream(std::string const& file, std::ios_base::openmode mode, StreamKey key, bool encrypt);

    void ReadWrite(
        std::function<std::streamsize(char* s, std::streamsize n)> const& readFunc,
        std::function<void(const char* s, std::streamsize n)> const&      writeFunc,
        StreamKey                                                         key);

    // Allow a process access to the fuse filesystem
    void AllowPid(int pid);

    // Remove access to the fuse filesystem
    void DisallowPid(int pid);

    // Return true if process allowed access to the fuse filesystem
    bool IsAllowedPid(int pid);

    // Allow a process group access to the fuse filesystem
    void AllowPgid(int pgid);

    // Remove access to the fuse filesystem
    void DisallowPgid(int pgid);

    // Return true if process group allowed access to the fuse filesystem
    bool IsAllowedPgid(int pgid);

    // Set the mount point for the fuse filesystem
    void SetMountPoint(std::string const& mountPoint);

    // Get the mount point for the fuse filesystem
    std::string GetMountPoint();

    // Returns true if the program was loaded from encrypted sources.
    bool IsProtectedProgram();

    // Returns true if we are in remote debug mode
    bool IsRemoteDebug();

    std::string ToBase64(std::string const& str, StreamKey key);

    std::string FromBase64(std::string const& str, StreamKey key);

    void StartServer();

    void StartClient();

    void StartStandalone();
}}}
#pragma GCC visibility pop
