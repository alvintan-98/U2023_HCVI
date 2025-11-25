#define BOOST_TEST_MODULE UnisonStartTest

#include "uxi/UxiManager.h"
#include "IsEncryptedFile.h"
#include "include/pstream.h"

#include "GlobalFixture.h"

#include <iostream>
#include <cstdlib>
#include <signal.h>
#include <sys/stat.h>

#include <boost/test/unit_test.hpp>
// #include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>

using namespace std;
using namespace LTXC;

// namespace bpo = boost::program_options;
namespace bfs = boost::filesystem;
namespace ba = boost::algorithm;

//-----------------------------------------------------------------------------
//
// Parses and validates the command-line options
//
//-----------------------------------------------------------------------------

namespace {
    std::string getTesterName(std::string simulatorDir)
    {
        return bfs::path(simulatorDir).filename().string();
    }

    bool copyDir(const bfs::path& source, const bfs::path& destination)
    {
        static const mode_t permissions = S_IRWXU | S_IRWXG;
        try
        {
            if (!bfs::exists(source) || !bfs::is_directory(source))
            {
                std::cerr << "Source directory " << source.string() << " does not exist or is not a directory." << std::endl;
                return false;
            }

            if (bfs::exists(destination))
            {
                std::cerr << "Destination directory " << destination.string() << " already exists." << std::endl;
                return false;
            }

            if (!bfs::create_directories(destination))
            {
                std::cerr << "Unable to create destination directory " << destination.string() << std::endl;
                return false;
            }
            else
                chmod(destination.string().c_str(), permissions);

            for (bfs::directory_iterator file(source); file != bfs::directory_iterator(); ++file)
            {
                bfs::path current(file->path());

                if (bfs::is_directory(current))
                {
                    if (!copyDir(current, destination / current.filename()))
                    {
                        return false;
                    }
                }
                else
                {
                    auto to = destination / current.filename();
                    bfs::copy_file(current, to);
                    chmod(to.string().c_str(), permissions);
                }
            }
        }
        catch (const bfs::filesystem_error& e)
        {
            std::cerr << e.what() << std::endl;
            return false;
        }

        return true;
    }
}

class UnisonStartFixture
{
public:
    UnisonStartFixture()
    {
        signal(SIGCHLD, SIG_IGN); // ignore SIGCHLD to prevent zombies
        setenv("OVERRIDE_TRUSTED_KEY_DIRECTORY", "/vobs/stage0/qce/stgcore_qce/tests/helpers", 1);
    }

    ~UnisonStartFixture()
    {
        unsetenv("OVERRIDE_TRUSTED_KEY_DIRECTORY");
    }
};

BOOST_GLOBAL_FIXTURE(GlobalFixture);

BOOST_FIXTURE_TEST_SUITE(UnisonStartTest, UnisonStartFixture)

BOOST_AUTO_TEST_CASE(StartTest)
{
    std::string releaseName = GlobalFixture::getUnisonRelease();
    std::string buildNumber = GlobalFixture::getBuildNumber();
    std::string releasePath = "/opt/ltx/releases/" + releaseName + "/updates/" + buildNumber + "/" + getenv("ARCH_NAME") + "/customer/bin/";
    string synchroSim = getenv("HOME") ?: "";
    synchroSim += "/synchro_sim";

    auto managerPtr = std::unique_ptr<UxiManager>(new UxiManager("", nullptr, nullptr, nullptr));
    UxiManager& uxiManager = *managerPtr;

    std::string outputPath = GlobalFixture::getTempDir() + "/";
    if (bfs::exists(outputPath))
        bfs::remove_all(outputPath);

    if (!copyDir(bfs::path("/vobs/stage0/qce/stgcore_qce/tests/e2e/AppLibBinChecker"), bfs::path(std::string(outputPath + "copy/BinChecker"))))
        throw runtime_error("Failed to copy source directory 'AppLibBinChecker'");

    std::string topLevelDir = "/vobs/stage0/qce/stgcore_qce/tests/e2e/";
    std::string srcUna = outputPath + "copy/BinChecker/Program/BinChecker.una";
    std::string encryptedUna = topLevelDir + outputPath + "BinChecker/Program/BinChecker.una";
    if (bfs::exists(srcUna) == false)
        throw runtime_error("Source una file does not exist: " + srcUna);


    // get sim
    std::string simDir = uxiManager.testerHost().MakeUnitTestSimulator("/vobs/stage0/qce/stgcore_qce/tests/e2e/unison_config" , std::move(synchroSim) , "", "");
    std::string testerName = getTesterName(simDir);
    uxiManager.setTesterName(testerName);
    BOOST_CHECK(uxiManager.getTesterName() == testerName);
    setenv("LTX_TESTER", testerName.c_str(), 1);

    // run MethodCompiler against copied una file
    {
        std::string command = releasePath + "MethodCompiler -force -f " + srcUna;
        std::cout << "Running MethodCompiler: " << command << std::endl;
        redi::ipstream proc(command, redi::pstreams::pstdout | redi::pstreams::pstderr);

        std::string line;
        std::string output = "";
        while (std::getline(proc.out(), line))
            output += line;
        if (proc.eof() && proc.fail())
            proc.clear();
        BOOST_CHECK(output.find("Successfully compiled all the Dynamic-Linked Method Library files.") != std::string::npos);

        std::string errorOutput = "";
        while (std::getline(proc.err(), line))
            errorOutput += line;
        BOOST_CHECK(errorOutput.empty() == true);
    }

    // export(encrypt) the program
    {
        std::string exportProgram = releasePath + "ExportProgram";
        std::string command = exportProgram + " -e -p SomePass -N -o " + outputPath + "BinChecker " + srcUna;
        std::cout << "Encrypting program: " << command << std::endl;
        system(command.c_str());

        BOOST_CHECK(bfs::exists(encryptedUna) == true);
        BOOST_CHECK(stgcore::Encryption::IsEncryptedFile(encryptedUna) == true);
        BOOST_CHECK(bfs::exists(outputPath + "BinChecker/Program/BinChecker_manifest.xml") == true);
    }

    // Load the encrypted program
    {
        std::cout << "Loading encrypted program: " << encryptedUna << std::endl;
        uxiManager.testerHost().LoadProgram(std::move(releaseName), std::move(encryptedUna), std::move(""), std::move("-noGUI"), std::move(""), 6000);
        while(!uxiManager.testerSession().IsLoaded())
            usleep(1000000);
        BOOST_CHECK(uxiManager.testerSession().IsLoaded() == true);
    }

    // Rebuild the encrypted application library
    {
        auto segment = uxiManager.programSession().GetExpression(std::string("TestProgData.SharedMemorySegment"), Uxi::ExpressionDisplayMode::Value);
        BOOST_CHECK(segment != "");
        std::string command = releasePath + "appLibBuilder +C" + segment + " -force -cflags -fmessage-length=0 BinCheckerAppLib";

        std::cout << "Building Application Library: " << command << std::endl;
        redi::ipstream proc(command, redi::pstreams::pstdout | redi::pstreams::pstderr);

        std::string line;
        std::string output = "";
        while (std::getline(proc.out(), line))
            output += line;
        if (proc.eof() && proc.fail())
            proc.clear();

        BOOST_CHECK(output.find("Unloading") != std::string::npos);
        BOOST_CHECK(output.find("Loading") != std::string::npos);

        std::string errorOutput = "";
        while (std::getline(proc.err(), line))
            errorOutput += line;
        BOOST_CHECK(errorOutput.empty() == true);
    }

    // test running the program
    {
        std::cout << "Running program to add NewFile.cpp into BinCheckerAppLib Application Library" << std::endl;
        std::cout << "Will loop for 10 seconds before either exiting or return tester running state is true" << std::endl;
        bool isRunning = true;
        uxiManager.programSession().Start();
        for (int ii = 0; ii < 10 && isRunning != false; ++ii)
        {
            usleep(1000000);
            isRunning = uxiManager.programSession().IsRunning();
        }
        BOOST_CHECK(isRunning == false);
    }

    // save the test program
    {
        std::cout << "Saving test program..." << std::endl;
        uxiManager.programSession().Save(encryptedUna, true);
        BOOST_CHECK(bfs::exists(encryptedUna + ".bak.01") == true);
        BOOST_CHECK(stgcore::Encryption::IsEncryptedFile(encryptedUna) == true);
        BOOST_CHECK(bfs::exists(topLevelDir + outputPath + "BinChecker/Libraries/AppsLib/NewFile.cpp") == true);
    }

    // validate manifest file and its contents
    {
        std::cout << "After saving, verify that the manifest file contains NewFile.cpp with correct xml attributes" << std::endl;
        bfs::ifstream file(outputPath + "BinChecker/Program/BinChecker_manifest.xml");
        std::string newFileString;
        if (file)
        {
            std::string line;
            while (std::getline(file, line))
            {
                if (line.find("Libraries/AppsLib/NewFile.cpp") != std::string::npos)
                {
                    newFileString = line;
                    break;
                }
            }
        }
        BOOST_CHECK(newFileString.empty() == false);
        BOOST_CHECK(newFileString.find("key=\"CPPSource\"") != std::string::npos);
        BOOST_CHECK(newFileString.find("encrypt=\"true\"") != std::string::npos);
    }

    // validate gold files
    {
        std::cout << "After Running, verify that the DisplayCell output log file matches the gold file" << std::endl;
        {
            bfs::ifstream binCheckerLog(topLevelDir + outputPath + "BinChecker.log");
            bfs::ifstream binCheckerGold("/vobs/stage0/qce/stgcore_qce/tests/e2e/goldfile.log");
            std::string contentsLog((std::istreambuf_iterator<char>(binCheckerLog)), std::istreambuf_iterator<char>());
            std::string contentsGold((std::istreambuf_iterator<char>(binCheckerGold)), std::istreambuf_iterator<char>());
            BOOST_CHECK(ba::equals(contentsLog, contentsGold) == true);
        }

        {
            bfs::ifstream bifLog(topLevelDir + outputPath + "BIF_IO_test.log");
            bfs::ifstream bifGold("/vobs/stage0/qce/stgcore_qce/tests/e2e/BIF.gold");
            std::string contentsLog((std::istreambuf_iterator<char>(bifLog)), std::istreambuf_iterator<char>());
            std::string contentsGold((std::istreambuf_iterator<char>(bifGold)), std::istreambuf_iterator<char>());
            BOOST_CHECK(ba::equals(contentsLog, contentsGold) == true);
        }
    }

    uxiManager.testerHost().Kill("");
    unsetenv("LTX_TESTER");
}

BOOST_AUTO_TEST_SUITE_END()
