#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
#include <boost/process.hpp>
#include <iostream>
#include <cstdlib>

namespace fs = boost::filesystem;
namespace bp = boost::process;

BOOST_AUTO_TEST_SUITE(compilerFlagsProg)

BOOST_AUTO_TEST_CASE(Test1)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path libraryPath = "/vobs/src/tools/MethodCompiler/unit_test/compilerFlagsProg/";
    libraryPath /= getenv("ARCH_NAME") ? : "x86_64_linux_3.10.0";
    libraryPath /= "libAppLib1.un.so";

    if (fs::exists(libraryPath))
        fs::remove(libraryPath);

    fs::path methodCompiler = fs::path(CUSTOMER_DIR) / "bin/MethodCompiler";
    BOOST_REQUIRE(fs::exists(methodCompiler));

    std::string cmd = methodCompiler.string() + " -force -f /vobs/src/tools/MethodCompiler/unit_test/compilerFlagsProg/program.una";
    std::cout << "Running:\n\t" << cmd << "\n";
    
    bp::ipstream compilerOutputStrm;
    BOOST_CHECK(bp::system(cmd, bp::std_out > compilerOutputStrm, bp::std_err > stderr, bp::std_in < stdin) == 0);
    std::string compilerOutput((std::istreambuf_iterator<char>(compilerOutputStrm)), std::istreambuf_iterator<char>());
    BOOST_CHECK(!compilerOutput.empty());
    BOOST_CHECK(compilerOutput.find("-fno-gnu-unique") != std::string::npos);
    BOOST_CHECK(compilerOutput.find("-Wvexing-parse") != std::string::npos);
    BOOST_CHECK(compilerOutput.find("-Wvexing-parse -Wvexing-parse") == std::string::npos);
    BOOST_CHECK(compilerOutput.find("-g -Wvexing-parse") == std::string::npos);
    BOOST_CHECK(compilerOutput.find("REMOVE_ME") == std::string::npos);

    // Check to make sure std::map doesn't introduce a unique symbol
    bp::ipstream readelfOutputStrm;
    BOOST_CHECK(bp::system("/usr/bin/readelf -Ws " + libraryPath.string(), bp::std_out > readelfOutputStrm, bp::std_err > stderr, bp::std_in < stdin) == 0);
    std::string readelfOutput((std::istreambuf_iterator<char>(readelfOutputStrm)), std::istreambuf_iterator<char>());
    BOOST_CHECK(readelfOutput.find("OBJECT  UNIQUE DEFAULT   14 _ZSt19piecewise_construct") == std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
