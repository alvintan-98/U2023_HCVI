#include <string.h>
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <sys/stat.h>
#include <pwd.h>
#include <unistd.h>
#include <dirent.h>

#include "TesterSessionImpl.h"
#include "ProgramSessionImpl.h"
#include "BridgeStateNotification.h"
#include "StatePublisherImpl.h"
#include "include/inv_comm_defs.h"
#include "common.h"
#include "evxa/MutexSupport.hxx"
#include "comm_utils/TesterHost.h"
#include "tpra/TpraDetails.h"
#include "tpra/tpra.h"
#include "restart_tester/RestartTester.h"

#include <boost/filesystem/fstream.hpp>

using namespace std;
using namespace LTXC::Uxi;

extern TestheadConnection*      testheadConnection;
extern ProgramControl*          programControl;
extern BridgeStateNotification* stateNotification;
extern StatePublisherImpl*      statePublisher;

TesterSessionImpl::TesterSessionImpl(const std::string& testerName)
{
    this->testerName = testerName;
}


TesterSessionImpl::~TesterSessionImpl()
{
}


bool TesterSessionImpl::IsLoaded()
{
    if (stateNotification->programServerUp())
        return statePublisher->GetTesterStateHistory().isLoaded;
    return false;
}


bool TesterSessionImpl::IsReady()
{
    EvxaMutex mutexLock(evxaMutex);
    testheadConnection->clearStatus();

    bool result = testheadConnection->isTesterReady();
    throwIfStatusNotOk(testheadConnection);
    return result;
}

namespace {
    vector<string> getTokens(const string& cmdline)
    {
        // tokenize the command line
        vector<string> tokens;
        string         token;
        istringstream  cmdlineStream(cmdline);
        while (getline(cmdlineStream, token, ' '))
            tokens.push_back(token);

        return tokens;
    }

    string readCommandLine(const string& process)
    {
        string   cmdline;
        ifstream in;

        // Sometimes the getline fails. Typically the first time a process has
        // been run in a while. I've no idea why. But if it happens then loop
        // and try again. It always seems to work the second time.
        do
        {
            string p = process + "/cmdline";
            in.open(p);
            if (in.fail())
                return ""; // Maybe the process has gone away?

            getline(in, cmdline);
        } while (in.fail()); // Did getline fail?

        // proc/cmdline uses nulls to separate arguments.

        size_t pos;
        while ((pos = cmdline.find('\0')) != string::npos)
            cmdline.replace(pos, 1, " ");

        return cmdline;
    }

    bool parseUtlmonCommandLine(const string& cmdline, string& testerName, string& releaseArchPath)
    {
        // Bail if this isn't utlmon
        vector<string> tokens = getTokens(cmdline);
        if (tokens.empty() || tokens.front().find("utlmon") == string::npos)
            return false;

        testerName.clear();
        releaseArchPath.clear();

        for (size_t i = 0; i < tokens.size(); i++)
        {
            if (tokens[i] == "-t" && tokens.size() > (i + 1))
                testerName = tokens[i + 1];
            else if (tokens[i] == "-ltx_path" && tokens.size() > (i + 1))
                releaseArchPath = tokens[i + 1];
        }
        return (!testerName.empty() && !releaseArchPath.empty());
    }

    string getUtlmonUserName(const string& tester, const string& release)
    {
        DIR* dir = opendir("/proc");
        if (!dir)
            return "";

        string name;

        // Check the directories in /proc for utlmon
        while (1)
        {
            struct dirent* entry = readdir(dir);
            if (!entry)
                break;

            if (atoi(entry->d_name) == 0)
                continue;

            string path    = string("/proc/") + entry->d_name;
            string cmdline = readCommandLine(path);
            string testerName;
            string releaseArchPath;

            // find the utlmon with the same tester name
            if (!parseUtlmonCommandLine(cmdline, testerName, releaseArchPath) || testerName != tester)
                continue;

            // get the relase name from the path and compare it
            size_t pos1 = releaseArchPath.rfind('/');
            size_t pos2 = releaseArchPath.rfind('/', pos1 - 1) + 1;
            string rel  = releaseArchPath.substr(pos2, pos1 - pos2);
            if (rel != release)
                continue;

            // get the user id of the running utlmon
            struct stat dirinfo;
            if (stat(path.c_str(), &dirinfo) < 0)
            {
                std::stringstream strm;
                strm << "Failed to get user id of utlmon process: errno=" << errno;
                throw runtime_error(strm.str());
            }

            // convert user id to user name
            char           buf[1024];
            struct passwd  pwd;
            struct passwd* result;
            getpwuid_r(dirinfo.st_uid, &pwd, buf, 1024, &result);
            if (result && result->pw_name)
                name = result->pw_name;
            break;
        }

        closedir(dir);
        return name;
    }

    string readUtl_iu_data_file(string const& testerName)
    {
        std::stringstream rval;
        std::stringstream iu_data_file;
        iu_data_file << stgcore::CommUtils::TesterHost::getTesterPath(testerName) << "/" << IU_DATA_FILE;
        boost::filesystem::ifstream fileStream(iu_data_file.str());
        if (!fileStream.is_open())
            throw runtime_error("Failed to read file: " + iu_data_file.str());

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
        return rval.str();
    }
}

string TesterSessionImpl::GetUserName()
{
    string unknown = "unknown";
    string release = GetReleaseName();
    string tester  = getenv("LTX_TESTER") ?: "";
    if (release.empty() || tester.empty())
        return unknown;

    // get the user name of utlmon running for the same tester and release
    string userName = getUtlmonUserName(tester, release);
    return (userName.empty() ? unknown : userName);
}


string TesterSessionImpl::GetProgramName()
{
    if (stateNotification->programServerUp())
        return statePublisher->GetTesterStateHistory().programName;
    return "";
}

string TesterSessionImpl::GetReleaseName()
{
    EvxaMutex mutexLock(evxaMutex);
    testheadConnection->clearStatus();
    string result = testheadConnection->getTesterRevision(true);
    throwIfStatusNotOk(testheadConnection);
    return result;
}

string TesterSessionImpl::GetBuildNumber()
{
    EvxaMutex mutexLock(evxaMutex);
    testheadConnection->clearStatus();

    string result = testheadConnection->getTesterBuildNumber();
    throwIfStatusNotOk(testheadConnection);
    return result;
}

bool TesterSessionImpl::IsInstance()
{
    return false;
}

string TesterSessionImpl::GetProgramPath()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string result = programControl->getProgramPath();
    throwIfStatusNotOk(programControl);
    return result;
}

string TesterSessionImpl::GetTesterInventory()
{
    EvxaMutex mutexLock(evxaMutex);
    testheadConnection->clearStatus();

    string result = string("Tester Name: ") + testheadConnection->getName() + '\n';
    result += string("Tester Software Revision: ") + testheadConnection->getTesterRevision(true) + '\n';
    result += string("Build Number: ") + testheadConnection->getTesterBuildNumber() + '\n';
    // read the utl_iu_data file
    result += "Tester Hardware:\n" + readUtl_iu_data_file(testheadConnection->getName()) + '\n';
    throwIfStatusNotOk(testheadConnection);
    return result;
}


string TesterSessionImpl::GetDefaultFileFilter(LTXC::Uxi::FileFilterType Type)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string filterType;

    switch (Type)
    {
    case FileFilterType::Load: filterType = "load"; break;
    case FileFilterType::Overlay: filterType = "overlay"; break;
    }

    string result;
    programControl->getDefaultFileFilter(filterType, result);

    throwIfStatusNotOk(programControl);
    return result;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


static void LoadOrNewProgram(
    EVXAStatus (ProgramControl::*pgapi)(const char*,
                                        WAIT_MODE    waitMode,
                                        DISPLAY_MODE displayMode,
#if UNISON_RELEASE > 184
                                        const char**),
#else
                                        char**),
#endif
    const string&         ProgramName,
    const vector<string>& Args)
{
    // Convert from C++ to C.

#if UNISON_RELEASE < 420
    char* cargs[Args.size() + 2];
#else
    const char* cargs[Args.size() + 2];
#endif // ENVISION

    size_t i;
    for (i = 0; i < Args.size(); ++i)
        cargs[i] = const_cast<char*>(Args[i].c_str());

    cargs[i++] = const_cast<char*>("-noGUI");
    cargs[i]   = 0; // Null delimiter

    // Call EVXA to get the work done. Need to always pass in NO_WAIT
    // or else we don't get any state notifications during the load.

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();
    (programControl->*pgapi)(ProgramName.c_str(), EVXA::NO_WAIT, EVXA::NO_DISPLAY, cargs);
    throwIfStatusNotOk(programControl);
}

// Load program into a running evxa sesion. Note: does not check tpra, make sure the correct
// session is running. Use -noGUI as a parameter to skip starting BinTool and ErrorTool
int TesterSessionImpl::LoadProgram(string&&         ProgramName,
                                    vector<string>&& Args)
{
    std::string program = ProgramName;
    std::string release(GetReleaseName());
    std::string buildNumber(GetBuildNumber());

    std::string utlrtArguments = "";
    for (unsigned i = 0; i < Args.size(); ++i)
        utlrtArguments += Args[i] + " ";
    
    // Wait for utlmon to be ready to load the program
    while (!IsReady())
        usleep(100000);

    // TODO: LoadTimeData

    std::string tpraFile(getenv("LTXC_TPRA_FILE") ?: ""); // tpraFile is only for the environment variable for U1709
    return stgcore::RestartTester::loadProgram(release, buildNumber, testerName, ProgramName, false, utlrtArguments, tpraFile);
}


void TesterSessionImpl::NewProgram(string&&         ProgramName,
                                   vector<string>&& Args)
{
    LoadOrNewProgram(&ProgramControl::newProgram, ProgramName, Args);
}


int32_t TesterSessionImpl::StartTool(vector<string>&& Args)
{
    pid_t        pid = 0;
    char*        arg_list[Args.size() + 1];
    unsigned int i = 0;

    for (i = 0; i < Args.size(); i++)
        arg_list[i] = (char*)Args[i].c_str();

    arg_list[i] = 0;

    EVXAStatus status = EVXA::startTool(arg_list, &pid);

    if (status != EVXA::OK)
    {
        stringstream err;
        err << "Unable to start tool: " << Args[0] << " : error " << EVXA::getStatusBuffer();
        throw runtime_error(err.str());
    }
    return pid;
}

void TesterSessionImpl::SetOperationMode(LTXC::Uxi::OperationMode Mode)
{
    EVX_OPERATION_MODE mode;
    switch (Mode)
    {
    case OperationMode::Production: mode = EVX_PRODUCTION_MODE; break;
    case OperationMode::Engineering: mode = EVX_ENGINEERING_MODE; break;
    default: mode = EVX_PRODUCTION_MODE; break;
    }

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();
    programControl->setOperationMode(mode);
    throwIfStatusNotOk(programControl);
}

void TesterSessionImpl::StartDiagnostics(vector<string>&& Args)
{
#if UNISON_RELEASE >= 420
    const char*  arg_list[Args.size() + 1];
    unsigned int i = 0;

    for (i = 0; i < Args.size(); i++)
        arg_list[i] = Args[i].c_str();

    arg_list[i] = 0;

    EvxaMutex  mutexLock(evxaMutex);
    EVXAStatus status = programControl->newDiagnosticSession(EVX_NO_SESSION_TYPE, "", EVXA::NO_WAIT, EVXA::DISPLAY, arg_list);

    if (status != EVXA::OK)
    {
        stringstream err;
        err << "Unable to start diagnostics: " << Args[0] << " : error " << EVXA::getStatusBuffer();
        throw runtime_error(err.str());
    }
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


// Exit process
void TesterSessionImpl::Exit()
{
    throwUnsupportedError(__PRETTY_FUNCTION__);
}
