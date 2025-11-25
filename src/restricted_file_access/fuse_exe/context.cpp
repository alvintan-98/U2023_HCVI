#include "context.h"

#include <filesystem>
namespace fs = std::filesystem;

namespace stgcore::RestrictedFileAccessFuse::details {
    std::optional<std::string> Context::mapAndValidatePath(const char* path)
    {
        auto fullPath = getFilePath(path);
        if (!fullPath)
            return std::nullopt;

        std::error_code ec;
        if (!fs::exists(*fullPath))
            return std::nullopt;

        return fullPath;
    }

    int Context::addOpenFile(std::unique_ptr<std::iostream>&& newOpenFile)
    {
        std::lock_guard lock {mtx};
        openFiles[++currentFileHandle] = std::move(newOpenFile);
        return currentFileHandle;
    }

    void Context::removeOpenFile(int fileHandle)
    {
        std::lock_guard lock {mtx};
        openFiles.erase(fileHandle);
    }

    std::unique_ptr<std::iostream>& Context::getOpenFile(int fileHandle)
    {
        std::lock_guard lock {mtx};
        auto            iter = openFiles.find(fileHandle);
        if (iter != openFiles.end())
            return iter->second;
        else
            throw std::runtime_error("open file not found");
    }
}