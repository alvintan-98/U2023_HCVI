#define BOOST_TEST_MODULE ProgramLoadTest
#include <boost/test/included/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <signal.h>
#include <iostream>
#include <sstream>
#include "include/pstream.h"
#include "tpra/TpraDetails.h"
#include "process/ProcessInfo.h"
#include "file/FileUtil.h"
#include "evxa/TestheadConnection.hxx"
#include "evxa/ProgramControl.hxx"
#include "KillUtil.h"

namespace bfs = boost::filesystem;
using namespace std;
using namespace LTXC;

extern pid_t utlrt_pid;

namespace {
    struct ProcOutput
    {
        string out;
        string err;
    };

    ProcOutput runCommand(string const& cmd)
    {
        cout << "Running command: " << cmd << "\n";
        redi::rpstream strm(cmd, redi::pstreams::pstdout | redi::pstreams::pstderr);
        string         buf;
        ProcOutput     ret;

        // while (getline(strm.err(), buf))
        //     ret.err += buf += "\n";

        // strm.clear();
        // while (getline(strm.out(), buf))
        //     ret.out += buf + "\n";

        return ret;
    }

    map<string, string> readUtlrtEnvVariables(pid_t pid)
    {
        // read utlrt process environment variable file
        stringstream strm;
        strm << "/proc/" << pid << "/environ";
        ifstream file(strm.str());
        strm.str(""); // clear
        strm << file.rdbuf();
        file.close();

        map<string, string> envMap;
        string              str;
        while (getline(strm, str, '\0'))
        {
            auto pos                   = str.find('=');
            envMap[str.substr(0, pos)] = str.substr(pos + 1);
        }

        return envMap;
    }
}

class ProgramLoadFixture
{
public:
    ProgramLoadFixture()
        : testheadConnection(nullptr)
        , programControl(nullptr)
    {
        userName    = Cosmos::ProcessInfo::getUserName();
        latestBuild = findGoodBuild("U1909_BN96900", Cosmos::FileUtil::getArchName());

        createSimulator();

        target   = Cosmos::FileUtil::getTargetName();
        launcher = string(getenv("CUSTOMER_DIR") ?: "") + "/com/launcher -e2e_test -nodisplay -f -t " + target + " -sim " + simName + " ";
    }

    ~ProgramLoadFixture()
    {
        delete programControl;
        delete testheadConnection;

        cout << "Killing tools" << endl;
        killAndWait({"utlrt"}, testerName); // just in case, should had been died with unload
        killAndWait({"optool"}, testerName, true);
        killAndWait({"utlmon"}, testerName);
        killAndWait({"dataviewer", "faproc", "errorTool", "binTool"}, testerName);
        cout << "Killed tools" << endl;

        if (!simDir.empty())
        {
            cout << "Remove " << simDir << endl;
            boost::system::error_code ec;
            bfs::remove_all(simDir, ec);

            string testerDir = string("/opt/ltx/testers/") + bfs::path(simDir).filename().string();
            cout << "Remove " << testerDir << endl;
            bfs::remove_all(testerDir, ec);
        }
    }

    void createSimulator()
    {
        string      sim    = string(getenv("HOME")) + "/synchro_sim/";
        const char* tester = getenv("LTX_TESTER");
        if (tester)
        {
            string name = tester;
            string dir  = sim + name + "/pwrup";
            if (bfs::exists(dir))
            {
                const string end = "_sim";
                if (name.find(userName + "_") != 0)
                    throw runtime_error("Tester name " + name + " does not start with user name");
                if (name.rfind(end) != name.size() - end.size())
                    throw runtime_error("Tester name " + name + " does not end with " + end);

                int start  = userName.size() + 1;
                simName    = name.substr(start, name.size() - start - end.size());
                testerName = name;
                return;
            }
        }

        // simulator name to conform to launcher -sim option
        stringstream strm;
        strm << "launchere2eut_" << getpid();
        simName    = strm.str();
        testerName = userName + "_" + simName + "_sim";
        string dir = sim + testerName + "/pwrup";

        cout << "Creating " << testerName << endl;
        bfs::create_directories(dir);
        BOOST_REQUIRE(bfs::exists(dir));
        string toFile = dir + "/unison_config";
        bfs::copy_file("unison_config", toFile);
        BOOST_REQUIRE(bfs::exists(toFile));
        simDir = bfs::path(dir).parent_path().string();
    }

    void connectToTester()
    {
        cout << "Waiting for testhead connection" << endl;
        const int timeout = isInstrumentedBuild() ? 10000 : 60; // Seconds

        string errMsg;
        for (int idx = 0; idx < timeout * 10; ++idx)
        {
            testheadConnection = new TestheadConnection(testerName.c_str(), 1, 1);
            if (testheadConnection->getStatus() == EVXA::OK)
                break;

            errMsg = testheadConnection->getStatusBuffer();
            delete testheadConnection;
            testheadConnection = nullptr;
            usleep(100000);
        }
        if (!testheadConnection)
        {
            unordered_set<pid_t> pids = getProcessIds({"optool"}, testerName);
            if (pids.empty())
                throw runtime_error("Failed to start optool: check DISPLAY.");
            throw runtime_error("Failed to connect to test head: " + errMsg);
        }

        cout << "Waiting for tester ready" << endl;
        while (!testheadConnection->isTesterReady())
            usleep(100000);

        programControl = new ProgramControl(*testheadConnection);
        if (programControl->getStatus() != EVXA::OK)
            throw runtime_error("Failed to create ProgramControl");
    }

    TestheadConnection* testheadConnection;
    ProgramControl*     programControl;

    string target;
    string userName;
    string simName;
    string testerName;
    string launcher;
    string simDir;
    string latestBuild;
};

BOOST_FIXTURE_TEST_SUITE(ProgramLoadTest, ProgramLoadFixture)

BOOST_AUTO_TEST_CASE(LoadTest)
{
    // load program using launcher
    auto output = runCommand(launcher + " -load simple.una");

    connectToTester();

    string buildNumber = Cosmos::FileUtil::getBuildNumber();
    BOOST_TEST(testheadConnection->getTesterRevision() == target);
    BOOST_TEST(testheadConnection->getTesterBuildNumber() == buildNumber);

    cout << "Waiting for program load done" << endl;
    while (!programControl->isProgramLoadDone())
        sleep(1);

    waitProcesses({"utlrt", "binTool", "errorTool"}, testerName, true); // wait for tools up
    BOOST_TEST(programControl->getProgramName() == "SimpleE2ETest");
    BOOST_TEST(programControl->getNumberOfLoadedSites() == 5);

    // check utlrt environment variables
    unordered_set<pid_t> pids = getProcessIds({"utlrt"}, testerName);
    BOOST_REQUIRE(pids.size() == 1);
    map<string, string> envMap   = readUtlrtEnvVariables(*pids.begin());
    string              archPath = Cosmos::FileUtil::getReleaseArchPath(target, buildNumber);
    BOOST_TEST(envMap["LTXHOME"] == archPath);
    BOOST_TEST(envMap["LTXPATH"].find(archPath) == 0);
    BOOST_TEST(envMap["CUSTOMER_DIR"] == archPath + "/customer");
    BOOST_TEST(envMap["LD_LIBRARY_PATH"].find(archPath) != string::npos);
    cout << "LD_LIBRARY_PATH=" << envMap["LD_LIBRARY_PATH"] << endl;

    cout << "Unloading program" << endl;
    BOOST_REQUIRE(programControl->unload(EVXA::WAIT, 60, true) == EVXA::OK);
    BOOST_TEST(programControl->isProgramLoaded() == false);
    waitProcesses({"utlrt", "binTool", "errorTool"}, testerName, false); // wait for tools down

    string tpraFile = "/opt/ltx/releases/" + latestBuild + "/tpra_files/LatestBuild.tpra";
    BOOST_REQUIRE(bfs::exists(tpraFile));

    cout << "Loading program with -tpra" << endl;
    const char* cmdArgs[] = {"-tpra", tpraFile.c_str(), 0};
    BOOST_REQUIRE(programControl->load("simple.una", EVXA::WAIT, EVXA::DISPLAY, cmdArgs) == EVXA::OK);

    cout << "Waiting for program load done" << endl;
    while (!programControl->isProgramLoadDone())
        sleep(1);

    waitProcesses({"utlrt", "binTool", "errorTool"}, testerName, true); // wait for tools up
    BOOST_TEST(programControl->getProgramName() == "SimpleE2ETest");
    BOOST_TEST(programControl->getNumberOfLoadedSites() == 5);

    UTL::TPRA::TpraDetails tpra(tpraFile);
    string                 tpraArchPath = Cosmos::FileUtil::getReleaseArchPath(tpra.GetVersion(), tpra.GetBuildNumber());

    // check utlrt environment variables
    map<string, string> tpraEnvMap = readUtlrtEnvVariables(utlrt_pid);
    BOOST_TEST(tpraEnvMap["LTXHOME"] == tpraArchPath);
    BOOST_TEST(tpraEnvMap["LTXPATH"].find(tpraArchPath) == 0);
    BOOST_TEST(tpraEnvMap["CUSTOMER_DIR"] == tpraArchPath + "/customer");
    BOOST_TEST(tpraEnvMap["LD_LIBRARY_PATH"].find(tpraArchPath) != string::npos);
    cout << "LD_LIBRARY_PATH=" << tpraEnvMap["LD_LIBRARY_PATH"] << endl;

    cout << "Unloading program loaded with -tpra" << endl;
    programControl->unload();
    BOOST_TEST(programControl->isProgramLoaded() == false);
}

BOOST_AUTO_TEST_SUITE_END()
