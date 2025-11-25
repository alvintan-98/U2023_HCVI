#pragma once
#include <string>
#include <memory>
#include <utility>
#include <iostream>
#include <vector>
#include <functional>
#include "EncryptionStreamKey.h"

#pragma GCC visibility push(default) 
namespace stgcore { namespace Encryption { inline namespace impl {

    void SetImportKeyNotificationCallback(std::function<void()> const& callback);

    void SetRemoteDebugNotificationCallback(std::function<void(bool)> const& callback);
    void SetRemoteDebugTimingOutCallback(std::function<bool(std::string const&)> const& openTimingOut, std::function<void()> const& closeTimingOut);
    void SetLicenseCheckoutCallback(std::function<bool(bool)> const& callback);

    // Generates a private remote debug key and exports the base64 blurb required for encryption
    std::string GenerateTrusted();

    // Imports the base64 blurb required for encryption
    void ImportTrusted(std::string const& data);

    // Generates a program key and exports the base64 blurb required for encryption
    // Will fail if a trusted key hasn't been imported first
    std::string Generate(std::string const& password);

    // Imports the base64 blurb required for encryption
    void Import(std::string const& data);

    // Clear/reset imported keys
    void ResetKeys();

    // Verify the credentials and enable remote debug
    bool EnableRemoteDebugWithPassword(std::string const& password);

    // call to end a current active remote debug session
    void EndRemoteDebugSession();

    // Creates an IO stream with the provided mode setting
    std::unique_ptr<std::iostream> CreateIOStream(std::string const& file, std::ios_base::openmode mode, StreamKey key, bool encrypt = true);
    // Creates an IO stream with std::ios::out|std::ios::trunc
    std::unique_ptr<std::ostream> CreateOStream(std::string const& file, StreamKey key, bool encrypt = true);
    // Creates an IO stream with std::ios::in
    std::unique_ptr<std::istream> CreateIStream(std::string const& file, StreamKey key);

    // Truncates encrypted or unencrypted ostreams to length
    int TruncateFile(std::string const& filename, off_t length);

    // Reads bytes through a reader callback function,
    // Writes bytes back out through a writer callback function
    void ReadWrite(
        std::function<std::streamsize(char* s, std::streamsize n)> const& readFunc,
        std::function<void(const char* s, std::streamsize n)> const&      writeFunc,
        StreamKey                                                         key);

    // Encrypts and converts to Base64
    std::string ToBase64(std::string const&, StreamKey key);

    // Converts from Base64 and decrypts
    std::string FromBase64(std::string const&, StreamKey key);

    // Allow a process access to the fuse filesystem
    void AllowPid(int32_t pid);

    // Remove access to the fuse filesystem
    void DisallowPid(int32_t pid);

    // Return true if processe allowed access to the fuse filesystem
    bool IsAllowedPid(int32_t pid);

    // Allow a process group access to the fuse filesystem
    void AllowPgid(int32_t pgid);

    // Remove access to the fuse filesystem
    void DisallowPgid(int32_t pgid);

    // Return true if process group allowed access to the fuse filesystem
    bool IsAllowedPgid(int32_t pgid);

    // Set the mount point for the fuse filesystem
    void SetMountPoint(std::string const& mountPoint);

    // Get the mount point for the fuse filesystem
    std::string GetMountPoint();

    // Returns true if the program was loaded from encrypted sources.
    bool IsProtectedProgram();

    // Returns true if we are in remote debug mode
    bool IsRemoteDebug();

    // Starts the UIPC key server
    void StartServer();
    // Starts the UIPC key client
    void StartClient();
    // Starts without and UIPC
    void StartStandalone();

    // filename needed for reader/writer functions
    // WRITERS MAKE SURE TO STRIP THE PATH!
    std::string const& TrustedKeyFilename();
}}}
#pragma GCC visibility pop
