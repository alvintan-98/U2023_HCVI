#include "TesterSessionImpl.h"
#include "StatePublisherImpl.h"
#include "comm_utils/TesterHost.h"
#include "comm_utils/FileUtil.h"
#include "EVXA.hxx"
#include "include/inv_comm_defs.h"
#include <sys/types.h>
#include <pwd.h>
#include <unistd.h>
#include <chrono>
#include <ctime>
#include <filesystem>
#include "comm_utils/TraceLog.h"
#include "cosmlib/process/ProcessInfo.h"

#include <boost/filesystem/fstream.hpp>

using namespace std;
using namespace LTXC;

extern BOOL get_tester_ready_status();

#define MAX_HEADS 2
extern BOOL load_status[MAX_HEADS+1];
extern BOOL is_pgm_running[MAX_HEADS+1];
extern char pgm_name[MAX_HEADS+1][MAX_PNAME];
extern char pgm_path[MAX_HEADS+1][MAX_PNAME];
extern char user_name[MAX_HEADS+1][MAX_PNAME];
extern char display[MAX_HEADS+1][MAX_PNAME];
extern char start_time[MAX_HEADS+1][MAX_PNAME];
extern const char *default_load_filter[3];
extern const char *default_overlay_filter[3];
extern string build_version;
extern EVX_OPERATION_MODE op_mode[MAX_HEADS+1];

namespace {
    string readUtl_iu_data_file(string const& testerName)
    {
        std::stringstream rval;
        std::stringstream iu_data_file;
        iu_data_file << stgcore::CommUtils::TesterHost::getTesterPath(testerName) << "/" << IU_DATA_FILE;
        boost::filesystem::ifstream fileStream(iu_data_file.str());
        if (!fileStream.is_open())
            rval << "Failed to read file: " << iu_data_file.str();
        else
        {
            string const& boardName = "Board Name";
            bool startCaching = false;
            string line;
            while (getline(fileStream, line))
            {
                // Start caching data on and after string "Board Name"
                if (!startCaching && line.find(boardName) == std::string::npos)
                {
                    continue;
                }
                startCaching = true;
                if (!line.empty())
                    rval << line << '\n';
            }
        }
        return rval.str();
    }
};

TesterSessionImpl::TesterSessionImpl(const string &testerName)
 : testerName(testerName)
{
}


TesterSessionImpl::~TesterSessionImpl()
{
}

bool TesterSessionImpl::IsLoaded()
{
    // TODO: once we revert the change where onLoad is running separately, we could consider using load_status for this.
    // enum EVX_LOAD_STATUS
    // {
    //     EVX_LOAD_SUCCEEDED,
    //     EVX_LOAD_FAILED,
    //     EVX_LOAD_NO_INFO
    // };
    // stgcore::CommUtils::TraceLog::info(__PRETTY_FUNCTION__) << "loaded=" << load_status[1] << endl;
    return std::dynamic_pointer_cast<LTXC::Uxi::StatePublisherServant>(LTXC::Uxi::getStatePublisherServant())->GetTesterStateHistory().isLoaded;
}


bool TesterSessionImpl::IsReady()
{
    return get_tester_ready_status();
}


string TesterSessionImpl::GetUserName()
{
    char buffer[1024];
    struct passwd password;
    struct passwd *result;

    getpwuid_r(getuid(), &password, buffer, 1024, &result);
    if (result)
        return result->pw_name;

    throw runtime_error("unknown user");
}


string TesterSessionImpl::GetProgramName()
{
    return pgm_name[1];
}


string TesterSessionImpl::GetProgramPath()
{
	return pgm_path[1];
}


string TesterSessionImpl::GetReleaseName()
{
    // build_version has revision@buildNumber, so return the text before the @
    return build_version.substr(0, build_version.find_first_of('@'));
}


string TesterSessionImpl::GetBuildNumber()
{
    // build_version has revision@buildNumber, so return the text after the @
    auto pos = build_version.find_first_of('@');
    return (pos == string::npos ? "" : build_version.substr(pos + 1));
}

bool TesterSessionImpl::IsInstance()
{
    return stgcore::CommUtils::TesterHost::isInstance(testerName);
}

std::string TesterSessionImpl::GetBaseTesterName()
{
    return stgcore::CommUtils::TesterHost::getBaseTesterName(testerName);
}

string TesterSessionImpl::GetTesterInventory()
{
    string rval = "Tester Name: " + testerName + '\n';
    rval += "Tester Software Revision: " + GetReleaseName() + '\n';
    rval += "Build Number: " + GetBuildNumber() + '\n';
    rval += "Tester Hardware:\n" + readUtl_iu_data_file(testerName);
    rval += '\n';
    return rval;
}


string TesterSessionImpl::GetDefaultFileFilter(Uxi::FileFilterType Type)
{
    string filter;

    switch (Type)
    {
    case Uxi::FileFilterType::Load:
        filter = default_load_filter[1];
        break;
    case Uxi::FileFilterType::Overlay:
        filter = default_overlay_filter[1];
        break;
    }

    return filter;
}

//
// Check if utlrt is already running for the same tester
void checkUtlrtAlreadyRunning(const string& testerName)
{
    // check utlrt is already running for the same tester and user
    // it may not have exited yet, so give it a few seconds
    int waitTimer = 0;
    while (waitTimer++ < 100)
    {
        if (LTXC::Cosmos::ProcessInfo::getProcessIds("utlrt", true, testerName).size() == 0)
            break; // utlrt is not running
        usleep(100000);
    }
    if (waitTimer == 100)
        throw runtime_error("Utlrt is already running");
}

pid_t TesterSessionImpl::startUtlrt(const string& program,
                    const string& utlrtArguments,
                    UtlrtStartMode mode)
{
    std::string release(GetReleaseName());
    std::string buildNumber(GetBuildNumber());
    string releaseArchPath = stgcore::CommUtils::FileUtil::getReleaseArchPath(release, buildNumber);

    // Build utlrt arguments

    ostringstream strm;
    strm << "+z -tname " << testerName
            << " -head 0 ";

    switch (mode)
    {
    case UtlrtStartMode::LOAD:
        strm << " -load " << program << " ";
        break;
    case UtlrtStartMode::NEW:
        strm << "-new " << program << " ";
        break;
    case UtlrtStartMode::SMCPLUS:
        strm << "-smcplus SystemDiagnostics ";
        break;
    }
    bool isSimulator = stgcore::CommUtils::TesterHost::GetHardwareName().empty();
    strm << (isSimulator ? "-simulate " : "-hardware ")
            << "-unison "
            << utlrtArguments;

    // What executable will we run?

    string executable = releaseArchPath + "/bin/utlrt";
    // Start utlrt process
    return stgcore::CommUtils::TesterHost::execute(executable, strm.str(), stgcore::CommUtils::TesterHost::makeEnvVars(release, buildNumber, testerName), -1);
}

// Load program into a running evxa sesion. Note: does not check tpra, make sure the correct
// session is running. Use -noGUI as a parameter to skip starting BinTool and ErrorTool
int TesterSessionImpl::LoadProgram(string &&ProgramName, vector<string> &&Args)
{
    // Check utlrt is not already running
    checkUtlrtAlreadyRunning(testerName);

    // Check that ProgramName is a valid file with extension .una or .uno
    filesystem::path ext = filesystem::path(ProgramName).extension();
    if (ext != ".una" && ext != ".uno")
        throw runtime_error("Invalid file extension: " + ProgramName);

    // Check that ProgramName exists
    filesystem::path path(ProgramName);
    if (!filesystem::exists(path))
        throw runtime_error("File not found: " + path.string());

    std::string utlrtArguments = "";
    for (unsigned i = 0; i < Args.size(); ++i)
        utlrtArguments += Args[i] + " ";
    
    // Wait for utlmon to be ready to load the program
    while (!IsReady())
        usleep(100000);

    // Update User LoadTimeData, this is for legacy support
    strncpy(user_name[1], GetUserName().c_str(), MAX_PNAME);
    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::strftime(start_time[1], MAX_PNAME, "%c", std::localtime(&currentTime));
    if (getenv("DISPLAY"))
        strncpy(display[1], getenv("DISPLAY"), MAX_PNAME);
    is_pgm_running[1] = NO;

    return startUtlrt(ProgramName, utlrtArguments, UtlrtStartMode::LOAD);
}

void TesterSessionImpl::NewProgram(string &&ProgramName, vector<string> &&Args)
{
    // Check utlrt is not already running
    checkUtlrtAlreadyRunning(testerName);

    std::string utlrtArguments = "";
    for (unsigned i = 0; i < Args.size(); ++i)
        utlrtArguments += Args[i] + " ";
    
    // Wait for utlmon to be ready to load the program
    while (!IsReady())
        usleep(100000);

    // Update User LoadTimeData, this is for legacy support
    strncpy(user_name[1], GetUserName().c_str(), MAX_PNAME);
    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::strftime(start_time[1], MAX_PNAME, "%c", std::localtime(&currentTime));
    if (getenv("DISPLAY"))
        strncpy(display[1], getenv("DISPLAY"), MAX_PNAME);
    is_pgm_running[1] = NO;

    startUtlrt(ProgramName, utlrtArguments, UtlrtStartMode::NEW);
}


int32_t TesterSessionImpl::StartTool(vector<string> &&Args)
{
    pid_t        pid = 0;
    char*        arg_list[Args.size() + 1];
    unsigned int i = 0;

    for (i = 0; i < Args.size(); i++)
        arg_list[i] = (char*)Args[i].c_str();

    arg_list[i] = 0;

    // TODO: Copy this code from EVXA
    EVXAStatus status = EVXA::startTool(arg_list, &pid);

    if (status != EVXA::OK)
    {
        stringstream err;
        err << "Unable to start tool: " << Args[0] << " : error " << EVXA::getStatusBuffer();
        throw runtime_error(err.str());
    }
    return pid;
}

void TesterSessionImpl::SetOperationMode(Uxi::OperationMode Mode)
{
    EVX_OPERATION_MODE modeToSet = INVALID_OPERATION_MODE;
    
    switch (Mode) {
        case Uxi::OperationMode::Production:  modeToSet = EVX_PRODUCTION_MODE;  break;
        case Uxi::OperationMode::Engineering: modeToSet = EVX_ENGINEERING_MODE; break;
        default:       /* modeToSet is already INVALID_OPERATION_MODE */        break;
    }

    op_mode[1] = modeToSet;
}

void TesterSessionImpl::StartDiagnostics(vector<string> &&Args)
{
    // Check utlrt is not already running
    checkUtlrtAlreadyRunning(testerName);

    std::string utlrtArguments = "";
    for (unsigned i = 0; i < Args.size(); ++i)
        utlrtArguments += Args[i] + " ";
    
    // Wait for utlmon to be ready to load the program
    while (!IsReady())
        usleep(100000);

    // Update User LoadTimeData, this is for legacy support
    strncpy(user_name[1], GetUserName().c_str(), MAX_PNAME);
    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::strftime(start_time[1], MAX_PNAME, "%c", std::localtime(&currentTime));
    if (getenv("DISPLAY"))
        strncpy(display[1], getenv("DISPLAY"), MAX_PNAME);
    is_pgm_running[1] = NO;

    startUtlrt("", utlrtArguments, UtlrtStartMode::SMCPLUS);
}

// Exit utlmon
void TesterSessionImpl::Exit()
{
    extern void exitUtlmon(); // in utlmon.cxx
    exitUtlmon();
}
