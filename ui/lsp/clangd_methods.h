#pragma once
// Clangd specific messages
#include "common.h"
#include "types.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {
    // Implements the clangd extension: textDocument/symbolInfo
    struct TextDocumentSymbolInfo
    {
        static inline boost::string_view method() { return "textDocument/symbolInfo"; }
        using Params = TextDocumentPositionParams;

        struct SymbolInfo
        {
            std::string           name;
            std::string           containerName;
            std::string           usr;
            Optional<std::string> id;
        };
        using Result = std::vector<SymbolInfo>;
    };

    template <class Function>
    void apply(TextDocumentSymbolInfo::SymbolInfo const& var, Function&& func)
    {
        func("name", var.name);
        func("containerName", var.containerName);
        func("usr", var.usr);
        func("id", var.id);
    }

    template <class Function>
    void apply(TextDocumentSymbolInfo::SymbolInfo& var, Function&& func)
    {
        func("name", var.name);
        func("containerName", var.containerName);
        func("usr", var.usr);
        func("id", var.id);
    }
}}
