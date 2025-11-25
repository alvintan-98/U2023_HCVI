#pragma once
#include <string>
#include <vector>

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {
    // Returns ccls or clangd, depending on whatever is set as the default in servers.cpp
    std::string getDefaultServer();
    // Searches for the provided command under the build vendor location
    std::string getServerCommand(std::string const& cmd = getDefaultServer());
    // Gets the clang resource dir (contains builtin headers required for clangd/ccls/etc)
    std::string getClangResourceDir();

    // ccls and clangd have a set of args we can pass on the commandline
    // For example, clangd has --recovery-ast and --background-index.
    // This also inserts the result from getServerCommand() as the first argument
    std::vector<std::string> getDefaultArgs(std::string const& cmd = getDefaultServer());
}}
#pragma GCC visibility pop
