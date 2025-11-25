#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <fstream>
#include <iostream>
#include <algorithm>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include "TestCommon.h"
using namespace stgcore::unit_test_utils;

#include "fileapi/CopyFile.h"

BOOST_FIXTURE_TEST_SUITE(CopyFileTest, CleanupPreviousTests)

BOOST_AUTO_TEST_CASE(Basic)
{
    using stgcore::FileAPI::CopyFile;
    using stgcore::FileAPI::Flags;

    auto originalPermissions = bfs::status("fileapiTest").permissions();

    // Normal copy
    CopyFile("fileapiTest", "testFilesDir/file1", stgcore::Encryption::StreamKey::Program);
    BOOST_TEST_REQUIRE(compareFiles("fileapiTest", "testFilesDir/file1"));
    BOOST_TEST_REQUIRE(bfs::status("testFilesDir/file1").permissions() == originalPermissions);
    // Overwrite test
    CopyFile("fileapiTest", "testFilesDir/file1", stgcore::Encryption::StreamKey::Program);
    BOOST_TEST_REQUIRE(compareFiles("fileapiTest", "testFilesDir/file1"));
    BOOST_TEST_REQUIRE(bfs::status("testFilesDir/file1").permissions() == originalPermissions);
    // Decrypt unencrypted test
    CopyFile("fileapiTest", "testFilesDir/file1", stgcore::Encryption::StreamKey::Program, Flags::Decrypt | Flags::Overwrite);
    BOOST_TEST_REQUIRE(compareFiles("fileapiTest", "testFilesDir/file1"));
    BOOST_TEST_REQUIRE(bfs::status("testFilesDir/file1").permissions() == originalPermissions);

    // Encrypted copy - not encrypting in this branch
    CopyFile("testFilesDir/file1", "testFilesDir/file2", stgcore::Encryption::StreamKey::Program, Flags::Encrypt);
    BOOST_TEST_REQUIRE(compareFiles("fileapiTest", "testFilesDir/file2"));
    BOOST_TEST_REQUIRE(bfs::status("testFilesDir/file2").permissions() == originalPermissions);

    // If everything passes, cleanup after ourselves:
    boost::system::error_code ec;
    bfs::remove_all("testFilesDir", ec);
}


BOOST_AUTO_TEST_CASE(Exceptions)
{
    using stgcore::FileAPI::CopyFile;
    using stgcore::FileAPI::Flags;

    // Test invalid flags
    BOOST_REQUIRE_EXCEPTION(
        CopyFile("fileapiTest", "testFilesDir/invalidFlags", stgcore::Encryption::StreamKey::Program, Flags::Encrypt | Flags::Decrypt),
        std::runtime_error,
        expectThrow("Copy file failed. Invalid flags."));
    BOOST_TEST_REQUIRE(!bfs::exists("testFilesDir/invalidFlags"));

    // Test non-existant 'from' file
    BOOST_REQUIRE_EXCEPTION(
        CopyFile("thisFileDoesNotExist", "testFilesDir/doesNotExist", stgcore::Encryption::StreamKey::Program),
        std::runtime_error,
        expectThrow("Copy file failed. Could not find input file: thisFileDoesNotExist"));
    BOOST_TEST_REQUIRE(!bfs::exists("testFilesDir/doesNotExist"));

    // Setup for test without Overwrite
    CopyFile("fileapiTest", "testFilesDir/file1", stgcore::Encryption::StreamKey::Program);

    // Test existing 'to' file without Overwrite flag
    BOOST_REQUIRE_EXCEPTION(
        CopyFile("fileapiTest", "testFilesDir/file1", stgcore::Encryption::StreamKey::Program, Flags::NoFlags),
        std::runtime_error,
        expectThrow("Copy file failed. File already exists: testFilesDir/file1"));

    // Setup for encrypt test without Overwrite
    CopyFile("fileapiTest", "testFilesDir/file1", stgcore::Encryption::StreamKey::Program, Flags::Encrypt | Flags::Overwrite);

    // Test existing 'to' file with Encrypt flag but without Overwrite
    BOOST_REQUIRE_EXCEPTION(
        CopyFile("CopyFileTest.o", "testFilesDir/file1", stgcore::Encryption::StreamKey::Program, Flags::Encrypt),
        std::runtime_error,
        expectThrow("Copy file failed. File already exists: testFilesDir/file1"));

    // Setup for decrypt test without Overwrite
    CopyFile("testFilesDir/file1", "testFilesDir/file2", stgcore::Encryption::StreamKey::Program, Flags::Decrypt | Flags::Overwrite);
    BOOST_TEST_REQUIRE(compareFiles("fileapiTest", "testFilesDir/file2"));

    // Test existing 'to' file with Decrypt flag but without Overwrite
    BOOST_REQUIRE_EXCEPTION(
        CopyFile("testFilesDir/file1", "testFilesDir/file2", stgcore::Encryption::StreamKey::Program, Flags::Decrypt),
        std::runtime_error,
        expectThrow("Copy file failed. File already exists: testFilesDir/file2"));

    // Make permissions cause file overwrite failure
    bfs::perms oldPerms = bfs::status("testFilesDir").permissions();
    bfs::permissions("testFilesDir/file1", bfs::perms::owner_read);
    bfs::permissions("testFilesDir", bfs::perms::owner_read | bfs::perms::owner_exe);

    // Test overwrite on permissions limited file
    BOOST_REQUIRE_EXCEPTION(
        CopyFile("CopyFileTest.o", "testFilesDir/file1", stgcore::Encryption::StreamKey::Program),
        std::runtime_error,
        expectThrow("Copy file failed. Could not overwrite file: testFilesDir/file1"));

    // Restore permissions
    bfs::permissions("testFilesDir", oldPerms);

    // Make permissions prevent read
    bfs::permissions("testFilesDir/file1", bfs::perms::owner_write | bfs::perms::owner_exe);
    BOOST_REQUIRE_EXCEPTION(
        CopyFile("testFilesDir/file1", "testFilesDir/invalidFlags", stgcore::Encryption::StreamKey::Program),
        std::runtime_error,
        expectThrow("Copy file failed. Could not access input file: testFilesDir/file1"));

    // If everything passes, cleanup after ourselves:
    boost::system::error_code ec;
    bfs::remove_all("testFilesDir", ec);
}

BOOST_AUTO_TEST_SUITE_END()
