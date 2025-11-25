#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE Decrypt Test
#include <boost/test/unit_test.hpp>

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <boost/filesystem.hpp>
#include <boost/process.hpp>

#include "cosmlib/file/FileUtil.h"

namespace fs = boost::filesystem;
namespace bp = boost::process;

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

        bp::opstream in;
        bp::ipstream out, err;

        bp::child child(cmd, bp::std_out > out, bp::std_err > err, bp::std_in < in);
        for(auto & str : inputs)
            in << str;

        child.wait();

        std::array<char, 1024> buff;
        out.read(buff.data(), buff.size());
        auto count = out.gcount();
        ret.out.append(buff.data(), count);

        err.read(buff.data(), buff.size());
        count = err.gcount();
        ret.err.append(buff.data(), count);

        return ret;
    }

    ProcessOutput runCommand(std::string const& cmd)
    {
        std::vector<std::string> inputs;
        return runCommand(cmd, inputs);
    }

    std::pair<int, std::string> DiffFile(const std::string& a, const std::string& b)
    {
        std::string           command("/bin/diff -I Unison:SyntaxRevision " + a + " " + b);
        std::array<char, 128> buffer;
        std::string           result;

        FILE* pipe = popen(command.c_str(), "r");
        if (!pipe)
            throw std::runtime_error("Could not execute " + command);
        while (fgets(buffer.data(), 128, pipe) != NULL)
        {
            result += buffer.data();
        }
        auto returnCode = pclose(pipe);

        return std::make_pair(returnCode, result);
    }

    struct OverrideTrustedKey
    {
        OverrideTrustedKey()
        {
            setenv("OVERRIDE_TRUSTED_KEY_DIRECTORY", "/vobs/stage0/qce/stgcore_qce/tests/helpers", 1);
        }
        ~OverrideTrustedKey()
        {
            unsetenv("OVERRIDE_TRUSTED_KEY_DIRECTORY");
        }
    };

    const std::string archPath       = LTXC::Cosmos::FileUtil::getArchPath();
    const std::string exportProgram  = archPath + "/bin/ExportProgram";
    const std::string decryptProgram = archPath + "/bin/DecryptProgram";
}

BOOST_GLOBAL_FIXTURE(OverrideTrustedKey);

BOOST_AUTO_TEST_SUITE(ExportDecryptProgramTest)

BOOST_AUTO_TEST_CASE(Basic)
{
    fs::path testDir = "testFilesDir";

    fs::remove_all(testDir);

    std::string inputUnaFile = "BinChecker/Program/BinChecker.una";

    // Export and encrypt BinChecker
    std::string outputEncryptedProgram = testDir.string() + "/EncryptedBinChecker";
    if (fs::exists(outputEncryptedProgram))
        fs::remove_all(outputEncryptedProgram);

    std::string   command       = exportProgram + " -o " + outputEncryptedProgram + " -e " + inputUnaFile + " -p a12345678";
    ProcessOutput processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.empty());

    // after exporting and encrypting, decrypt program and verify
    std::string outputDecryptedProgram = testDir.string() + "/DecryptedBinChecker";
    if (fs::exists(outputDecryptedProgram))
        fs::remove_all(outputDecryptedProgram);

    command       = decryptProgram + " -o " + outputDecryptedProgram + " " + outputEncryptedProgram + "/Program/BinChecker.una";
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.empty());

    // BinChecker.una
    std::string                 decryptedFile = outputDecryptedProgram + "/Program/BinChecker.una";
    std::string                 originalFile  = "BinChecker/Program/BinChecker.una";
    std::pair<int, std::string> diff          = DiffFile(decryptedFile, originalFile);
    BOOST_TEST(diff.second.empty(), "Errors don't match gold file \n"
                                        << diff.second);
    BOOST_TEST(diff.first == 0);

    // BinChecker.cpp
    decryptedFile = outputDecryptedProgram + "/Libraries/AppsLib/BinChecker.cpp";
    originalFile  = "BinChecker/Libraries/AppsLib/BinChecker.cpp";
    diff          = DiffFile(decryptedFile, originalFile);
    BOOST_TEST(diff.second.empty(), "Errors don't match gold file \n"
                                        << diff.second);
    BOOST_TEST(diff.first == 0);

    // libBinCheckerAppLib.un.so
    BOOST_TEST(fs::exists(outputDecryptedProgram + "/Libraries/AppsLib/x86_64_linux_5.14.0/libBinCheckerAppLib.un.so"));
}

BOOST_AUTO_TEST_CASE(CsvFile)
{
    fs::path testDir = "csvFilesDir";
    fs::remove_all(testDir);

    // Export and encrypt BinChecker
    std::string outputEncryptedProgram = testDir.string() + "/Encrypted";
    if (fs::exists(outputEncryptedProgram))
        fs::remove_all(outputEncryptedProgram);

    std::string   inputUnaFile  = "CsvTest/CsvTest.una";
    std::string   command       = exportProgram + " -o " + outputEncryptedProgram + " -e " + inputUnaFile + " -p a12345678";
    ProcessOutput processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.empty());

    // after exporting and encrypting, decrypt program and verify
    std::string outputDecryptedProgram = testDir.string() + "/Decrypted";
    if (fs::exists(outputDecryptedProgram))
        fs::remove_all(outputDecryptedProgram);

    command       = decryptProgram + " -o " + outputDecryptedProgram + " " + outputEncryptedProgram + "/CsvTest.una";
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.empty());

    // CsvTest.una
    std::string                 decryptedFile = outputDecryptedProgram + "/CsvTest.una";
    std::string                 originalFile  = inputUnaFile;
    std::pair<int, std::string> diff          = DiffFile(decryptedFile, originalFile);
    BOOST_TEST(diff.second.empty(), "Errors don't match gold file \n" + diff.second);
    BOOST_TEST(diff.first == 0);

    // limit.csv
    decryptedFile = outputDecryptedProgram + "/limit.csv";
    originalFile  = "CsvTest/limit.csv";
    diff          = DiffFile(decryptedFile, originalFile);
    BOOST_TEST(diff.second.empty(), "Errors don't match gold file \n" + diff.second);
    BOOST_TEST(diff.first == 0);

    // check limit.csv is partially encrypted
    std::ifstream      file(outputEncryptedProgram + "/limit.csv");
    std::ostringstream buf;
    buf << file.rdbuf();
    std::string str = buf.str();
    BOOST_TEST(str.find("__[") != str.npos);
    BOOST_TEST(str.find("]__") != str.npos);
    BOOST_TEST(str.find("GoodDUT") == str.npos); // encrypted lines

    // test number and name columns are not encrypted
    BOOST_TEST(str.find("CSV File Test") != str.npos);
    BOOST_TEST(str.find("10,") != str.npos);
    BOOST_TEST(str.find("200,") != str.npos);
    BOOST_TEST(str.find("LimitStruct_10,") != str.npos);
    BOOST_TEST(str.find("LimitStruct_200,") != str.npos);

    // not encrypted lines
    int    cnt = 0;
    size_t pos = 0;
    while (1)
    {
        pos = str.find("BadDUT", pos);
        if (pos++ == str.npos)
            break;
        ++cnt;
    }
    BOOST_TEST(cnt == 2);
}

BOOST_AUTO_TEST_SUITE_END()
