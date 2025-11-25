#pragma once
#include <vector>
#include <string>
#include <functional>
#include "ProgramFiles.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace TestProgram {
    struct ExportManifest
    {
        std::string           programKey;
        std::string           watermarkId;
        std::string           outputDirectory;
        std::string           logFilePath;
        std::string           tarFilePath;
        bool                  encryptionFlag = false;
        std::pair<bool, bool> fromDecrypt    = std::make_pair<bool, bool>(false, false);
        ProgramFiles          files;
    };
    std::string    UnaToManifest(std::string unaPath);
    void           WriteExportManifest(const ExportManifest& data, const std::string& path = "");
    ExportManifest ReadExportManifest(const std::string& path);
    ExportManifest CleanManifest(ExportManifest const& manifest);
    // merge means we haven't registered the program so we shouldn't re-use any encryption stuff
    // as such, the manifest returned will ALWAYS have an empty programKey & watermarkId
    ExportManifest MergeManifest(const ExportManifest& filesFromDisk, const ExportManifest& filesFromUna);
    ExportManifest MergeManifest(ProgramFiles const& filesFromUna);
}}
#pragma GCC visibility pop
