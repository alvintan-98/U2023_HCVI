#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include "Fixture.h"

#include <iostream>
#include <fstream>
#include <array>
#include <random>

#include <openssl/evp.h>
#include "encrypt/EncryptedStream.h"
#include "encrypt/Encryption_AES256CTR.h"
#include "encrypt/EncryptedHeader.h"

using namespace std;
using namespace stgcore;

namespace {
    void writeEncryptedFile()
    {
        EncryptedStream                      os("testFilesDir/encrypted.txt", std::ios::out | std::ios::trunc | std::ios::binary);
        std::ostream_iterator<unsigned char> osIt(os);
        std::copy(GlobalFixture::shortsBuffer.ubytes.begin(), GlobalFixture::shortsBuffer.ubytes.end(), osIt);
    }

    inline auto expectThrow(const char* str)
    {
        return [str](std::exception const& ex) {
            BOOST_TEST_INFO(std::string("Actual: \"") + ex.what() + '"');
            return std::string(ex.what()) == str;
        };
    }

    struct SuiteFixture
    {
        SuiteFixture()
        {
            // Write out an unencrypted binary filled with 16 bit incrementing unsigned values
            std::ofstream os("testFilesDir/unencrypted.txt", std::ios::out | std::ios::trunc);
            os.write(GlobalFixture::shortsBuffer.bytes.data(), GlobalFixture::shortsBuffer.bytes.size());

            // Write out an openssl encrypted file
            writeEncryptedFile();
        }
    };
}

BOOST_AUTO_TEST_SUITE(EncryptedStreamTest, *boost::unit_test::fixture<SuiteFixture>())

BOOST_AUTO_TEST_CASE(ReadUnencrypted)
{
    std::fstream    file1("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    EncryptedStream file2("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    BOOST_TEST_REQUIRE(file2.is_open());
    BOOST_TEST_REQUIRE(const_cast<EncryptedStream const&>(file2).is_open());

    // Test file length (Thus the ios_base::ate above)
    BOOST_TEST_REQUIRE(file1.tellg() == file2.tellg());

    // Seek back to the start
    file1.seekg(0);
    file2.seekg(0);

    std::istreambuf_iterator<char> it1(file1);
    std::istreambuf_iterator<char> it2(file2);

    // Compare the contents
    BOOST_TEST_REQUIRE(std::equal(it1, std::istreambuf_iterator<char>(), it2));
}

BOOST_AUTO_TEST_CASE(ReadUnencryptedOpen)
{
    std::fstream    file1("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    EncryptedStream file2;
    file2.open("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    BOOST_TEST_REQUIRE(file2.is_open());

    // Test file length (Thus the ios_base::ate above)
    BOOST_TEST_REQUIRE(file1.tellg() == file2.tellg());

    // Seek back to the start
    file1.seekg(0);
    file2.seekg(0);

    std::istreambuf_iterator<char> it1(file1);
    std::istreambuf_iterator<char> it2(file2);

    // Compare the contents
    BOOST_TEST_REQUIRE(std::equal(it1, std::istreambuf_iterator<char>(), it2));
}

BOOST_AUTO_TEST_CASE(ReadEncrypted)
{
    std::fstream    file1("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    EncryptedStream file2("testFilesDir/encrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    BOOST_TEST_REQUIRE(file2.is_open());

    // Test file length (Thus the ios_base::ate above)
    BOOST_TEST_REQUIRE(file1.tellg() == file2.tellg());

    // Seek back to the start
    file1.seekg(0);
    file2.seekg(0);

    std::istreambuf_iterator<char> it1(file1);
    std::istreambuf_iterator<char> it2(file2);

    // Compare the contents
    BOOST_TEST_REQUIRE(std::equal(it1, std::istreambuf_iterator<char>(), it2));
}

BOOST_AUTO_TEST_CASE(ReadEncryptedOpen)
{
    std::fstream    file1("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    EncryptedStream file2;
    file2.open("testFilesDir/encrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    BOOST_TEST_REQUIRE(file2.is_open());

    // Test file length (Thus the ios_base::ate above)
    BOOST_TEST_REQUIRE(file1.tellg() == file2.tellg());

    // Seek back to the start
    file1.seekg(0);
    file2.seekg(0);

    std::istreambuf_iterator<char> it1(file1);
    std::istreambuf_iterator<char> it2(file2);

    // Compare the contents
    BOOST_TEST_REQUIRE(std::equal(it1, std::istreambuf_iterator<char>(), it2));
}

BOOST_AUTO_TEST_CASE(WriteUnencrypted)
{
    std::fstream file1("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    auto         len = file1.tellg();
    file1.seekg(0);
    {
        EncryptedStream file2("testFilesDir/unencrypted2.txt", EncryptMode::Off, std::ios::out | std::ios::trunc | std::ios::binary);
        BOOST_TEST_REQUIRE(file2.is_open());

        file2 << file1.rdbuf();
    }
    {
        // Standard read
        std::fstream file2("testFilesDir/unencrypted2.txt", std::ios::in | std::ios::binary | std::ios::ate);

        BOOST_TEST_REQUIRE(len == file2.tellg());

        file2.seekg(0);

        std::istreambuf_iterator<char> it1(file1);
        std::istreambuf_iterator<char> it2(file2);
    }
    file1.seekg(0);
    {
        // Encrypted stream read
        EncryptedStream file2("testFilesDir/unencrypted2.txt", std::ios::in | std::ios::binary | std::ios::ate);
        BOOST_TEST_REQUIRE(file2.is_open());

        BOOST_TEST_REQUIRE(len == file2.tellg());

        file2.seekg(0);

        std::istreambuf_iterator<char> it1(file1);
        std::istreambuf_iterator<char> it2(file2);
        BOOST_TEST_REQUIRE(std::equal(it1, std::istreambuf_iterator<char>(), it2));
    }
}

BOOST_AUTO_TEST_CASE(WriteEncrypted)
{
    std::fstream file1("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
    auto         len = file1.tellg();
    file1.seekg(0);
    {
        EncryptedStream file2("testFilesDir/encrypted.txt", EncryptMode::On, std::ios::in | std::ios::out | std::ios::binary);
        BOOST_TEST_REQUIRE(file2.is_open());

        file2 << file1.rdbuf();
    }
    file1.seekg(0);
    {
        EncryptedStream file2("testFilesDir/encrypted.txt", std::ios::in | std::ios::binary | std::ios::ate);
        BOOST_TEST_REQUIRE(file2.is_open());

        BOOST_TEST_REQUIRE(len == file2.tellg());

        file2.seekg(0);

        std::istreambuf_iterator<char> it1(file1);
        std::istreambuf_iterator<char> it2(file2);
        BOOST_TEST_REQUIRE(std::equal(it1, std::istreambuf_iterator<char>(), it2));
    }
}

BOOST_AUTO_TEST_CASE(ReadRandomAccessUnencrypted)
{
    EncryptedStream file1("testFilesDir/unencrypted.txt", std::ios::in | std::ios::binary);
    BOOST_TEST_REQUIRE(file1.is_open());

    // Init a random seed
    auto seed = std::random_device()();
    BOOST_TEST_CONTEXT("Shuffle seed: " << seed)
    {
        // Get a random number generator for values within the uint16_t range.
        std::mt19937                            gen {seed};
        std::uniform_int_distribution<uint16_t> dis;

        for (auto it = 0; it < 10; ++it)
        {
            // Generate random uint16_t value
            uint16_t val1 = dis(gen);

            // Get the file position of that short
            auto pos1 = val1 * sizeof(uint16_t);

            // Seek to it
            file1.seekg(pos1);

            // Safely read into a uint16_t
            union SingleShortUnion {
                uint16_t val;
                char     bytes[sizeof(uint16_t)];
            } st;
            file1.read(st.bytes, sizeof(st.bytes));

            // Compare the expected value to the read value
            BOOST_TEST_REQUIRE(st.val == val1);

            uint16_t val2 = std::numeric_limits<uint16_t>::max() - val1 + 1;
            file1.seekg(-pos1, file1.end);
            file1.read(st.bytes, sizeof(st.bytes));
            BOOST_TEST_REQUIRE(st.val == val2);
        }
    }
}

BOOST_AUTO_TEST_CASE(ReadRandomAccessEncrypted)
{
    EncryptedStream file1("testFilesDir/encrypted.txt", std::ios::in | std::ios::binary);
    BOOST_TEST_REQUIRE(file1.is_open());

    // Init a random seed
    auto seed = std::random_device()();
    BOOST_TEST_CONTEXT("Shuffle seed: " << seed)
    {
        // Get a random number generator for values within the uint16_t range.
        std::mt19937                            gen {seed};
        std::uniform_int_distribution<uint16_t> dis;

        for (auto it = 0; it < 10; ++it)
        {
            // Generate random uint16_t value
            uint16_t val1 = dis(gen);

            // Get the file position of that short
            auto pos1 = val1 * sizeof(uint16_t);

            // Seek to it
            file1.seekg(pos1);

            // Safely read into a uint16_t
            union SingleShortUnion {
                uint16_t val;
                char     bytes[sizeof(uint16_t)];
            } st;
            file1.read(st.bytes, sizeof(st.bytes));

            // Compare the expected value to the read value
            BOOST_TEST_REQUIRE(st.val == val1);

            uint16_t val2 = std::numeric_limits<uint16_t>::max() - val1 + 1;
            file1.seekg(-pos1, file1.end);
            file1.read(st.bytes, sizeof(st.bytes));
            BOOST_TEST_REQUIRE(st.val == val2);
        }
    }
}

BOOST_AUTO_TEST_CASE(WriteRandomAccessEncrypted)
{
    bfs::copy("testFilesDir/encrypted.txt", "testFilesDir/encrandom.txt");
    EncryptedStream file1("testFilesDir/encrandom.txt", std::ios::in | std::ios::out | std::ios::binary);
    BOOST_TEST_REQUIRE(file1.is_open());

    // Init a random seed
    auto seed = std::random_device()();
    BOOST_TEST_CONTEXT("Shuffle seed: " << seed)
    {
        std::mt19937 gen {seed};
        auto         shuffledShorts = GlobalFixture::shortsBuffer.shorts;
        std::shuffle(shuffledShorts.begin(), shuffledShorts.end(), gen);

        const size_t count = 100;
        // write
        {
            // Get a random number generator for values within the uint16_t range.
            std::mt19937                            gen {seed};
            std::uniform_int_distribution<uint16_t> dis;

            for (size_t it = 0; it < count; ++it)
            {
                // Generate random unique uint16_t value
                uint16_t val1 = shuffledShorts[it];

                // Get the file position of that short
                auto pos1 = val1 * sizeof(uint16_t);

                // Seek to it
                file1.seekg(pos1);

                // Safely write into a uint16_t
                union SingleShortUnion {
                    uint16_t val;
                    char     bytes[sizeof(uint16_t)];
                } st;
                st.val = it;
                file1.write(st.bytes, sizeof(st.bytes));
            }
        }
        // read, use same seed for random numbers
        {
            // Get a random number generator for values within the uint16_t range.
            std::mt19937                            gen {seed};
            std::uniform_int_distribution<uint16_t> dis;

            for (size_t it = 0; it < count; ++it)
            {
                // Generate random unique uint16_t value
                uint16_t val1 = shuffledShorts[it];

                // Get the file position of that short
                auto pos1 = val1 * sizeof(uint16_t);

                // Seek to it
                file1.seekg(pos1);

                // Safely read into a uint16_t
                union SingleShortUnion {
                    uint16_t val;
                    char     bytes[sizeof(uint16_t)];
                } st;
                file1.read(st.bytes, sizeof(st.bytes));

                // Compare the expected value to the read value
                BOOST_TEST_REQUIRE(st.val == it);
            }
        }
    }
}

BOOST_AUTO_TEST_CASE(EncryptBufferCallback)
{
    std::stringstream stream;
    std::string       str       = "1234567890";
    int               goldCount = 0;
    for (int i = 0; i < 5000; ++i)
    {
        stream << str;
        goldCount += str.size();
    }

    int count = 0;
    Encryption::EncryptBufferCallback(
        [&](char* buff, std::streamsize len) {
            stream.read(buff, len);
            return stream.gcount();
        },
        [&](const char*, std::streamsize len) {
            count += len;
        });
    BOOST_TEST_REQUIRE(count == goldCount + HeaderSize());
}

BOOST_AUTO_TEST_CASE(FdStuff)
{
    bfs::copy("testFilesDir/encrypted.txt", "testFilesDir/fd.txt");
    EncryptedStream file1("testFilesDir/fd.txt", std::ios::in | std::ios::out | std::ios::binary);
    BOOST_TEST_REQUIRE(file1.is_open());

    BOOST_TEST(file1.fd() != -1);
    file1.truncate(1000);
    file1.seekg(0, std::ios::end);
    size_t len = file1.tellg();
    BOOST_TEST(len == 1000);
}

BOOST_AUTO_TEST_CASE(Coverage)
{
    // Test invalid flags
    BOOST_REQUIRE_EXCEPTION(
        EncryptedStream file1("testFilesDir/encrypted.txt", EncryptMode::On, std::ios::out | std::ios::binary),
        std::runtime_error,
        expectThrow("Unexpected file open mode"));
}

BOOST_AUTO_TEST_SUITE_END()
