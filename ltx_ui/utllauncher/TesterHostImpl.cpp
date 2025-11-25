#include "TesterHostImpl.h"
#include "ServerSettings.h"
#include "FileInputOutputImpl.h"
#include "TpraDetails.h"
#include "include/split.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/file/FileUtil.h"
#include "uxi/UxiIf.h"
#include <dirent.h>
#include <dlfcn.h>
#include <fstream>
#include <fcntl.h>
#include <iostream>
#include <link.h>
#include <pwd.h>
#include <algorithm>
#include <functional>
#include <set>
#include <string.h>
#include <sstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <cstdio>
#include <cctype>
#include <boost/algorithm/string/replace.hpp>
#include <boost/filesystem.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/tokenizer.hpp>
#include <boost/xpressive/xpressive.hpp>

using namespace std;
using namespace LTXC;
using namespace LTXC::Uii;
namespace bfs = boost::filesystem;
namespace xpr = boost::xpressive;
const char* simNameFormatString = "%s_utllauncher2_%d_sim";

// The list of all our child processes. We need
// this so we can kill them when we're exiting.

static set<pid_t> runningPids;

// Parent-child process info, used when killing child processes.
// ParentPidMap[child] = parent;

typedef map<pid_t, pid_t> ParentPidMap;

string GetServerConfigSettingInternal(const string &settingName);


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void throwErrno(const string &message, int errorNum)
{
    char buffer[BUFSIZ];

    throw runtime_error(message + ": " + strerror_r(errorNum, buffer, sizeof(buffer)));
}


//-----------------------------------------------------------------------------
//
// Returns the architecture name. E.g: x86_64_linux_2.6.32
//
//-----------------------------------------------------------------------------

static string getArchName()
{
    return LTXC::Cosmos::FileUtil::getArchName();
}


//-----------------------------------------------------------------------------
//
// Returns the release's path. E.g: /opt/ltx/releases/U1709
//
//-----------------------------------------------------------------------------

static string getReleasePath(const string &releaseName)
{
    string buildNumber = LTXC::Cosmos::FileUtil::getReleaseDefaultBuildNumber(releaseName);
    return LTXC::Cosmos::FileUtil::getReleaseTargetPath(releaseName, buildNumber);
}


//-----------------------------------------------------------------------------
//
// E.g: /opt/ltx/releases/U1703/x86_64_linux_2.6.32
//
//-----------------------------------------------------------------------------

static string getArchPath(const string &releaseName)
{
    string buildNumber = LTXC::Cosmos::FileUtil::getReleaseDefaultBuildNumber(releaseName);
    return LTXC::Cosmos::FileUtil::getReleaseArchPath(releaseName, buildNumber);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static string getCommandLine(const string &processId)
{
    string cmdline;
    ifstream in;

    // Sometimes the getline fails. Typically the first time a process has
    // been run in a while. I've no idea why. But if it happens then loop
    // and try again. It always seems to work the second time.

    do
    {
        in.open(string("/proc/") + processId + "/cmdline");
        if (in.fail())
            return "";    // Maybe the process has gone away?

        getline(in, cmdline);
    }
    while (in.fail());  // Did getline fail?

    // proc/cmdline uses nulls to separate arguments.

    size_t pos;
    while ((pos = cmdline.find('\0')) != string::npos)
        cmdline.replace(pos, 1, " ");

    return cmdline;
}


static vector<string> listDirectory(const string &path)
{
    vector<string> entries;
    
    DIR *dir = opendir(path.c_str());
    if (dir == 0)
        throwErrno("Cannot list directory " + path, errno);

    // Read each entry in the directory in turn

    struct dirent *result;
    while ((result = readdir(dir)) != NULL)
    {
        string filename = result->d_name;

        if ((filename != ".") && (filename != ".."))
            entries.push_back(filename);
    }

    closedir(dir);
    return entries;
}


static bool isValidReleasePath(string path)
{
    path += "/bin";
    return (access(path.c_str(), X_OK) == 0);
}


//-----------------------------------------------------------------------------
//
// TODO: the name could be a .una file or a TPRA .xml sidecar file??
//
//-----------------------------------------------------------------------------

static void validateRelease(const string &releaseName)
{
    string buildNumber = LTXC::Cosmos::FileUtil::getReleaseDefaultBuildNumber(releaseName);
    if (!isValidReleasePath(LTXC::Cosmos::FileUtil::getReleaseArchPath(releaseName, buildNumber)))
        throw runtime_error("Unknown Unison release " + releaseName);
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static string makeLdLibraryPath(const string &releaseName,
                                const string &oldPath)
{
    vector<string> paths = split(oldPath, ":");

    string ldLibraryPath;
    string value;
    string archPath = getArchPath(releaseName);

    // If the lib is not the first thing in the current path, then prepend it.
    // lib or lib64 or $LIB??

// Quick hack, should modify existing oldPath ??

    value  = archPath + "/extm/ovi/$LIB:";  // Need for EnVision R15.8
    value += archPath + "/$LIB/DNT/DNT:";   // Need for EnVision R15.8
    value += archPath + "/$LIB/DNT:";       // Need for EnVision R15.8
    value += archPath + "/$LIB";

    ldLibraryPath = value;

    return ldLibraryPath;
}


//-----------------------------------------------------------------------------
//
// Grab the user's current environment.
//
//-----------------------------------------------------------------------------

static map<string, string> getEnvVars()
{
    map<string, string> envVars;

    for (int i = 0; environ[i]; ++i)
    {
        string env = environ[i];
        size_t equals = env.find('=');

        if (equals != string::npos)
        {
            string val = env.substr(equals+1);
            env.erase(equals);

            envVars[env] = val;
        }
    }

    return envVars;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static map<string, string> makeEnvVars(const string &releaseName, const string &testerName)
{
    map<string, string> envVars = getEnvVars();

    string username = Cosmos::ProcessInfo::getUserName();
    string homedir  = Cosmos::ProcessInfo::getHomeDir();

    // Add/replace what we want.

    string rlsPath  = getReleasePath(releaseName);
    string archPath = getArchPath(releaseName);
    string home     = homedir;

    envVars["ARCH"]         = LTXC::Cosmos::FileUtil::getArch();
    envVars["ARCH_NAME"]    = getArchName();
    envVars["BITMAP_PATH"]  = string(".:") + home + "/bitmaps:"
                               + rlsPath + "/common/bitmaps";
    envVars["CALFILES"]     = archPath + "/testers/" + testerName + "/calfiles";
    envVars["CADENCE_DIR"]  = archPath;
    envVars["CUSTOMER_DIR"] = archPath + "/customer";
    envVars["DMD"]          = archPath + "/SiteConfig";
    envVars["ENV_INCLUDE_PATH"] = string(".:") + home + "/include:"
                                   + archPath + "/include";
    envVars["GDT_PATH"]     = string(".:") + home + "/gdt_support:"
                               + rlsPath + "/common/gdt_support";
    envVars["HELPDOC_PATH"] = string(".:") + home + ":"
                               + rlsPath + "/common/doc";
    envVars["LD_LIBRARY_PATH"] = makeLdLibraryPath(releaseName, envVars["LD_LIBRARY_PATH"]);
    envVars["LTXHOME"]      = archPath;
    envVars["LTX_TESTER"]   = testerName;
    envVars["MANPATH"]      = string("/usr/share/man:")
                               + archPath + "/unison/ltx/docs/UnisonAPI/man";
    envVars["PROJECTBIN"]   = archPath + "/bin";
    envVars["RDBU_PATH"]    = string(".:") + home + ":"
                               + rlsPath + "/common/rdbu_data";
    envVars["TARGET_NAME"]  = releaseName;
    envVars["TESTER"]       = "FX1";
    envVars["TESTER_ROOT"]  = rlsPath;
    envVars["TM_PATH"]      = string(".:") + home + "/tm_src/" + releaseName
                               + ":/opt/ltx/tm_src/" + releaseName
                               + ":" + archPath + "/custom_methods"
                               + ":" + archPath + "/test_methods";
    envVars["XUSERFILESEARCHPATH"] = home + "/unison-defaults/%N";

    // Don't change the operator tp path if it is already set.

    if (envVars.find("OPERATOR_TP_PATH") == envVars.end())
        envVars["OPERATOR_TP_PATH"] = string(".:") + home + ":" + archPath + "/testers/" + testerName + "/user_data:" + archPath + "/site";

    // Don't change LTX if it is already set.

    if (envVars.find("LTX") == envVars.end())
        envVars["LTX"] = "/opt/ltx";

    // Augment XFILESEARCHPATH

    string value = archPath + "/defaults/%N:"
                 + rlsPath + "/common/app-defaults/%N";

    if (envVars.find("XFILESEARCHPATH") == envVars.end())
        envVars["XFILESEARCHPATH"] = string("%D:") + value;
    else
    {
        string env = envVars["XFILESEARCHPATH"];
        if (env.find(value) == string::npos)
            envVars["FILESEARCHPATH"] = env + ":" + value;
    }

    // Prepend to various paths

    envVars["PATH"] = archPath + "/bin:"
                    + archPath + "/bin/DNT:"    // For EnVision R15.8
                    + archPath + "/com:"
                    + archPath + "/cmd:"
                    + archPath + "/scripts:"
                    + envVars["PATH"];

    envVars["LTXPATH"] = archPath + "/bin:"
                       + archPath + "/bin/DNT:"    // For EnVision R15.8
                       + archPath + "/com:"
                       + archPath + "/cmd:"
                       + archPath + "/scripts:"
                       + envVars["LTXPATH"];

    // All done

    return envVars;
}


//-----------------------------------------------------------------------------
//
// We can't call setenv because we may have multiple instances of LocalTester
// talking to different releases.
//
//-----------------------------------------------------------------------------

static pid_t execute(const string &releaseName, const string &testerName,
                     const string &path,
                     string args, const string &logFile)
{
    pid_t pid = 0;
    char szError[1024];
    int fd = -1;
    int flags = 0;
    mode_t mode = 0;

    if ( !logFile.empty() )
    {
        if( !access(logFile.c_str(),W_OK))
            flags = O_WRONLY;
        else if (errno == ENOENT)
        {
            flags = O_WRONLY | O_CREAT;
            mode = 0644;
        }
        else
            throwErrno("Cannot open log file " + logFile, errno);

        if (mode)
            fd = open(logFile.c_str(), flags, mode);
        else
            fd = open(logFile.c_str(), flags);

        if (fd < 0)
        {
            cerr << "Failed to open log file : " << logFile 
                 << " : "<<  errno 
                 << " : "<<  strerror_r(errno, szError, 1024) 
                 << endl;
            exit(1);    //??
        }
    }

    // Separate the command-line arguments.

    vector<string> argv = split(args, " ");
    argv.insert(argv.begin(), path);   // Follow linux conventions 

    // Convert from C++ to C

    const char *cargv[argv.size()+1];

    for (size_t i = 0; i < argv.size(); ++i)
        cargv[i] = argv[i].c_str();
    cargv[argv.size()] = 0;   // Null delimiter

    // Reformat the environment variables.

    map<string, string> env = makeEnvVars(releaseName, testerName);

    vector<string> envs;

    for (auto it = env.begin(); it != env.end(); ++it)
    {
        stringstream ss;
        ss << it->first << "=" << it->second;
        envs.push_back(ss.str());
    }

    // Convert from C++ to C

    const char *cenvs[envs.size()+1];

    for (size_t i = 0; i < envs.size(); ++i)
        cenvs[i] = envs[i].c_str();
    cenvs[envs.size()] = 0;   // Null delimiter

    // Now we're ready to go, run the command.

    pid = fork();

    if (pid == 0)
    {
        dup2(fd, 1);
        dup2(fd, 2);
        close(fd);

        execve(path.c_str(), (char * const *)cargv, (char * const *)cenvs);
    }
    else if (pid == -1)
        throwErrno("Cannot start process " + path, errno);

    close(fd);
    return pid;
}


//-----------------------------------------------------------------------------
//
// Returns the process ID of the named process.
// Returns 0 if the process is not found.
//
//-----------------------------------------------------------------------------

static pid_t getProcessId(const string &processName, const string &args, string *release)
{
    // Walk through all the running processes in /proc. Boost has nice classes
    // and methods to do things like this, but we don't want to introduce a
    // dependency on boost or deployment will become a big mess.

    DIR *dp = opendir("/proc");
    size_t procNameLen = processName.length();

    dirent *entry;
    while ((entry = readdir(dp)) != 0)
    {
        pid_t pid = atoi(entry->d_name);
        if (pid == 0)
            continue;   // Only look for running process IDs

        string exePath = string("/proc/") + entry->d_name + "/exe";
        char resolved[PATH_MAX+1];

        if (realpath(exePath.c_str(), resolved) == 0)
            continue;   // Skip entries if error

        // Check if the resolved path ends with "/processName"

        size_t resolvedLen = strlen(resolved);

        if (resolvedLen <= procNameLen)
            continue;   // Not found

        size_t baseLen = resolvedLen - procNameLen;

        if (resolved[baseLen-1] != '/')
            continue;   // Not found
        if (processName != &resolved[baseLen])
            continue;   // Not found

        // Is it connected to our tester? Check the command line to make sure

        string cmdline;
        ifstream in(string("/proc/") + entry->d_name + "/cmdline");
        getline(in, cmdline);

        if (cmdline.find(args) != string::npos)
        {
            // Yes, its already running!

            if (release)
            {
                string procpath(resolved);

                string::size_type arch = procpath.rfind("/x86_64_linux_");

                if (arch !=  string::npos)
                {
                    procpath = procpath.substr(0, arch);

                    string::size_type relStart = procpath.rfind('/' );

                    if (relStart !=  string::npos)
                        *release = procpath.substr(relStart+1, string::npos);
                }
            }

            closedir(dp);
            return pid;
        }
    }

    // Didn't find a running bridge executable

    closedir(dp);
    return 0;
}


//-----------------------------------------------------------------------------
//
// Returns the path containing /bin/utllauncher.
// The path will be something like <path>/x86_64_linux_2.6.32
//
//-----------------------------------------------------------------------------

static string findOurArchPath()
{
    bfs::path binPath  = bfs::read_symlink("/proc/self/exe").parent_path();
    bfs::path archPath = binPath.parent_path();
    return archPath.string();
}


//-----------------------------------------------------------------------------
//
// Returns the path of the matching uxi2evxa bridge executable to use.
//
// If there is no suitable bridge, or we don't need one, then an empty
// string is returned.
//
//-----------------------------------------------------------------------------

static string matchedBridge(const string &evxaLib)
{
    string ourPath = findOurArchPath();
    return ourPath + "/bin/uxi2evxa-U1909";

    // TODO: The tests should really be using the Producer package for this instead of
    // having a copy of utllauncher.
    // For the ubi and FUT tests, they can just hardcode the 1909 bridge


    // // All the known exported symbols of all known libevxa.so libraries.

    // extern vector<string> symbolTableU432;
    // extern vector<string> symbolTableU520;
    // extern vector<string> symbolTableU1709;
    // extern vector<string> symbolTableU1909;

    // // R15.8.4, CentOS 6.2, 32-bit
    // // U4.2.0, CentOS 6.2, 32-bit
    // // U4.2.1, CentOS 6.2, 32-bit
    // // U4.3.0, CentOS 6.2, 32-bit
    // // U5.1.0, CentOS 6.2, 32-bit

    // // Any override specified?

    // string ourPath = findOurArchPath();

    // if (getenv("UXI_FORCE_BRIDGE"))
    //     return ourPath + "/bin/uxi2evxa-" + getenv("UXI_FORCE_BRIDGE");

    // // Read the exported symbols from the libevxa.so
    // // that is in the release's archPath.

    // set<string> librarySymbols = readExportedSymbols(evxaLib);

    // // Does the symbol table we read in contain all the symbols we need for the
    // // bridge? Check in the order of most symbols to least

    // if (checkSymbols(symbolTableU1909, librarySymbols))
    //     return ourPath + "/bin/uxi2evxa-U1909";
    // if (checkSymbols(symbolTableU1709, librarySymbols))
    //     return ourPath + "/bin/uxi2evxa-U1709";
    // if (checkSymbols(symbolTableU520, librarySymbols))
    //     return ourPath + "/bin/uxi2evxa-U5.2.0";
    // if (checkSymbols(symbolTableU432, librarySymbols))
    //     return ourPath + "/bin/uxi2evxa-U4.3.2";

    // // No suitable bridge was found

    // return "";
}


//-----------------------------------------------------------------------------
//
// Returns the path of the appropriate uxi2evxa bridge executable to use.
//
//-----------------------------------------------------------------------------

static string getBridgePath(const string &releaseName)
{
    string archPath = getArchPath(releaseName);

    // Try the 64-bit version first
 
    string evxaLib = archPath + "/lib64/libevxa.so";
    if (access(evxaLib.c_str(), X_OK) == 0)
        return matchedBridge(evxaLib);

    evxaLib = archPath + "/lib/libevxa.so";
    if (access(evxaLib.c_str(), X_OK) == 0)
        return matchedBridge(evxaLib);

    // If we get here then we didn't find an evxa library.

    return "";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static bool isBridgeRunning(string bridgePath, const string &testerName)
{
    // We only care about the name of the executable, not it's path

    size_t pos = bridgePath.rfind('/');
    if (pos != string::npos)
        bridgePath.erase(0, pos+1);

    string args = "-tester";
    args += '\0';   // Arguments in /proc/.../cmdline are separated by zero
    args += testerName;

    return getProcessId(bridgePath, args, 0/*??*/);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void launchBridge(const string &releaseName,
                         const string &testerName,
                         const string &bridgePath)
{
#if 1
    string args;
    args += "-tester ";
    args += testerName;

    execute(releaseName, testerName, bridgePath, args, "/dev/null");
#else
    string args;

    args += " --tool=memcheck --track-origins=yes --show-possibly-lost=no --num-callers=100 --xml=yes --xml-file=/u/cgavin/vg_%p.xml ";
    args += bridgePath;
    args += " -tester ";
    args += testerName;

    execute(releaseName, testerName, "/user/tools/LINUX/Development/valgrind/v3.12.0/x86_64_linux_3.10.0/bin/valgrind", args, "/dev/null");
#endif
}


//-----------------------------------------------------------------------------
//
// Make sure we can communicate with the TesterServer (utlmon).
// We don't actually need to communicate so we just let the remote server
// go out of scope after we've established the connection.
//
// timeout = number of seconds to wait
//
//-----------------------------------------------------------------------------

static void connectToTesterServer(const string &testerName, int timeout)
{
    for (int i = 0; (timeout < 0) || (i <= timeout*10); ++i)
    {
        try
        {
            Uipc::RemoteServer testerServer(testerName, "UtlTesterServer");
            return;
        }
        catch (exception &exp)
        {
            // Ignore any exception during the timeout period and keep trying.

            usleep(100000);
        }
    }

    // Try one more time. If it fails this time, then let
    // the exception ripple back to the caller.

    Uipc::RemoteServer testerServer(testerName, "UtlTesterServer");
}


//-----------------------------------------------------------------------------
//
// Get the tester that a utlmon is running on
//
//-----------------------------------------------------------------------------

const string getUtlmonTester(const vector<string> &parts)
{
    auto it = find(parts.begin(), parts.end(), "-t");

    if ((it != parts.end()) && (++it != parts.end()))
        return *it;

    return "";
}


//-----------------------------------------------------------------------------
//
// Get the release that a utlmon is running from
//
//-----------------------------------------------------------------------------

const string getUtlmonRelease(const vector<string> &parts)
{
    auto it = find(parts.begin(), parts.end(), "-ltx_path");
    if ((it == parts.end()) || (++it == parts.end()))
        return "";

    // Now we know the release path
    string path = *it;
    std::string releaseName, buildNumber;
    LTXC::Cosmos::FileUtil::parsePath(path, releaseName, buildNumber);
    return releaseName;
    // auto slash = path.find("/x86_64_linux_");
    // if (slash != string::npos)
    //     path.erase(slash);

    // slash = path.rfind('/');
    // if (slash)
    // {
    //     path.erase(0, slash+1);
    //     return path;
    // }

    return "";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void killChildren()
{
    for (auto &it : runningPids)
        kill(it, SIGKILL);  // This is a bit drastic, maybe should be kinder
}


//-----------------------------------------------------------------------------
// Attempt to kill tester processes using their uxi interfaces
//-----------------------------------------------------------------------------
void KillTesterProcesses (const std::string& TesterName)
{
    // Exit utlrt
    try
    {
        std::string service = Uipc::lookupService(TesterName, "UtlProgramServer");
        shared_ptr<Uipc::RemoteServer> remoteServer(new Uipc::RemoteServer(service));
        Uxi::TesterSession object(*remoteServer, "ProgramSession");
        object.Exit();
    }
    catch(...)
    {}    // Exit Gem
    try
    {
        std::string service = Uipc::lookupService(TesterName, "UtlGemServer");
        shared_ptr<Uipc::RemoteServer> remoteServer(new Uipc::RemoteServer(service));
        Uxi::TesterSession object(*remoteServer, "Gem");
        object.Exit();
    }
    catch(...)
    {}
    // Exit Faproc
    try
    {
        std::string service = Uipc::lookupService(TesterName, "UtlFamoduleServer");
        shared_ptr<Uipc::RemoteServer> remoteServer(new Uipc::RemoteServer(service));
        Uxi::TesterSession object(*remoteServer, "Famodule");
        object.Exit();
    }
    catch(...)
    {}
    // Exit utlmon
    try
    {
        std::string service = Uipc::lookupService(TesterName, "UtlTesterServer");
        shared_ptr<Uipc::RemoteServer> remoteServer(new Uipc::RemoteServer(service));
        Uxi::TesterSession object(*remoteServer, "TesterSession");
        object.Exit();
    }
    catch(...)
    {}
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

TesterHostImpl::TesterHostImpl(WebServer &webServer)
 : webServer(webServer)
{
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

TesterHostImpl::~TesterHostImpl()
{
    try
    {
        killChildren();
        killOurSimulator();
        removeSimulators();
        removeQueuedFiles();
    }
    catch (exception &)
    {
        // This method is called when exiting, so if anything
        // goes wrong there is not much we can do about it.
    }
}


//-----------------------------------------------------------------------------
//
// Deletes any files which were queued up.
//
//-----------------------------------------------------------------------------

void TesterHostImpl::removeQueuedFiles()
{
    // We don't check for errors, can't do much about them now.

    boost::system::error_code ec;

    for (auto &it : filesToBeRemoved)
        bfs::remove_all(it, ec);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

vector<string> TesterHostImpl::GetDefaultSimulators(string &&ReleaseName)
{
    string path = getArchPath(ReleaseName) + "/default_sims";

    return listDirectory(path);
}


//-----------------------------------------------------------------------------
//
// Get the username
//
//-----------------------------------------------------------------------------

string TesterHostImpl::GetUsername()
{
    return Cosmos::ProcessInfo::getUserName();
}

//-----------------------------------------------------------------------------
//
// Find the user's home directory
//
//-----------------------------------------------------------------------------

string TesterHostImpl::GetHomeDirectory()
{
    return Cosmos::ProcessInfo::getHomeDir();
}

//-----------------------------------------------------------------------------
//
// Get the list of groups the user belongs
//
//-----------------------------------------------------------------------------
vector<string> TesterHostImpl::GetUserGroups()
{
    return Cosmos::ProcessInfo::getUserGroups();
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

vector<string> TesterHostImpl::GetReleases()
{
    return listDirectory("/opt/ltx/releases");
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

vector<Session> TesterHostImpl::GetRunningSessions()
{
    vector<Session> sessions;

    // Walk through all the running processes in /proc. Boost has nice classes
    // and methods to do things like this, but we don't want to introduce a
    // dependency on boost or deployment will become a big mess.

    DIR *dp = opendir("/proc");

    dirent *entry;
    while ((entry = readdir(dp)) != 0)
    {
        // Only check running processes, not other things in /proc

        if (atoi(entry->d_name) == 0)
            continue;

        // Find something with utlmon in the command line

        string cmdline = getCommandLine(entry->d_name);
        if ((cmdline.find("utlmon ") == string::npos)   // Unison
         && (cmdline.find("nicmond ") == string::npos)) // Envision
            continue;

        // We've found a Unison session running.

        Session session;
        vector<string> parts = split(cmdline, " ");

        session.tester        = getUtlmonTester(parts);
        session.release       = getUtlmonRelease(parts);
        session.loadedProgram = GetLoadedProgram(string(session.tester));

        // Remember for the caller

        sessions.push_back(session);
    }

    closedir(dp);
    return sessions;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string TesterHostImpl::GetRunningRelease(string &&TesterName)
{
    // Walk through all the running processes in /proc.

    DIR *dp = opendir("/proc");

    dirent *entry;
    while ((entry = readdir(dp)) != 0)
    {
        // Only check running processes, not other things in /proc

        if (atoi(entry->d_name) == 0)
            continue;

        // Find something with utlmon in the command line

        string cmdline = getCommandLine(entry->d_name);
        if ((cmdline.find("utlmon ") == string::npos)   // Unison
         && (cmdline.find("nicmond ") == string::npos)) // Envision
            continue;

        // Is the utlmon running on the named tester?

        vector<string> parts = split(cmdline, " ");
        if (getUtlmonTester(parts) != TesterName)
            continue;

        // We've found a Unison session running on the named tester.
        // So now let's figure out what release it is.

        string release = getUtlmonRelease(parts);
        if (!release.empty())
        {
            closedir(dp);
            return release;
        }
    }

    // There are no utlmon processes running on the named tester

    closedir(dp);
    return "";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string TesterHostImpl::GetLoadedProgram(string &&TesterName)
{
    // Walk through all the running processes in /proc.

    DIR *dp = opendir("/proc");

    dirent *entry;
    while ((entry = readdir(dp)) != 0)
    {
        // Only check running processes, not other things in /proc

        if (atoi(entry->d_name) == 0)
            continue;

        // Find something with utlrt in the command line

        string cmdline = getCommandLine(entry->d_name);
        if ((cmdline.find("utlrt ") == string::npos)    // Unison
         && (cmdline.find("utlrt ") == string::npos))   // Envision
            continue;

        // Is the utlrt running on the named tester?

        vector<string> parts = split(cmdline, " ");
        auto it = find(parts.begin(), parts.end(), "-tname");
        if (it == parts.end())
            continue;

        if ((++it == parts.end()) || (*it != TesterName))
            continue;

        // it's a match! We've found a Unison session running on
        // the named tester. So now let's figure out the name of
        // the loaded test-program.

        if (((it = find(parts.begin(), parts.end(), "-load")) == parts.end())
         && ((it = find(parts.begin(), parts.end(), "-new")) == parts.end()))
            continue;

        if (++it == parts.end())
            continue;

        closedir(dp);
        return *it;
    }

    // There are no matching utlrt processes running on the tester

    closedir(dp);
    return "";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string TesterHostImpl::GetDefaultRelease()
{
    // see if the server setting is configured
    string default_release = GetServerConfigSettingInternal("DEFAULT_RELEASE");

    // next try target name environment variable
    if (default_release.empty())
        default_release = getenv("TARGET_NAME") ?: "";

    // next try finding the relative path from utllauncher
    if (default_release.empty())
    {
        // archPath could be:
        // /opt/ltx/releases/<release_name>/x86_64_linux_3.10.0/customer/bin/utllauncher
        // or
        // /opt/ltx/releases/<release_name>/unison_tools/x86_64_linux_3.10.0/bin/utllauncher
        string ourPath = findOurArchPath();
        size_t endPos = ourPath.find_last_of('/');
        size_t startPos = ourPath.find_last_of('/', endPos);
        if (endPos != string::npos && startPos != string::npos && startPos != endPos)
        {
            --endPos;
            string releaseName = ourPath.substr(startPos+1, endPos-startPos);
            // if we came up with unison_tools, go back one more
            if (releaseName == "unison_tools")
            {
                endPos = startPos-1;
                startPos = ourPath.find_last_of('/', endPos);
                releaseName = ourPath.substr(startPos+1, endPos-startPos);
            }
        }
    }
    return default_release;
}

//-----------------------------------------------------------------------------
//  Looks for a tpra file that matches the given test program. Returns the release
//  name from the Tpra file.
//  @param Unafile the full path to the .una file
//  @note returns empty string if no tpra was found.
//-----------------------------------------------------------------------------

string  TesterHostImpl::GetTpraRelease(string &&Unafile)
{
    return UTL::TPRA::TpraDetails(Unafile).GetVersion();
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

vector<string> TesterHostImpl::GetSimulators()
{
    string home = Cosmos::ProcessInfo::getHomeDir();

    return listDirectory(home + "/synchro_sim");
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string TesterHostImpl::GetTesterName()
{
    char buffer[PATH_MAX+1];

    if (readlink("/opt/ltx/sys/node_data/ltx", buffer, sizeof(buffer)) == -1)
        return "";

    // The last part of the path is the tester's name

    char *slash = strrchr(buffer, '/');
    if (slash)
        return slash+1;

    // Give up

    return "";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void TesterHostImpl::Restart(string &&ReleaseName,
                             string &&TesterName,
                             string &&Options,
                             string &&LogFile)
{
    // Kill all tester processes using their uxi interfaces. Hopefully this works
    // and all processes are dead before we call RestartTester
    KillTesterProcesses(TesterName);

    validateRelease(ReleaseName);

    // Run the restart_tester command and wait for it to complete.
    int status = 0;
    pid_t pid = execute(ReleaseName, TesterName,
                        getArchPath(ReleaseName) + "/com/restart_tester",
                        TesterName + " " + Options,
                        LogFile.empty() ? "/dev/null" : LogFile);
 
    if (waitpid(pid, &status, 0) == -1)
        throw runtime_error("Failed to invoke restart_tester");

    // Any bad return value?

    if (WEXITSTATUS(status) != 0)
    {
        if (WEXITSTATUS(status) == 3)
            throw runtime_error("You don't have permission to kill the tester");

        if (WEXITSTATUS(status) == 4)
            throw runtime_error("Cannot start a simulator on a real tester");

        stringstream str;
        str << "restart_tester returned status " << WEXITSTATUS(status);

        throw runtime_error(str.str());
    }
}


//-----------------------------------------------------------------------------
//
// Returns a unique simulator name that we can use.
//
//-----------------------------------------------------------------------------

static string getOurSimName()
{
    static char buffer[80];
    const char* unitTestSim = getenv ("UNIT_TEST_SIMULATOR");
    if (unitTestSim)
        sprintf (buffer, unitTestSim);
    else
        sprintf (buffer, simNameFormatString, Cosmos::ProcessInfo::getUserName().c_str(), getpid());
    return string(buffer);
}


string TesterHostImpl::CreateEmptySimulator() {
    string username = Cosmos::ProcessInfo::getUserName();
    string homedir  = Cosmos::ProcessInfo::getHomeDir();
    
    // Create the sim directory
    if (!bfs::is_directory(homedir))
        throw runtime_error("User's home directory does not exist " + homedir);

    string simname = getOurSimName();
    string fullpath = homedir + "/synchro_sim/" + simname;
    MakeDirectory(fullpath + "/pwrup");
    //
    // minimum viable dmdx sim
    string simfile = fullpath + "/pwrup/unison_config";
    if( access( simfile.c_str(), F_OK ) == -1 ) {
        ofstream simFile(simfile);

        if (!simFile.good()) {
            string errMsg(strerror(errno));
            throw runtime_error(string("Failed to open") + simfile + ", " + errMsg);
        }

        simFile << "[TestHeadInventory]" << endl;
        simFile << "S30   = PHX_THCTL               , 974-1297-00-?-?,	n/a "
                << endl;
    }
    else
        throw runtime_error(string("TesterHostImpl::CreateEmptySimulator() file: ") + simfile + " already existed.");

    ifstream testFile(simfile.c_str());
    if (!testFile.good())
        throw runtime_error(string("TesterHostImpl::CreateEmptySimulator() failed to create file: ") + simfile);

    std::string firstLine;
    testFile >> firstLine;
    if (firstLine != "[TestHeadInventory]")
        throw runtime_error(string("TesterHostImpl::CreateEmptySimulator() badly formed file: ") + simfile);

    return simname;
}


//-----------------------------------------------------------------------------
//
// If we left a simulator running, then kill it
//
//-----------------------------------------------------------------------------

void TesterHostImpl::killOurSimulator()
{
    string simname = getOurSimName();
    vector<Session> runningSessions = GetRunningSessions();

    for (auto &runningSession : runningSessions)
    {
        if (runningSession.tester == simname)
            Kill(string(runningSession.release), string(simname), "", "/dev/null", true);
    }
}


//-----------------------------------------------------------------------------
//
// Finds all simulators that were started by a utllauncher
//
//-----------------------------------------------------------------------------

vector<SimInfo> TesterHostImpl::getOurSimulatorDirs()
{
    vector<SimInfo> simInfos;

    string username = Cosmos::ProcessInfo::getUserName();
    string formatString = username + string(simNameFormatString).substr(2);

    // Find all simulator directories
    vector<string> simulators = GetSimulators();
    for (auto simulator : simulators)
    {
        // Check if they were created by utllauncher
        int pid = -1;
        if (sscanf(simulator.c_str(), formatString.c_str(), &pid) == 1)
        {
            // Found one!
            simInfos.push_back({simulator, pid});
        }
    }
    const char* unitTestSim = getenv ("UNIT_TEST_SIMULATOR");
    if (unitTestSim)
        simInfos.push_back({string(unitTestSim), getpid()});

    return simInfos;
}


#ifdef UNUSED_CODE
//-----------------------------------------------------------------------------
//
// Check if the simulator is running on the current host
//
//-----------------------------------------------------------------------------
static bool isSimOnCurrentHost(const string &simName)
{
    string hostname = Cosmos::ProcessInfo::getHostName();
    string homedir  = Cosmos::ProcessInfo::getHomeDir();
    string simdir   = homedir + "/synchro_sim/";

    // Read the simulator's host name

    string hostfileName = simdir + simName + "/ports/utl_nic_host";
    ifstream hostFile(hostfileName);

    if (hostFile.good())
    {
        string simHost;
        hostFile >> simHost;

        if (simHost == hostname)
            return true;

    }

    return false;
}

#endif
//-----------------------------------------------------------------------------
//
// Remove any generated simulators directories and processes that are not
// associated with running testers.
// TBD - I could not figure out how to identify an orphaned sim, so I got rid
// of the cleanup of other sims.
//-----------------------------------------------------------------------------

void TesterHostImpl::removeSimulators()
{
    string homedir = Cosmos::ProcessInfo::getHomeDir();
    string simdir  = homedir + "/synchro_sim/";
    vector<SimInfo> simInfos = getOurSimulatorDirs();
    for (auto &simInfo : simInfos)
    {
        // Remove the simulator directory if it was created by this process or
        // belongs to a process that is no longer running.
        if (simInfo.name == getOurSimName())
        {
            // Try to remove the simulator directory
            boost::system::error_code ec;   // Ignore errors
            bfs::remove_all(simdir + simInfo.name, ec);

            // Remove the link in /opt/ltx/testers too
            bfs::remove("/opt/ltx/testers/" + simInfo.name, ec);
        }
    }
}


//-----------------------------------------------------------------------------
//
// Connect to the specified tester.
//
// Timeout is in seconds. If negative then infinte timeout.
//
//-----------------------------------------------------------------------------

void TesterHostImpl::Connect(string &&TesterName, int Timeout)
{
    // Find out what release is currently running

    string releaseName;
    for (int i = 0; (Timeout < 0) || (i <= Timeout*10); ++i)
    {
        releaseName = GetRunningRelease(std::move(TesterName));
        if (!releaseName.empty())
            break; // Found the release!

        usleep(100000); // 100ms
    }

    // Did we timeout?

    if (releaseName.empty())
        throw runtime_error("Unison is not running on the requested tester");

    // Should we start the uxi2evxa bridge or not?

    string bridgePath = getBridgePath(releaseName);
    if (!bridgePath.empty() && !isBridgeRunning(bridgePath, TesterName))
        launchBridge(releaseName, TesterName, bridgePath);

    // Now try to connect to a Uxi server. This will either
    // be the bridge or directly to native processes.
 
    connectToTesterServer(TesterName, Timeout);

    // Remember for calls to lookupService

    testerName = TesterName;
}


void TesterHostImpl::Kill(string &&ReleaseName,
                          string &&TesterName,
                          string &&Options,
                          string &&LogFile,
                          bool Wait)
{
    validateRelease(ReleaseName);

    // Run the normal restart_tester script but with the extra -k argument.

    string args = "-k ";
    args += Options;

    Restart(std::move(ReleaseName), std::move(TesterName), std::move(args), std::move(LogFile));

    if (!Wait)
        return;

    // Now wait for all the processes that are using the tester to go away.
    // Unfortunately the restart_tester script may return before all child
    // process have actually been killed.

    bool running;

    do
    {
        running = false;

        // Walk through all the running processes in /proc.

        DIR *dp = opendir("/proc");

        dirent *entry;
        while ((entry = readdir(dp)) != 0)
        {
            pid_t pid = atoi(entry->d_name);
            if (pid == 0)
                continue;   // Only look for running process IDs

            // Check the command-line to see if it is using our tester.

            string cmdline;
            ifstream in(string("/proc/") + entry->d_name + "/cmdline");
            getline(in, cmdline);

            // proc/cmdline uses nulls to separate arguments.

            size_t pos;
            while ((pos = cmdline.find('\0')) != string::npos)
                cmdline.replace(pos, 1, " ");

            // Is it using our tester?

            if (cmdline.find(TesterName) != string::npos)
                running = true;
        }
        closedir(dp);

        // Give the processes a moment to actually go away.

        if (running)
            usleep(100000);
    }
    while (running);    // Keep trying until no more processes are running.
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void TesterHostImpl::CopySimulator(string &&ReleaseName,
                                   string &&SourceSim,
                                   string &&DestSim)
{
    // Check if the source simulator exists
    string username = Cosmos::ProcessInfo::getUserName();
    string homedir  = Cosmos::ProcessInfo::getHomeDir();

    string sourceDir = getArchPath(ReleaseName) + "/default_sims/" + SourceSim;
    if (!bfs::exists(sourceDir))
        throw runtime_error("source simulator was not found");

    // Check if the destination simulator already exists

    string destDir = homedir + "/synchro_sim/" + DestSim;
    if (bfs::exists(destDir))
        throw runtime_error("destination simulator already exists");

    // Create the destination directory

    boost::system::error_code ec;
    if (!bfs::create_directory(destDir, ec))
        throwErrno("Cannot create simulator directory " + destDir, ec.value());

    // Now recursively copy all the files

    for (const auto &file : bfs::recursive_directory_iterator(sourceDir))
    {
        string relative = file.path().string();
        boost::replace_first(relative, sourceDir, "");
        string destFile = destDir + relative;

        bfs::copy(file.path(), destFile, bfs::copy_options::overwrite_existing);
    }

    // Open up permissions on pwrup files so users can immediately edit them

    vector<string> dirs = {destDir + "/pwrup", destDir + "/unison_pwrup"};

    for (const auto &dir : dirs)
    {
        if (bfs::exists(dir))
        {
            for (const auto &file : bfs::recursive_directory_iterator(dir))
                bfs::permissions(file.path(), bfs::add_perms|bfs::owner_write);
        }
    }
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string TesterHostImpl::LookupService(string &&Service)
{
    if (Service == "WebServer")
        return webServer.getAddress();
    else
        return Uipc::lookupService(testerName, Service);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
string GetServerConfigSettingInternal(const string &settingName)
{
    // check for environment variable override from the unit test
    string override_settingName = settingName;
    transform (override_settingName.begin(), override_settingName.end(), override_settingName.begin(), ::toupper);
    replace (override_settingName.begin(), override_settingName.end(), ' ', '_');
    replace (override_settingName.begin(), override_settingName.end(), '.', '_');
    override_settingName += "_OVERRIDE";
    const char *override_env = getenv(override_settingName.c_str());
    if (override_env)
        return string(override_env);

    return ServerSettings::instance().get(settingName);
}

string ExpandCommandInternal(const string &Command, const vector<NameValuePair> &Args, bool obfuscatePasswords)
{
    // Lookup the actual linux command to execute

    string line = GetServerConfigSettingInternal(Command);

    if (line.empty())
    {
        stringstream errMsg;
        errMsg << "The command: " << Command << " was not found in the server configuration.";
        throw runtime_error(errMsg.str().c_str());
    }

    // Substitute arguments etc.

    size_t pos;
    while ((pos = line.find("${")) != string::npos)
    {
        string replacement;
        bool found = false; // used to detect when an argument was present, but empty

        size_t endPos = line.find("}", pos);
        string key = line.substr(pos+2, endPos-pos-2);

        // Check for the magic path first

        if (key == "LAUNCHER_ARCHPATH")
            replacement = findOurArchPath();

        // Now check the arguments
        if (replacement.empty())
        {
            for (auto &arg : Args)
            {
                if (arg.name == key)
                {
                    found = true;
                    replacement = arg.value;
                }
            }
        }

        // Check the server settings

        if (replacement.empty())
            replacement = GetServerConfigSettingInternal(key);
    
        // Substitute the argument into the command line
        if (replacement.empty() && !found)
        {
            stringstream errMsg;
            errMsg << "The server command " << Command << " requires the argument: " << key << ", which was not provided. Parameters passed to this command are: ";
            for (auto arg : Args)
                errMsg << ((arg.name != Args.front().name) ? ", " : "") << arg.name;

            throw runtime_error(errMsg.str().c_str());
        }
        line.replace(pos, endPos-pos+1, replacement);
    }
    
    // obfuscate passwords: replace all characters in a key with PASSWORD in the name with a *
    if (obfuscatePasswords)
    {
        // see if this command contains a password argument
        const string pwArgString = "--password ";
        size_t pwLoc = line.find(pwArgString);
        if (pwLoc != string::npos)
        { 
            // fine the beginning and end of the actual password value
            size_t pwFieldStart = pwLoc + pwArgString.size();
            size_t pwFieldStop = line.find_first_of(' ', pwFieldStart);
            if (pwFieldStop == string::npos)
                pwFieldStop = line.size();
            // convert string locations to iterators for the transform algorithm
            string::iterator pwBegin = line.begin() + pwFieldStart;
            string::iterator pwEnd = line.begin() + pwFieldStop;
            transform (pwBegin, pwEnd, pwBegin, [=](char) { return '*'; });
        }
    }

    return line;
}

string TesterHostImpl::ExpandCommand(string &&Command, vector<NameValuePair> &&Args)
{
    return ExpandCommandInternal(Command, Args, true);
}

//-----------------------------------------------------------------------------
// Return the list of parameters for a command
// @param Command the name of the command whose parameters are to be returned
// Returns the list of paramters for the command
//-----------------------------------------------------------------------------

vector<string> TesterHostImpl::GetCommandParameters(string &&Command)
{
    vector<string> rval;
    // Lookup the actual linux command to execute

    string line = GetServerConfigSetting(std::move(Command));
    
    // Get arguments
    size_t pos = 0;
    while ((pos = line.find("${", pos)) != string::npos)
    {
        size_t endPos = line.find("}", pos);
        string key = line.substr(pos+2, endPos-pos-2);
        rval.push_back(key);
        pos = endPos+1;
    }
    return rval;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

FileInputOutput TesterHostImpl::Open(string &&path, FileAccessFlag flag, int32_t mode)
{
    FileInputOutputImpl *impl = new FileInputOutputImpl(path, flag, mode);
    uipcGetServer()->serve(impl);
    return *impl;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool TesterHostImpl::RemoveFile(string &&Path)
{
    return bfs::remove(Path);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void TesterHostImpl::RemoveFileAtExit(string &&Path)
{
    filesToBeRemoved.push_back(Path);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string TesterHostImpl::CanonicalizePath(string &&path)
{
    return bfs::canonical(path).native();
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static ssize_t readPipe(int fd, string *output, ExecuteCallback *callback,
                        void (ExecuteCallback::*func)(const string &))
{
    char buffer[1024];
    ssize_t len = read(fd, buffer, 102);

    if (len > 0)
    {
        buffer[len] = '\0';

        if (output)
            *output += buffer;      // Accumulate the output

        if (callback)
            (callback->*func)(buffer); // Send it to the client
    }

    return len;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static int execute(const string &commandLine,
                   string *stdoutStr, string *stderrStr,
                   ExecuteCallback *callback)
{
    int status;

    // Convert the arguments from C++ to C

    vector<string> argv = split(commandLine, " ");

    const char *cargv[4];
    cargv[0] = "/usr/bin/sh";
    cargv[1] = "-c";
    cargv[2] = commandLine.c_str();
    cargv[3] = nullptr;

    // Create the pipes to read from the child process
    int stdoutfd[2];    // 0 is read end, 1 is write end
    int stderrfd[2];

    if ((pipe(stdoutfd) == -1) || (pipe(stderrfd) == -1))
        throwErrno("Cannot create pipe for process " + commandLine, errno);

    // Now we're ready to go

    pid_t pid = fork();
    if (pid == -1)
        throwErrno("Cannot start process " + commandLine, errno);

    if (pid == 0)   // Child
    {
        // The order here is important. Because we've already closed stdout
        // and stderr of the utllauncher process, we need to close the unused
        // file descriptors before the dup or we may end up closing what we
        // just dup'ed.
 
        close(stdoutfd[0]);
        close(stderrfd[0]);

        dup2(stdoutfd[1], 1);
        dup2(stderrfd[1], 2);

        close(stdoutfd[1]);
        close(stderrfd[1]);

        // Run the command
        execv(cargv[0], (char * const *)cargv);

        // Nothing much we can do if execv fails

        _exit(0);
    }

    // We are the parent now

    runningPids.insert(pid);
    if (callback)
        callback->ChildProcessId(pid);

    // Don't need these

    close(stdoutfd[1]);
    close(stderrfd[1]);

    // Read all the output from the command

    ssize_t lenStdout;
    ssize_t lenStderr;

    do
    {
        lenStdout = 0;
        lenStderr = 0;

        // Wait for something to arrive from the child

        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(stdoutfd[0], &readfds);
        FD_SET(stderrfd[0], &readfds);

        select(max(stdoutfd[0], stderrfd[0]) + 1, &readfds, 0, 0, 0);

        // Something from stdout?

        if (FD_ISSET(stdoutfd[0], &readfds))
        {
            lenStdout = readPipe(stdoutfd[0], stdoutStr, callback,
                                 &ExecuteCallback::Stdout);
        }

        // Something from stderr?

        if (FD_ISSET(stderrfd[0], &readfds))
        {
            lenStderr = readPipe(stderrfd[0], stderrStr, callback,
                                 &ExecuteCallback::Stderr);
        }
    }
    while ((lenStdout > 0) || (lenStderr > 0)); // Keep going as long as we read something

    // No more output. Probably the pipes have been closed.

    runningPids.erase(pid);

    if (waitpid(pid, &status, 0) == -1)
        throwErrno("Problem waiting for process " + commandLine, errno);

    // Return the child processes exit code

    return status;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

ExecuteResult TesterHostImpl::Execute(string &&Command, vector<NameValuePair> &&Args)
{
    string output;
    string error;

    int status = execute(ExpandCommandInternal(Command, Args, false), &output, &error, nullptr);

    return ExecuteResult{output, error, status};
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

int TesterHostImpl::StartExecute(string &&Command, vector<NameValuePair> &&Args, const ExecuteCallback &Callback)
{
    ExecuteCallback callback = Callback;

    return execute(ExpandCommandInternal(Command, Args, false), nullptr, nullptr, &callback);
}


//-----------------------------------------------------------------------------
//
// Find the process info for every process.
//
//-----------------------------------------------------------------------------

static ParentPidMap ReadAllProcesses()
{
    ParentPidMap parents;

	// Match the /proc/*/stat file, whose process names might have spaces

	xpr::sregex rex = xpr::sregex::compile("^(\\d+)\\s+(\\([^)]+\\))\\s+(\\S+)\\s+(\\d+)\\s+(\\d+)\\b");

	for (bfs::directory_iterator it("/proc"); it != bfs::directory_iterator(); ++it)
	{
		int pid = atoi(bfs::path(*it).filename().c_str());

		if (pid == 0)
            continue;

	    try
		{
			bfs::path p = *it / "stat";
			ifstream file(p.c_str());
			string line;
			getline(file, line);
			if (line.empty())
				continue;

			xpr::smatch match;
			if (!xpr::regex_search(line, match, rex))
				continue;

			pid_t pid = boost::lexical_cast<pid_t>(match[1].str());
			pid_t parentPid = boost::lexical_cast<pid_t>(match[4].str());

			parents[pid] = parentPid;
		}
		catch (exception &)
		{
			// If anything went wrong reading the process's info, then
			// just ignore that process. This can happen for example
			// if the process goes away after we open the ifstream.
		}
	}

    return parents;
}


//-----------------------------------------------------------------------------
//
// Recursively kills all the children, grand-children, etc.
// of the specified parent.
//
//-----------------------------------------------------------------------------

static void killChildren(pid_t parentPid, int signalNumber)
{
    ParentPidMap parents = ReadAllProcesses();

    for (auto it = parents.begin(); it != parents.end(); ++it)
    {
        if (it->second == parentPid)
        {
            kill(it->first, signalNumber);
            killChildren(it->first, signalNumber);
        }
    }
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void TesterHostImpl::Signal(int ProcessId, int SignalNumber, bool SendToChildren)
{
    auto it = runningPids.find(ProcessId);

    if (it == runningPids.end())
        throw runtime_error("unknown process");

    if (kill(ProcessId, SignalNumber) != 0)
        throwErrno("Cannot send signal", errno);

    if (SendToChildren)
        killChildren(ProcessId, SignalNumber);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------


string TesterHostImpl::GetServerConfigSetting(string &&settingName)
{
    return GetServerConfigSettingInternal(settingName);
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string TesterHostImpl::GetTempFilename()
{
    return bfs::unique_path("/tmp/utl%%%%%%%%%%%%").string();
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

DirectoryEntry TesterHostImpl::GetFileInfo(string &&Path)
{
    DirectoryEntry entry;
    entry.name = Path;

    if (!stat(Path, entry))
        throw runtime_error("unknown file");

    return entry;
}

 
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

vector<DirectoryEntry> TesterHostImpl::ReadDirectory(string &&Path)
{
    vector<DirectoryEntry> entries;

    DIR *dir = opendir(Path.c_str());
    if (!dir)
        throwErrno("Cannot read directory " + Path, errno);

    // Read each entry in the directory in turn

    struct dirent *result;
    while ((result = readdir(dir)) != NULL)
    {
        DirectoryEntry entry;
        entry.name = result->d_name;

        // Just ignore entries that we can't stat

        if (stat(Path + '/' + entry.name, entry))
            entries.push_back(entry);
    }

    closedir(dir);
    return entries;
}

 
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void TesterHostImpl::MakeDirectory(string &&Path)
{
    boost::system::error_code ec;

    if (!bfs::create_directories(Path, ec))
        throwErrno("Cannot create directory " + Path, ec.value());
}

 
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void TesterHostImpl::RemoveDirectory(string &&Path)
{
    boost::system::error_code ec;

    if (!bfs::remove(Path, ec))
        throwErrno("Cannot remove directory " + Path, ec.value());
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool TesterHostImpl::stat(const string &path, DirectoryEntry &entry)
{
    struct stat buf;

    // We use stat so that we will follow symbolic links and return 
    // info about the file/directory that the link points to.

    if (::stat(path.c_str(), &buf))
        return false;

    entry.permissions  = buf.st_mode;
    entry.size         = buf.st_size;
    entry.modifiedTime = buf.st_mtime;

    // What type is the file?

    if (S_ISREG(buf.st_mode))
        entry.type = DirectoryEntryType::File;
    else if (S_ISDIR(buf.st_mode))
        entry.type = DirectoryEntryType::Directory;
    else
        entry.type = DirectoryEntryType::Other;

    return true;
}

