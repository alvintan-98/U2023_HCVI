#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
#include <iostream>
#include <sstream>

#include "TestCommon.h"
using namespace stgcore::unit_test_utils;

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include "fileapi/ExportFiles.h"

BOOST_FIXTURE_TEST_SUITE(ExportPackageTest, CleanupPreviousTests)

BOOST_AUTO_TEST_CASE(Basic)
{
    using namespace stgcore::FileAPI;
    bfs::path from = "../BinChecker";
    bfs::path to   = "testFilesDir/package_out_1";

    Files pkg {};
    pkg.basePath = from.string();
    pkg.files    = std::vector<Files::File> {
        {
            .relativeToBasePath = "Program"
        },
        {
            .relativeToBasePath = "Program/BinChecker.una",
            .key                = stgcore::Encryption::StreamKey::Program,
            .flags              = Flags::Encrypt
        }   ,                        // Encrypt the una
        {
            .relativeToBasePath = "Makefile",
            .key                = stgcore::Encryption::StreamKey::Program,
        },                   // Copy something at the top level
        {
            .relativeToBasePath = "Program/README",
            .key                = stgcore::Encryption::StreamKey::UserData,
        },             // Normal file
        {
            .relativeToBasePath = "Program/enVisionCoords.def",
            .key                = stgcore::Encryption::StreamKey::Program,
        }, // Unencrypted unison file
        {
            .relativeToBasePath = "Libraries/AppsLib/BinChecker.cpp",
            .key                = stgcore::Encryption::StreamKey::CPPSource,
            .flags              = Flags::Encrypt
        }
    }; // Encrypt the source

    std::stringstream          strm;
    stgcore::FileAPI::Progress progress;
    ExportFiles(pkg, to.string(), strm, &progress);

    // Verify we got everything

    for (auto& file : pkg.files)
    {
        bfs::path fromFile = from / file.relativeToBasePath;
        bfs::path toFile   = to / file.relativeToBasePath;
        BOOST_TEST(bfs::exists(fromFile));
        BOOST_TEST(bfs::exists(toFile));

        if (bfs::is_directory(fromFile))
            BOOST_TEST(bfs::is_directory(toFile));
        else
            // If the file was encrypted, it won't match the from file - not encrypting in this branch
            BOOST_TEST(compareFiles(fromFile.string(), toFile.string()));

        bfs::perms fromPerms = bfs::status(fromFile).permissions();
        bfs::perms toPerms   = bfs::status(toFile).permissions();
        BOOST_TEST(fromPerms == toPerms);
    }

    // split stream to lines
    std::vector<std::string> lines;
    std::string              line;
    while (std::getline(strm, line, '\n'))
    {
        if (line.find("Copying ") == 0)
            lines.push_back(line);
    }

    // verify transcript
    int idx = 0;
    for (auto& file : pkg.files)
    {
        if (file.relativeToBasePath == "Program")
            continue;

        bfs::path fromFile = bfs::weakly_canonical(from / file.relativeToBasePath);
        bfs::path toFile   = bfs::weakly_canonical(to / file.relativeToBasePath);
        line               = "Copying " + fromFile.string() + "  to " + toFile.string();
        if (TestFlag(file.flags, Flags::Encrypt))
            line += " (Encrypt)";
        BOOST_TEST(line == lines[idx++]);
    }

    // Test exceptions below
    BOOST_REQUIRE_EXCEPTION(
        CheckToPath(to),
        std::runtime_error,
        expectThrow("Expected an empty directory: testFilesDir/package_out_1"));

    BOOST_REQUIRE_EXCEPTION(
        CheckToPath(to / "Program/BinChecker.una"),
        std::runtime_error,
        expectThrow("Expected a directory: testFilesDir/package_out_1/Program/BinChecker.una"));

    bfs::path to2 = "testFilesDir/package_out_2";
    bfs::create_directories(to2);
    bfs::perms oldPerms = bfs::status(to2).permissions();
    bfs::permissions(to2, bfs::perms::owner_read);

    BOOST_REQUIRE_EXCEPTION(
        CheckToPath(to2),
        std::runtime_error,
        expectThrow("Directory permissions do not allow writing: testFilesDir/package_out_2"));

    BOOST_REQUIRE_EXCEPTION(
        CheckToPath(to2 / "cannot_create"),
        std::runtime_error,
        expectThrow("Failed to create directory: testFilesDir/package_out_2/cannot_create"));

    // Test ExportFiles exceptions from CheckToPath - just 1 to ensure it's called, others covered above
    std::ostringstream estrm;
    const char*        expected = "Expected an empty directory: testFilesDir/package_out_1";
    BOOST_REQUIRE_EXCEPTION(
        ExportFiles(pkg, to.string(), estrm),
        std::runtime_error,
        expectThrow(expected));
    BOOST_TEST(estrm.str().find(expected) != std::string::npos); // message in the transcript

    bfs::permissions(to2, oldPerms);

    bfs::path from2 = to;
    Files     pkg2  = pkg;
    pkg2.basePath   = from2.string();

    bfs::path  fileToChangePerms1 = from2 / "Program/BinChecker.una";
    bfs::path  fileToChangePerms2 = from2 / "Program/README";
    bfs::perms oldPerms1          = bfs::status(fileToChangePerms1).permissions();
    bfs::perms oldPerms2          = bfs::status(fileToChangePerms2).permissions();
    bfs::permissions(fileToChangePerms1, bfs::perms::owner_exe);
    bfs::permissions(fileToChangePerms2, bfs::perms::owner_exe);

    BOOST_REQUIRE_EXCEPTION(
        ExportFiles(pkg2, to2.string()),
        std::runtime_error,
        expectThrow("File permissions do not allow read: testFilesDir/package_out_1/Program/BinChecker.una, testFilesDir/package_out_1/Program/README"));

    bfs::permissions(fileToChangePerms1, oldPerms1);
    bfs::permissions(fileToChangePerms2, oldPerms2);

    // If everything passes, cleanup after ourselves:
    boost::system::error_code ec;
    bfs::remove_all("testFilesDir", ec);
}


BOOST_AUTO_TEST_SUITE_END()
