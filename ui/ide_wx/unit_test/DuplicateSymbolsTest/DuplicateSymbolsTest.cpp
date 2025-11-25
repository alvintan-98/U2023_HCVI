#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE DuplicateSymbols_Unit_Test
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <iostream>

using namespace std;
namespace bfs = boost::filesystem;

void DuplicateSymbolsValidationImpl(const vector<string>& libraryNames, ostream& out, ostream& err);

BOOST_AUTO_TEST_SUITE(DuplicateSymbolsTestSuite)

BOOST_AUTO_TEST_CASE(DuplicateSymbolsTestCase)
{
    const char *archEnv = getenv("ARCH_NAME");
    BOOST_ASSERT(archEnv != NULL);
    string archName(archEnv);
    const char *targetEnv = getenv("TARGET_NAME");
    BOOST_ASSERT(targetEnv && strncmp(targetEnv, "development", strlen("development")) != 0);
    bfs::path cacheFile = bfs::path("/tmp/") / (string(targetEnv) + "_symbols.csv");

    if (bfs::exists(cacheFile))
        bfs::remove(cacheFile);
    
    ostringstream out, err;
    vector<string> libraryNames;
    libraryNames.push_back(string("/vobs/ui/ide_wx/unit_test/DuplicateSymbolsTest/") + archName + "/libSimpleTestLibrary.un.so");
    BOOST_TEST_MESSAGE("Unison target is: " << targetEnv);
    BOOST_TEST_MESSAGE("perfoming unit test on shared library: " << libraryNames.front());
    DuplicateSymbolsValidationImpl(libraryNames, out, err);
    string expectString("The symbol _res is in the application library libSimpleTestLibrary.un.so and also in the library libc");
    BOOST_CHECK(out.str().find(expectString) != string::npos);
    BOOST_CHECK(err.str().empty());
    BOOST_TEST_MESSAGE(out.str());
    BOOST_TEST_MESSAGE(err.str());
    
    // Now run the test with a cache file
    BOOST_TEST_MESSAGE("Running with cache");
    ostringstream outCache, errCache;
    DuplicateSymbolsValidationImpl(libraryNames, outCache, errCache);
    BOOST_CHECK(outCache.str().find(expectString) != string::npos);
    BOOST_CHECK(errCache.str().empty());
    BOOST_TEST_MESSAGE(outCache.str());
    BOOST_TEST_MESSAGE(errCache.str());
    if (bfs::exists(cacheFile))
        bfs::remove(cacheFile);
}

BOOST_AUTO_TEST_SUITE_END()
