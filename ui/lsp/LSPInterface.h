#pragma once
#include "enums.h"
#include <string>
#include <vector>
#include <functional>
#include <set>
#include <vector>
#include <mutex>
#include <atomic>
#include <memory>

#pragma GCC visibility push(default)

namespace stgcore { namespace LSP {
    // Predeclare internal data structure
    struct Protocol;

    typedef std::function<void(const std::string& tooltip)>                            HoverResponseCallback;
    typedef std::function<void(const std::string& name, const std::string& container)> SymbolInfoResponseCallback;

    struct LSPRange
    {
        int startLine;
        int startColumn;
        int endLine;
        int endColumn;

        LSPRange()
            : startLine(-1)
            , startColumn(-1)
            , endLine(-1)
            , endColumn(-1)
        {
        }
        bool valid() { return (startLine >= 0 && startColumn >= 0 && endLine >= 0 && endColumn >= 0); }
        bool operator()() { return valid(); }
    };

    struct LSPCompletionItem
    {
        CompletionItemKind kind;    // display type
        std::string        label;   // display string
        std::string        newText; // substitution text
        LSPRange           range;   // substitution location, might not be filled in
    };

    typedef std::function<void(const std::vector<LSPCompletionItem>&)> CompletionResponseCallback;

    struct FileLocation
    {
        std::string file;
        int64_t     line;
        int64_t     character;
    };
    typedef std::function<void(const FileLocation&)> DefinitionResponseCallback;
    typedef std::function<void(const FileLocation&)> DeclarationResponseCallback;

    struct LSPSignatureItem
    {
        std::string              label;
        std::vector<std::string> parameters;
    };

    typedef std::function<void(const std::vector<LSPSignatureItem>&, int, int)> SignatureHelpResponseCallback;

    struct ChangeTextNotification
    {
        int         startLine;
        int         startCharacter;
        int         endLine;
        int         endCharacter;
        std::string newText;
    };

    typedef std::function<void(const bool done, const std::string& file)> IndexingEventCallback;


    class LSPInterface
    {
    public:
        LSPInterface();
        ~LSPInterface();

        void SetInitializeOptions(const std::string& rootDir, const std::string& lspCacheDir, const std::vector<std::string>& extraFlags);

        // Start the LSP server - Call SetInitializeOptions first
        void Start();
        // Stop the LSP server
        void Stop();
        // Restart the LSP server (useful to re-parse compile_commands.json)
        void Restart();

        // Client Requests
        void OpenTextDocumentNotification(const std::string& document, const std::string& contents);
        void SaveTextDocumentNotification(const std::string& document, int version, const std::string& contents);
        void CloseTextDocumentNotification(const std::string& document);
        void ChangeTextDocumentNotification(const std::string& document, int version, const std::vector<ChangeTextNotification>& change);
        void ChangeTextDocumentNotification(const std::string& document, int version, const std::string& contents);

        void HoverRequest(std::string document, int line, int character, HoverResponseCallback callback);
        void CompletionRequest(std::string document, int line, int character, CompletionResponseCallback callback);
        void SignatureHelpRequest(std::string document, int line, int character, SignatureHelpResponseCallback callback);
        void DefinitionRequest(std::string document, int line, int character, DefinitionResponseCallback callback);
        void DeclarationRequest(std::string document, int line, int character, DeclarationResponseCallback callback);

        void SymbolInfoRequest(std::string document, int line, int character, SymbolInfoResponseCallback callback);

        void SetIndexingEventCallback(IndexingEventCallback indexingEventCallback);

        bool IsInitialized() { return initialized; }

        static LSPInterface& instance();

    private:
        void InitializeRequest();

        std::atomic<bool>         initialized;
        std::mutex                mtx;
        std::unique_ptr<Protocol> protocol;
        std::string               rootDir;
        std::string               lspCacheDir;
        std::vector<std::string>  extraFlags;
        IndexingEventCallback indexingEventCallback;
    };
}
}
#pragma GCC visibility pop
