#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "EncryptionInterface.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <array>

#include <boost/utility/string_view.hpp>

using namespace stgcore;
using namespace stgcore::Encryption;

namespace {
    // Useful for debugging
    template <class T>
    void print(T const& c, boost::string_view n)
    {
        std::cout << n << '[' << c.size() << ']' << ": ";
        for (auto& v : c)
        {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << unsigned(v);
        }
        std::cout << std::dec << '\n';
    }
}

BOOST_AUTO_TEST_SUITE(FileIOTest)

BOOST_AUTO_TEST_CASE(CreateIOStreamTest)
{
    boost::string_view testStr = "Testing 1 2 3";
    {
        auto  strmPtr = CreateIOStream("testFilesDir/encrypted.enc", std::ios::out | std::ios::trunc, StreamKey::Global, true);
        auto& strm    = *strmPtr;
        strm << testStr << std::endl;
    }
    {
        auto        strmPtr = CreateIOStream("testFilesDir/encrypted.enc", std::ios::in, StreamKey::Global, true);
        auto&       strm    = *strmPtr;
        std::string line;
        BOOST_TEST(std::getline(strm, line).fail() == false);
        BOOST_TEST(line == testStr);
    }
}

BOOST_AUTO_TEST_CASE(ReadWriteTest)
{
    boost::string_view testStr = "Testing 1 2 3";
    {
        std::stringstream istrm;
        istrm << testStr << std::endl;
        istrm.seekg(0);

        std::ofstream encstrm("testFilesDir/readwrite.enc", std::ios::out | std::ios::binary | std::ios::trunc);

        std::function<std::streamsize(char* s, std::streamsize n)> read =
            [&](char* s, std::streamsize n) -> std::streamsize {
            istrm.read(s, n);
            return istrm.gcount();
        };

        std::function<void(const char* s, std::streamsize n)> write =
            [&](const char* s, std::streamsize n) -> void {
            encstrm.write(s, n);
        };

        ReadWrite(read, write, StreamKey::Program);
    }

    {
        auto  strmPtr = CreateIOStream("testFilesDir/readwrite.enc", std::ios::in | std::ios::binary, StreamKey::Program, true);
        auto& strm    = *strmPtr;

        std::string line;
        BOOST_TEST(std::getline(strm, line).fail() == false);
        BOOST_TEST(line == testStr);
    }
}

BOOST_AUTO_TEST_SUITE_END()
