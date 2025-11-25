#pragma once

#include <string>
#include <memory>
#include <functional>

namespace stgcore::RestrictedFileAccessFuse {

    struct Mount
    {
        using IsPidAllowedCallbackType   = std::function<bool(pid_t)>;
        using CreateIOStreamCallbackType = std::function<std::unique_ptr<std::iostream>(std::string const&, std::ios_base::openmode)>;
        using ActualFileSizeCallbackType = std::function<std::uintmax_t(std::string const&)>;
        Mount(
            std::string const&           path,                 // The path to mount the filesystem to
            IsPidAllowedCallbackType&&   isPidAllowedCallback, // A callback for specifying if a pid is allowed to access a file or not
            CreateIOStreamCallbackType&& createIOStream,       // See stgcore::Encryption::CreateIOStream
            ActualFileSizeCallbackType&& actualFileSize        // For handling encrypted file headers, see stgcore::Encryption::ActualFileSize
        );
        ~Mount();

        void AddFile(std::string const& filename);
        void RemoveFile(std::string const& filename);

        void Stop();

        // Make /.ready available
        void SetReady();

    private:
        struct Impl;
        std::unique_ptr<Impl> impl;
    };

}
