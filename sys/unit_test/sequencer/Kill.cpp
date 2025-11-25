#include "Process.h"
#include "VncServer.h"
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <sstream>
#include <vector>
#include <memory>
#include <boost/algorithm/string/predicate.hpp>
#include <boost/filesystem.hpp>
#include <pwd.h>

using namespace std;
namespace bfs = boost::filesystem;

extern string getTime();
extern bfs::path const & getStartingDir();

set<pid_t> groupsToKill;

//-----------------------------------------------------------------------------
//
// Cleanly kills, or at least signals, the specified process.
//
// Returns true if the process was killed.
//
//-----------------------------------------------------------------------------

static bool killProcess(int signum, pid_t pid, const string &name)
{
    // Is the process still there?

    TEMP_FAILURE_RETRY(waitpid(pid, nullptr, WNOHANG));
    if (TEMP_FAILURE_RETRY(kill(pid, 0)) == -1 && errno == ESRCH)
        return false;

    // The process is still running
    // Are we killing with vengence?

    if (signum == SIGKILL)
    {
        // A stack dump may be useful to debug hung processes

        stringstream stack;
        stack << "/usr/bin/pstack " << pid;
        system(stack.str().c_str());

        // Now kill it for real

        TEMP_FAILURE_RETRY(kill(pid, signum));
        TEMP_FAILURE_RETRY(waitpid(pid, 0, 0)); // Remove zombies.

        cerr << "ut_sequencer " << getTime() << ": killed leftover child process: " << pid << " " << name << endl;
    }
    else
    {
        TEMP_FAILURE_RETRY(kill(pid, signum));
        TEMP_FAILURE_RETRY(waitpid(pid, nullptr, WNOHANG));

        if (signum != 0)
            cerr << "ut_sequencer " << getTime() << ": signaled leftover child process: " << pid << " " << name << " with " << signum << endl;
    }

    return true;
}


//-----------------------------------------------------------------------------
//
// Kills all the children and siblings of the specified parent.
//
//-----------------------------------------------------------------------------

// Recursively get the PIDs to signal
// We do this first to make sure we can get to everyone if a parent disappears from another thing dieing.
// We'll also grab all the group IDs so we can add them as additional groups to kill as some programs change their group
static void GetPidsToKill(ProcessMap const & processes, pid_t parent, std::map<pid_t, PidInfo> & pidsToKill, bool directOnly)
{
    // TODO:
    // See https://stackoverflow.com/questions/21458095/php-how-can-i-uniquely-identify-a-process-on-linux
    // We can make a list of all the PIDs at any step that match our critera and make sure to kill them later,
    // even if their ppid changes
    if (groupsToKill.empty())
        groupsToKill.insert(getpgrp());

    for (auto it = processes.begin(); it != processes.end(); ++it)
    {
        auto & key = it->first;
        auto & value = it->second;

        if (pidsToKill.find(key) != pidsToKill.end())
            continue;

        // Don't kill ourselves!
        if (key == getpid())
            continue;

        if (value.ppid == parent || groupsToKill.count(value.grp))
        {
            if (value.grp != 1)
                groupsToKill.insert(value.grp);
            pidsToKill[value.pid] = value;
            if (!directOnly)
                GetPidsToKill(processes, value.pid, pidsToKill, directOnly);
        }
    }
}

static bool killProcesses(int signum, pid_t parent, bool directOnly = false)
{
    bool anyKilled = false;

    size_t count = 1;
    // Try extra hard for SIGSTOP
    if (signum == SIGSTOP)
        count = 5;

    for(size_t it = 0; it < count; ++it)
    {
        if (it != 0)
            usleep(10000);

        std::map<pid_t, PidInfo> pids;
        ProcessMap processes = ReadAllProcesses();
        GetPidsToKill(processes, parent, pids, directOnly);
        // If there were no PIDs left, return
        if (pids.empty())
            return anyKilled;

        for(auto & pair : pids)
        {
            auto & info = pair.second;
            anyKilled |= killProcess(signum, info.pid, info.name);
        }
    }

    return anyKilled;
}


//-----------------------------------------------------------------------------
//
// Kill all our child processes
//
//-----------------------------------------------------------------------------

static bool killChildren(int signum, bool directOnly = false)
{
    return killProcesses(signum, getpid(), directOnly);
}


//-----------------------------------------------------------------------------
//
// Returns true if there are no child processes running.
//
//-----------------------------------------------------------------------------

static bool waitForChildrenToExit(int timeout, bool directOnly = false)
{
    cerr << "ut_sequencer " << getTime() << ": waiting for children to exit for " << timeout << " seconds" << endl;

    // Run at least once, even if we're exiting
    int count = 1;
    if (timeout)
        count = timeout;
    for (int i = 0; i < count; ++i)
    {
        // Use signal 0 to check if any processes are still alive.
        // If nothing was "killed", then there are no children still running.

        if (killChildren(0, directOnly) == false)
            return true;

        if (timeout)
            sleep(1);
    }

    return false;
}

struct CleanupFuseMounts
{
    ~CleanupFuseMounts()
    {
        // Search under /tmp/unison_<username>/lib for mounted directories.
        // Check if pid exists. If pid does not exist, then unmount directory and remove directory
        uid_t uid = geteuid();
        struct passwd* pw = getpwuid(uid);
        std::string username("");
        if (pw)
            username = pw->pw_name;        
        const std::string path = "/tmp/unison_" + username + "/mounts";
        bfs::path tmpFusePath(path);

        if (bfs::exists(tmpFusePath))
        {
            bfs::directory_iterator end;

            for (bfs::directory_iterator itr(tmpFusePath); itr != end; ++itr)
            {
                try
                {
                    const bfs::path fuseMount = *itr;
                    const std::string parentFusePid = fuseMount.filename().string();
                    if (kill(stoi(parentFusePid), 0) == 0 || errno != ESRCH)
                        continue;
                    boost::system::error_code ec;
                    // Ignore any errors from the command by sending them to dev null
                    std::string command = "/usr/bin/fusermount -u " + fuseMount.string() + " >& /dev/null";
                    system(command.c_str());

                    if (!fuseMount.empty() && bfs::exists(fuseMount, ec))
                        bfs::remove_all(fuseMount, ec);
                }
                catch(std::exception&)
                {}
            }
        }        
    }
};


//-----------------------------------------------------------------------------
//
// Kills any left-over child processes that are still running.
//
// Returns true if there was nothing to do, false if something needed to be
// cleaned up.
//
//-----------------------------------------------------------------------------

bool CleanUpChildProcesses(bool instrumentedBuild, int timeout, std::unique_ptr<VncServer> && vncServerPtr)
{
    // Before returning, check for any leftover fuse mounts
    CleanupFuseMounts cleanupCtx {};
	if (instrumentedBuild)
		timeout *= 100;

    cerr << "ut_sequencer " << getTime() << ": cleaning up any leftover child processes. Timeout is " << timeout << " seconds. PGRP is: " << getpgrp() << endl;

    // First of all, let's wait for the child processes to exit by themselves.
    // Sometimes some of them may be a bit slow.

    // Note that this is not directOnly so we can gather all the group IDs
    if (waitForChildrenToExit(instrumentedBuild ? timeout : 0))
        return true;

    // If we had a VNC, now that we've waited once and got the pgid list
    // Kill the vnc server:
    if (vncServerPtr)
    {
        vncServerPtr.reset();
        if (waitForChildrenToExit(timeout ?: 2))
            return true;
    }

    // Now ask our direct children to go away

    cerr << "ut_sequencer " << getTime() << ": sending SIGTERM to children" << endl;
    killChildren(SIGTERM, true);

    // And give them some time

    if (waitForChildrenToExit(timeout ?: 10, true))
        return true;

    // If we get here then there are still child processes running, so its
    // time to get mean. Firstly stop everything so we don't get new children
    // created

    cerr << "ut_sequencer " << getTime() << ": sending SIGSTOP+SIGKILL to children" << endl;
    killChildren(SIGSTOP);

    std::map<pid_t, PidInfo> pids;
    ProcessMap processes = ReadAllProcesses();
    GetPidsToKill(processes, getpid(), pids, false);

    bool leftoverUnison = false;
    for(auto const & pair : pids)
    {
        auto const & exe  = pair.second.exe;
        if (boost::starts_with(exe, "/opt/ltx/") ||
            boost::starts_with(exe, "/vobs/")||
            boost::starts_with(exe, "/view/"))
        {
            leftoverUnison = true;
            break;
        }
    }

    // For anything left over, get coredumps for them which can be seen with a debugger to see what the stack/variables/etc looked like
    {
        std::map<pid_t, PidInfo> pids;
        ProcessMap processes = ReadAllProcesses();
        GetPidsToKill(processes, getpid(), pids, false);

        try {
            // Clean up any existing coredumps
            bfs::path coreDirPath = getStartingDir() / "coredumps";
            if (bfs::exists(coreDirPath))
                bfs::remove_all(coreDirPath);

            for(auto const & pair : pids)
            {
                auto const & exe  = pair.second.exe;
                if (boost::starts_with(exe, "/opt/ltx/") ||
                    boost::starts_with(exe, "/vobs/")||
                    boost::starts_with(exe, "/view/"))
                {
                    try
                    {
                        bfs::path path = coreDirPath / exe;
                        bfs::create_directories(path.parent_path());
                        std::stringstream cmd;
                        cmd << "/usr/bin/gcore -o " << path << " " << pair.first;
                        system(cmd.str().c_str());
                    }
                    catch(std::exception &)
                    {
                    }
                }
            }
        }
        catch(std::exception &)
        {
        }
    }

    // And now force kill them
    killChildren(SIGKILL);

    waitForChildrenToExit(timeout);

    if (leftoverUnison)
        cerr << "ut_sequencer " << getTime() << ": testcase failed due to leftover child unison related process(s)" << endl;

    return !leftoverUnison;
}
