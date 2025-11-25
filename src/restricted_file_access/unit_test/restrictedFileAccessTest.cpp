#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE FILEACCESS Test
#include <fstream>

#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include "restricted_file_access/Server.h"
#include "restricted_file_access/Fuse.h"
#include "fileapi/FileStream.h"
#include "encryption/EncryptionInterface.h"

using namespace std;
namespace bfs = boost::filesystem;

namespace {
    char ipsum[] = R"(Lorem ipsum dolor sit amet, at nulla metus. Nec in ac dui a sollicitudin. Fusce porta a phasellus amet pharetra massa, non ligula elit, dolor urna, magna ligula mauris erat nunc vestibulum. Etiam suscipit metus leo in magna egestas, pellentesque malesuada quam blandit tempor diam. Ultrices libero luctus sapien elementum.

Nullam ut suspendisse sit elit, nulla morbi vivamus laoreet, adipiscing tellus lectus mauris donec, donec pede urna ac ultrices arcu dis. Sed lectus, nibh lobortis orci tellus sem orci aliquam, lacus aliqua, ut phasellus porta. Inceptos mollis amet, etiam non pellentesque eleifend interdum ullamcorper sed, suspendisse libero non, orci elementum mattis eu pharetra. Donec vivamus imperdiet, orci sollicitudin integer perspiciatis sapien mauris, tempor pretium nam, sapien parturient aliquam, maecenas ipsum imperdiet et purus tortor. Cubilia nibh lacus nec fusce, dui urna ac. Tristique ipsum vestibulum, magna ut, enim libero quam, et sodales. Quis non sagittis et, pulvinar sit, rutrum praesent vivamus fermentum maecenas ut, pellentesque vestibulum ac gravida pellentesque pulvinar, aut augue mattis tincidunt in. Dui nunc felis facilisi in sociis, fermentum condimentum eros maecenas metus. Mauris sed egestas a, ligula dui integer id orci, erat tincidunt, non suspendisse sollicitudin non mattis dictum fermentum, eget wisi wisi id.

Turpis elementum odit duis facilisis, donec reiciendis neque pellentesque in, mauris aliquet, vel ac ligula. Nam fusce mattis, est cursus dui, amet integer sapien donec a nulla proin, leo in amet imperdiet arcu. Purus dolor lacus amet integer est aliquam, risus pellentesque natoque eu, penatibus taciti et, velit mi nibh. Suspendisse duis in duis sodales quis, tortor est interdum nunc. Sed quam sed mauris malesuada commodo, eleifend qui quis in praesent tortor accumsan, non molestie wisi in lorem rhoncus id. Mi vel non ut ac eros ante.

Nulla feugiat amet odio sit ut sem, non mollis parturient dolor, consequat sit. Sapien magnis vestibulum nesciunt vel a. Justo quis, et in ipsum, at convallis, erat nibh suspendisse dignissim, id duis elit convallis porta neque. Sit aliquam facilisis pede wisi, ac cum nec turpis. Habitant massa suscipit integer lobortis.)";

    // Returns a lambda for the BOOST_*_EXCEPTION predicate
    // to compare the exception string and add context in case it fails
    inline auto expectThrow(const char* str)
    {
        return [str](std::exception const& ex) {
            BOOST_TEST_INFO(std::string("Actual: \"") + ex.what() + '"');
            return std::string(ex.what()) == str;
        };
    }
    std::string ipsumStr(ipsum, sizeof(ipsum));
}

BOOST_AUTO_TEST_CASE(FuseMountTest)
{
    // uncomment to enable tracelog, but clearcase will be unhappy
    // {
    //     auto logsDir = bfs::current_path() / "logs";
    //     bfs::remove_all(logsDir);
    //     setenv("LTXC_TRACELOG_DIR", logsDir.c_str(), 1);
    //     setenv("LTXC_TRACELOG", "STGCORE_FUSE", 1);
    //     setenv("STGCORE_FUSE_DEBUG", "1", 1);
    // }

    pid_t runningPid = getpid();
    bfs::create_directory("testFilesDir");

    using namespace stgcore::FileAPI;

    // TODO: Test this stuff from the PROT build
    // stgcore::Encryption::StartServer();
    // stgcore::Encryption::AllowPid(runningPid);

    {
        // pre-create the files
        std::ofstream("testFilesDir/file1.txt");
        std::ofstream("testFilesDir/file2.txt");
    }

    stgcore::RestrictedFileAccessServer::AddFile("testFilesDir/file1.txt");
    stgcore::RestrictedFileAccessServer::AddFile("testFilesDir/file2.txt");

    stgcore::RestrictedFileAccessServer::StartServer();
    stgcore::RestrictedFileAccessFuse::Mount("mountPath");

    // Write unencrypted file
    {
        auto  strmPtr = OFileStream("testFilesDir/file1.txt");
        auto& strm    = *strmPtr;
        strm << ipsumStr;
        strm.flush();
    }

    BOOST_TEST(bfs::is_regular_file("testFilesDir/file1.txt"));
    BOOST_TEST(bfs::is_regular_file("testFilesDir/file2.txt"));
    BOOST_TEST(bfs::is_regular_file("mountPath/file1.txt"));
    BOOST_TEST(bfs::is_regular_file("mountPath/file2.txt"));

    // read from mounted path and verify
    {
        std::ifstream     stream("mountPath/file1.txt");
        std::stringstream sstrm;
        sstrm << stream.rdbuf();
        BOOST_TEST_INFO("mountPath/file1.txt");
        BOOST_TEST_REQUIRE(sstrm.str() == ipsumStr);
    }

    // Write encrypted file
    {
        auto  strmPtr = OFileStream("testFilesDir/file2.txt");
        auto& strm    = *strmPtr;
        strm << ipsumStr;
    }

    // read from mount path and verify
    {
        // read from ifstream and verify information
        std::ifstream     stream("mountPath/file2.txt");
        std::stringstream sstrm;
        sstrm << stream.rdbuf();
        BOOST_TEST_INFO("mountPath/file2.txt");
        BOOST_TEST_REQUIRE(sstrm.str() == ipsumStr);
    }

    // If file doesn't exist, it shouldn't open
    {
        std::ifstream stream("mountPath/file3.txt");
        BOOST_TEST_INFO("mountPath/file3.txt");
        BOOST_TEST_REQUIRE(stream.is_open() == false);
    }
    // TODO: Test this stuff from the PROT build

    //     stgcore::Encryption::DisallowPid(runningPid);

    //     // verify that disallowing pid doesn't return data
    //     {
    //         // verify original file exists before accessing in mounted path
    //         BOOST_TEST_REQUIRE(!bfs::exists("mountPath/file1.txt"));
    //         std::ifstream stream("mountPath/file1.txt");
    //         // should mimick as if file doesn't exists since pid is no longer allowed to access the file
    //         BOOST_TEST_REQUIRE(stream.is_open() == false);
    //     }
    //     stgcore::Encryption::AllowPid(runningPid);

    // Allow all pids.  Should behave normally
    {
        // read directly from file location and verify data
        auto  strmPtr = IFileStream("testFilesDir/file1.txt");
        auto& strm    = *strmPtr;

        std::stringstream sstrm;
        sstrm << strm.rdbuf();
        BOOST_TEST_INFO("testFilesDir/file1.txt");
        BOOST_TEST_REQUIRE(sstrm.str() == ipsumStr);
    }

    stgcore::RestrictedFileAccessServer::Remove("testFilesDir/file2.txt");

    {
        // verify original file exists before accessing in mounted path
        BOOST_TEST_REQUIRE(!bfs::exists("mountPath/file2.txt"));
        std::ifstream stream("mountPath/file2.txt");
        // should mimick as if file doesn't exists since pid is no longer allowed to access the file
        BOOST_TEST_REQUIRE(stream.is_open() == false);
    }
    // TODO: Test this stuff from the PROT build
    //     stgcore::Encryption::DisallowPid(runningPid);

    //     // verify that disallowing all pids doesn't return data
    //     {
    //         // verify original file exists before accessing in mounted path
    //         BOOST_TEST_REQUIRE(!bfs::exists("mountPath/file1.txt"));
    //         std::ifstream stream("mountPath/file1.txt");
    //         // should mimick as if file doesn't exists since pid is no longer allowed to access the file
    //         BOOST_TEST_REQUIRE(stream.is_open() == false);
    //     }

    //     stgcore::Encryption::AllowPid(runningPid);
    // Allow all pids.  Should behave normally
    {
        auto  strmPtr = IFileStream("mountPath/file1.txt");
        auto& strm    = *strmPtr;

        std::stringstream sstrm;
        sstrm << strm.rdbuf();
        BOOST_TEST_REQUIRE(sstrm.str() == ipsumStr);
    }
}
BOOST_AUTO_TEST_CASE(FuseMountBuildTest)
{
    // Test /build path
    bfs::path cwd       = bfs::current_path();
    bfs::path buildPath = "mountPath/build" / cwd;
    bfs::path testPath  = buildPath / "testFilesDir2";

    // Not seeing mkdir in the fuse debug for some reason, but it gets created properly
    bfs::create_directory(testPath);
    BOOST_TEST_REQUIRE(bfs::exists(testPath));
    BOOST_TEST_REQUIRE(bfs::exists(cwd / "testFilesDir2"));
    // Test open / write / release
    {
        ofstream strm((testPath / "file1.txt").native());
        BOOST_TEST(strm.good());
        BOOST_TEST(strm.is_open());
        strm << ipsumStr;
        strm.close();
        BOOST_TEST(!strm.is_open());
    }

    // Test open / read / release
    {
        ifstream strm((testPath / "file1.txt").native());
        BOOST_TEST(strm.good());
        BOOST_TEST(strm.is_open());
        std::stringstream sstrm;
        sstrm << strm.rdbuf();
        BOOST_TEST_REQUIRE(sstrm.str() == ipsumStr);
        strm.close();
        BOOST_TEST(!strm.is_open());
    }
    // Test mknod
    system(("touch " + (testPath / "file2.txt").native()).c_str());
}
BOOST_AUTO_TEST_CASE(FuseRuntimeError)
{
    BOOST_REQUIRE_EXCEPTION(
        stgcore::RestrictedFileAccessFuse::Mount(""),
        std::runtime_error,
        expectThrow("Cannot attempt Fuse mount with empty string"));
}