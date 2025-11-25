#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <boost/process.hpp>

#include "encryption/EncryptionInterface.h"
#include "encryption/IsEncryptedFile.h"

namespace fs = boost::filesystem;
namespace bp = boost::process;

#include <iostream>
#include <fstream>
#include <set>

using namespace std;

fs::path    testDir             = fs::read_symlink("/proc/self/exe").parent_path();
std::string customerDir         = std::getenv("CUSTOMER_DIR") ?: "";
std::string targetName          = std::getenv("TARGET_NAME") ?: "";
std::string executable          = customerDir + "/bin/ExportProgram ";
std::string unaFile             = fs::path(testDir / "BinChecker" / "Program" / "BinChecker.una").string();
std::string outputDir           = fs::path(testDir / "output").string() + "/";
std::string manifestFile        = fs::path(testDir / "BinChecker" / "Program" / "BinChecker_manifest.xml").string();
// *_manifest.xml.dis file is used to copy over to _manifest.xml for testing purposes.
std::string manifestDisFile     = fs::path(testDir / "BinChecker" / "Program" / "BinChecker_manifest.xml.dis").string();
std::string tpraFileSource      = std::string("/opt/ltx/releases/" + targetName + "/tpra_files/LatestBuild.tpra");
std::string tpraFileDest        = fs::path(testDir / "BinChecker" / "Program" / "BinChecker.tpra").string();
std::string ARCH_NAME           = std::getenv("ARCH_NAME") ?: "";

namespace {
    static bool debug = true;
    struct SetEnvCxt
    {
        SetEnvCxt(const char* env, const char* value)
            : envName(env)
        {
            setenv(env, value, 1);
        }
        ~SetEnvCxt() { unsetenv(envName.c_str()); }

        std::string envName;
    };

    int DiffFile(const std::string& a, const std::string& b)
    {
        std::string diff = "/bin/diff -b";
        std::string           command(diff + " " + a + " " + b);
        std::array<char, 128> buffer;

        FILE* pipe = popen(command.c_str(), "r");
        if (!pipe)
            throw runtime_error("Could not execute " + command);
        auto returnCode = pclose(pipe);

        return returnCode;
    }

    bool CheckWord(std::string filename, std::string search)
    {
        int           offset;
        std::string   line;
        std::ifstream file;
        file.open(filename.c_str());

        if (!file.is_open())
            throw std::runtime_error("Unable to open: \n" + filename);
        if (file.is_open())
        {
            while (!file.eof())
            {
                getline(file, line);
                if ((offset = line.find(search.c_str(), 0)) != std::string::npos)
                    return true;
            }
            file.close();
        }
        return false;
    }

    struct ProcessOutput
    {
        std::string out, err;
    };

    // Runs a command, splits out stderr and stdout,
    // replaces the HostId in the string with HOSTID
    ProcessOutput runCommand(std::string const& cmd, std::vector<std::string> const& inputs)
    {
        ProcessOutput ret {};
        if (debug)
            std::cout << "Running command: " << cmd << "\n";

        bp::opstream in;
        bp::ipstream out, err;

        bp::child child(cmd, bp::std_out > out, bp::std_err > err, bp::std_in < in);
        for (auto& str : inputs)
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

    struct ExportedFile
    {
        std::string path;
        // encrypted:
        //      exported files: true means that the file is encrypted
        //      manifest files: true means that "<encryption>true</encryption>" exists in manifest file
        bool        encrypted;
        bool        exists;
        std::string expectedManString;
    };

    void VerifyManifest(ExportedFile expectedManFile, fs::path outputProgram)
    {
        fs::path manFilePath = fs::path(outputProgram) / "BinChecker" / expectedManFile.path;

        BOOST_TEST(fs::exists(manFilePath) == expectedManFile.exists);
        BOOST_TEST(stgcore::Encryption::IsEncryptedFile(manFilePath.string()) == false);
        BOOST_TEST(CheckWord(manFilePath.string(), "<encryption>true</encryption>") == expectedManFile.encrypted);
    }

    void VerifyFile(ExportedFile file, fs::path outputProgram, std::string relativeManPath)
    {
        fs::path fpath = fs::path(outputProgram) / "BinChecker" / file.path;
        fs::path manFilePath = fs::path(outputProgram) / "BinChecker" / relativeManPath;

        BOOST_TEST(fs::exists(fpath) == file.exists);
        if (file.exists)
            BOOST_TEST(stgcore::Encryption::IsEncryptedFile(fpath.string()) == file.encrypted);
        BOOST_TEST(CheckWord(manFilePath.string(), file.expectedManString) == true);
    }
}

BOOST_AUTO_TEST_SUITE(ExportProgramTest)

BOOST_AUTO_TEST_CASE(Setup)
{
    std::cout << "Begin Setup" << std::endl;
    fs::permissions(manifestDisFile, fs::add_perms | fs::owner_write | fs::group_write | fs::others_write);
    if (fs::exists(outputDir))
    {
        fs::permissions(outputDir, fs::add_perms | fs::owner_write | fs::group_write | fs::others_write);
        fs::remove_all(outputDir);
    }

    fs::create_directory(outputDir);
    fs::permissions(outputDir, fs::add_perms | fs::owner_write | fs::group_write | fs::others_write);

    // copy over current target release .tpra file to BinChecker/Program/BinChecker.tpra
    if (fs::exists(tpraFileSource))
        fs::copy_file(tpraFileSource, tpraFileDest, fs::copy_options::overwrite_existing);
    else
        BOOST_FAIL(tpraFileSource + " does not exist.");
    std::cout << "End Setup" << std::endl;
}


BOOST_AUTO_TEST_CASE(BasicNonEncr)
{
    std::cout << "Begin BasicNonEncr test" << std::endl;
    if (fs::exists(manifestFile))
        fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));

    std::string outputProgram = outputDir + "BasicNonEncr/";
    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    std::string command = executable + " -o " + outputProgram + "BinChecker " + unaFile;
    if (debug)
        std::cout << command << std::endl;
    ProcessOutput processOutput = runCommand(command);
    if (!processOutput.err.empty())
    {
        BOOST_TEST_INFO(processOutput.err);
        BOOST_TEST(false); // automatically fail if output error is not empty
    }

    ExportedFile expectedManFile {"Program/BinChecker_manifest.xml", false, true, ""};

    // verify newly written manifest file
    BOOST_TEST_CONTEXT("Manifest file failure: " << outputProgram << "BinChecker/" << expectedManFile.path)
    {
        VerifyManifest(expectedManFile, outputProgram);
    }

    std::vector<ExportedFile> expectedFiles {
        {"Libraries/AppsLib/BinChecker.cpp", false, true,
         "<file exists=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/BinChecker.cpp</file>"},
        {"Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so", false, false,
         "<file require=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so</file>"},
        {"Program/BinChecker.tpra", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/BinChecker.tpra</file>"},
        {"Program/BinChecker.una", false, true,
         "<file exists=\"true\" require=\"true\" encrypt=\"true\" key=\"Program\">Program/BinChecker.una</file>"},
        {"Program/Watermark.txt", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/Watermark.txt</file>"}};

    // verify exported files
    for (auto const& file : expectedFiles)
        BOOST_TEST_CONTEXT("Expected file failure: " << file.path)
        {
            VerifyFile(file, outputProgram, expectedManFile.path);
        }

    fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));
    std::cout << "End BasicNonEncr test" << std::endl;
}

BOOST_AUTO_TEST_CASE(BasicEncr)
{
    std::cout << "Begin BasicEncr test" << std::endl;
    if (fs::exists(manifestFile))
        fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));


    std::string outputProgram = outputDir + "BasicEncr/";
    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    SetEnvCxt cxt("OVERRIDE_TRUSTED_KEY_DIRECTORY", "..");

    std::string command = executable + " -e -N -p SomePass -o " + outputProgram + "BinChecker " + unaFile;
    if (debug)
        std::cout << command << std::endl;
    ProcessOutput processOutput = runCommand(command);
    if (!processOutput.err.empty())
    {
        BOOST_TEST_INFO(processOutput.err);
        BOOST_TEST(false); // automatically fail if output error is not empty
    }

    ExportedFile expectedManFile {"Program/BinChecker_manifest.xml", true, true, ""};

    // verify newly written manifest file
    BOOST_TEST_CONTEXT("Manifest file failure: " << outputProgram << "BinChecker/" << expectedManFile.path)
    {
        VerifyManifest(expectedManFile, outputProgram);
    }

    std::vector<ExportedFile> expectedFiles {
        {"Libraries/AppsLib/BinChecker.cpp", true, true,
         "<file exists=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/BinChecker.cpp</file>"},
        {"Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so", true, false,
         "<file require=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so</file>"},
        {"Program/BinChecker.tpra", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/BinChecker.tpra</file>"},
        {"Program/BinChecker.una", true, true,
         "<file exists=\"true\" require=\"true\" encrypt=\"true\" key=\"Program\">Program/BinChecker.una</file>"},
        {"Program/Watermark.txt", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/Watermark.txt</file>"}};

    // verify exported files
    for (auto const& file : expectedFiles)
        BOOST_TEST_CONTEXT("Expected file failure: " << file.path)
        {
            VerifyFile(file, outputProgram, expectedManFile.path);
        }

    fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));
    std::cout << "End BasicEncr test" << std::endl;
}

BOOST_AUTO_TEST_CASE(TarFileNonEncr)
{
    std::cout << "Begin TarFileNonEncr test" << std::endl;
    if (fs::exists(manifestFile))
        fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));

    std::string outputProgram = outputDir + "TarFileNonEncr/";
    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    std::string command = executable + " -t " + outputProgram + "tarfile.tar.gz " + unaFile;
    if (debug)
        std::cout << command << std::endl;
    ProcessOutput processOutput = runCommand(command);
    if (!processOutput.err.empty())
    {
        BOOST_TEST_INFO(processOutput.err);
        BOOST_TEST(false); // automatically fail if output error is not empty
    }

    fs::path tarPath = fs::path(outputProgram) / "tarfile.tar.gz";
    BOOST_REQUIRE(fs::exists(tarPath));

    // comand to untar the .tar.gz file
    command = "tar -xzf " + tarPath.string() + " -C " + outputProgram + "/.";
    if (debug)
        std::cout << command << std::endl;
    processOutput = {};
    processOutput = runCommand(command);

    ExportedFile expectedManFile {"Program/BinChecker_manifest.xml", false, true, ""};

    // verify newly written manifest file
    BOOST_TEST_CONTEXT("Manifest file failure: " << outputProgram << "BinChecker/" << expectedManFile.path)
    {
        VerifyManifest(expectedManFile, outputProgram);
    }

    std::vector<ExportedFile> expectedFiles {
        {"Libraries/AppsLib/BinChecker.cpp", false, true,
         "<file exists=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/BinChecker.cpp</file>"},
        {"Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so", false, false,
         "<file require=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so</file>"},
        {"Program/BinChecker.tpra", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/BinChecker.tpra</file>"},
        {"Program/BinChecker.una", false, true,
         "<file exists=\"true\" require=\"true\" encrypt=\"true\" key=\"Program\">Program/BinChecker.una</file>"},
        {"Program/Watermark.txt", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/Watermark.txt</file>"}};

    // verify exported files
    for (auto const& file : expectedFiles)
        BOOST_TEST_CONTEXT("Expected file failure: " << file.path)
        {
            VerifyFile(file, outputProgram, expectedManFile.path);
        }
    std::cout << "End TarFileNonEncr test" << std::endl;
}

BOOST_AUTO_TEST_CASE(TarFileEncr)
{
    std::cout << "Begin TarFileEncr test" << std::endl;
    if (fs::exists(manifestFile))
        fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));

    std::string outputProgram = outputDir + "TarFileEncr/";
    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    SetEnvCxt cxt("OVERRIDE_TRUSTED_KEY_DIRECTORY", "..");

    std::string command = executable + " -e -N -p SomePass -t " + outputProgram + "tarfile.tar.gz " + unaFile;
    if (debug)
        std::cout << command << std::endl;
    ProcessOutput processOutput = runCommand(command);
    if (!processOutput.err.empty())
    {
        BOOST_TEST_INFO(processOutput.err);
        BOOST_TEST(false); // automatically fail if output error is not empty
    }

    fs::path tarPath = fs::path(outputProgram) / "tarfile.tar.gz";
    BOOST_REQUIRE(fs::exists(tarPath));

    // comand to untar the .tar.gz file
    command = "tar -xzf " + tarPath.string() + " -C " + outputProgram + "/.";
    if (debug)
        std::cout << command << std::endl;
    processOutput = {};
    processOutput = runCommand(command);

    ExportedFile expectedManFile {"Program/BinChecker_manifest.xml", true, true, ""};

    // verify newly written manifest file
    BOOST_TEST_CONTEXT("Manifest file failure: " << outputProgram << "BinChecker/" << expectedManFile.path)
    {
        VerifyManifest(expectedManFile, outputProgram);
    }

    std::vector<ExportedFile> expectedFiles {
        {"Libraries/AppsLib/BinChecker.cpp", true, true,
         "<file exists=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/BinChecker.cpp</file>"},
        {"Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so", true, false,
         "<file require=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so</file>"},
        {"Program/BinChecker.tpra", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/BinChecker.tpra</file>"},
        {"Program/BinChecker.una", true, true,
         "<file exists=\"true\" require=\"true\" encrypt=\"true\" key=\"Program\">Program/BinChecker.una</file>"},
        {"Program/Watermark.txt", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/Watermark.txt</file>"}};

    // verify exported files
    for (auto const& file : expectedFiles)
        BOOST_TEST_CONTEXT("Expected file failure: " << file.path)
        {
            VerifyFile(file, outputProgram, expectedManFile.path);
        }
    std::cout << "End TarFileEncr test" << std::endl;
}

BOOST_AUTO_TEST_CASE(Logfile)
{
    std::cout << "Begin Logfile test" << std::endl;
    if (fs::exists(manifestFile))
        fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));

    std::string outputProgram = outputDir + "Logfile/";
    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    std::string command = executable + " -o " + outputProgram + "BinChecker -l " + outputProgram + "logfile.txt " + unaFile;
    if (debug)
        std::cout << command << std::endl;
    ProcessOutput processOutput = runCommand(command);
    if (!processOutput.err.empty())
    {
        BOOST_TEST_INFO(processOutput.err);
        BOOST_TEST(false); // automatically fail if output error is not empty
    }

    fs::path logPath = fs::path(outputProgram) / "logfile.txt";

    BOOST_REQUIRE(fs::exists(logPath));

    std::string logGoldFile = "../logfile.txt.gold";
    BOOST_TEST_INFO("Logging gold file failed " << logPath.string() << " " << logGoldFile);
    BOOST_REQUIRE(DiffFile(logPath.string(), logGoldFile) == 0);
    std::cout << "End Logfile test" << std::endl;
}

BOOST_AUTO_TEST_CASE(ConfigEncr)
{
    std::cout << "Begin ConfigEncr test" << std::endl;
    if (fs::exists(manifestFile))
        fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));


    std::string outputProgram = outputDir + "ConfigEncr/";
    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    // [export]
    // unencrypted_files = ["*.cpp"]
    SetEnvCxt configCxt("EXPORT_CONFIG_OVERRIDE", "../local_options.cfg");
    SetEnvCxt keyCxt("OVERRIDE_TRUSTED_KEY_DIRECTORY", "..");

    std::string command = executable + " -e -N -p SomePass -o " + outputProgram + "BinChecker " + unaFile;
    if (debug)
        std::cout << command << std::endl;
    ProcessOutput processOutput = runCommand(command);
    if (!processOutput.err.empty())
    {
        BOOST_TEST_INFO(processOutput.err);
        BOOST_TEST(false); // automatically fail if output error is not empty
    }

    ExportedFile expectedManFile {"Program/BinChecker_manifest.xml", true, true, ""};

    // verify newly written manifest file
    BOOST_TEST_CONTEXT("Manifest file failure: " << outputProgram << "BinChecker/" << expectedManFile.path)
    {
        VerifyManifest(expectedManFile, outputProgram);
    }

    std::vector<ExportedFile> expectedFiles {
        {"Libraries/AppsLib/BinChecker.cpp", false, true,
         "<file exists=\"true\" key=\"CPPSource\">Libraries/AppsLib/BinChecker.cpp</file>"},
        {"Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so", true, false,
         "<file require=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so</file>"},
        {"Program/BinChecker.tpra", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/BinChecker.tpra</file>"},
        {"Program/BinChecker.una", true, true,
         "<file exists=\"true\" require=\"true\" encrypt=\"true\" key=\"Program\">Program/BinChecker.una</file>"},
        {"Program/Watermark.txt", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/Watermark.txt</file>"}};

    // verify exported files
    for (auto const& file : expectedFiles)
        BOOST_TEST_CONTEXT("Expected file failure: " << file.path)
        {
            VerifyFile(file, outputProgram, expectedManFile.path);
        }

    fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));
    std::cout << "End ConfigEncr test" << std::endl;
}

/*
    manifestDisFile: <unit_test_dir>/BinChecker/Program/BinChecker_manifest.xml.dis
    The manifest file being tested contains the following string:
        "<file exists="true" encrypt="true" key="Program">Program/BinChecker.una</file>"
    What is incorrect about it is that it should also contain: require="true"
    When written out, the string should contain the following with the added require xml attribute:
        "<file exists=\"true\" require=\"true\" encrypt=\"true\" key=\"Program\">Program/BinChecker.una</file>"
*/
BOOST_AUTO_TEST_CASE(Manifest)
{
    std::cout << "Begin Manifest test" << std::endl;
    BOOST_REQUIRE(fs::exists(manifestDisFile));
    fs::copy_file(manifestDisFile, manifestFile, fs::copy_options::overwrite_existing);
    BOOST_REQUIRE(fs::exists(manifestFile));

    std::string outputProgram = outputDir + "Manifest/";
    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    std::string command = executable + " -o " + outputProgram + "BinChecker " + unaFile;
    if (debug)
        std::cout << command << std::endl;
    ProcessOutput processOutput = runCommand(command);
    if (!processOutput.err.empty())
    {
        BOOST_TEST_INFO(processOutput.err);
        BOOST_TEST(false); // automatically fail if output error is not empty
    }

    ExportedFile expectedManFile {"Program/BinChecker_manifest.xml", false, true, ""};

    // verify newly written manifest file
    BOOST_TEST_CONTEXT("Manifest file failure: " << outputProgram << "BinChecker/" << expectedManFile.path)
    {
        VerifyManifest(expectedManFile, outputProgram);
    }

    std::vector<ExportedFile> expectedFiles {
        {"Libraries/AppsLib/BinChecker.cpp", false, true,
         "<file exists=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/BinChecker.cpp</file>"},
        {"Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so", true, false,
         "<file require=\"true\" encrypt=\"true\" key=\"CPPSource\">Libraries/AppsLib/" + ARCH_NAME + "/libBinCheckerAppLib.un.so</file>"},
        {"Program/BinChecker.tpra", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/BinChecker.tpra</file>"},
        {"Program/BinChecker.una", false, true,
         "<file exists=\"true\" require=\"true\" encrypt=\"true\" key=\"Program\">Program/BinChecker.una</file>"},
        {"Program/Watermark.txt", false, true,
         "<file exists=\"true\" require=\"true\" key=\"Program\">Program/Watermark.txt</file>"}};

    // verify exported files
    for (auto const& file : expectedFiles)
        BOOST_TEST_CONTEXT("Expected file failure: " << file.path)
        {
            VerifyFile(file, outputProgram, expectedManFile.path);
        }

    BOOST_TEST_INFO("Failed to find __AdapterBoard in " << (fs::path(outputProgram) / "BinChecker" / "Program" / "BinChecker.una").string());
    BOOST_TEST(CheckWord((fs::path(outputProgram) / "BinChecker" / "Program" / "BinChecker.una").string(), "__AdapterBoard"));

    fs::remove(manifestFile);
    BOOST_REQUIRE(!fs::exists(manifestFile));
    std::cout << "End Manifest test" << std::endl;
}

//Negative testing
BOOST_AUTO_TEST_CASE(NegativeTesting)
{
    std::cout << "Begin NegativeTesting test" << std::endl;
    fs::copy_file(manifestDisFile, manifestFile, fs::copy_options::overwrite_existing);
    fs::permissions(manifestFile, fs::remove_perms | fs::owner_write | fs::group_write | fs::others_write);

    std::string outputProgram = outputDir + "NegativeTesting/";
    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    BOOST_REQUIRE(fs::exists(manifestDisFile));
    std::string unittestEnc = " --unittest one -e -p SomeUnitTestPass ";

    std::string   command       = executable + " -t output/NegativeTesting/tarfile -l output/NegativeTesting/logfile.txt" + unittestEnc + " -o output/NegativeTesting/BinChecker BinChecker/Program/BinChecker.una";
    ProcessOutput processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: Cannot overwrite existing manifest file:") != std::string::npos);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    fs::permissions(manifestFile, fs::remove_perms | fs::owner_read | fs::group_read | fs::others_read);
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: Failed to read file: ") != std::string::npos);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    fs::permissions(manifestFile, fs::add_perms | fs::owner_read | fs::group_read | fs::others_read);
    fs::permissions(manifestFile, fs::add_perms | fs::owner_write | fs::group_write | fs::others_write);

    fs::permissions(outputDir, fs::remove_perms | fs::owner_write | fs::group_write | fs::others_write);
    command       = executable + " -t output/NegativeTesting/tarfile" + unittestEnc + " -o /dev/null BinChecker/Program/BinChecker.una";
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_REQUIRE(!fs::exists(outputProgram));
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: Permissions do not allow writing: ") != std::string::npos);

    command       = executable + " -l output/NegativeTesting/logfile.txt" + unittestEnc + " -o /dev/null BinChecker/Program/BinChecker.una";
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: Permissions do not allow writing: ") != std::string::npos);

    fs::permissions(outputDir, fs::add_perms | fs::owner_write | fs::group_write);

    command       = executable + " -t -l output/NegativeTesting/logfile.txt" + unittestEnc + " -o output/NegativeTesting/BinChecker BinChecker/Program/BinChecker.una";
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: the required argument for option '--tarfile' is missing") != std::string::npos);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    command       = executable + " -o output/NegativeTesting/BinChecker /dev/null";
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: Parsing Unison program failed:") != std::string::npos);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    command       = executable + " -o output/NegativeTesting/BinChecker" + unittestEnc + "";
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: input test program filename option missing") != std::string::npos);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    command       = executable + " -o output/NegativeTesting/BinChecker \"\"";
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Error: input test program filename option is empty") != std::string::npos);
    BOOST_REQUIRE(!fs::exists(outputProgram));

    // check error if master key file doesn't exist
    setenv("UNIT_TEST_ALT_PATH_FOR_TRUSTED_KEY_BIN_FILE", "/vobs/src/test_program/utils/export_program_cli/unit_test/altkey_missing.bin", 1);
    command = executable + unittestEnc + " -o output/NegativeTesting/BinChecker BinChecker/Program/BinChecker.una";
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_TEST_CONTEXT(processOutput.err)
    {
        BOOST_REQUIRE(processOutput.err.find("Required file \"" + stgcore::Encryption::TrustedKeyFilename() + "\" does not exist.") != std::string::npos);
        BOOST_REQUIRE(processOutput.err.find("The file is generated using program GenerateTrustedKey.") != std::string::npos);
    }
    BOOST_REQUIRE(!fs::exists(outputProgram + "BinChecker/Program"));

    // check if can't read master key file
    fs::path lockedFile(outputDir + "altkey_locked.bin");
    setenv("UNIT_TEST_ALT_PATH_FOR_TRUSTED_KEY_BIN_FILE", fs::absolute(lockedFile).string().c_str(), 1);
    BOOST_REQUIRE(!fs::exists(lockedFile));
    std::ofstream ofs(lockedFile.string());
    BOOST_REQUIRE(ofs.is_open());
    ofs << "some garbage" << std::endl;
    ofs.close();
    BOOST_REQUIRE(fs::exists(lockedFile));
    fs::permissions(lockedFile, fs::remove_perms | fs::owner_read | fs::group_read | fs::others_read);
    command = executable + unittestEnc + " -o output/NegativeTesting/BinChecker BinChecker/Program/BinChecker.una";
    processOutput = {};
    processOutput = runCommand(command);
    BOOST_TEST_INFO(processOutput.err);
    BOOST_REQUIRE(processOutput.err.find("Cannot open file \"" + stgcore::Encryption::TrustedKeyFilename() + "\"") != std::string::npos);
    BOOST_REQUIRE(!fs::exists(outputProgram + "BinChecker/Program"));

    // cleanup master key
    unsetenv("UNIT_TEST_ALT_PATH_FOR_TRUSTED_KEY_BIN_FILE");
    fs::remove(lockedFile);
    BOOST_REQUIRE(!fs::exists(lockedFile));

    command = executable + " -o output/NegativeTesting/BinChecker BinChecker/Program/BinChecker.una";
    processOutput = runCommand(command);
    BOOST_REQUIRE(fs::exists(outputProgram + "BinChecker/Program"));
    std::cout << "End NegativeTesting test" << std::endl;
}

BOOST_AUTO_TEST_SUITE_END()
