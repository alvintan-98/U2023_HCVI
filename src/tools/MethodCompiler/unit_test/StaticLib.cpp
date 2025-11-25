#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
#include <iostream>
#include <cstdlib>
#include "pstream.h"

namespace fs = boost::filesystem;

BOOST_AUTO_TEST_SUITE(StaticLib)

BOOST_AUTO_TEST_CASE(Test1)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path libraryPath = "/vobs/src/tools/MethodCompiler/unit_test/staticTestProg/";
    libraryPath /= getenv("ARCH_NAME") ? : "x86_64_linux_3.10.0";
    libraryPath /= "libAppLib1.un.so";

    if (fs::exists(libraryPath))
        fs::remove(libraryPath);

    fs::path methodCompiler = fs::path(CUSTOMER_DIR) / "bin/MethodCompiler";
    BOOST_REQUIRE(fs::exists(methodCompiler));

    std::string cmd = methodCompiler.string() + " -force -f /vobs/src/tools/MethodCompiler/unit_test/staticTestProg/program.una";
    std::cout << "Running:\n\t" << cmd << "\n";
    
    redi::ipstream compilerStrm(cmd);
    {
        std::string line;
        bool foundCustomAll = false;
        bool foundCustomClean = false;
        while(std::getline(compilerStrm, line))
        {
            if (line.find("Makefile.custom clean") != std::string::npos)
                foundCustomClean = true;
            if (line.find("Makefile.custom all") != std::string::npos)
                foundCustomAll = true;
        }
        BOOST_REQUIRE(foundCustomClean);
        BOOST_REQUIRE(foundCustomAll);
    }
    compilerStrm.rdbuf()->close();
    BOOST_REQUIRE_EQUAL(0, compilerStrm.rdbuf()->status());

    cmd = "nm -u " + libraryPath.string();
    std::cout << "Running:\n\t" << cmd << "\n";
    // Process stderr as nm on AlmaLinux 8.5 has a bug unrelated to our code
    redi::ipstream nmStrm(cmd, redi::pstreams::pstdout|redi::pstreams::pstderr);
    {
        std::string line;
        while(std::getline(nmStrm, line))
        {
            BOOST_REQUIRE(line.find("U staticFuncForUnitTest") == std::string::npos);
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()
