/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "ProcessInfo.h"
#include <fstream>
#include <limits.h>
#include <netdb.h>
#include <pwd.h>
#include <grp.h>
#include <stdlib.h>
#include <sstream>
#include <iostream>
#include <string.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/types.h>
#include <dirent.h>
#include "cosmlib/file/FileUtil.h"
#include <errno.h>
#include <stdexcept>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

using namespace std;
using namespace LTXC;
using namespace LTXC::Cosmos;

static std::string getStatusLine(unsigned int processId, std::string matchField)
{
    stringstream filename;
    filename << "/proc/" << processId << "/status";

    ifstream in(filename.str());
    
    while (in.good())
    {
        string line, field;
        getline(in, line);
        istringstream lineStream(line);
        lineStream >> field;
        if (field == matchField)
            return line;

    }
    return "";
}


static string determineProcessName(unsigned int pid = 0)
{
    char buffer[PATH_MAX+1];
    string path = pid ? ("/proc/" + to_string(pid) + "/exe") : "/proc/self/exe";
    ssize_t len = readlink(path.c_str(), buffer, sizeof(buffer)-1);

    if (len < 0)
        len = 0;
    buffer[len] = 0; // Assure null terminated;

    // Just use the part after the final '/'.

    string name = buffer;

    size_t pos = name.rfind('/');
    if (pos != string::npos)
        return name.substr(pos+1);

    // There was no '/' in the name.

    return name;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string ProcessInfo::getProcessName()
{
	static string *procName(new string(determineProcessName()));

	// Sometimes utlrt is renamed to utlrt.real and replaced by a script
	// for running valgrind, totalview, etc. So if our process name is
	// utlrt.xyz, then lets say that it is utlrt.

	if (procName->compare(0, 5, "utlrt") == 0)
		return "utlrt";

	return *procName;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string ProcessInfo::getProcessName(unsigned int processId)
{
    // this will return empty if we are not the owner
    std::string name = determineProcessName(processId);
    if (name.empty())
    {
        // backup plan, get it from the status file
        std::string line = getStatusLine(processId, "Name:");
        istringstream lineStream(line);
        std::string field;
        lineStream >> field >> name;
    }
    return name;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
namespace {
    string testerName(const string& n) {
        if (n.empty()) { // If not given the tester name, do our best to determine it.
            const char *env(getenv("LTX_TESTER")); // First check the env.  This could be the simulator name.
            if ((env != 0) && (env[0] != 0))
                return env;
            if (FileUtil::fileExists("/opt/ltx_nic"))
                return ProcessInfo::getHostName(); // If on a realHW, the hostName is the default testerName.
        }
        return n;
    }
    const std::string &savedTesterName(const string& n="") {
        static string *save(new string(testerName(n))); // Assure name is valid even during shutdown.
        return *save;
    }
}

string ProcessInfo::getTesterName()
{
    return savedTesterName();
}

void ProcessInfo::setTesterName(const string &n)
{
    savedTesterName(n); // only sets on first set/get access.
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
namespace {
    string extendProcName(const string& n) {
        return ProcessInfo::getProcessName() + n;
    }
    const std::string &savedExtendedProcName(const string& n="") {
        static string *save(new string(extendProcName(n))); // Assure name is valid even during shutdown.
        return *save;
    }
}

string ProcessInfo::getExtendedProcessName()
{
    return savedExtendedProcName();
}

void ProcessInfo::setProcessNameExtension(const string &n)
{
    savedExtendedProcName(n); // only sets on first set/get access.
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string ProcessInfo::getUserName()
{
    const int BufLen = 1024*10;
    char buffer[BufLen];
    struct passwd pwd;
    struct passwd *result = NULL;

    getpwuid_r(getuid(), &pwd, buffer, BufLen, &result);
    if (result)
        return result->pw_name;

    return "unknown";
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

vector<string> ProcessInfo::getUserGroups()
{
    int          size = 20;
    gid_t        gids[size];
    const size_t buflen = 10240;
    char         buf[buflen];
    std::vector<std::string> groups;

    int numGrps = getgroups(size, gids);
    groups.reserve(numGrps);
    for (int idx = 0; idx < numGrps; ++idx) {
        struct group  grp;
        struct group *result = 0;
        getgrgid_r(gids[idx], &grp, buf, buflen, &result);
        if (result)
            groups.push_back(result->gr_name);
    }

    return groups;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string ProcessInfo::getHomeDir()
{
    // First try the environment variables

    const char *home = getenv("HOME");

    if (home)
        return home;

    // Then check the password file

    const int BufLen = 1024*10;
    char buffer[BufLen];
    struct passwd pwd;
    struct passwd *result = NULL;

    getpwuid_r(getuid(), &pwd, buffer, BufLen, &result);
    if (result == nullptr)
        return "";

    if (result->pw_dir)
        return result->pw_dir;

    // Nothing found

    return "";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string ProcessInfo::getHostName()
{
	char host[NI_MAXHOST+1];

	if (gethostname(host, NI_MAXHOST) == 0)
		return host;

	return "unknown";
}


//-----------------------------------------------------------------------------
//
// Check if the process is actually valgrind (or helgrind, etc.)
//
//-----------------------------------------------------------------------------

static bool isValgrind(unsigned int processId)
{
    stringstream filename;
    filename << "/proc/" << processId << "/exe";

    char resolved[PATH_MAX+1];
    if (realpath(filename.str().c_str(), resolved) == 0)
        return false;    // Maybe the process has gone away?

    return (strstr(resolved, "valgrind") != 0);
}


//-----------------------------------------------------------------------------
//
// Get the command line for the specified process ID.
//
//-----------------------------------------------------------------------------

string ProcessInfo::getCommandLine(unsigned int processId)
{
    stringstream filename;
    filename << "/proc/" << processId << "/cmdline";

    // Sometimes the getline fails. Typically the first time a process has
    // been run in a while. I've no idea why. But if it happens then loop
    // and try again. It always seems to work the second time.

    string cmdline;
    ifstream in;

    do
    {
        in.open(filename.str());
        if (in.fail())
            return "";    // Maybe the process has gone away?

        getline(in, cmdline);
    }
    while (in.fail());  // Did getline fail?

    // proc/cmdline uses nulls to separate arguments,
    // so replace them all with spaces.

    size_t pos;
    while ((pos = cmdline.find('\0')) != string::npos)
        cmdline.replace(pos, 1, " ");

    // trim space from the end
    cmdline.erase(cmdline.find_last_not_of(" ")+1);
    
    // Remove valgrind arguments

    if (isValgrind(processId))
    {
        size_t pos = 0;

        do
        {
            pos = cmdline.find(' ', pos) + 1;
        }
        while (cmdline[pos] == '-');

        cmdline.erase(0, pos);
    }

    return cmdline;
}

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
    //-----------------------------------------------------------------------------
    //
    // Checks a process's command line to see if it contains both the process name
    // and the tester name.
    //
    // If testerName is empty, then it is not checked.
    //
    //-----------------------------------------------------------------------------

    bool matchProcessName(const string& cmdline, const string& processName,
                          const string& testerName)
    {
        // Bail if this isn't the right process

        vector<string> tokens = getTokens(cmdline);
        if (tokens.empty() || tokens.front().find(processName) == string::npos)
            return false;

        // Check if the tester name appears on the command line

        if (testerName.empty())
            return true;

        for (size_t i = 0; i < tokens.size(); i++)
        {
            if (tokens[i] == testerName)
                return true;
        }

        return false;
    }

// }
    // pid_t findPid(const string& processName,
    //               const string& testerNameOrPath, unsigned int userId)
    // {
    //     string testerName = TesterHost::getTesterName(testerNameOrPath);

    //     // Check the directories in /proc for the process

    //     fs::directory_iterator end;
    //     for (fs::directory_iterator it("/proc"); it != end; ++it)
    //     {
    //         // If the entry is not numeric, then it's not a process

    //         pid_t pid = atoi(it->path().filename().string().c_str());
    //         if (pid == 0)
    //             continue;

    //         // Check if it's the process with the same tester name

    //         string cmdline = TesterHost::readCommandLine(it->path());

    //         if (!matchProcessName(cmdline, processName, testerName))
    //             continue;

    //         // Make sure the userId matches the running process

    //         // If the passed in userid was 0, don't check the user id
    //         // This should be OK as we should never be looking specifically for a process
    //         // owned by root, and id 0 is always root.
    //         if (userId == 0)
    //             return pid;

    //         struct stat dirinfo;
    //         if (stat(it->path().string().c_str(), &dirinfo) < 0)
    //             throw runtime_error(string("Failed to get user id of process: ") + strerror(errno));

    //         if (dirinfo.st_uid == userId)
    //             return pid;
    //     }

    //     return 0;
    // }
//-----------------------------------------------------------------------------
//
// Get the process IDs for all processes which match the process name.
//
//-----------------------------------------------------------------------------

vector<unsigned int> ProcessInfo::getProcessIds(const string &processName, bool /* allUsers */, std::string testerName)
{
    vector<unsigned int> pids;

    // Walk through all the running processes in /proc.

    DIR *dp = opendir("/proc");
    // size_t procNameLen = processName.length();

    dirent *entry;
    while (dp && ((entry = readdir(dp)) != 0))
    {
        pid_t pid = atoi(entry->d_name);
        if (pid == 0)
            continue;   // Only look for running process IDs

        string resolvedPath;

        string cmdLine = ProcessInfo::getCommandLine(pid);
        // size_t pos = cmdLine.find(' ');
        // if (pos != string::npos)
        //     resolvedPath = cmdLine.substr(0, pos);

        // // proc/<pid>/exe is only readable by the owner of the process
        // // so if we want to see all the processes, look at /proc/<pid>/cmdline
        // if (!isValgrind(pid) && !allUsers)
        // {
        //     string exePath = string("/proc/") + entry->d_name + "/exe";
        //     char resolved[PATH_MAX+1];

        //     // Fully resolve the path and use that path if possible
        //     if (realpath(exePath.c_str(), resolved) == 0)
        //         // Fall back to what the soft link is pointing to if realpath fails this can happen when dealing with
        //         // processes in containers/podman
        //         if (readlink(exePath.c_str(), resolved, sizeof(resolved) -1) <= 0)
        //             continue;   // Skip entries if error

        //     resolvedPath = resolved;
        // }

        // // Check if the resolved path ends with "/processName"

        // size_t resolvedLen = resolvedPath.length();

        // if (resolvedLen <= procNameLen)
        //     continue;   // Not found

        // size_t baseLen = resolvedLen - procNameLen;

        // if (resolvedPath[baseLen-1] != '/')
        //     continue;   // Not found
        // if (processName != &resolvedPath[baseLen])
        //     continue;   // Not found

        // The process matches
        if (matchProcessName(cmdLine, processName, testerName))
            pids.push_back(pid);
    }


    closedir(dp);
    return pids;
}

//-----------------------------------------------------------------------------
// special execute command. Strips LD_LIBRARY_PATH of unison directories.
//-----------------------------------------------------------------------------
ProcessInfo::ExecuteResults ProcessInfo::executeUnisonProcess(const std::string& exePath,
                                               const std::vector<std::string>& args,
                                               bool waitForProcess,
                                               const std::string& logFile)
{
   std::vector<std::string> patchEnvs({"LD_LIBRARY_PATH","LTXPATH","PATH","TM_PATH","BITMAP_PATH","GDT_PATH","CUSTOMER_DIR","HELPDOC_PATH","OPERATOR_TP_PATH","LTXHOME","XFILESEARCHPATH","CALFILES"});
    ExecuteResults rval;
    // Need to control the environment to insure LD_LIBRARY_PATH is not set
    std::vector<char*> cenvs;
    std::vector<char*> cargv;
    std::string        patchedLD_LIBRARY_PATH;

    // Fork for the command.
    pid_t newpid = fork();

    // Child process, exec the command.
    if (newpid == 0)
    {
        if (!logFile.empty())
        {
            int fd = -1;
            fd = TEMP_FAILURE_RETRY(open(logFile.c_str(), O_RDWR | O_CREAT, S_IRWXU | S_IRWXG | S_IRWXO));
            dup2(fd, STDOUT_FILENO);   // make stdout go to file
            dup2(fd, STDERR_FILENO);   // make stderr go to file
            close(fd);
        }
        for (std::string const& arg : args)
            cargv.push_back(const_cast<char*>(arg.c_str()));
        cargv.push_back(nullptr);

        std::string releaseName, buildNumber, newReleaseArch;
        if (FileUtil::parsePath(exePath, releaseName, buildNumber))
            newReleaseArch = FileUtil::getReleaseArchPath(releaseName, buildNumber);
        // keep this storage around until after the exec, so the pointers are are putting in the
        // venvs array stay valid.
        std::vector<std::string> patchedVenvs;
        for (int ii = 0; environ[ii] != nullptr; ++ii)
        {
            std::string env = environ[ii];
            size_t equalPos = env.find_first_of('=');
            string envName = env.substr(0, equalPos);
            string envValue = (equalPos != string::npos) ? env.substr(equalPos+1) : "";
            if (find(patchEnvs.begin(), patchEnvs.end(), envName) != patchEnvs.end() && 
                !newReleaseArch.empty())
            {
                std::string updated = FileUtil::updatePathForRelease(envValue, newReleaseArch);
                patchedVenvs.push_back(envName + "=" + FileUtil::updatePathForRelease(envValue, newReleaseArch));
                cenvs.push_back(const_cast<char*>(patchedVenvs.back().c_str()));
            }
            else
                cenvs.push_back(environ[ii]);
        }
        cenvs.push_back(nullptr);
        if (execve(exePath.c_str(), cargv.data(), cenvs.data()))
        {
            cerr << "Failed to exec " << exePath << ": " << strerror(errno) << endl;
            exit(-1);
        }
    }
    else if (waitForProcess)
    {
        int status = 0;
        TEMP_FAILURE_RETRY(waitpid(newpid, &status, 0));
        rval.status = WEXITSTATUS(status);
        rval.pid        = -1;
    }
    else
        rval.pid = newpid;

    return rval;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

unsigned int ProcessInfo::getProcessId()
{
	return getpid();
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

unsigned int ProcessInfo::getParentId()
{
	return getppid();
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

unsigned int ProcessInfo::getParentId(unsigned int processId)
{
    std::string line = getStatusLine(processId, "PPid:");
    istringstream lineStream(line);
    std::string field;
    unsigned int ppid = 0;
    lineStream >> field >> ppid;
    return ppid;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

unsigned int ProcessInfo::getUserId()
{
	return getuid();
}

unsigned int ProcessInfo::getProcessOwner(unsigned int processId)
{
    // The entry we are looking for in the status file looks like:
    // Uid:	8484	8484	8484	8484
    std::string line = getStatusLine(processId, "Uid:");
    istringstream lineStream(line);
    std::string field;
    unsigned int uid = 0;
    lineStream >> field >> uid;
    return uid;
}

bool ProcessInfo::isProcessRunning(unsigned int processId)
{
    try
    {
        if (kill(processId, 0) && (errno == ESRCH))
            return false;

        // The process appears to be running, but check if it's just a zombie

        string   filename = "/proc/" + to_string(processId) + "/status";
        ifstream ifs(filename);

        while (ifs.good())
        {
            string line;
            getline(ifs, line);

            if (line == "State:\tZ (zombie)")
                return false; // It's not really running
        }
    }
    catch (exception&)
    {
    }
    // If we get here then the process is alive and well

    return true;
}

std::set<unsigned int> ProcessInfo::getChildren(unsigned int processId, std::set<std::string> const& processNames)
{
    std::set<unsigned int> rval;
    // Walk through all the running processes in /proc.
    DIR *dp = opendir("/proc");

    dirent *entry;
    while (dp && ((entry = readdir(dp)) != 0))
    {
        pid_t pid = atoi(entry->d_name);
        if (pid == 0)
            continue;   // Only look for running process IDs

        unsigned int parentId = getParentId(pid);
        if (parentId == processId)
        {
            std::string processName = getProcessName(pid);
            if (processNames.empty() || processNames.count(processName))
            {
                std::set<unsigned int> grandChildren;
                rval.insert(pid);
                grandChildren = getChildren(pid, processNames);
                rval.insert(grandChildren.begin(), grandChildren.end());
            }
        }
    }
    // Didn't find a running bridge executable

    closedir(dp);
    return rval;
}
