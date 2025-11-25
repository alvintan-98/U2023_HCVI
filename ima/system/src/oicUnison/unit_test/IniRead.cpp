#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE IniRead
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <fstream>
#include "CSCOICNonGuiUtils.h"
#include <iostream>

namespace fs = boost::filesystem;

fs::path testDir = fs::read_symlink("/proc/self/exe").parent_path();
fs::path optFilePath(testDir / "options.ini");

using namespace std;

BOOST_AUTO_TEST_SUITE(IniRead)

BOOST_AUTO_TEST_CASE(ReadProper)
{

    {
        std::ofstream ini(optFilePath.string(), std::ofstream::out | std::ofstream::trunc);
        ini << R"([user_interface]
oicu_dataviewer_buffer_size = 1234000
)";
    }

    cout << "Testing proper file format with size 1234000" << endl;
    BOOST_TEST(CSC::OIC::getIniDataviewerSize(optFilePath.string()) == 1234000);
}

BOOST_AUTO_TEST_CASE(ReadSmall)
{

    {
        std::ofstream ini(optFilePath.string(), std::ofstream::out | std::ofstream::trunc);
        ini << R"([user_interface]
oicu_dataviewer_buffer_size = 1234
)";
    }

    cout << "Testing proper file format with size 1234" << endl;
    BOOST_TEST(CSC::OIC::getIniDataviewerSize(optFilePath.string()) == 204800);
}

BOOST_AUTO_TEST_CASE(ReadNegative)
{

    {
        std::ofstream ini(optFilePath.string(), std::ofstream::out | std::ofstream::trunc);
        ini << R"([user_interface]
oicu_dataviewer_buffer_size = -10
)";
    }

    cout << "Testing proper file format with size -10" << endl;
    BOOST_TEST(CSC::OIC::getIniDataviewerSize(optFilePath.string()) == 0x7FFFFFFF);
}

BOOST_AUTO_TEST_CASE(ReadLarge)
{

    {
        std::ofstream ini(optFilePath.string(), std::ofstream::out | std::ofstream::trunc);
        ini << R"([user_interface]
oicu_dataviewer_buffer_size = 4000000000;
)";
    }

    cout << "Testing proper file format with size 4000000000" << endl;
    BOOST_TEST(CSC::OIC::getIniDataviewerSize(optFilePath.string()) == 0x7FFFFFFF);
}

BOOST_AUTO_TEST_CASE(ReadString)
{

    {
        std::ofstream ini(optFilePath.string(), std::ofstream::out | std::ofstream::trunc);
        ini << R"([user_interface]
oicu_dataviewer_buffer_size = true;
)";
    }

    cout << "Testing proper file format with size true" << endl;
    BOOST_TEST(CSC::OIC::getIniDataviewerSize(optFilePath.string()) == 204800);
}

BOOST_AUTO_TEST_CASE(ReadMalformedGroup)
{
    {
        std::ofstream ini(optFilePath.string(), std::ofstream::out | std::ofstream::trunc);
        ini << R"([usr_interface]
oicu_dataviewer_buffer_size = 1234
)";
    }

    cout << "Testing typoed group name in file" << endl;
    BOOST_TEST(CSC::OIC::getIniDataviewerSize(optFilePath.string()) == 5120000);

}

BOOST_AUTO_TEST_CASE(ReadMalformedVar)
{
    {
        std::ofstream ini(optFilePath.string(), std::ofstream::out | std::ofstream::trunc);
        ini << R"([user_interface]
oicu_dataviewer_bufer_size = 1234
)";
    }

    cout << "Testing typoed variable name in file" << endl;
    BOOST_TEST(CSC::OIC::getIniDataviewerSize(optFilePath.string()) == 5120000);

}

BOOST_AUTO_TEST_CASE(MissingFile)
{
    if (fs::is_regular_file(optFilePath))
        fs::remove(optFilePath);

    cout << "Testing no file" << endl;
    BOOST_TEST(CSC::OIC::getIniDataviewerSize(optFilePath.string()) == 5120000);
}

BOOST_AUTO_TEST_SUITE_END()
