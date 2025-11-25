#include "LSPInterface.h"
#include "protocol.h"
#include "debug.h"
#include "clangd_methods.h"
#include "boost/filesystem.hpp"
#include <boost/algorithm/string/join.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <iconv.h>

namespace fs = boost::filesystem;
using namespace stgcore::LSP;
using namespace std;

namespace {
    // This is encapsulated here so we don't need to include the implementation headers in the main API header.
    inline std::string makeUri(const std::string& path) { return "file://" + path; }
    void               HoverResponse(Optional<HoverRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, HoverResponseCallback callback);
    void               CompletionResponse(Optional<CompletionRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, CompletionResponseCallback callback);
    void               SignatureHelpResponse(Optional<SignatureHelpRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, SignatureHelpResponseCallback callback);
    void               DefinitionResponse(Optional<DefinitionRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, DefinitionResponseCallback callback);
    void               DeclarationResponse(Optional<DeclarationRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, DeclarationResponseCallback callback);
    void               SymbolInfoResponse(Optional<TextDocumentSymbolInfo::Result>&& data, Optional<ResponseErrorLiteral>&& errors, SymbolInfoResponseCallback callback);
    void               DebugCallback(Protocol::DebugMessageType type, boost::string_view const& payload);

    std::string replace_invalid_characters(const std::string& input) 
    {
        // Open iconv descriptor for converting UTF-8 to UTF-8 with transliteration mode enabled
        iconv_t cd = iconv_open("UTF-8//IGNORE", "UTF-8");

        // Set up input and output buffers
        const char* inbuf = input.c_str();
        size_t inbytesleft = input.length();
        std::string outbuf(input.length()+1, '\0'); // Allocate memory for output buffer
        char* outptr = &outbuf[0];
        size_t outbytesleft = outbuf.size();

        // Perform conversion
        size_t result = iconv(cd, (char**)&inbuf, &inbytesleft, &outptr, &outbytesleft);

        // Close iconv descriptor
        iconv_close(cd);

        if (result == size_t(-1)) 
        {
            // Conversion failed
            return input;
        }

        // Return converted string
        return outbuf;
    }

}

LSPInterface& LSPInterface::instance()
{
    static LSPInterface* instance = new LSPInterface();
    return *instance;
}

LSPInterface::LSPInterface()
    : initialized(false),
      indexingEventCallback (nullptr)
{
}

LSPInterface::~LSPInterface()
{
}

void LSPInterface::SetInitializeOptions(const string& rootDir, const string& lspCacheDir, const vector<string>& extraFlags)
{
    std::lock_guard<std::mutex> lock {mtx};
    this->rootDir     = rootDir;
    this->lspCacheDir = lspCacheDir;
    this->extraFlags  = extraFlags;
}

void LSPInterface::Start()
{
    std::lock_guard<std::mutex> lock {mtx};
    if (rootDir.empty())
        return;

    if (protocol)
        return;

    if (getenv("UNISON_DEBUG_LSP"))
        protocol.reset(new Protocol(getDefaultArgs(), std::move(indexingEventCallback), ::DebugCallback));
    else
        protocol.reset(new Protocol(getDefaultArgs(), std::move(indexingEventCallback)));
    InitializeRequest();
}

void LSPInterface::Stop()
{
    std::lock_guard<std::mutex> lock {mtx};
    initialized = false;
    protocol.reset();
}

void LSPInterface::Restart()
{
    Stop();
    Start();
}

// Requests
void LSPInterface::InitializeRequest()
{
    RequestWithParams<LSP::InitializeRequest> initializeRequestData {};
    initializeRequestData.params.rootUri   = makeUri(rootDir);
    initializeRequestData.params.processId = getpid();

    initializeRequestData.params.capabilities.window = rapidjson::Document();
    auto& window = *initializeRequestData.params.capabilities.window;
    window.SetObject();
    window.AddMember("workDoneProgress", true, window.GetAllocator());  

    // Set the compile DB dir to search for both clangd and ccls
    initializeRequestData.params.initializationOptions = rapidjson::Document();
    // Set up initializationOptions for LSP server (Maybe move to another function)
    {
        // Essentially we're making a structure like:
        // "initializationOptions": {
        //     "compilationDatabaseDirectory": "/tmp/unison_username/compile_commands/pid",
        //     "compilationDatabasePath": "/tmp/unison_username/compile_commands/pid",
        //     "fallbackFlags": "-I/path/to/build/x86_64_linux_3.10.0/unison/ltx/include -stdlib=libstdc++",
        //     "clang": {
        //         "extraArgs": [
        //             "-I/path/to/build/x86_64_linux_3.10.0/unison/ltx/include",
        //             "-stdlib=libstdc++"
        //         ]
        //     },
        //     "clangdFileStatus": true
        // },

        auto& initOptions = *initializeRequestData.params.initializationOptions;
        auto& allocator   = initOptions.GetAllocator();
        initOptions.SetObject();
        initOptions.AddMember("compilationDatabaseDirectory", lspCacheDir, allocator); // ccls
        initOptions.AddMember("compilationDatabasePath", lspCacheDir, allocator);      // clangd

        std::string extraFlagsStr = boost::algorithm::join(extraFlags, " ");
        initOptions.AddMember("fallbackFlags", extraFlagsStr, allocator); // clangd

        // ccls extra flags
        rapidjson::Value clang, extraArgs;
        clang.SetObject();
        extraArgs.SetArray();

        for (string const& flag : extraFlags)
        {
            rapidjson::Document::StringRefType str {flag.c_str(), static_cast<rapidjson::SizeType>(flag.size())};
            extraArgs.PushBack(str, allocator);
        }

        clang.AddMember("extraArgs", extraArgs, allocator);
        initOptions.AddMember("clang", clang, allocator);

        // Option for clangd to report on file index status
        initOptions.AddMember("clangdFileStatus", true, allocator);
        
    }

    initializeRequestData.results = [this](Optional<InitializeRequest::Result>&&, Optional<ResponseErrorLiteral>&&) {
        std::lock_guard<std::mutex> lock {mtx};
        // In case we got stopped before the initialize responded:
        if (!protocol)
            return;
        initialized = true;
        Notification<InitializedNotification> initializedData {};
        protocol->Notify(move(initializedData));
    };

    protocol->Request(move(initializeRequestData));
}

void LSPInterface::OpenTextDocumentNotification(const std::string& document, const std::string& contents)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    NotificationWithParams<DidOpenTextDocumentNotification> didOpenTextDocumentNotificationData {};
    didOpenTextDocumentNotificationData.params.textDocument.uri        = makeUri(document);
    didOpenTextDocumentNotificationData.params.textDocument.languageId = "cpp";
    didOpenTextDocumentNotificationData.params.textDocument.version    = 0;
    didOpenTextDocumentNotificationData.params.textDocument.text       = replace_invalid_characters(contents);

    protocol->Notify(move(didOpenTextDocumentNotificationData));
}

void LSPInterface::SaveTextDocumentNotification(const std::string& document, int version, const std::string& contents)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    NotificationWithParams<DidSaveTextDocumentNotification> didSaveTextDocumentNotificationData {};
    didSaveTextDocumentNotificationData.params.textDocument.uri     = makeUri(document);
    didSaveTextDocumentNotificationData.params.textDocument.version = version;
    didSaveTextDocumentNotificationData.params.text                 = replace_invalid_characters(contents);

    protocol->Notify(move(didSaveTextDocumentNotificationData));
}

void LSPInterface::CloseTextDocumentNotification(const std::string& document)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    NotificationWithParams<DidCloseTextDocumentNotification> didCloseTextDocumentNotificationData {};
    didCloseTextDocumentNotificationData.params.textDocument.uri = makeUri(document);

    protocol->Notify(move(didCloseTextDocumentNotificationData));
}

void LSPInterface::ChangeTextDocumentNotification(const std::string& document, int version, const std::vector<ChangeTextNotification>& changeVector)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    NotificationWithParams<DidChangeTextDocumentNotification> didChangeTextDocumentNotificationData {};
    didChangeTextDocumentNotificationData.params.textDocument.uri     = makeUri(document);
    didChangeTextDocumentNotificationData.params.textDocument.version = version;

    for (auto change : changeVector)
    {
        TextDocumentContentChangeEvent_1_type changeEvent_1_type;
        changeEvent_1_type.range.start.line      = change.startLine;
        changeEvent_1_type.range.start.character = change.startCharacter;
        changeEvent_1_type.range.end.line        = change.endLine;
        changeEvent_1_type.range.end.character   = change.endCharacter;
        changeEvent_1_type.text                  = change.newText;

        didChangeTextDocumentNotificationData.params.contentChanges.push_back(changeEvent_1_type);
    }
    protocol->Notify(move(didChangeTextDocumentNotificationData));
}

void LSPInterface::ChangeTextDocumentNotification(const std::string& document, int version, const std::string& contents)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    NotificationWithParams<DidChangeTextDocumentNotification> didChangeTextDocumentNotificationData {};
    didChangeTextDocumentNotificationData.params.textDocument.uri     = makeUri(document);
    didChangeTextDocumentNotificationData.params.textDocument.version = version;

    TextDocumentContentChangeEvent_2_type changeEvent_2_type;
    changeEvent_2_type.text = replace_invalid_characters(contents);
    didChangeTextDocumentNotificationData.params.contentChanges.push_back(changeEvent_2_type);
    protocol->Notify(move(didChangeTextDocumentNotificationData));
}

void LSPInterface::HoverRequest(string document, int line, int character, HoverResponseCallback callback)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    RequestWithParams<LSP::HoverRequest> data {};
    data.params.textDocument.uri   = makeUri(document);
    data.params.position.line      = line;
    data.params.position.character = character;
    data.results                   = [=](Optional<HoverRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors) { HoverResponse(std::move(data), std::move(errors), callback); };
    protocol->Request(move(data));
}

void LSPInterface::CompletionRequest(string document, int line, int character, CompletionResponseCallback callback)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    RequestWithParams<LSP::CompletionRequest> data {};
    data.params.textDocument.uri   = makeUri(document);
    data.params.position.line      = line;
    data.params.position.character = character;
    data.results                   = [=](Optional<CompletionRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors) { CompletionResponse(std::move(data), std::move(errors), callback); };
    protocol->Request(move(data));
}

void LSPInterface::DefinitionRequest(string document, int line, int character, DefinitionResponseCallback callback)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    RequestWithParams<LSP::DefinitionRequest> data {};
    data.params.textDocument.uri   = makeUri(document);
    data.params.position.line      = line;
    data.params.position.character = character;
    data.results                   = [=](Optional<DefinitionRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors) { DefinitionResponse(std::move(data), std::move(errors), callback); };
    protocol->Request(move(data));
}

void LSPInterface::DeclarationRequest(string document, int line, int character, DeclarationResponseCallback callback)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    RequestWithParams<LSP::DeclarationRequest> data {};
    data.params.textDocument.uri   = makeUri(document);
    data.params.position.line      = line;
    data.params.position.character = character;
    data.results                   = [=](Optional<DeclarationRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors) { DeclarationResponse(std::move(data), std::move(errors), callback); };
    protocol->Request(move(data));
}


void LSPInterface::SignatureHelpRequest(string document, int line, int character, SignatureHelpResponseCallback callback)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    RequestWithParams<LSP::SignatureHelpRequest> data {};

    data.params.textDocument.uri   = makeUri(document);
    data.params.position.line      = line;
    data.params.position.character = character;
    data.results                   = [=](Optional<SignatureHelpRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors) { SignatureHelpResponse(std::move(data), std::move(errors), callback); };
    protocol->Request(move(data));
}

void LSPInterface::SymbolInfoRequest(string document, int line, int character, SymbolInfoResponseCallback callback)
{
    std::lock_guard<std::mutex> lock {mtx};
    if (!IsInitialized())
        return;

    RequestWithParams<LSP::TextDocumentSymbolInfo> data {};
    data.params.textDocument.uri   = makeUri(document);
    data.params.position.line      = line;
    data.params.position.character = character;
    data.results                   = [=](Optional<TextDocumentSymbolInfo::Result>&& data, Optional<ResponseErrorLiteral>&& errors) { SymbolInfoResponse(std::move(data), std::move(errors), callback); };
    protocol->Request(move(data));
}

void LSPInterface::SetIndexingEventCallback(IndexingEventCallback indexingEventCallback)
{
    std::lock_guard<std::mutex> lock {mtx};
    this->indexingEventCallback = indexingEventCallback;
}


namespace {
    // Local functions
    void DebugCallback(Protocol::DebugMessageType type, boost::string_view const& payload)
    {
        switch (type)
        {
        case Protocol::DebugMessageType::STDIN:
            std::cout << "[ --> LSP]: ";
            break;
        case Protocol::DebugMessageType::STDERR:
            std::cout << "[ <-- LSP]! ";
            break;
        case Protocol::DebugMessageType::STDOUT:
            std::cout << "[ <-- LSP]: ";
            break;
        case Protocol::DebugMessageType::INTERNAL:
            std::cout << "[INTERNAL]: ";
            break;
        }
        std::cout << payload << "\n";
    }

    std::string GetMarkedString(const MarkedString& markedString)
    {
        if (markedString.type() == typeid(std::string))
            return boost::get<std::string>(markedString);
        else if (markedString.type() == typeid(MarkedString_1_type))
            return boost::get<MarkedString_1_type>(markedString).value;
        else
            return "";
    }

    std::string GetHoverResult(const Union<Hover, Null>& data)
    {
        std::string hoverResult;

        if (data.type() == typeid(Hover))
        {
            Hover const& hoverData = boost::get<Hover>(data);
            if (hoverData.contents.type() == typeid(MarkupContent))
            {
                return boost::get<MarkupContent>(hoverData.contents).value;
            }
            else if (hoverData.contents.type() == typeid(MarkedString))
            {
                return GetMarkedString(boost::get<MarkedString>(hoverData.contents));
            }
            else if (hoverData.contents.type() == typeid(std::vector<MarkedString>))
            {
                // For an array I'm just returning the last element of the array because with the results
                // I'm getting the last element is the c++ declaration and the previous result is a comment.
                auto vectorMarkedString = boost::get<std::vector<MarkedString>>(hoverData.contents);
                if (!vectorMarkedString.empty())
                    hoverResult = GetMarkedString(vectorMarkedString.back());
            }
        }
        return hoverResult;
    }

    void HoverResponse(Optional<HoverRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, HoverResponseCallback callback)
    {
        std::string tooltipString;

        if (data)
        {
            if (data->type() == typeid(Hover))
            {
                std::string tooltipString = GetHoverResult(boost::get<Union<Hover, Null>>(data));
                if (!tooltipString.empty())
                    callback(tooltipString);
            }
        }
    }

    std::vector<LSPCompletionItem> GetCompletionItemVector(const std::vector<CompletionItem>& items)
    {
        std::vector<LSPCompletionItem> rval;
        for (auto const& item : items)
        {
            LSPCompletionItem completionItem;
            completionItem.label = item.label;
            completionItem.kind  = item.kind ? *(item.kind) : CompletionItemKind::Text;
            if (item.insertText)
                completionItem.newText = *(item.insertText);
            else if (item.textEdit && item.textEdit->type() == typeid(TextEdit))
            {
                auto textEdit                    = boost::get<TextEdit>(*item.textEdit);
                completionItem.newText           = textEdit.newText;
                completionItem.range.startLine   = textEdit.range.start.line;
                completionItem.range.startColumn = textEdit.range.start.character;
                completionItem.range.endLine     = textEdit.range.end.line;
                completionItem.range.endColumn   = textEdit.range.end.character;
            }
            else
                completionItem.newText = item.label;

            rval.push_back(completionItem);
        }
        return rval;
    }

    void CompletionResponse(Optional<CompletionRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, CompletionResponseCallback callback)
    {
        if (data)
        {
            if (data->type() == typeid(std::vector<CompletionItem>))
                callback(GetCompletionItemVector(boost::get<std::vector<CompletionItem>>(*data)));
            else if (data->type() == typeid(CompletionList))
                callback(GetCompletionItemVector(boost::get<CompletionList>(*data).items));
        }
    }

    LSPSignatureItem GetSignatureItem(const SignatureInformation& signatureInformation)
    {
        LSPSignatureItem signatureItem;
        signatureItem.label = signatureInformation.label;
        if (signatureInformation.parameters)
        {
            for (ParameterInformation const& parameter : *(signatureInformation.parameters))
            {
                if (parameter.label.type() == typeid(std::string))
                    signatureItem.parameters.push_back(boost::get<std::string>(parameter.label));
                else if (parameter.label.type() == typeid(Tuple<int64_t, int64_t>))
                {
                    Tuple<int64_t, int64_t> offsets = boost::get<Tuple<int64_t, int64_t>>(parameter.label);
                    int64_t                 start   = boost::fusion::get<0>(offsets);
                    int64_t                 end     = boost::fusion::get<1>(offsets);
                    signatureItem.parameters.push_back(signatureItem.label.substr(start, end - start + 1));
                }
            }
        }
        return signatureItem;
    }

    void SignatureHelpResponse(Optional<SignatureHelpRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, SignatureHelpResponseCallback callback)
    {
        std::vector<LSPSignatureItem> signatureItems;
        int64_t activeSig = 0;
        int64_t activeParam = 0;
        if (data && data->type() == typeid(SignatureHelp))
        {
            auto signatureHelp = boost::get<SignatureHelp>(*data);
            for (SignatureInformation signatureInformation : signatureHelp.signatures)
                signatureItems.push_back(GetSignatureItem(signatureInformation));
            activeSig = boost::get<int64_t>(signatureHelp.activeSignature);
            activeParam = boost::get<int64_t>(signatureHelp.activeParameter);
        }
        callback(signatureItems, activeSig, activeParam);
    }

    Location GetDefinitionResult(const Union<Definition, std::vector<DefinitionLink>, Null>& data)
    {
        if (data.type() == typeid(Definition))
        {
            Definition const& DefinitionData = boost::get<Definition>(data);
            if (DefinitionData.type() == typeid(Location))
                return boost::get<Location>(DefinitionData);
            else if (DefinitionData.type() == typeid(std::vector<Location>))
            {
                auto locs = boost::get<std::vector<Location>>(DefinitionData);
                if (!locs.empty())
                    return locs.front(); // TODO: multiple definitions?
            }
        }
        return Location();
    }

    inline string getFile(const std::string& name)
    {
        const char* prefix = "file://";
        return (name.find(prefix) == 0 ? name.substr(strlen(prefix)) : name);
    }

    void DefinitionResponse(Optional<DefinitionRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, DefinitionResponseCallback callback)
    {
        if (data)
        {
            // TODO: DefinitionLink?
            if (data->type() == typeid(Definition))
            {
                Location loc = GetDefinitionResult(boost::get<Union<Definition, std::vector<DefinitionLink>, Null>>(data));
                if (!loc.uri.empty())
                {
                    callback({getFile(loc.uri), loc.range.start.line, loc.range.start.character});
                    return;
                }
            }
        }
        callback({"", -1, -1});
    }


    Location GetDeclarationResult(const Union<Declaration, std::vector<DeclarationLink>, Null>& data)
    {
        if (data.type() == typeid(Declaration))
        {
            Declaration const& DeclarationData = boost::get<Declaration>(data);
            if (DeclarationData.type() == typeid(Location))
                return boost::get<Location>(DeclarationData);
            else if (DeclarationData.type() == typeid(std::vector<Location>))
            {
                auto locs = boost::get<std::vector<Location>>(DeclarationData);
                if (!locs.empty())
                    return locs.front(); // TODO: multiple Declarations?
            }
        }
        return Location();
    }

    void DeclarationResponse(Optional<DeclarationRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors, DeclarationResponseCallback callback)
    {
        if (data)
        {
            // TODO: DeclarationLink?
            if (data->type() == typeid(Declaration))
            {
                Location loc = GetDeclarationResult(boost::get<Union<Declaration, std::vector<DeclarationLink>, Null>>(data));
                if (!loc.uri.empty())
                {
                    callback({getFile(loc.uri), loc.range.start.line, loc.range.start.character});
                    return;
                }
            }
        }
        callback({"", -1, -1});
    }

    void SymbolInfoResponse(Optional<TextDocumentSymbolInfo::Result>&& data, Optional<ResponseErrorLiteral>&& errors, SymbolInfoResponseCallback callback)
    {
        if (data)
        {
            const auto& info = boost::get<std::vector<TextDocumentSymbolInfo::SymbolInfo>>(data);
            if (!info.empty())
            {
                const auto& symbol = info.front();
                callback(symbol.name, symbol.containerName);
                return;
            }
        }
        callback("", "");
    }
}
