#pragma once
#include <vector>
#include <string>

#pragma GCC visibility push(default)
namespace stgcore { namespace TestProgram {
    struct ExportConfig
    {
        std::vector<std::string> additionalFiles;
        std::vector<std::string> excludedFiles;
        std::vector<std::string> encryptedFiles;
        std::vector<std::string> unencryptedFiles;
    };

    // read the export section of options.cfg.
    // unaPath: path to find local_options.cfg.
    ExportConfig ReadExportConfig(const std::string& unaPath);
}}
#pragma GCC visibility pop
