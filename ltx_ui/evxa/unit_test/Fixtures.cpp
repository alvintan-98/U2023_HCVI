#include "Fixtures.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include <boost/filesystem.hpp>
#include <boost/test/unit_test.hpp>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <sys/wait.h>
#include <time.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>


namespace bfs = boost::filesystem;
using namespace LTXC;
using namespace std;

string                                    StartUnisonFixture::unitTestTesterName;
string                                    StartUnisonFixture::unitTestReleaseName;
string                                    StartUnisonFixture::unitTestVersionString;
string                                    StartUnisonFixture::unitTestReleaseList;
string                                    StartUnisonFixture::unitTestBuildNumber;
string                                    StartUnisonFixture::currentReleaseName = LTXC::Cosmos::FileUtil::getTargetName();
string                                    StartUnisonFixture::currentBuildNumber = LTXC::Cosmos::FileUtil::getBuildNumber();
string                                    StartUnisonFixture::unitTestProgramPath;
std::mutex                                StartUnisonFixture::dataMutex;

std::shared_ptr<TesterConnection>         StartUnisonFixture::Tester;
std::shared_ptr<TestheadConnection>       StartUnisonFixture::cxnPtr;
std::shared_ptr<ProgramControl>           StartUnisonFixture::Program;
std::shared_ptr<BasicStateNotification>   StartUnisonFixture::stateNotification;
std::shared_ptr<BasicEvxioStreamClient>   StartUnisonFixture::streamsClient;
std::shared_ptr<BasicCommandNotification> StartUnisonFixture::commandNotification;

CreateSimulator::CreateSimulator(string simulatorName)
    : createdSim(false)
    , testerPath()
{
    setenv("MOCK_CURI_VALUES", "true", 1);
    try
    {
        string archName = LTXC::Cosmos::FileUtil::getArchName();
        char   cwd[PATH_MAX];
        getcwd(cwd, PATH_MAX);
        bfs::path curPath(cwd);
        string    simdir;
        string    homeDir = getenv("HOME") ?: "";
        if (homeDir.empty())
            throw runtime_error("HOME environment variable is not set");
        bfs::path simdir_path = homeDir + "/synchro_sim";
        testerPath            = simdir_path.native();

        bfs::path mksim_path   = bfs::path("/vobs/release") / string(archName) / "/bin/mksim";
        string    mksimCommand = mksim_path.native();
        // sim directory (optional)
        mksimCommand += " -d " + testerPath;
        // config file
        mksimCommand += string(" -c ") + "unison_config";

        // simulator name (optional)
        if (!simulatorName.empty())
            mksimCommand += " -s " + simulatorName;

        FILE* pipe = popen(mksimCommand.c_str(), "r");
        if (!pipe)
            throw runtime_error("popen failed");

        // Read all its output
        string result;
        char   buffer[1024];

        while (!feof(pipe))
        {
            if (fgets(buffer, sizeof(buffer), pipe))
                result += buffer;
        }

        // Note: do not call pclose. That will wait for mksim to exit and it doesn't
        // strip whitespace (result will have a carriage return that we don't want)
        result.erase(remove_if(result.begin(), result.end(),
                               [](unsigned char c) { return std::isspace(c); }),
                     result.end());

        size_t lastSlash = result.rfind("/");
        if (lastSlash == string::npos)
            throw runtime_error("mksim output unexpected: " + result);
        StartUnisonFixture::unitTestTesterName = result.substr(lastSlash + 1);
        cout << "Created simulator " << StartUnisonFixture::unitTestTesterName << endl;
    }
    catch (exception& e)
    {
        cerr << __FUNCTION__ << " " << e.what() << endl;
    }
}

CreateSimulator ::~CreateSimulator() {}

int StartUnisonFixture::counter = 0;

StartUnisonFixture::StartUnisonFixture()
{
    if (getenv("LTX") == NULL)
        setenv("LTX", "/opt/ltx", 1);

    Tester = std::shared_ptr<TesterConnection>(new TesterConnection(unitTestTesterName.c_str()));
    if (Tester->restartTester("") != EVXA::OK)
        throw runtime_error(string("restartTester failed: ") + Tester->getStatusBuffer());

    cxnPtr = std::shared_ptr<TestheadConnection>(new TestheadConnection(unitTestTesterName.c_str(), 1));
    if (cxnPtr->getStatus() != EVXA::OK)
        throw runtime_error(string("TestheadConnection constructor failed: ") + cxnPtr->getStatusBuffer());

    int  timeout      = 60;
    bool tester_ready = false;
    while (--timeout && !tester_ready)
    {
        tester_ready = cxnPtr->isTesterReady();
        sleep(1);
    }
    if (!tester_ready)
        throw runtime_error("simulator " + unitTestTesterName + " did not start.");

    stateNotification = std::shared_ptr<BasicStateNotification>(new BasicStateNotification(*cxnPtr));
    if (stateNotification->getStatus() != EVXA::OK)
        throw runtime_error(string("stateNotification constructor failed: ") + stateNotification->getStatusBuffer());

    // std::shared_ptr<BasicEvxioStreamClient> streamsClient;
    streamsClient = std::shared_ptr<BasicEvxioStreamClient>(new BasicEvxioStreamClient(cxnPtr));
    if (streamsClient->getStatus() != EVXA::OK)
        throw runtime_error(string("streamsClient constructor failed: ") + streamsClient->getStatusBuffer());

    Program = std::shared_ptr<ProgramControl>(new ProgramControl(*cxnPtr));
    if (Program->getStatus() != EVXA::OK)
        throw runtime_error(string("ProgramControl constructor failed: ") + Program->getStatusBuffer());

    commandNotification = std::shared_ptr<BasicCommandNotification>(new BasicCommandNotification(*cxnPtr));
    if (commandNotification->getStatus() != EVXA::OK && !isU4Release())
        throw runtime_error(string("commandNotification constructor failed: ") + commandNotification->getStatusBuffer());
}

StartUnisonFixture::~StartUnisonFixture()
{
    // stop reconnection before restart_tester
    streamsClient->stopReconnect();
    stateNotification->stopReconnect();
    commandNotification->stopReconnect();

    // shut down the tester
    cout << "shutting down tester " << unitTestTesterName << endl;
    Tester->restartTester("-k");
    Program.reset();
    cxnPtr.reset();
    Tester.reset();
    stateNotification.reset();
    streamsClient.reset();
    commandNotification.reset();
    cout << "done with tester shutdown" << endl;
}

void StartUnisonFixture::setUtlrtPid()
{
}

void StartUnisonFixture::setUnitTestReleaseName(const std::string& newReleaseName)
{
    std::unique_lock<std::mutex> lock(dataMutex);
    unitTestReleaseName = newReleaseName;
}

void StartUnisonFixture::setUnitTestBuildNumber(const std::string& newBuildNumber)
{
    std::unique_lock<std::mutex> lock(dataMutex);
    unitTestBuildNumber = newBuildNumber;
}

bool StartUnisonFixture::getVersionString()
{
    std::unique_lock<std::mutex> lock(dataMutex);
    std::string versionFile = LTXC::Cosmos::FileUtil::getReleaseArchPath(unitTestReleaseName, unitTestBuildNumber) + "/unison/ltx/include/UnisonRelease.h";

    // Now parse it and find the release name/number, this should be consistent regardless of the build name
    // U1909 and U1709 have this line: #define UTL_UNISON_VERSION_MAJOR 1909
    // U4.4.5 only has this line: #define UTL_UNISON_RELEASE      "U4.4.5"
    // Prefer the VERSION_MAJOR when it's there, if it's not do string matching on the
    // UTL_UNISON_RELEASE string.
    // 
    unitTestVersionString.clear();
    std::string str;
    std::ifstream versionFileStream(versionFile);
    std::vector<std::string> lines;
    while (std::getline(versionFileStream, str))
        lines.push_back(str);

    if (lines.empty())
        std::cerr << "Warning: " << __PRETTY_FUNCTION__ << " failed to read " << versionFile << std::endl;

    // Search the lines of the files for the #defines we are looking for
    for (auto line : lines)
    {
        std::string token;
        std::istringstream lineStream(line);
        lineStream >> token;
        if (token == "#define")
        {
            lineStream >> token;
            if (token == "UTL_UNISON_RELEASE")
            {
                lineStream >> unitTestVersionString;
                break;
            }
        }
    }
    // string leading and trailing quotes
    unitTestVersionString = unitTestVersionString.substr(unitTestVersionString.find_first_of("\"") + 1);
    unitTestVersionString = unitTestVersionString.substr(0, unitTestVersionString.find_last_of("\""));
    if (unitTestVersionString.empty())
    {
        std::cerr << "Warning: failed to get release version string" << endl;
        return false;
    }
    cout << "version string= " << unitTestVersionString << endl;
    return true;
}

bool StartUnisonFixture::isCurrentRelease()
{
    std::unique_lock<std::mutex> lock(dataMutex);
    return (unitTestReleaseName == currentReleaseName);
}

bool StartUnisonFixture::isU1909ContainerRelease()
{
    std::unique_lock<std::mutex> lock(dataMutex);
    return (unitTestVersionString.find("U1909") != std::string::npos || unitTestVersionString.find("UTL") != std::string::npos);
}



bool StartUnisonFixture::isU2023Release()
{
    return true; // Linux next currently supports everything
    std::unique_lock<std::mutex> lock(dataMutex);
    // TODO: Need a more robust way to identify the release. Copy the method from ConnectionImpl::updateTesterVersion()
    return (unitTestVersionString.find("U2023") != std::string::npos || unitTestVersionString.find("UTL") != std::string::npos);
}

bool StartUnisonFixture::isU1909Release()
{
    return true; // Linux next currently supports everything
    std::unique_lock<std::mutex> lock(dataMutex);
    return (unitTestVersionString.find("U1909") != std::string::npos || unitTestVersionString.find("UTL") != std::string::npos);
}

bool StartUnisonFixture::isU1709Release()
{
    std::unique_lock<std::mutex> lock(dataMutex);
    return (unitTestVersionString.find("U1709") != std::string::npos);
}
bool StartUnisonFixture::isU5Release()
{
    std::unique_lock<std::mutex> lock(dataMutex);
    return (unitTestVersionString.compare(0, strlen("U5."), "U5.") == 0);
}

bool StartUnisonFixture::isU4Release()
{
    std::unique_lock<std::mutex> lock(dataMutex);
    return (unitTestVersionString.compare(0, strlen("U4."), "U4.") == 0);
}

void StartUnisonFixture::loadProgram(const string& programPath)
{
    int timeout = 60;
    Program->load(programPath.c_str());
    while (--timeout && !Program->isProgramLoaded())
        sleep(1);
}

void StartUnisonFixture::unloadProgram()
{
    Program->unload();

    utlrtPid = 0;
}

LoadProgramFixture::LoadProgramFixture(const string& programPathArg)
    : StartUnisonFixture()
    , programPath(programPathArg)
{
    loadProgram(programPath);
}
LoadProgramFixture::~LoadProgramFixture() {}

namespace {
    std::map<EVXA::EVXAStatus, std::string> statusToString = {
        {EVXA::OK, "OK"},
        {EVXA::UNKNOWN_COMMAND, "UNKNOWN_COMMAND"},
        {EVXA::BAD_REPLY, "BAD_REPLY"},
        {EVXA::BAD_TC_DATA, "BAD_TC_DATA"},
        {EVXA::BAD_INDEX, "BAD_INDEX"},
        {EVXA::NOT_EXIST, "NOT_EXIST"},
        {EVXA::NO_NICIF, "NO_NICIF"},
        {EVXA::CONNECT_NOT_ALLOW, "CONNECT_NOT_ALLOW"},
        {EVXA::CONNECTION_TIMEDOUT, "CONNECTION_TIMEDOUT"},
        {EVXA::CONNECTION_RESET, "CONNECTION_RESET"},
        {EVXA::DEBUG_SESSION, "DEBUG_SESSION"},
        {EVXA::FILE_NOT_OPEN, "FILE_NOT_OPEN"},
        {EVXA::ILLEGAL_VAL, "ILLEGAL_VAL"},
        {EVXA::BAD_STATUS, "BAD_STATUS"},
        {EVXA::MULT_PROGS, "MULT_PROGS"},
        {EVXA::NEED_STRUCTURE, "NEED_STRUCTURE"},
        {EVXA::LOAD_FAILED, "LOAD_FAILED"},
        {EVXA::PROGRAM_LOADED, "PROGRAM_LOADED"},
        {EVXA::NO_PROGRAM_LOADED, "NO_PROGRAM_LOADED"},
        {EVXA::SAVE_FAILED, "SAVE_FAILED"},
        {EVXA::PROGRAM_RUNNING, "PROGRAM_RUNNING"},
        {EVXA::SET_SIGHANDLER_ERR, "SET_SIGHANDLER_ERR"},
        {EVXA::TC_IS_BOOTING, "TC_IS_BOOTING"},
        {EVXA::TC_IS_BUSY, "TC_IS_BUSY"},
        {EVXA::TC_IS_DOWN, "TC_IS_DOWN"},
        {EVXA::MODEVAR_NO_EXIST, "MODEVAR_NO_EXIST"},
        {EVXA::UNIX_ERR, "UNIX_ERR"},
        {EVXA::EVXIO_ERR, "EVXIO_ERR"},
        {EVXA::FILE_NOT_FOUND, "FILE_NOT_FOUND"},
        {EVXA::FILE_NOT_EXECUTABLE, "FILE_NOT_EXECUTABLE"},
        {EVXA::FORK_FAILED, "FORK_FAILED"},
        {EVXA::RECONNECT_FAILED, "RECONNECT_FAILED"},
        {EVXA::NO_LTXHOME, "NO_LTXHOME"},
        {EVXA::UNKNOWN_TOOL, "UNKNOWN_TOOL"},
        {EVXA::NO_WINDOW_ID, "NO_WINDOW_ID"},
        {EVXA::OBJECT_DOWN, "OBJECT_DOWN"},
        {EVXA::NO_ENVIF, "NO_ENVIF"},
        {EVXA::NAME_TOO_LONG, "NAME_TOO_LONG"},
        {EVXA::ILLEGAL_NULL_PTR, "ILLEGAL_NULL_PTR"},
        {EVXA::OUT_OF_MEMORY, "OUT_OF_MEMORY"},
        {EVXA::NO_MV_NAME, "NO_MV_NAME"},
        {EVXA::UNKNOWN_MV_TYPE, "UNKNOWN_MV_TYPE"},
        {EVXA::NO_MODEVARS, "NO_MODEVARS"},
        {EVXA::NO_MV_VALUE, "NO_MV_VALUE"},
        {EVXA::PARSE_ERROR, "PARSE_ERROR"},
        {EVXA::MV_TYPE_MISMATCH, "MV_TYPE_MISMATCH"},
        {EVXA::INVALID_MV_DATA, "INVALID_MV_DATA"},
        {EVXA::CANNOT_SET_ARRAY, "CANNOT_SET_ARRAY"},
        {EVXA::NO_LTX, "NO_LTX"},
        {EVXA::PUTENV_FAILED, "PUTENV_FAILED"},
        {EVXA::ILLEGAL_NOTIFICATION_SOCKET_ID, "ILLEGAL_NOTIFICATION_SOCKET_ID"},
        {EVXA::NOTIFICATION_REGISTRATION_FAILED, "NOTIFICATION_REGISTRATION_FAILED"},
        {EVXA::NOTIFICATION_UNREGISTRATION_FAILED, "NOTIFICATION_UNREGISTRATION_FAILED"},
        {EVXA::EXPRESSION_REGISTRATION_FAILED, "EXPRESSION_REGISTRATION_FAILED"},
        {EVXA::EXPRESSION_UNREGISTRATION_FAILED, "EXPRESSION_UNREGISTRATION_FAILED"},
        {EVXA::OBJECT_REGISTRATION_FAILED, "OBJECT_REGISTRATION_FAILED"},
        {EVXA::OBJECT_UNREGISTRATION_FAILED, "OBJECT_UNREGISTRATION_FAILED"},
        {EVXA::CANNOT_APPEND_VAR, "CANNOT_APPEND_VAR"},
        {EVXA::KILL_FAILED, "KILL_FAILED"},
        {EVXA::OPEN_FAILED, "OPEN_FAILED"},
        {EVXA::LOCKF_FAILED, "LOCKF_FAILED"},
        {EVXA::POPEN_FAILED, "POPEN_FAILED"},
        {EVXA::UNLOAD_FAILED, "UNLOAD_FAILED"},
        {EVXA::FILE_NOT_READABLE, "FILE_NOT_READABLE"},
        {EVXA::INVALID_PRINTER, "INVALID_PRINTER"},
        {EVXA::NO_PRINTER, "NO_PRINTER"},
        {EVXA::ILLEGAL_EXPR_VALUE, "ILLEGAL_EXPR_VALUE"},
        {EVXA::ILLEGAL_EXPR_TYPE, "ILLEGAL_EXPR_TYPE"},
        {EVXA::ILLEGAL_FAIL_ALARM, "ILLEGAL_FAIL_ALARM"},
        {EVXA::ILLEGAL_SAMPLE, "ILLEGAL_SAMPLE"},
        {EVXA::NO_FILE_NAME, "NO_FILE_NAME"},
        {EVXA::FOPEN_FAILED, "FOPEN_FAILED"},
        {EVXA::SELECT_FAILED, "SELECT_FAILED"},
        {EVXA::SYSTEM_FAILED, "SYSTEM_FAILED"},
        {EVXA::NO_CLIENTS_CONNECTED, "NO_CLIENTS_CONNECTED"},
        {EVXA::NO_SUCH_CLIENT, "NO_SUCH_CLIENT"},
        {EVXA::ILLEGAL_STREAM, "ILLEGAL_STREAM"},
        {EVXA::ILLEGAL_OBJECT, "ILLEGAL_OBJECT"},
        {EVXA::TOO_FEW_ARGS, "TOO_FEW_ARGS"},
        {EVXA::TESTER_NOT_RESET, "TESTER_NOT_RESET"},
        {EVXA::TESTER_MEMORY_NOT_CLEARED, "TESTER_MEMORY_NOT_CLEARED"},
        {EVXA::UNKNOWN_DISPLAY_MODE_TYPE, "UNKNOWN_DISPLAY_MODE_TYPE"},
        {EVXA::UNKNOWN_FILTER_TYPE, "UNKNOWN_FILTER_TYPE"},
        {EVXA::BAD_CLIENT_NAME, "BAD_CLIENT_NAME"},
        {EVXA::FILE_EXISTS, "FILE_EXISTS"},
        {EVXA::BACKUP_OK, "BACKUP_OK"},
        {EVXA::BACKUP_FAILED, "BACKUP_FAILED"},
        {EVXA::NO_DATAVIEWER, "NO_DATAVIEWER"},
        {EVXA::SUNTC_NOT_RUN, "SUNTC_NOT_RUN"},
        {EVXA::ABORT_LOAD_FAILED, "ABORT_LOAD_FAILED"},
        {EVXA::PROGRAM_NOT_READY, "PROGRAM_NOT_READY"},
        {EVXA::DMD_RI_NOT_CONNECTED, "DMD_RI_NOT_CONNECTED"},
        {EVXA::DMD_RI_SOCKET_ERROR, "DMD_RI_SOCKET_ERROR"},
        {EVXA::DMD_RI_CONNECTION_LOST, "DMD_RI_CONNECTION_LOST"},
        {EVXA::DMD_RI_TEST_EXECUTIVE_ERROR, "DMD_RI_TEST_EXECUTIVE_ERROR"},
        {EVXA::DMD_RI_CONNECTION_REFUSED, "DMD_RI_CONNECTION_REFUSED"},
        {EVXA::DMD_RI_HOST_RESOLVE_ERROR, "DMD_RI_HOST_RESOLVE_ERROR"},
        {EVXA::DMD_RI_FORK_ERROR, "DMD_RI_FORK_ERROR"},
        {EVXA::DMD_RI_INVALID_ARGUMENT, "DMD_RI_INVALID_ARGUMENT"},
        {EVXA::DMD_RI_UNKNOWN_ERROR, "DMD_RI_UNKNOWN_ERROR"},
        {EVXA::CONNECTION_REFUSED, "CONNECTION_REFUSED"},
        {EVXA::IMA_CONFIGURATION_FAILED, "IMA_CONFIGURATION_FAILED"},
        {EVXA::IMA_CHECK_VERSIONS_FAILED, "IMA_CHECK_VERSIONS_FAILED"},
        {EVXA::IMA_VERSIONS_INCOMPATIBLE, "IMA_VERSIONS_INCOMPATIBLE"},
        {EVXA::IMA_UNABLE_GET_MOD_SW_VER, "IMA_UNABLE_GET_MOD_SW_VER"},
        {EVXA::IMA_CUR_VER_EMPTY, "IMA_CUR_VER_EMPTY"},
        {EVXA::IMA_STATE_NOTIF_THREAD_FAILED, "IMA_STATE_NOTIF_THREAD_FAILED"},
        {EVXA::IMA_EVXIO_STREAMS_CLIENT_THREAD_FAILED, "IMA_EVXIO_STREAMS_CLIENT_THREAD_FAILED"},
        {EVXA::IMA_DATALOG_FILTER_MISMATCH, "IMA_DATALOG_FILTER_MISMATCH"},
        {EVXA::UNSUPPORTED_LEGACY_COMMAND, "UNSUPPORTED_LEGACY_COMMAND"},
        {EVXA::START_BLOCKED, "START_BLOCKED"},
        {EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED, "COMMAND_NOTIFICATION_REGISTRATION_FAILED"},
        {EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED, "COMMAND_NOTIFICATION_UNREGISTRATION_FAILED"},
        {EVXA::LAST, "LAST"}};
};

bool StartUnisonFixture::checkStatus(EVXAStatus status)
{
    if (status != EVXAStatus::OK)
    {
        cerr << "EVXA failing status: " << statusToString[status] << endl;
        cerr << Program->getStatusBuffer() << endl;
        Program->clearStatus();
    }
    return (status == EVXAStatus::OK);
}
