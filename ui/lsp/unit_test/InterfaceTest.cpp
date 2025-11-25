#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "TestCommon.h"
using namespace stgcore::unit_test_utils;

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include "lsp/LSPInterface.h"

#include <valgrind/valgrind.h>

#include <unistd.h>

#include <iostream>
#include <fstream>
#include <future>
#include <atomic>

static std::string readFile(bfs::path const& file)
{
    std::ifstream strm(file.string());
    return std::string((std::istreambuf_iterator<char>(strm)),
                       std::istreambuf_iterator<char>());
}

const std::string src1 = R"(#include "library.h"

int myfunc1()
{
    std::string str = "Hello, world";
    return 0;
}

namespace MyNamespace
{
    void MyClass::MyStruct::method(int32_t x)
    {
        // line 13
    }
    void MyClass::MyStruct::method(std::string const & str, double y)
    {
        
    }
}

)";


const std::string src2 = R"(#include "library.h"

int myfunc1()
{
    std::string str = "Hello, world";
    return 0;
}

namespace MyNamespace
{
    void MyClass::MyStruct::method(int32_t x)
    {
        method("test", ); // line 13
    }
    void MyClass::MyStruct::method(std::string const & str, double y)
    {

    }
}

)";


const std::string src3 = R"(#include "library.h"

int myfunc1()
{
    std::string str = "Hello, world";
    return 0;
}

namespace MyNamespace
{
    void MyClass::MyStruct::method(int32_t x)
    {
        method("test", x); // line 13
    }
    void MyClass::MyStruct::method(std::string const & str, double y)
    {

    }
}

)";

BOOST_FIXTURE_TEST_SUITE(InterfaceTest, CleanupPreviousTests)

// This test stresses the ASIO jsonrpc interface and can help find bugs in the ASIO implementation
BOOST_AUTO_TEST_CASE(Stress)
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

    std::string sourceStr = sourcePath.string();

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

    LSPInterface lspi;
    lspi.SetInitializeOptions(rootURIPath.string(), CDBPath.string(), {});
    lspi.Start();

    while (!lspi.IsInitialized())
        sleep(1);

    lspi.OpenTextDocumentNotification(sourceStr, readFile(sourcePath));

    {
        std::promise<std::string> promise {};

        lspi.HoverRequest(sourceStr, 10, 32, [&promise](std::string const& str) {
            promise.set_value(str);
        });
        auto result = promise.get_future().get();
        BOOST_TEST(!result.empty());
    }

    int                 version = 1;
    std::atomic<size_t> respondedCount {0};

    auto doSig = [&](int line, int col, std::string const& src, bool wait, int iter) {
        std::promise<bool> promise {};
        lspi.ChangeTextDocumentNotification(sourceStr, version++, src);

        lspi.SignatureHelpRequest(sourcePath.string(), line, col, [&promise, wait, iter, &respondedCount](const std::vector<LSPSignatureItem>& vec, int activeSig, int activeParam) {
            if (wait)
                promise.set_value(true);

            ++respondedCount;
        });
        if (!wait)
            return;
        auto result = promise.get_future().get();
        BOOST_TEST(result);
    };

    auto   total = RUNNING_ON_VALGRIND ? 10 : 100;
    size_t count = 0;
    for (size_t it = 0; it < total; ++it)
    {
        doSig(12, 22, src2, false, ++count);
        doSig(12, 24, src3, false, ++count);
        doSig(12, 15, src2, false, ++count);
    }

    doSig(12, 22, src2, true, ++count);
    doSig(12, 24, src3, true, ++count);
    doSig(12, 15, src2, true, ++count);

    // Give clangd 30 seconds to complete before failing
    for (size_t it = 0; it < 30 && count != respondedCount; ++it)
    {
        sleep(1);
    }
    BOOST_TEST(count == respondedCount);

    lspi.Stop();

    // If everything passes, cleanup after ourselves:
    boost::system::error_code ec;
    bfs::remove_all(testFilesPath, ec);
}


BOOST_AUTO_TEST_SUITE_END()
