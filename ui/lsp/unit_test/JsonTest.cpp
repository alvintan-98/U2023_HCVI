#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "TestCommon.h"
using namespace stgcore::unit_test_utils;

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include "lsp/clangd_methods.h"
#include "lsp/protocol.h"
#include "lsp/debug.h"

#include <unistd.h>

#include <iostream>
#include <fstream>
#include <future>

static std::string readFile(bfs::path const& file)
{
    std::ifstream strm(file.string());
    return std::string((std::istreambuf_iterator<char>(strm)),
                       std::istreambuf_iterator<char>());
}

BOOST_FIXTURE_TEST_SUITE(JsonTest, CleanupPreviousTests)

BOOST_AUTO_TEST_CASE(Basic)
{
    using namespace stgcore::LSP;
    // SPR182947 - Rather than having these temporary files in the view and
    // being tracked my clearmake, put them outside the view to avoid the issue
    //
    char buf[512];
    pid_t pid;
    pid = getpid();
    snprintf(buf, sizeof(buf), "/tmp/testFilesDir.%i", pid);
    bfs::path testFilesPath = buf;
    //
    bfs::path copyToPath    = testFilesPath / "test_prog";
    bfs::path headerPath    = copyToPath / "library.h";
    bfs::path sourcePath    = copyToPath / "library.cpp";

    bfs::path rootURIPath = copyToPath;
    bfs::path CDBPath     = testFilesPath / "cdb";

    std::string headerURI = "file://" + headerPath.string();
    std::string sourceURI = "file://" + sourcePath.string();
    std::string rootURI   = "file://" + rootURIPath.string();
    {
        bfs::create_directories(testFilesPath);
        bfs::copy("/vobs/ui/lsp/unit_test/test_prog", copyToPath, bfs::copy_options::overwrite_existing);
        bfs::copy("/vobs/ui/lsp/unit_test/test_prog/library.h", headerPath, bfs::copy_options::overwrite_existing);
        bfs::copy("/vobs/ui/lsp/unit_test/test_prog/library.cpp", sourcePath, bfs::copy_options::overwrite_existing);
        bfs::create_directories(CDBPath);
        std::ofstream commands((CDBPath / "compile_commands.json").string(), std::ios::trunc);
        commands << R"([{ "arguments": [ "/usr/bin/g++", "-c", "library.cpp" ],  "file": "library.cpp", "directory": )";
        commands << copyToPath;
        commands << R"( }])" << std::endl;
    }
    sync();

    {
        auto debugCallback = [](Protocol::DebugMessageType type, boost::string_view const& payload) {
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
        };

        auto args = getDefaultArgs();
        args.push_back("--compile-commands-dir");
        args.push_back(CDBPath.string());
        Protocol protocol {args, debugCallback};

        {
            std::promise<void>                   initializedPromise {};
            std::future<void>                    initializedFuture = initializedPromise.get_future();
            RequestWithParams<InitializeRequest> data {};
            data.params.rootUri   = rootURI;
            data.params.processId = getpid();
            data.results          = [&initializedPromise](Optional<InitializeRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors) {
                std::cout << "Got initialized response\n";
                if (data)
                    Debug(*data);
                if (errors)
                    Debug(*errors);
                initializedPromise.set_value();
            };
            protocol.Request(std::move(data));
            initializedFuture.wait();
        }
        {
            Notification<InitializedNotification> data {};
            protocol.Notify(std::move(data));
        }
        {
            NotificationWithParams<DidOpenTextDocumentNotification> data {};
            data.params.textDocument.uri        = headerURI;
            data.params.textDocument.languageId = "cpp";
            data.params.textDocument.version    = 0;
            data.params.textDocument.text       = readFile(headerPath);

            protocol.Notify(std::move(data));
        }

        {
            using result_type = Optional<TextDocumentSymbolInfo::Result>;
            using error_type  = Optional<ResponseErrorLiteral>;
            using type        = std::pair<result_type, error_type>;

            RequestWithParams<TextDocumentSymbolInfo> data {};
            data.params.textDocument.uri   = headerURI;
            data.params.position.line      = 10;
            data.params.position.character = 20;

            std::promise<type> promise {};
            std::future<type>  future = promise.get_future();

            bool ready   = false;
            data.results = [&promise, &ready](result_type&& data, error_type&& errors) {
                if (!errors)
                    ready = true;
                type result {std::move(data), std::move(errors)};
                promise.set_value(std::move(result));
            };

            protocol.Request(std::move(data));
            future.wait();
            auto result = future.get();
            BOOST_REQUIRE(result.first);
            BOOST_REQUIRE(!result.second);
            Debug(*result.first);
        }

        for (size_t line = 12; line < 16; ++line)
        {
            using result_type = Optional<TextDocumentSymbolInfo::Result>;
            using error_type  = Optional<ResponseErrorLiteral>;
            using type        = std::pair<result_type, error_type>;

            RequestWithParams<TextDocumentSymbolInfo> data {};
            data.params.textDocument.uri   = headerURI;
            data.params.position.line      = line;
            data.params.position.character = 27;

            std::promise<type> promise {};
            std::future<type>  future = promise.get_future();

            bool ready   = false;
            data.results = [&promise, &ready](result_type&& data, error_type&& errors) {
                if (!errors)
                    ready = true;
                type result {std::move(data), std::move(errors)};
                promise.set_value(std::move(result));
            };

            protocol.Request(std::move(data));
            future.wait();

            auto result = future.get();
            BOOST_REQUIRE(result.first);
            BOOST_REQUIRE(!result.second);
            Debug(*result.first);
        }

        // {
        //     NotificationWithParams<DidOpenTextDocumentNotification> data {};
        //     data.params.textDocument.uri        = "file:///vobs/ui/lsp/unit_test/test_prog/library.cpp";
        //     data.params.textDocument.languageId = "cpp";
        //     data.params.textDocument.version    = 0;
        //     data.params.textDocument.text       = readFile("/vobs/ui/lsp/unit_test/test_prog/library.cpp");

        //     protocol.Notify(std::move(data));
        // }
        bool ready = false;
        for (size_t it = 0; !ready && it < 20; ++it)
        {
            sleep(1);
            using result_type = Optional<DefinitionRequest::Result>;
            using error_type  = Optional<ResponseErrorLiteral>;
            using type        = std::pair<result_type, error_type>;

            std::promise<type> promise {};
            std::future<type>  future = promise.get_future();

            RequestWithParams<DefinitionRequest> data {};
            data.params.textDocument.uri   = headerURI;
            data.params.position.line      = 3;
            data.params.position.character = 5;

            data.results = [&promise, &ready](result_type&& data, error_type&& errors) {
                if (!errors)
                    ready = true;
                type result {std::move(data), std::move(errors)};
                promise.set_value(std::move(result));
            };

            protocol.Request(std::move(data));
            future.wait();
            auto result = future.get();
            if (result.second)
            {
                Debug(*result.second);
                continue;
            }

            BOOST_REQUIRE(result.first);
            Debug(*result.first);

            {
                auto& defData   = *result.first;
                auto& def       = boost::get<Definition>(defData);
                auto& locations = boost::get<std::vector<Location>>(def);

                if (locations.size() != 1 || locations[0].uri != sourceURI)
                {
                    ready = false;
                    continue;
                }

                BOOST_REQUIRE(locations.size() == 1);
                BOOST_REQUIRE(locations[0].uri == sourceURI);
                BOOST_REQUIRE(locations[0].range.start.line == 2);
                BOOST_REQUIRE(locations[0].range.start.character == 4);
                BOOST_REQUIRE(locations[0].range.end.line == 2);
                BOOST_REQUIRE(locations[0].range.end.character == 11);
            }
        }
        BOOST_REQUIRE(ready);
    }

    // If everything passes, cleanup after ourselves:
    boost::system::error_code ec;
    bfs::remove_all(testFilesPath, ec);
}


BOOST_AUTO_TEST_SUITE_END()
