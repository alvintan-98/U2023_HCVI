#include "encrypt/EncryptedStream.h"
#include "encrypt/EncryptionKeyContext.h"
#include "encrypt/EncryptedBytes.h"
#include "KeyUipcServer.h"
#include "encrypt/Encryption_AES256CTR.h"
#include "InterfaceImpl.h"
#include "EncryptionStreamKey.h"
#include "RemoteDebugTimeout.h"
#include "encrypt/ImportCallback.h"

#include "CheckSumValue.h"

#include "IsEncryptedFile.h"

#include <fstream>
#include <random>
#include <vector>
#include <mutex>
#include <iostream>
#include <functional>
#include <atomic>

#include <boost/filesystem.hpp>
namespace fs = boost::filesystem;

namespace stgcore { namespace Encryption { namespace impl {
    namespace {
        std::atomic<bool> encrReady {false};

        std::mutex                 licenseCheckCallbackMutex;
        std::function<bool(bool)>& licenseCheckCallback()
        {
            static std::function<bool(bool)> cb;
            return cb;
        }

        EncryptionKeyContext::Context convert(StreamKey key)
        {
            switch (key)
            {
            case StreamKey::Global: return EncryptionKeyContext::Context::Global;
            case StreamKey::Program: return EncryptionKeyContext::Context::Program;
            case StreamKey::UserData: return EncryptionKeyContext::Context::UserData;
            case StreamKey::CPPSource: return EncryptionKeyContext::Context::CPPSource;
            case StreamKey::Datalog: return EncryptionKeyContext::Context::Datalog;
            }
            return EncryptionKeyContext::Context::Program;
        }
    }

#pragma GCC visibility push(default)

    void SetImportKeyNotificationCallback(std::function<void()> const& callback)
    {
        if (!encrReady)
            return;

        stgcore::Encryption::SetImportKeyNotificationCallback(callback);
    }


    void SetRemoteDebugNotificationCallback(std::function<void(bool)> const& callback)
    {
        if (!encrReady)
            return;

        stgcore::Encryption::SetRemoteDebugNotificationCallback(callback);
    }

    void SetRemoteDebugTimingOutCallback(std::function<bool(std::string const&)> const& openTimingOut, std::function<void()> const& closeTimingOut)
    {
        if (!encrReady)
            return;

        stgcore::Encryption::SetRemoteDebugTimingOutCallback(openTimingOut, closeTimingOut);
    }

    void SetLicenseCheckoutCallback(std::function<bool(bool)> const& callback)
    {
        if (!encrReady)
            return;

        std::lock_guard<std::mutex> lock {licenseCheckCallbackMutex};
        licenseCheckCallback() = callback;
    }

    std::string GenerateTrusted()
    {
        std::string ret;
        if (!encrReady)
            return ret;

        return Encryption::Keys::GenerateTrusted();
    }

    void ImportTrusted(std::string const& data)
    {
        if (!encrReady)
            return;

        Encryption::Keys::ImportTrusted(data);
    }

    std::string Generate(std::string const& password)
    {
        std::string ret;
        if (!encrReady)
            return ret;

        std::function<bool(bool)> licenseCheck;
        {
            std::lock_guard<std::mutex> lock {licenseCheckCallbackMutex};
            licenseCheck = licenseCheckCallback();
        }

        // if license callback check doesn't exist, return default value: false
        if (!licenseCheck)
            return ret;

        // will throw exception if license checks fails
        licenseCheck(true); // param true checks for "Encrypt-Dev" license

        ret = Encryption::Keys::Generate(password);
        NotifyKeyChange(ret);
        return ret;
    }

    void Import(std::string const& data)
    {
        if (!encrReady)
            return;

        std::function<bool(bool)> licenseCheck;
        {
            std::lock_guard<std::mutex> lock {licenseCheckCallbackMutex};
            licenseCheck = licenseCheckCallback();
        }

        // if license callback check doesn't exist, return default value: false
        if (!licenseCheck)
            return;

        // will throw exception if license checks fails
        licenseCheck(false); // param false checks for "Encrypt-Prod" license

        Encryption::Keys::Import(data);
        NotifyKeyChange(data);
        stgcore::Encryption::SetProtectedProgram(true);
    }

    void ResetKeys()
    {
        if (!encrReady)
            return;

        stgcore::Encryption::DisableRemoteDebug();
        Encryption::Keys::Reset();
    }

    // Checks password to see if it was a valid
    // Caller should make sure this is rate limited
    // Caller should make sure the user knows what version to enter the code for (GetLatestEncryptionVersion())
    // User needs to have the correct time set otherwise it will not match up
    bool EnableRemoteDebugWithPassword(std::string const& password)
    {
        bool ret = false;
        if (!encrReady)
            return ret;

        std::function<bool(bool)> licenseCheck;
        {
            std::lock_guard<std::mutex> lock {licenseCheckCallbackMutex};
            licenseCheck = licenseCheckCallback();
        }

        // if license callback check doesn't exist, return default value: false
        if (!licenseCheck)
            return ret;

        ret = stgcore::Encryption::Keys::VerifyCredentials(password);

        // we only want to check license callback if credentials have been verified
        if (ret)
            // If license check fails, it will throw an exception and MUST be handled to whoever is calling this API
            ret &= licenseCheck(true); // param true checks for "Encrypt-Dev" license

        // if we're still verified after checking license, enable remote debug and return true
        if (ret)
            stgcore::Encryption::EnableRemoteDebug();

        return ret;
    }

    // disable RemoteDebugSession
    void EndRemoteDebugSession()
    {
        if (!encrReady)
            return;

        stgcore::Encryption::DisableRemoteDebug();
    }

    // Get an object that knows how to open a file and return an iostream.
    // If encryption is enabled, this will handle decrypting the file
    // This can be used to implement fileapi and also passed into the ascii_io library.
    std::unique_ptr<std::iostream> CreateIOStream(std::string const& file, std::ios_base::openmode mode, StreamKey key, bool encrypt)
    {
        if (!encrReady)
            return std::unique_ptr<std::iostream>(new std::fstream(file, mode));

        auto encryptionKey = convert(key);
        if (!Encryption::Keys::HaveKey(encryptionKey))
            return std::unique_ptr<std::iostream>(new std::fstream(file, mode));

        // boost::iostreams will throw if a file doesn't exist for a std::ios::in.
        // Instead of throwing, we'll catch it and act like fstream:
        try
        {
            auto ctx = EncryptionKeyContext(encryptionKey);
            return std::unique_ptr<std::iostream>(new EncryptedStream(file, EncryptMode::On, mode));
        }
        catch (std::exception&)
        {
            return std::unique_ptr<std::iostream>(new std::fstream(file, mode));
        }
    }

    namespace {
        void ReadWriteBasic(std::function<std::streamsize(char* s, std::streamsize n)> const& readFunc,
                            std::function<void(const char* s, std::streamsize n)> const&      writeFunc)
        {
            constexpr auto               BLOCK_SIZE = 8192;
            std::array<char, BLOCK_SIZE> buffer;

            // Read in, write out
            std::streamsize bytes;
            while ((bytes = readFunc(buffer.data(), BLOCK_SIZE)) > 0)
                writeFunc(buffer.data(), bytes);
        }
    }

    void ReadWrite(
        std::function<std::streamsize(char* s, std::streamsize n)> const& readFunc,
        std::function<void(const char* s, std::streamsize n)> const&      writeFunc,
        StreamKey                                                         key)
    {
        if (!encrReady)
        {
            ReadWriteBasic(readFunc, writeFunc);
            return;
        }

        auto encryptionKeyContext = convert(key);
        if (!Encryption::Keys::HaveKey(encryptionKeyContext))
        {
            ReadWriteBasic(readFunc, writeFunc);
            return;
        }

        auto ctx = EncryptionKeyContext(encryptionKeyContext);
        Encryption::EncryptBufferCallback(readFunc, writeFunc);
    }

    // Allow a process access to the fuse filesystem
    void AllowPid(int pid)
    {
        if (!encrReady)
            return;

        stgcore::Encryption::AllowPid(pid);
    }

    // Remove access to the fuse filesystem
    void DisallowPid(int pid)
    {
        if (!encrReady)
            return;

        stgcore::Encryption::DisallowPid(pid);
    }

    // Return true if process allowed access to the fuse filesystem
    bool IsAllowedPid(int pid)
    {
        if (!encrReady)
            return false;

        return stgcore::Encryption::IsAllowedPid(pid);
    }

    // Allow a process group access to the fuse filesystem
    void AllowPgid(int pgid)
    {
        if (!encrReady)
            return;

        stgcore::Encryption::AllowPgid(pgid);
    }

    // Remove access to the fuse filesystem
    void DisallowPgid(int pgid)
    {
        if (!encrReady)
            return;

        stgcore::Encryption::DisallowPgid(pgid);
    }

    // Return true if process group allowed access to the fuse filesystem
    bool IsAllowedPgid(int pgid)
    {
        if (!encrReady)
            return false;

        return stgcore::Encryption::IsAllowedPgid(pgid);
    }

    // Set the mount point for the fuse filesystem
    void SetMountPoint(std::string const& mountPoint)
    {
        if (!encrReady)
            return;

        stgcore::Encryption::SetMountPoint(std::string(mountPoint));
    }

    // Get the mount point for the fuse filesystem
    std::string GetMountPoint()
    {
        if (!encrReady)
            return "";

        return stgcore::Encryption::GetMountPoint();
    }

    // Returns true if the program was loaded from encrypted sources.
    bool IsProtectedProgram()
    {
        if (!encrReady)
            return false;

        return stgcore::Encryption::IsProtectedProgram();
    }

    // Returns true if we are in remote debug mode
    bool IsRemoteDebug()
    {
        if (!encrReady)
            return false;

        return stgcore::Encryption::IsRemoteDebug();
    }

    std::string ToBase64(std::string const& str, StreamKey key)
    {
        std::string ret;
        if (!encrReady)
            return ret;

        auto encryptionKey = convert(key);
        if (!Encryption::Keys::HaveKey(encryptionKey))
            return ret;

        auto ctx = EncryptionKeyContext(encryptionKey);
        ret      = Encryption::ToBase64(str);
        return ret;
    }

    std::string FromBase64(std::string const& str, StreamKey key)
    {
        std::string ret;
        if (!encrReady)
            return ret;

        auto encryptionKey = convert(key);
        if (!Encryption::Keys::HaveKey(encryptionKey))
            return ret;

        auto ctx = EncryptionKeyContext(encryptionKey);
        ret      = Encryption::FromBase64(str);
        return ret;
    }

    void StartServer()
    {
        encrReady = true;

        StartKeyNotifyServer();
    }

    void StartClient()
    {
        encrReady = true;

        ListenForKeyChange();
    }

    void StartStandalone()
    {
        encrReady = true;
    }

    std::unique_ptr<std::ostream> CreateOStream(std::string const& file, StreamKey key, bool encrypt)
    {
        return CreateIOStream(file, std::ios::out | std::ios::trunc | std::ifstream::binary, key, encrypt);
    }

    std::unique_ptr<std::istream> CreateIStream(std::string const& file, StreamKey key)
    {
        return CreateIOStream(file, std::ios::in | std::ifstream::binary, key, true);
    }

    int TruncateFile(std::string const& filename, off_t length)
    {
        if (IsEncryptedFile(filename))
            length += AESHeaderSize + IVHeaderSize;

        return ::truncate(filename.c_str(), length);
    }

    static std::string StaticKeyLocation()
    {
        std::string ret = "/opt/ltx/site";
        // Mainly for unit testing:
        const char* override = getenv("OVERRIDE_TRUSTED_KEY_DIRECTORY");
        if (override)
            ret = override;
        return ret;
    }

    std::string const& TrustedKeyFilename()
    {
        static std::string filename = StaticKeyLocation() + "/trusted_key_v2.bin";
        return filename;
    }
#pragma GCC visibility pop
}}}
