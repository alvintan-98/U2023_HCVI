#pragma once
#include <string>
#include <vector>

namespace stgcore { namespace LSP {
    // Generates a path for a temporary compile commands and caching directory
    // Sets an atexit to remove the directory
    std::string GetTemporaryDir();

    // Writes compile_commands.json to the dir returned from GetTemporaryCommandsDir()
    void WriteCompileCommandsFile();

    // Provides default flags for Unison to help LSP servers
    std::vector<std::string> GetExtraFlags();
}}
