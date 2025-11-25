#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include "test_program/utils/ReadExportConfig.h"
#include <iostream>
#include <fstream>

namespace bfs = boost::filesystem;
using namespace stgcore::TestProgram;

namespace {
    // Returns a lambda for the BOOST_*_EXCEPTION predicate
    // to compare the exception string and add context in case it fails
    inline auto expectThrow(const std::string& str)
    {
        return [str](std::exception const& ex) {
            BOOST_TEST_INFO(std::string("Actual: \"") + ex.what() + '"');
            return std::string(ex.what()) == str;
        };
    }
}


BOOST_AUTO_TEST_SUITE(ReadExportConfigTest)

BOOST_AUTO_TEST_CASE(Config)
{
    auto config = ReadExportConfig("..");

    BOOST_TEST(config.additionalFiles.size() == 3);
    BOOST_TEST("*.una" == config.additionalFiles[0]);
    BOOST_TEST("README*" == config.additionalFiles[1]);
    BOOST_TEST("*.cpp.d" == config.additionalFiles[2]);

    BOOST_TEST(config.excludedFiles.size() == 1);
    BOOST_TEST("Patterns/**/*.uno" == config.excludedFiles[0]);

    BOOST_TEST(config.encryptedFiles.size() == 2);
    BOOST_TEST("*.uno" == config.encryptedFiles[0]);
    BOOST_TEST("*.una" == config.encryptedFiles[1]);

    BOOST_TEST(config.unencryptedFiles.size() == 2);
    BOOST_TEST("ObjectsSubdir1/**" == config.unencryptedFiles[0]);
    BOOST_TEST("*.h" == config.unencryptedFiles[1]);

    // negative tests
    std::string   line = "additional_files = [\"*.una\"";
    std::ofstream file("local_options.cfg", std::ofstream::trunc);
    file << "[export]" << std::endl
         << line << std::endl;
    file.close();
    BOOST_REQUIRE_EXCEPTION(ReadExportConfig("."), std::runtime_error,
                            expectThrow("Failed to parse ./local_options.cfg: Missing bracket: " + line));

    line = "additional_files = [*.una\"]";
    file.open("local_options.cfg", std::ofstream::trunc);
    file << "[export]" << std::endl
         << line << std::endl;
    file.close();
    BOOST_REQUIRE_EXCEPTION(ReadExportConfig("."), std::runtime_error,
                            expectThrow("Failed to parse ./local_options.cfg: Missing '\"' in the string: " + line));
    
    // clean up the malformed file as it can affect other tests
    bfs::remove(bfs::path("local_options.cfg"));
}

BOOST_AUTO_TEST_SUITE_END()
