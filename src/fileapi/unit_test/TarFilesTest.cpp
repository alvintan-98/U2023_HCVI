#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
#include <iostream>
#include <sstream>
#include "encryption/IsEncryptedFile.h"

#include "TestCommon.h"
using namespace stgcore::unit_test_utils;

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include "fileapi/CopyFile.h"
#include "fileapi/TarFiles.h"

std::string DiffFile(const std::string& a, const std::string& b)
{
    std::string           command("/bin/diff " + a + " " + b);
    std::array<char, 128> buffer;
    std::string           result;

    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe)
        throw std::runtime_error("Could not execute " + command);
    while (fgets(buffer.data(), 128, pipe) != NULL)
    {
        result += buffer.data();
    }
    int status = pclose(pipe);
    if (status)
        result += "FAILED: diff command returned fail status. " + command + "\n";

    return result;
}


BOOST_FIXTURE_TEST_SUITE(TarFileTest, CleanupPreviousTests)

BOOST_AUTO_TEST_CASE(Basic)
{
    using namespace stgcore::FileAPI;
    std::string baseDirectory = "testFilesDir/";                           // base directory in the x86 build architecture
    std::string tarCommand    = "";                                        // tar command
    std::string rmBinCommand  = "rm -fr " + baseDirectory + "BinChecker/"; // rm system command string for after tar'ing a file
    bfs::path   from          = "../BinChecker";                           // /vobs/src/fileapi/BinChecker

    Files pkg {};
    pkg.basePath = from.string();
    pkg.files    = std::vector<Files::File> {
        {.relativeToBasePath = "Program"},
        {
            .relativeToBasePath = "Program/BinChecker.una",
            .key = stgcore::Encryption::StreamKey::Program,
            .flags = stgcore::FileAPI::Flags::Encrypt
        },
        {.relativeToBasePath = "Makefile"},
        {.relativeToBasePath = "Program/README"},
        {.relativeToBasePath = "Program/enVisionCoords.def"},
        {.relativeToBasePath = "Libraries/AppsLib/BinChecker.cpp"}};

    stgcore::FileAPI::Progress progress;

    // the process all across this test are the same steps
    // set path
    // call TarFiles that creats the archive file
    // verify that archive file exists
    // create and execute the tar command. Set error messages ("2> /dev/null") to empty directory to stop messages
    // (cont'd) from causing unit test to fail
    // verify a file exists in the newly tar'd directory
    // call rmBinCommand twice.  Once for the files and another for the directories that were not removed.

    bfs::path to = baseDirectory + "gzipTest.tar.gz";
    TarFiles(pkg, to.string(), TarCompressionType::GZip);
    BOOST_TEST(bfs::exists(to));
    tarCommand = "tar xzf " + to.string() + " -C " + baseDirectory + ". 2> /dev/null";
    system(tarCommand.c_str());
    BOOST_TEST(bfs::exists(baseDirectory + "BinChecker/Program/BinChecker.una"));
    system(rmBinCommand.c_str());
    system(rmBinCommand.c_str());

    to = baseDirectory + "tgzTest.tgz";
    TarFiles(pkg, to.string(), TarCompressionType::GZip);
    BOOST_TEST(bfs::exists(to));
    tarCommand = "tar xzf " + to.string() + " -C " + baseDirectory + ". 2> /dev/null";
    system(tarCommand.c_str());
    BOOST_TEST(bfs::exists(baseDirectory + "BinChecker/Makefile"));
    system(rmBinCommand.c_str());
    system(rmBinCommand.c_str());

    to = baseDirectory + "tbzTest.tbz";
    TarFiles(pkg, to.string(), TarCompressionType::BZip2);
    BOOST_TEST(bfs::exists(to));
    tarCommand = "tar xjf " + to.string() + " -C " + baseDirectory + ". 2> /dev/null";
    system(tarCommand.c_str());
    BOOST_TEST(bfs::exists(baseDirectory + "BinChecker/Program/README"));
    system(rmBinCommand.c_str());
    system(rmBinCommand.c_str());

    to = baseDirectory + "tarbz2Test.tar.bz2";
    TarFiles(pkg, to.string(), TarCompressionType::BZip2);
    BOOST_TEST(bfs::exists(to));
    tarCommand = "tar xjf " + to.string() + " -C " + baseDirectory + ". 2> /dev/null";
    system(tarCommand.c_str());
    BOOST_TEST(bfs::exists(baseDirectory + "BinChecker/Program/enVisionCoords.def"));
    system(rmBinCommand.c_str());
    system(rmBinCommand.c_str());

    to = baseDirectory + "txzTest.txz";
    TarFiles(pkg, to.string(), TarCompressionType::XZ);
    BOOST_TEST(bfs::exists(to));
    tarCommand = "tar xJf " + to.string() + " -C " + baseDirectory + ". 2> /dev/null";
    system(tarCommand.c_str());
    BOOST_TEST(bfs::exists(baseDirectory + "BinChecker/Libraries/AppsLib/BinChecker.cpp"));
    system(rmBinCommand.c_str());
    system(rmBinCommand.c_str());

    to = baseDirectory + "tarxzTest.tar.xz";
    std::ostringstream strm;
    TarFiles(pkg, to.string(), TarCompressionType::XZ, strm, &progress);
    BOOST_TEST(bfs::exists(to));
    tarCommand = "tar xJf " + to.string() + " -C " + baseDirectory + ". 2> /dev/null";
    system(tarCommand.c_str());
    BOOST_TEST(bfs::exists(baseDirectory + "BinChecker/Program"));
    system(rmBinCommand.c_str());
    system(rmBinCommand.c_str());

    BOOST_CHECK(strm.str().find("Compressing from ../BinChecker to testFilesDir/tarxzTest.tar.xz") != std::string::npos);

    // Test FileCompressionType function
    BOOST_CHECK(FileCompressionType("testing.tbz") == TarCompressionType::BZip2);
    BOOST_CHECK(FileCompressionType("testing.tar.bz2") == TarCompressionType::BZip2);
    BOOST_CHECK(FileCompressionType("testing.tgz") == TarCompressionType::GZip);
    BOOST_CHECK(FileCompressionType("testing.tar.gz") == TarCompressionType::GZip);
    BOOST_CHECK(FileCompressionType("testing.txz") == TarCompressionType::XZ);
    BOOST_CHECK(FileCompressionType("testing.tar.xz") == TarCompressionType::XZ);
    BOOST_CHECK(FileCompressionType("testing.defaults.to.GZip", &progress) == TarCompressionType::GZip);

    // test error handling
    Files pkgFail {};
    pkgFail.basePath = from.string();
    pkgFail.files    = std::vector<Files::File> {
        {.relativeToBasePath = "Program/NonExistentFile.txt"}};

    to = baseDirectory + "fail.tar.xz";
    BOOST_REQUIRE_EXCEPTION(
        // TarFiles(pkgFail, to.string(), TarCompressionType::XZ),
        TarFiles(pkgFail, to.string(), strm, &progress),
        std::runtime_error,
        expectThrow("Failed to find file: ../BinChecker/Program/NonExistentFile.txt"));

    bfs::perms save = bfs::status(baseDirectory).permissions();
    bfs::permissions(baseDirectory, bfs::remove_perms | bfs::owner_exe | bfs::group_exe);
    std::string expect = std::string("Failed to open tar file: ") + to.string();
    BOOST_REQUIRE_EXCEPTION(
        TarFiles(pkg, to.string(), TarCompressionType::XZ),
        std::runtime_error,
        expectThrow(expect.c_str()));
    bfs::permissions(baseDirectory, save);
}

BOOST_AUTO_TEST_SUITE_END()
