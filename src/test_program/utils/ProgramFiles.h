#pragma once
#include "encryption/EncryptionInterface.h"
#include <string>
#include <vector>
#include <map>
#include <set>

#pragma GCC visibility push(default)
namespace stgcore { namespace TestProgram {
    // extensions to be assigned the associated key
    static const std::set<std::string> CPPSourceExtensions = {".h", ".hpp", ".hxx", ".hh", ".c", ".cpp", ".cc", ".cxx", ".so"}; // cpp source key
    static const std::set<std::string> ProgramExtensions   = {".una", ".unl", ".uno", ".upf", ".gpdb"};                         // program key

    // Files to be included by default, even though the program does not explicitly reference them. They will not be flagged as required.
    static const std::set<std::string> ExtraIncludedFiles = {".so", ".gpdb", ".h", ".hpp", ".hxx", ".hh", ".unl"};

    // These files will be flagged as required if they were directly referenced by the test program objects
    static const std::set<std::string> RequiredEncryptedFiles = {".una", ".uno", ".csv", ".so", ".upf", ".unl"};

    static const std::set<std::string> SpecialFiles = {"Watermark.txt"};

    struct ProgramFiles
    {
        struct ProgramFile
        {
            std::string           path; // if localToProgram, relative, otherwise absolute
            bool                  exists;
            bool                  required;
            bool                  excluded;
            bool                  encrypted;
            Encryption::StreamKey key;
            bool                  localToProgram;
            inline bool           operator<(const ProgramFiles::ProgramFile& obj) const
            {
                return this->path < obj.path;
            }
        };
        std::string              basePath;
        std::string              unaFileName;
        std::vector<ProgramFile> files;

        std::map<std::string, bool> csvPrivateLimitTable; // true if csv file is used by private limit table
    };
}}
#pragma GCC visibility pop
