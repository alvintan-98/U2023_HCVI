#define BOOST_TEST_DYN_LINK
#include <iostream>
#include <fstream>
#include "include/pstream.h"
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>

namespace fs = boost::filesystem;
using namespace std;

fs::path    testDir           = fs::read_symlink("/proc/self/exe").parent_path();
std::string archName          = std::getenv("ARCH_NAME") ?: "";
std::string cutomerDir        = std::getenv("CUSTOMER_DIR") ?: "";
std::string decryptProgram    = cutomerDir + "/bin/DecryptProgram ";
std::string unaFile           = fs::path(testDir / "BinChecker" / "Program" / "BinChecker.una").string();
std::string outputDir         = fs::path(testDir / "output").string() + "/";
std::string manuscriptFile    = fs::path(testDir / "BinChecker" / "Program" / "BinChecker_manifest.xml").string();
std::string manuscriptDisFile = fs::path(testDir / "BinChecker" / "Program" / "BinChecker_manifest.xml.dis").string();

namespace {
    struct ProcessOutput
    {
        std::string out, err;
    };

    // Runs a command, splits out stderr and stdout,
    // replaces the HostId in the string with HOSTID
    ProcessOutput runCommand(std::string const& cmd, std::vector<std::string> const& inputs)
    {
        ProcessOutput ret {};
        std::cout << "Running command: " << cmd << "\n";
        redi::rpstream strm(cmd, redi::pstreams::pstdout | redi::pstreams::pstderr | redi::pstreams::pstdin);
        std::string    buff;

        for (auto& str : inputs)
            strm << str << std::endl;

        while (getline(strm.err(), buff))
        {
            ret.err += buff;
            ret.err += "\n";
        }
        strm.clear();
        while (getline(strm.out(), buff))
        {
            ret.out += buff;
            ret.out += "\n";
        }

        return ret;
    }

    ProcessOutput runCommand(std::string const& cmd)
    {
        std::vector<std::string> inputs;
        return runCommand(cmd, inputs);
    }
}


BOOST_AUTO_TEST_SUITE(DecryptProgramTest)

BOOST_AUTO_TEST_CASE(Setup)
{
    if (fs::exists(outputDir))
    {
        fs::permissions(outputDir, fs::add_perms | fs::owner_write | fs::group_write);
        fs::remove_all(outputDir);
    }
    fs::create_directory(outputDir);
}

BOOST_AUTO_TEST_CASE(LogFiles)
{
    if (fs::exists("test.log"))
        fs::remove("test.log");
    std::string command = cutomerDir + "/bin/DecryptProgram -o test.log encLogFile.log";
    ProcessOutput processOutput = runCommand(command);

    BOOST_REQUIRE(fs::exists("logFile.gold"));
    BOOST_REQUIRE(fs::exists("test.log"));

    std::ifstream strm1("test.log"), strm2("logFile.gold");
    std::string file((std::istreambuf_iterator<char>(strm1)),
                      std::istreambuf_iterator<char>());

    std::string gold((std::istreambuf_iterator<char>(strm2)),
                          std::istreambuf_iterator<char>());
    BOOST_CHECK(file == gold);


}

BOOST_AUTO_TEST_CASE(NegativeTesting)
{
    std::string outputProgram = outputDir + "NegativeTesting/";
    BOOST_REQUIRE(!fs::exists(outputProgram));

    if (fs::exists(manuscriptFile))
        fs::remove(manuscriptFile);

    std::string decryptUnittest = decryptProgram + " --unittest one";

    ProcessOutput processOutput = runCommand(decryptUnittest);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: input test program filename option missing") != std::string::npos);

    processOutput = runCommand(decryptUnittest + " test.una");
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: 'test.una' does not exist") != std::string::npos);

    fs::permissions(outputDir, fs::remove_perms | fs::owner_write | fs::group_write | fs::others_write);
    std::string command = decryptUnittest + " -l output/NegativeTesting " + unaFile;
    processOutput       = runCommand(command);
    BOOST_REQUIRE(!fs::exists(outputProgram));
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: Permissions do not allow writing: ") != std::string::npos);
    fs::permissions(outputDir, fs::add_perms | fs::owner_write | fs::group_write);

    command       = decryptUnittest + " -o output/NegativeTesting -l output/NegativeTesting/log " + unaFile;
    processOutput = runCommand(command);
    BOOST_REQUIRE(!fs::exists(outputProgram));
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: Manifest file does not exist") != std::string::npos);

    command = cutomerDir + "/bin/DecryptProgram -h";
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Usage: DecryptProgram") != std::string::npos);

}

BOOST_AUTO_TEST_SUITE_END()
