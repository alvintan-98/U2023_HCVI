#define BOOST_TEST_MODULE EvxaUnitTest
#include <boost/test/included/unit_test.hpp>

#include "Fixtures.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <iostream>

#include <boost/filesystem.hpp>
#include <boost/chrono.hpp>
#include <boost/interprocess/sync/file_lock.hpp>
#include <thread>
#include <chrono>

// restart_tester test plan
// ------------------------
// - restart_tester: utlmon get started
// - kill tester: utlmon gets killed
// - usage: output comes out
// - tester link management: /opt/ltx/testers link gets created and removed

// variants
// --------
// - simulation vs tester (run by hand on tester)
// - no previous session vs previous session (TpraTest)
// - remote session vs local session (manual)
// - different processes running (manual)
// - TPRA and different releases (TpraTest)
// - ima (manual)
// - hung processes (hang option and non-hang option) (manual)
// - negative: multiple restart_tester running  (NegativeMultipleInstance)
// - negative: simulator on tester (TesterTests, run by hand on tester)
// - negative: kill tester without permission (manual)


bool verbose = true;
using namespace std;
using namespace LTXC;
namespace fs = boost::filesystem;

std::string restartPath = "/vobs/release/" + Cosmos::FileUtil::getArchName() + "/com/restart_tester";

class RestartTesterFixture
{
public:
    RestartTesterFixture() 
    : simulator()
    , basicArgs({"restart_tester", testerName()})
    , testerLink("/opt/ltx/testers/" + testerName())
    , releaseName(Cosmos::FileUtil::getTargetName())
    , buildNumber(Cosmos::FileUtil::getBuildNumber())
    {
        if (verbose)
            basicArgs.push_back("-v");
        basicKillArgs = basicArgs;
        basicKillArgs.push_back("-k");
    }
    ~RestartTesterFixture() {}

    CreateSimulator simulator;
    std::string simulatorName() { return simulator.simulatorName; }
    std::string testerName() { return simulator.testerName; }
    std::vector<std::string> basicArgs;
    std::vector<std::string> basicKillArgs;
    std::string testerLink;
    string releaseName;
    string buildNumber;

    unsigned int ProcessIsRunningForTester(std::string const &process, std::string const& tester);
    void CheckRunningReleaseAndBuildNumber(unsigned int pid, std::string const& expectedRelease, std::string const& expectedBuildNumber);

};

namespace
{
bool isFileReady(const std::string& filePath) {
    if (boost::filesystem::exists(filePath)) {
        try {
            // Try to lock the file exclusively
            boost::interprocess::file_lock lock(filePath.c_str());
            if (lock.try_lock()) {
                // File exists and is not locked, now check if it's ready to be read
                std::ifstream file(filePath);
                if (file.is_open()) {
                    file.close();
                    lock.unlock();
                    return true;  // File is ready and can be opened
                }
            }
        } catch (const boost::interprocess::interprocess_exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    return false;
}

bool waitForEitherFile(const std::string& filePath1, const std::string& filePath2) {
    const int timeout_seconds = 30;
    auto start = boost::chrono::steady_clock::now();

    while (boost::chrono::duration_cast<boost::chrono::seconds>(
               boost::chrono::steady_clock::now() - start).count() < timeout_seconds) {

        if (isFileReady(filePath1) || isFileReady(filePath2)) {
            return true;  // One of the files is ready
        }

        // Sleep for a short time before trying again
        usleep(500000);
        //boost::this_thread::sleep_for(boost::chrono::milliseconds(500));
    }

    // Timeout
    return false;
}

}

// only works for processes where the tester name shows up in the command line, e.g. utlmon and utlrt
unsigned int RestartTesterFixture::ProcessIsRunningForTester(std::string const &process, std::string const& tester)
{
    std::vector<unsigned int> pids = Cosmos::ProcessInfo::getProcessIds(process);
    for (unsigned int pid : pids)
        if (Cosmos::ProcessInfo::getCommandLine(pid).find(testerName()) != string::npos)
            return pid;
    return 0;
}

void RestartTesterFixture::CheckRunningReleaseAndBuildNumber(unsigned int pid, std::string const& expectedRelease, std::string const& expectedBuildNumber)
{
    std::string releaseName, buildNumber;
    std::string exeLink = "/proc/" + to_string(pid) + "/exe";
    boost::system::error_code ec;
    auto path = fs::read_symlink(exeLink, ec);
    BOOST_TEST(!path.empty());
    Cosmos::FileUtil::parsePath(path.string(), releaseName, buildNumber);
    BOOST_TEST(expectedRelease == releaseName);
    BOOST_TEST(expectedBuildNumber == buildNumber);
}

BOOST_FIXTURE_TEST_SUITE(RestartTesterTest, RestartTesterFixture)

BOOST_AUTO_TEST_CASE(UsageTest)
{
    Cosmos::ProcessInfo::ExecuteResults res;
    std::vector<std::string> args = {"restart_tester", "-h"};
    boost::system::error_code ec;
    fs::remove("usage.txt", ec);
    res = Cosmos::ProcessInfo::executeUnisonProcess(restartPath, args, true, "usage.txt");
    BOOST_TEST(res.status == 1);
    std::ifstream t("usage.txt");
    std::stringstream buffer;
    buffer << t.rdbuf();
    BOOST_TEST(buffer.str().find("Usage:") != string::npos);
}

BOOST_AUTO_TEST_CASE(TpraTest)
{
    std::cout << "START TpraTest" << std::endl;

    std::string release = "U2023";
    fs::path releasePath = fs::path("/opt/ltx/releases") / release / "updates";
    if (fs::exists(releasePath))
    {
        //BOOST_TEST(fs::exists(testerLink) == false);
        std::string portFile1 = testerLink + "/ports/utl_nic_host";
        std::string portFile2 = testerLink + "/ports/utlnic";
        std::string updateNumber;
        for (const auto & entry : fs::directory_iterator(releasePath))
        {
            updateNumber = entry.path().filename().string();
            break;
        }
        fs::path tpraFile = fs::path("/opt/ltx/releases") / release / "tpra_files" / (updateNumber + ".tpra");
        BOOST_TEST(!updateNumber.empty());
        Cosmos::ProcessInfo::ExecuteResults res;
        std::vector<std::string> args;
        // USING RESTART TESTER TO START IN A TPRA RELEASE, RESTART IN THE DEFAULT RELEASE AND THEN STOP
        args = basicArgs;
        args.push_back("-tpra");
        args.push_back(tpraFile.string());
        std::cout << "Calling restart tester with TPRA: " << testerName() << std::endl;

        res = Cosmos::ProcessInfo::executeUnisonProcess(restartPath, args, true);
        BOOST_TEST(waitForEitherFile(portFile1, portFile2));
        BOOST_TEST(res.status == 0);
        int utlmon_pid = ProcessIsRunningForTester("utlmon", testerName());
        BOOST_TEST(utlmon_pid != 0);
        BOOST_TEST(fs::exists(testerLink) == true);
        CheckRunningReleaseAndBuildNumber(utlmon_pid, release, updateNumber);

        std::cout << "Calling restart tester: " << testerName() << std::endl;
        res = Cosmos::ProcessInfo::executeUnisonProcess(restartPath, basicArgs, true);
        BOOST_TEST(waitForEitherFile(portFile1, portFile2));
        int new_utlmon_pid = ProcessIsRunningForTester("utlmon", testerName());
        BOOST_TEST(res.status == 0);
        BOOST_TEST(new_utlmon_pid != 0);
        BOOST_TEST(new_utlmon_pid != utlmon_pid);
        BOOST_TEST(fs::exists(testerLink) == true);
        CheckRunningReleaseAndBuildNumber(new_utlmon_pid, releaseName, buildNumber);
        
        std::cout << "Calling restart tester -kill: " << testerName() << std::endl;
        res = Cosmos::ProcessInfo::executeUnisonProcess(restartPath, basicKillArgs, true);
        BOOST_TEST(res.status == 0);
 
        while (ProcessIsRunningForTester("restart_tester", testerName()) != 0)
        usleep(100000);

        BOOST_TEST(ProcessIsRunningForTester("utlmon", testerName()) == 0);
        if (!Cosmos::FileUtil::runningOnTester())
            BOOST_TEST(fs::exists(testerLink) == false);
   }
}

// The following test was found to be causing intermittent build failures.
// Attempts to make it work consistently have failed.
#ifdef NOT_RELIABLE
BOOST_AUTO_TEST_CASE(NegativeMultipleInstance)
{
    Cosmos::ProcessInfo::ExecuteResults res;
    std::vector<std::string> args;
    static string logfile = "fail_multiple.txt";

    // Make certain it's not already running
    while (ProcessIsRunningForTester("restart_tester", testerName()) != 0)
        usleep(100000);

    // Start restart_tester, don't wait
    args = basicArgs;
    res = Cosmos::ProcessInfo::executeUnisonProcess(restartPath, args, false);

    // Give the first restart_tester time to get past the multiple instance test.
    // Otherwise the first one will fail instead of the second one.
    sleep(2);

    // Start restart_tester again, this one should fail
    boost::system::error_code ec;
    fs::remove(logfile, ec);
    res = Cosmos::ProcessInfo::executeUnisonProcess(restartPath, args, true, logfile);
    cout << "second restart_tester pid " << res.pid << endl;
    BOOST_TEST(res.status == 1);
    std::ifstream t(logfile);
    std::stringstream buffer;
    buffer << t.rdbuf();
    cout << buffer.str() << endl;
    BOOST_TEST(buffer.str().find("Multiple instance of restart_tester are concurrently running for this tester. Please wait until all those instances finish.") != string::npos);

    // wait for first restart_tester to complete
    while (ProcessIsRunningForTester("restart_tester", testerName()) != 0)
        usleep(100000);

    // kill session
    res = Cosmos::ProcessInfo::executeUnisonProcess(restartPath, basicKillArgs, true);
    BOOST_TEST(res.status == 0);
    BOOST_TEST(ProcessIsRunningForTester("utlmon", testerName()) == 0);
    if (!Cosmos::FileUtil::runningOnTester())
        BOOST_TEST(fs::exists(testerLink) == false);
}
#endif

BOOST_AUTO_TEST_CASE(TesterOnlyTests)
{ 
    if (!Cosmos::FileUtil::runningOnTester())
        return;

    Cosmos::ProcessInfo::ExecuteResults res;
    std::vector<std::string> args({"restart_tester", simulatorName()});
    static string logfile = "fail_tester.txt";
    boost::system::error_code ec;
    fs::remove(logfile, ec);
    res = Cosmos::ProcessInfo::executeUnisonProcess(restartPath, args, true, logfile);
    BOOST_TEST(res.status == 1);
    std::ifstream t(logfile);
    std::stringstream buffer;
    buffer << t.rdbuf();
    BOOST_TEST(buffer.str().find("Error: Cannot start a personal simulator on a real tester") != string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
