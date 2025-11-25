#include "Fixtures.h"
#include "uxi/UxiManager.h"
#include "GlobalFixture.h"
#include <stdexcept>
#include <iostream>
#include <sstream>
#include <boost/filesystem.hpp>
#include <boost/test/unit_test.hpp>
#include <time.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdlib.h>

namespace bfs = boost::filesystem;
using namespace LTXC;
using namespace std;

string StartUnisonFixture::unitTestTesterName;
string StartUnisonFixture::unitTestSimdirPath;
string StartUnisonFixture::unitTestReleaseName;

const bool DebugMode = true;


static string timeStamp()
{
    auto now       = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    char buf[128];
    strftime(buf, sizeof(buf), "%m%d%H%M%S", std::localtime(&in_time_t));
    return buf;
}

int StartUnisonFixture::counter = 0;

StartUnisonFixture::StartUnisonFixture(const std::string& program, const std::string& adapterBoard)
{
    ++counter;
    StartUnisonFixture::unitTestTesterName  = GlobalFixture::getSimulatorName();
    StartUnisonFixture::unitTestSimdirPath  = GlobalFixture::getSimulatorPath();
    StartUnisonFixture::unitTestReleaseName = GlobalFixture::getUnisonRelease();

    if (DebugMode)
        cout << __FUNCTION__ << " begin " << timeStamp() << endl;
    if (unitTestTesterName.empty())
        throw std::runtime_error("Tester name not set. Please specify the -tester parameter.");

    ::unsetenv("LD_LIBRARY_PATH"); // trpa to U1909 will crash with missing symbols

    // Instantiate our callback objects
    if (DebugMode)
        cout << __FUNCTION__ << " uximanager startup " << timeStamp() << endl;
    uxiManager = std::unique_ptr<LTXC::Uxi::UxiManager>(new LTXC::Uxi::UxiManager(unitTestSimdirPath, nullptr, nullptr, nullptr));

    // Always listen to errors to prevent any hangs, etc.
    errorCallback = shared_ptr<ErrorCallback>(new ErrorCallback(manager()));
    manager().setErrorCallback(errorCallback);
    
    stateCallback = shared_ptr<StateCallback>(new StateCallback());
    manager().setStateCallback(stateCallback);


    if (program.empty())
    {
        if (DebugMode)
            cout << __FUNCTION__ << " restart tester " << timeStamp() << endl;
        uxiManager->testerHost().Restart(unitTestReleaseName, "", "", true, "", "");

        // Now try to connect to a LTXC::Uxi server. This will either
        // be the bridge or directly to native processes.
        while (!manager().testerServerUp())
            usleep(1000000); // Keep trying until tester server is available
        if (DebugMode)
            cout << __FUNCTION__ << " tester server up" << timeStamp() << endl;
    }
    else
    {
        if (DebugMode)
            cout << __FUNCTION__ << " load program " << timeStamp() << endl;
        uxiManager->testerHost().LoadProgram(unitTestReleaseName, program, adapterBoard, false, "", "-noGUI", "", true, isValgrind() ? 1200 : 120);
        if (DebugMode)
            cout << __FUNCTION__ << " load program complete" << timeStamp() << endl;
    }
}


StartUnisonFixture::~StartUnisonFixture()
{
    std::string errLog = errorCallback->getLog();
    if (!errLog.empty())
    {
        std::cout << "unhandled errors from run:" << endl;
        std::cout << errLog << endl;
        std::cout << "end of unhandled errors from run" << endl;
    }
    if (DebugMode)
        cout << __FUNCTION__ << " begin " << timeStamp() << endl;
    try
    {
        uxiManager->testerHost().Kill("");

        if (DebugMode)
            cout << __FUNCTION__ << " end " << timeStamp() << endl;
    }
    catch (std::exception& exp)
    {
        cerr << exp.what() << endl;
        abort();
    }
}

LTXC::Uxi::UxiManager& StartUnisonFixture::manager() { return *uxiManager; }

bool StartUnisonFixture::isU2023Release() const
{
    return (unitTestReleaseName.compare(0, strlen("U2023"), "U2023") == 0);
}

bool StartUnisonFixture::isU1909Release() const
{
    return (unitTestReleaseName.compare(0, strlen("U1909"), "U1909") == 0);
}

bool StartUnisonFixture::isU1709Release() const
{
    return (unitTestReleaseName.compare(0, strlen("U1709"), "U1709") == 0);
}


bool StartUnisonFixture::isU5Release() const
{
    return (unitTestReleaseName.compare(0, strlen("U5."), "U5.") == 0);
}

bool StartUnisonFixture::isU4Release() const
{
    return (unitTestReleaseName.compare(0, strlen("U4."), "U4.") == 0);
}

bool StartUnisonFixture::isUxiNative() const
{
    return !(isU1909Release() || isU1709Release() || isU5Release() || isU4Release());
}

#if UXI_UNIT_TEST_UNISON
#include <valgrind/valgrind.h>
#endif
bool StartUnisonFixture::isValgrind() const
{
#if UXI_UNIT_TEST_UNISON
    if (RUNNING_ON_VALGRIND)
        setenv("DO_VALGRIND", "1", 1);
    return (RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"));
#else
    return false;
#endif
}

void StartUnisonFixture::loadProgram(const string& programPath)
{
    std::cout << "Load: " << programPath << std::endl;
    std::vector<std::string> args {"-noGUI", "-noErrorTool"};
    manager().testerSession().LoadProgram(bfs::weakly_canonical(programPath).string(), args);
}

void StartUnisonFixture::unloadProgram()
{
    if (!tryUnload)
        return;

    if (manager().programServerUp())
        manager().programSession().Exit();

    // Check and make sure the error log is empty
    // Tests that fail this on purpose should clear the log at the end of their test
    // using the clearLog API.
    if (!errorCallback->getLog().empty())
    {
        cerr << "Unhandled errors: " + errorCallback->getFullLog() << endl;
        BOOST_TEST(false);
    }
    errorCallback->clearLog();
}


LoadProgramFixture::LoadProgramFixture(const string& programPathArg)
    : StartUnisonFixture()
    , programPath(programPathArg)
{
    if (DebugMode)
        std::cout << __FUNCTION__ << " begin " << timeStamp() << endl;

    const int SLEEP_TIME = 100000; // in usec

    //
    // Create a default dataviewer to make datalog happy
    vector<LTXC::Uxi::IOStreamSetup> clients = manager().iostreamManager().GetClients();
    bool                             foundIt = true;
    foundIt                                  = any_of(clients.begin(), clients.end(), [](const LTXC::Uxi::IOStreamSetup& client) { return (client.type == LTXC::Uxi::IOType::DataViewer); });
    if (!foundIt)
        manager().iostreamManager().AddClient("DataViewerDefault:" + unitTestTesterName, LTXC::Uxi::IOType::DataViewer, "");

    while (!manager().testerSession().IsReady())
        usleep(SLEEP_TIME);

    //
    // Now load the program
    loadProgram(programPath);

    bool done = false;
    while (!done)
    {
        if (!manager().programServerUp())
            usleep(SLEEP_TIME);
        else
            done = true;
    }
    if (!done)
        throw std::runtime_error("timed out waiting for program load to start");


    done = false;
    while (!manager().testerSession().IsLoaded())
    {
        usleep(SLEEP_TIME);
    }
    if (!manager().testerSession().IsLoaded())
        throw std::runtime_error("timed out waiting for program load to complete");
    if (DebugMode)
        std::cout << __FUNCTION__ << " end " << timeStamp() << endl;
}
LoadProgramFixture::~LoadProgramFixture()
{
    if (DebugMode)
        std::cout << __PRETTY_FUNCTION__ << endl;
}
