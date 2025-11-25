#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "EncryptionInterface.h"

#include "boost/filesystem.hpp"

namespace fs = boost::filesystem;

struct GlobalFixture
{
    GlobalFixture()
    {
        using namespace stgcore::Encryption;
        BOOST_TEST_INFO("Removing old test files");
        boost::system::error_code ec;
        if (fs::exists("testFilesDir", ec))
            fs::remove_all("testFilesDir");
        fs::create_directory("testFilesDir");

        StartServer();
        SetLicenseCheckoutCallback([](bool) { return true; });
        GenerateTrusted();
        Generate("password");
    }

    ~GlobalFixture()
    {
        // Clean up leftover test files
        boost::system::error_code ec;
        fs::remove_all("testFilesDir", ec);
    }
};

BOOST_GLOBAL_FIXTURE(GlobalFixture);
