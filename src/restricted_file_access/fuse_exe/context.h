#pragma once
#include <atomic>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <string>

#include "fuselib.h"

namespace stgcore::RestrictedFileAccessFuse::details {
    struct Context
    {
        std::atomic<bool> shouldExit {false};
        // Set to true when /.ready should exist, must be after the publisher is connected
        // so that timing issues in unit tests aren't problems.
        std::atomic<bool> ready {false};

        std::function<std::optional<std::string>(const char*)> getFilePath;

        Mount::IsPidAllowedCallbackType   isPidAllowed;
        Mount::CreateIOStreamCallbackType createIOStream;
        Mount::ActualFileSizeCallbackType actualFileSize;

        // Calls getFilePath then checks if the file exists with std::filesystem::exists, returns nullopt if not.
        std::optional<std::string> mapAndValidatePath(const char* path);

        // Keeps track of opened files that were opened with stgcore::Encryption::CreateIOStream
        std::mutex mtx {};

        int                                           currentFileHandle = 0;
        std::map<int, std::unique_ptr<std::iostream>> openFiles {};

        int                             addOpenFile(std::unique_ptr<std::iostream>&& newOpenFile);
        void                            removeOpenFile(int fileHandle);
        std::unique_ptr<std::iostream>& getOpenFile(int fileHandle);
    };
}