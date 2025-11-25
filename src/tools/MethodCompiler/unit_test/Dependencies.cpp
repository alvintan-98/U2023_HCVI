#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "pstream.h"

namespace fs = boost::filesystem;


struct Fixture
{
    Fixture()
    {
        const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
        BOOST_REQUIRE(CUSTOMER_DIR != NULL);

        const char * ARCH_NAME = getenv("ARCH_NAME") ? : "x86_64_linux_3.10.0";

        fs::path programPath = "/vobs/src/tools/MethodCompiler/unit_test/dependenciesTestProg/";
        libraryPath = programPath;
        libraryPath /= ARCH_NAME;
        libraryPath /= "libAppLib1.un.so";

        fs::remove_all(programPath / "build");
        fs::remove_all(programPath / ARCH_NAME);

        sourcePath = programPath / "lib.cpp";
        if (fs::exists(sourcePath))
            fs::remove(sourcePath);
        headerPath = programPath / "lib.h";
        if (fs::exists(headerPath))
            fs::remove(headerPath);

        fs::path methodCompiler = fs::path(CUSTOMER_DIR) / "bin/MethodCompiler";
        BOOST_REQUIRE(fs::exists(methodCompiler));

        cmd = methodCompiler.string() + " -f /vobs/src/tools/MethodCompiler/unit_test/dependenciesTestProg/program.una";
    }

    std::string cmd;
    fs::path libraryPath, sourcePath, headerPath;

};

BOOST_FIXTURE_TEST_SUITE(Dependencies, Fixture)

/*

This test sets up a library with a lib.cpp and lib.h
We then change the text in these two files and recompile multiple times.
If nothing changes, we expect a recompile to have nothing to do.
If something changes, we verify we did something.

We also test making lib.cpp not depend on lib.h and make sure nothing is rebuilt if lib.h changes.

*/

// This function makes sure out mtime on the file is different from the current time
// (ie. waits 1 second effectively) so we force there to be a time difference between
// the source files and the .o's, otherwise gmake might consider there is no change
// if things happen in the same second
void WaitForTimeChange(fs::path const & p1, fs::path const & p2)
{
    auto t1 = fs::last_write_time(p1);
    auto t2 = fs::last_write_time(p2);
    auto ctime = std::time(0);
    while (ctime <= t1 || ctime <= t2)
    {
        sleep(1);
        ctime = std::time(0);
    }
}

BOOST_AUTO_TEST_CASE(Test1)
{
    // Write the source/headers
    {
        std::ofstream source(sourcePath.string());
        source << "#include \"lib.h\"\n";
        std::ofstream header(headerPath.string());
        header << "#pragma once\n";
        WaitForTimeChange(sourcePath, headerPath);
    }

    {
        std::cout << "Source: #include \"lib.h\"\n"
                  << "Header: #pragma once\n";
        std::cout << "Running:\n\t" << cmd << "\n";
        redi::ipstream compilerStrm(cmd);
        {
            std::string line;
            while(std::getline(compilerStrm, line))
            {
                BOOST_REQUIRE(line.find("Nothing to be done for") == std::string::npos);
            }
        }
        compilerStrm.rdbuf()->close();
        BOOST_REQUIRE_EQUAL(0, compilerStrm.rdbuf()->status());
    }

    BOOST_REQUIRE(fs::exists(libraryPath));

    {
        std::cout << "Source: No change\n"
                  << "Header: No change\n";
        std::cout << "Running:\n\t" << cmd << "\n";
        redi::ipstream compilerStrm(cmd);
        {
            bool sawNothingToDo = false;
            std::string line;
            while(std::getline(compilerStrm, line))
            {
                if (line.find("Nothing to be done for") != std::string::npos)
                    sawNothingToDo = true;
            }
            BOOST_REQUIRE(sawNothingToDo);
        }
        compilerStrm.rdbuf()->close();
        BOOST_REQUIRE_EQUAL(0, compilerStrm.rdbuf()->status());
    }

    // Write the header for lib.cpp, again
    {
        std::ofstream header(headerPath.string());
        header << "#pragma once\n#error FORCED_COMPILE_ERROR\n";
        WaitForTimeChange(sourcePath, headerPath);
    }

    {
        std::cout << "Source: No change\n"
                  << "Header: #error\n";
        std::cout << "Running:\n\t" << cmd << "\n";
        redi::ipstream compilerStrm(cmd);
        {
            bool sawError = false;
            std::string line;
            while(std::getline(compilerStrm, line))
            {
                BOOST_REQUIRE(line.find("Nothing to be done for") == std::string::npos);
                if (line.find("FORCED_COMPILE_ERROR") != std::string::npos)
                    sawError = true;
            }
            BOOST_REQUIRE(sawError);
        }
        compilerStrm.rdbuf()->close();
        BOOST_REQUIRE(compilerStrm.rdbuf()->status() != 0);
    }

    // Write the header for lib.cpp, again
    {
        std::ofstream header(headerPath.string());
        header << "#pragma once\n";
        WaitForTimeChange(sourcePath, headerPath);
    }

    {
        std::cout << "Source: No change\n"
                  << "Header: #error removed\n";
        std::cout << "Running:\n\t" << cmd << "\n";
        redi::ipstream compilerStrm(cmd);
        {
            std::string line;
            while(std::getline(compilerStrm, line))
            {
                BOOST_REQUIRE(line.find("Nothing to be done for") == std::string::npos);
            }
        }
        compilerStrm.rdbuf()->close();
        BOOST_REQUIRE_EQUAL(0, compilerStrm.rdbuf()->status());
    }

    {
        std::ofstream source(sourcePath.string());
        source << "\n";
        WaitForTimeChange(sourcePath, headerPath);
    }

    {
        std::cout << "Source: Remove #include\n"
                  << "Header: No change\n";
        std::cout << "Running:\n\t" << cmd << "\n";
        redi::ipstream compilerStrm(cmd);
        {
            std::string line;
            while(std::getline(compilerStrm, line))
            {
                BOOST_REQUIRE(line.find("Nothing to be done for") == std::string::npos);
            }
        }
        compilerStrm.rdbuf()->close();
        BOOST_REQUIRE_EQUAL(0, compilerStrm.rdbuf()->status());
    }

    {
        std::ofstream header(headerPath.string());
        header << "#pragma once\n#error NOT_AN_ERROR\n";
        WaitForTimeChange(sourcePath, headerPath);
    }

    {
        std::cout << "Source: No change\n"
                  << "Header: #error\n";
        std::cout << "Running:\n\t" << cmd << "\n";
        redi::ipstream compilerStrm(cmd);
        {
            bool sawNothingToDo = false;
            std::string line;
            while(std::getline(compilerStrm, line))
            {
                if (line.find("Nothing to be done for") != std::string::npos)
                    sawNothingToDo = true;
            }
            BOOST_REQUIRE(sawNothingToDo);
        }
        compilerStrm.rdbuf()->close();
        BOOST_REQUIRE_EQUAL(0, compilerStrm.rdbuf()->status());
    }

}

BOOST_AUTO_TEST_CASE(Test2)
{
    {
        std::ofstream source(sourcePath.string());
        source << "#include \"lib.h\"\n";
        std::ofstream header(headerPath.string());
        header << "#pragma once\n";
        WaitForTimeChange(sourcePath, headerPath);
    }

    {
        std::cout << "Source: #include \"lib.h\"\n"
                  << "Header: #pragma once\n";
        std::cout << "Running:\n\t" << cmd << "\n";
        redi::ipstream compilerStrm(cmd);
        {
            std::string line;
            while(std::getline(compilerStrm, line))
            {
                BOOST_REQUIRE(line.find("Nothing to be done for") == std::string::npos);
            }
        }
        compilerStrm.rdbuf()->close();
        BOOST_REQUIRE_EQUAL(0, compilerStrm.rdbuf()->status());
    }
}

BOOST_AUTO_TEST_SUITE_END()
