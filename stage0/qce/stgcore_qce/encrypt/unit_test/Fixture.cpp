#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include "Fixture.h"

#include <openssl/rand.h>
#include <iostream>
#include <iomanip>
#include <numeric>

namespace stgcore { inline namespace EncryptionTest {

    namespace {
        GlobalFixture::IVecType generateIV()
        {
            GlobalFixture::IVecType ret {};
            RAND_bytes(ret.ubytes, 16);
            return ret;
        }

        GlobalFixture::BufferType generateShorts()
        {
            GlobalFixture::BufferType ret;
            std::iota(ret.shorts.begin(), ret.shorts.end(), 0);
            return ret;
        }
    }

    GlobalFixture::IVecType   GlobalFixture::ivec         = generateIV();
    GlobalFixture::BufferType GlobalFixture::shortsBuffer = generateShorts();
    std::string GlobalFixture::remoteDebugKey;
    std::string GlobalFixture::programKey;

    GlobalFixture::GlobalFixture()
    {
        BOOST_TEST_INFO("Removing old test files");
        boost::system::error_code ec;
        if (bfs::exists("testFilesDir", ec))
            bfs::remove_all("testFilesDir");
        bfs::create_directory("testFilesDir");

        remoteDebugKey = Keys::GenerateTrusted();
        programKey = Keys::Generate("password");

        // cout the used IV in case we need to reproduce for a specific one
        std::cout << "IV: " << ivec.u64[0] << " " << ivec.u64[1] << "\n";
    }
    GlobalFixture::~GlobalFixture()
    {
        // Clean up leftover test files
        boost::system::error_code ec;
        bfs::remove_all("testFilesDir", ec);
    }

    BOOST_GLOBAL_FIXTURE(GlobalFixture);
}}
