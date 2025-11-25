#pragma once
#include "Flags.h"
#include "encryption/EncryptionInterface.h"
#include <vector>
#include <string>

#pragma GCC visibility push(default)
namespace stgcore { namespace FileAPI {
    struct Files
    {
        // Top level directory which all files are relative to
        std::string basePath;
        struct File
        {
            // Path of the file relative to the basePath
            std::string relativeToBasePath;
            Encryption::StreamKey key;
            // See Flags.h, useful here would be the Encrypt flag
            Flags flags;
        };
        // List of files in the package
        std::vector<File> files;
    };
}}
#pragma GCC visibility pop
