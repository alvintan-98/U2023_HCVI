#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include "TestCommon.h"
using namespace stgcore::unit_test_utils;

#include "fileapi/FileStream.h"

namespace {
    char ipsum[] = R"(Lorem ipsum dolor sit amet, at nulla metus. Nec in ac dui a sollicitudin. Fusce porta a phasellus amet pharetra massa, non ligula elit, dolor urna, magna ligula mauris erat nunc vestibulum. Etiam suscipit metus leo in magna egestas, pellentesque malesuada quam blandit tempor diam. Ultrices libero luctus sapien elementum.

Nullam ut suspendisse sit elit, nulla morbi vivamus laoreet, adipiscing tellus lectus mauris donec, donec pede urna ac ultrices arcu dis. Sed lectus, nibh lobortis orci tellus sem orci aliquam, lacus aliqua, ut phasellus porta. Inceptos mollis amet, etiam non pellentesque eleifend interdum ullamcorper sed, suspendisse libero non, orci elementum mattis eu pharetra. Donec vivamus imperdiet, orci sollicitudin integer perspiciatis sapien mauris, tempor pretium nam, sapien parturient aliquam, maecenas ipsum imperdiet et purus tortor. Cubilia nibh lacus nec fusce, dui urna ac. Tristique ipsum vestibulum, magna ut, enim libero quam, et sodales. Quis non sagittis et, pulvinar sit, rutrum praesent vivamus fermentum maecenas ut, pellentesque vestibulum ac gravida pellentesque pulvinar, aut augue mattis tincidunt in. Dui nunc felis facilisi in sociis, fermentum condimentum eros maecenas metus. Mauris sed egestas a, ligula dui integer id orci, erat tincidunt, non suspendisse sollicitudin non mattis dictum fermentum, eget wisi wisi id.

Turpis elementum odit duis facilisis, donec reiciendis neque pellentesque in, mauris aliquet, vel ac ligula. Nam fusce mattis, est cursus dui, amet integer sapien donec a nulla proin, leo in amet imperdiet arcu. Purus dolor lacus amet integer est aliquam, risus pellentesque natoque eu, penatibus taciti et, velit mi nibh. Suspendisse duis in duis sodales quis, tortor est interdum nunc. Sed quam sed mauris malesuada commodo, eleifend qui quis in praesent tortor accumsan, non molestie wisi in lorem rhoncus id. Mi vel non ut ac eros ante.

Nulla feugiat amet odio sit ut sem, non mollis parturient dolor, consequat sit. Sapien magnis vestibulum nesciunt vel a. Justo quis, et in ipsum, at convallis, erat nibh suspendisse dignissim, id duis elit convallis porta neque. Sit aliquam facilisis pede wisi, ac cum nec turpis. Habitant massa suscipit integer lobortis.)";
}


BOOST_FIXTURE_TEST_SUITE(FileStreamTest, CleanupPreviousTests)

BOOST_AUTO_TEST_CASE(Basic)
{
    std::string ipsumStr(ipsum, sizeof(ipsum));
    using namespace stgcore::FileAPI;
    // Write unencrypted file
    {
        std::ofstream strm("testFilesDir/file1.txt", std::ios_base::out | std::ios_base::trunc | std::ios_base::binary);
        strm << ipsumStr;
    }
    // Read unencrypted file
    {
        auto        strmPtr = IFileStream("testFilesDir/file1.txt");
        auto&       strm    = *strmPtr;
        std::string tmp;
        strm >> tmp;
        BOOST_TEST_REQUIRE(tmp == "Lorem");
        strm >> tmp;
        BOOST_TEST_REQUIRE(tmp == "ipsum");
    }

    // Write encrypted file
    {
        auto  strmPtr = OFileStream("testFilesDir/file2.txt");
        auto& strm    = *strmPtr;
        strm << ipsumStr;
    }
    // Read encrypted file
    {
        auto              strmPtr = IFileStream("testFilesDir/file2.txt");
        auto&             strm    = *strmPtr;
        std::stringstream sstrm;
        sstrm << strm.rdbuf();
        BOOST_TEST_REQUIRE(sstrm.str() == ipsumStr);
    }
    // not encrypting in this branch
    BOOST_TEST_REQUIRE(compareFiles("testFilesDir/file1.txt", "testFilesDir/file2.txt"));

    // Test rdbuf
    {
        auto          strmPtr = IFileStream("testFilesDir/file2.txt");
        std::ofstream strm("testFilesDir/file3.txt", std::ios_base::out | std::ios_base::trunc | std::ios_base::binary);
        strm << strmPtr->rdbuf();
    }
    BOOST_TEST_REQUIRE(compareFiles("testFilesDir/file1.txt", "testFilesDir/file3.txt"));

    // Test WholeFile APIs
    {
        BOOST_TEST_REQUIRE(ReadWholeFile("testFilesDir/file1.txt") == ipsumStr);
        BOOST_TEST_REQUIRE(ReadWholeFile("testFilesDir/file2.txt") == ipsumStr);

        std::string newStr = ipsumStr + " new string";

        WriteWholeFile("testFilesDir/file4.txt", ipsumStr);
        BOOST_TEST_REQUIRE(ReadWholeFile("testFilesDir/file4.txt") == ipsumStr);
        // not encrypting in this branch
        BOOST_TEST_REQUIRE(compareFiles("testFilesDir/file1.txt", "testFilesDir/file4.txt"));

        WriteWholeFile("testFilesDir/file5.txt", newStr);
        BOOST_TEST_REQUIRE(ReadWholeFile("testFilesDir/file5.txt") == newStr);

        WriteWholeFile("testFilesDir/file6.txt", newStr);
        BOOST_TEST_REQUIRE(ReadWholeFile("testFilesDir/file6.txt") == newStr);

        // not encrypting in this branch
        BOOST_TEST_REQUIRE(compareFiles("testFilesDir/file5.txt", "testFilesDir/file6.txt"));
    }

    // negative tests
    BOOST_REQUIRE_EXCEPTION(ReadWholeFile("dummy"),
                            std::runtime_error,
                            expectThrow("Failed to open file: dummy"));
    bfs::perms save = bfs::status("testFilesDir").permissions();
    bfs::permissions("testFilesDir", bfs::remove_perms | bfs::owner_write | bfs::group_write);
    BOOST_REQUIRE_EXCEPTION(WriteWholeFile("testFilesDir/dummy", "contents"),
                            std::runtime_error,
                            expectThrow("Failed to create file: testFilesDir/dummy"));
    bfs::permissions("testFilesDir", save);

    // If everything passes, cleanup after ourselves:
    boost::system::error_code ec;
    bfs::remove_all("testFilesDir", ec);
}

BOOST_AUTO_TEST_SUITE_END()
