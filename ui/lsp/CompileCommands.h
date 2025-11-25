#pragma once
#include <string>
#include <vector>

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {
    struct CompileEntry
    {
        std::string directory;
        std::string file;
        std::vector<std::string> arguments;
    };
    std::string GenerateCompileCommands(std::vector<CompileEntry> const& entries);
}}
#pragma GCC visibility pop
