#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include <fstream>

#include "encrypt/EncryptedHeader.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::Encryption;

BOOST_AUTO_TEST_SUITE(EncryptedHeaderTest)

BOOST_AUTO_TEST_CASE(Basic)
{
    BOOST_TEST_REQUIRE(bfs::exists("Encrypted_V2.una"));
    BOOST_TEST_REQUIRE(IsEncryptedFile("Encrypted_V2.una"));
    BOOST_TEST_REQUIRE(IsEncryptedFile(bfs::absolute("Encrypted_V2.una").string()));

    // Legacy encrypted file
    BOOST_TEST_REQUIRE(bfs::exists("UnsupportedEncrypted_V1.una"));
    BOOST_CHECK_THROW(IsEncryptedFile("UnsupportedEncrypted_V1.una"), std::runtime_error);
    BOOST_CHECK_THROW(IsEncryptedFile(bfs::absolute("UnsupportedEncrypted_V1.una").string()), std::runtime_error);

    {
        // Make a random file
        std::ofstream strm("testFilesDir/test.txt");
        strm << "testing\n";
    }
    BOOST_TEST_REQUIRE(bfs::exists("testFilesDir/test.txt"));
    BOOST_TEST_REQUIRE(!IsEncryptedFile("testFilesDir/test.txt"));
    BOOST_TEST_REQUIRE(!IsEncryptedFile(bfs::absolute("testFilesDir/test.txt").string()));

    // Size 0 file
    BOOST_TEST_REQUIRE(!IsEncryptedFile("/dev/null"));

    // Fail to open file
    BOOST_CHECK_THROW(IsEncryptedFile("/dev/null/throw"), std::runtime_error);
}

BOOST_AUTO_TEST_SUITE_END()
