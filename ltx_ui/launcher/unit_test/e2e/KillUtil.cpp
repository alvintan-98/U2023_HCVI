#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <chrono>
#include <thread>
#include <boost/filesystem.hpp>
#include <boost/regex.hpp>
#include "process/ProcessInfo.h"

using namespace std;
using namespace LTXC;
namespace bfs = boost::filesystem;

// Copied from UNISON_TOOLS RestartTester.cpp & TesterHost.cpp

class HighResTimer
{
public:
    HighResTimer()
        : start(chrono::high_resolution_clock::now())
    {
    }

    ~HighResTimer() {}

    int elapsedSeconds()
    {
        return chrono::duration_cast<chrono::seconds>(chrono::high_resolution_clock::now() - start).count();
    }

private:
    std::chrono::high_resolution_clock::time_point start;
};

static bool isEnvSet(const char* env)
{
    const char* value = getenv(env);
    return (value && (strlen(value) > 0));
}

bool isInstrumentedBuild()
{
    return (isEnvSet("DO_VALGRIND") || isEnvSet("DO_HELGRIND") || isEnvSet("DO_CALLGRIND") || isEnvSet("PRE_UT"));
}

static vector<string> getTokens(const string& cmdline)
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
static bool matchProcessName(const string& cmdline, const string& processName,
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

string readCommandLine(const bfs::path& process)
{
    string   cmdline;
    ifstream in;

    // Sometimes the getline fails. Typically the first time a process has
    // been run in a while. I've no idea why. But if it happens then loop
    // and try again. It always seems to work the second time.
    do
    {
        bfs::path p = process / "cmdline";
        in.open(p.string());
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

//-----------------------------------------------------------------------------
//
// Find the named process running on the name tester as the specified user
//
//-----------------------------------------------------------------------------

pid_t findPid(const string& processName, const string& testerName, unsigned int userId)
{
    // Check the directories in /proc for the process

    bfs::directory_iterator end;
    for (bfs::directory_iterator it("/proc"); it != end; ++it)
    {
        // If the entry is not numeric, then it's not a process

        pid_t pid = atoi(it->path().filename().string().c_str());
        if (pid == 0)
            continue;

        // Check if it's the process with the same tester name

        string cmdline = readCommandLine(it->path());

        if (!matchProcessName(cmdline, processName, testerName))
            continue;

        // Make sure the userId matches the running process

        // If the passed in userid was 0, don't check the user id
        // This should be OK as we should never be looking specifically for a process
        // owned by root, and id 0 is always root.
        if (userId == 0)
            return pid;

        struct stat dirinfo;
        if (stat(it->path().string().c_str(), &dirinfo) < 0)
            throw runtime_error(string("Failed to get user id of process: ") + strerror(errno));

        if (dirinfo.st_uid == userId)
            return pid;
    }

    return 0;
}

bool isProcessRunning(pid_t pid)
{
    try
    {
        if (kill(pid, 0) && (errno == ESRCH))
            return false;

        // The process appears to be running, but check if it's just a zombie

        string   filename = "/proc/" + to_string(pid) + "/status";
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


//-----------------------------------------------------------------------------
//
// Waits for all the processes to go away.
// Removes pids from the set if the process is no longer running
//
//-----------------------------------------------------------------------------

void waitForProcesses(unordered_set<pid_t>& pids, int timeout, bool running = false)
{
    HighResTimer start;

    while ((pids.size() > 0) && (start.elapsedSeconds() < timeout))
    {
        for (auto& pid : pids)
        {
            if ((running && isProcessRunning(pid)) || (!running && !isProcessRunning(pid)))
            {
                pids.erase(pid);
                break; // Go back to the while loop because we've invalidated the iterator
            }
        }

        this_thread::yield();
    }
}

//-----------------------------------------------------------------------------
//
// Convert process names to pids
//
//-----------------------------------------------------------------------------

unordered_set<pid_t> getProcessIds(const vector<string>& processNames, const string& testerSimName)
{
    unsigned int uid = Cosmos::ProcessInfo::getUserId();

    unordered_set<pid_t> pids;
    for (auto& it : processNames)
    {
        pid_t pid = findPid(it, testerSimName, uid);
        if (pid != 0)
            pids.insert(pid);
    }

    return pids;
}

void killAndWait(const vector<string>& processNames, const string& testerSimName, bool force)
{
    const int timeout = isInstrumentedBuild() ? 10000 : 60; // Seconds

    // Convert process names to pids

    unordered_set<pid_t> pids = getProcessIds(processNames, testerSimName);

    // Ask each process to go away nicely. Keep signalling every second until
    // they go away. Pre-U1909 utlmon can miss a signal if it is sent too
    // early while the process is starting up.

    if (!force)
    {
        for (int i = 0; (i < timeout) && !pids.empty(); ++i)
        {
            for (auto& pid : pids)
                kill(pid, SIGTERM);

            // Wait for them to exit
            waitForProcesses(pids, 1);
        }
    }

    // No more being nice
    for (auto& pid : pids)
        kill(pid, SIGKILL);

    // Wait for them to exit
    waitForProcesses(pids, timeout);
}

void waitProcesses(const vector<string>& processNames, const string& testerSimName, bool running)
{
    unordered_set<pid_t> pids = getProcessIds(processNames, testerSimName);

    const int timeout = isInstrumentedBuild() ? 10000 : 60; // Seconds
    waitForProcesses(pids, timeout, running);

    if (!pids.empty())
    {
        stringstream strm;
        strm << "Timeout waiting for processes to be " << (running ? "up" : "down") << ":";
        for (auto& name : processNames)
            strm << " " << name;
        throw std::runtime_error(strm.str());
    }
}

string findGoodBuild(const std::string& release, const std::string& archName)
{
    set<string>             builds;
    boost::regex            reg {release + "\\.\\w\\w\\d+$"};
    bfs::directory_iterator endItr;
    for (bfs::directory_iterator itr("/opt/ltx/releases"); itr != endItr; ++itr)
    {
        string buildName = itr->path().filename().string();
        if (!boost::regex_match(buildName, reg))
            continue;

        ifstream file((itr->path() / "working" / archName / "BuildSummary.xml").string());
        if (!file)
            continue;

        stringstream strm;
        strm << file.rdbuf();
        std::string str = strm.str();
        if (str.find("<Error>0</Error>") != str.npos && str.find("<Warning>0</Warning>") != str.npos && str.find("<Failure>0</Failure>") != str.npos)
            builds.insert(buildName);
    }

    if (!builds.empty())
        return *builds.rbegin();
    return "";
}