#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <errno.h>
#include <iostream>
#include <map>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <atomic>
#include <memory>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <sys/prctl.h>
#include <unistd.h>
#include <vector>
#include <set>
#include <regex>
#include <thread>
#include <typeinfo>
#include <sys/resource.h>
#include <boost/tokenizer.hpp>
#include <boost/filesystem.hpp>
#include <boost/xpressive/xpressive.hpp>
#include <boost/lexical_cast.hpp>
#include "ChangeDirectory.h"
#include "ConfigFile.h"
#include "ErrorFile.h"
#include "SerializedLock.h"
#include "Simulator.h"
#include "VncServer.h"
#include "Process.h"
#include "include/ThreadSafeSignalHandler.h"

extern bool CleanUpChildProcesses(bool instrumentedBuild, int timeout, std::unique_ptr<VncServer> && vncServerPtr);

using namespace std;
namespace bfs = boost::filesystem;
namespace xpr = boost::xpressive;


// Variables to accumulate the results.

static int numPass = 0;
static int numFail = 0;

static bool longTimeout = false;
static bool serialize   = false;
static bool runVnc      = false;
static bool noChangeDirectory = false;
static string utPath;
static string utArgs;
static vector<string> argGroups;
static int simCount = 0;
static std::atomic<int> cleanupTimeout { 60 };
static std::atomic<bool> receivedExitSignal { false };

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

LTXC::ThreadSafeSignalHandler & threadSafeSignalHandler();


bfs::path const & getStartingDir()
{
    static bfs::path path = bfs::current_path();
    return path;
}
// Call early before ChangeDirectory to store our starting path
static auto const & dummyPath = getStartingDir();

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static bool IsEnvSet(const char *env)
{
    const char *value = getenv(env);

    return (value && (strlen(value) > 0));
}


//-----------------------------------------------------------------------------
//
// Check to see if the build is running with special instrumentation.
//
//-----------------------------------------------------------------------------

static bool IsInstrumentedBuild()
{
    return (IsEnvSet("DO_VALGRIND") ||
            IsEnvSet("DO_HELGRIND") ||
            IsEnvSet("DO_CALLGRIND") ||
            IsEnvSet("PRE_UT"));
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

string getTime()
{
    time_t t = time(0);
    char buffer[1024];

    strftime(buffer, 1024, "%F %T", localtime(&t));

    return buffer;
}


//-----------------------------------------------------------------------------
//
// How long should we allow each unit-test to run for?
//
//-----------------------------------------------------------------------------

static int GetTimeout()
{
    // Instrumented builds may take a lot longer to run.
    if (IsInstrumentedBuild())
    {
        if (serialize)
            return 3600; // 1 hour for serialized tests
        return 86400; // 24 hours for parallel tests
    }
    // Check if we are running longtest stuff, if yes then increase the timeout
    else if (longTimeout)
        return 3600; // 1 hour
    return 1800; // 30 minutes
}

//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

static string GetPreUt()
{
    string env;
    const char *ptr = getenv("PRE_UT");

    if (ptr)
        env = string(ptr) + ' ';

    return env;
}


//-----------------------------------------------------------------------------
//
// Returns true if there was nothing to do, false if something needed to be
// cleaned or if the cleanup was unsuccessful.
//
// Prints an "Info:" message if one or more shmid's is seen in multiple cleanups
//-----------------------------------------------------------------------------

static bool CleanUpSharedMemorySegments(pid_t childPid, bool silent)
{
    // Grab the output from the ipcs command.

    FILE *file = popen("ipcs -mp", "r");

    if (!file)
        throw runtime_error("FAILURE, Can't execute \"ipcs -mp\", shared memory won't be cleaned up.");

    // Loop for each line of output.

    bool result = true;

    while (!feof(file))
    {
        char buffer[1024];
        if (fgets(buffer, sizeof(buffer), file) == nullptr)
            break;  // End of file.

        // Extract the shared-memory id and the creator's pid.

        unsigned int shmid;
        pid_t cpid;

        if (sscanf(buffer, "%u %*s %i %*uh", &shmid, &cpid) != 2)
            continue;   // Wasn't a line with data.

        // Only deal with shared-memory that the specified process created.

        if (cpid != childPid)
            continue;

        // We found one to be removed.

        char command[100];
        sprintf(command, "ipcrm -m %u > /dev/null 2>&1", shmid);

        if (system(command) != 0)
        {
            cerr << "ut_sequencer " << getTime() << ": warning, shared memory segment id " << shmid
                 << " could not be removed." << endl;
        }

        result = true;
    }

    // All done.

    pclose(file);

    if (!result && !silent)
        cerr << "ut_sequencer " << getTime() << ": testcase failed due to leftover shared memory" << endl;

    return result;
}


//-----------------------------------------------------------------------------
//
// Returns true if there was nothing to do, false if something needed to be
// cleaned or if the cleanup was unsuccessful.
//
// Prints an "Info:" message if one or more semid's is seen in multiple cleanups
//
//-----------------------------------------------------------------------------

static bool CleanUpSemaphores(pid_t childPid, bool silent)
{
    // Grab the output from the ipcs command.

    FILE *file = popen("ipcs -s", "r");

    if (!file)
        throw runtime_error("FAILURE, Can't execute \"ipcs -s\", semaphores won't be cleaned up.");

    // Loop for each line of output.

    bool result = true;

    while (!feof(file))
    {
        char buffer[1024];
        if (fgets(buffer, sizeof(buffer), file) == nullptr)
            break;  // End of file.

        // Extract the semaphore id.

        unsigned int semid;
        if (sscanf(buffer, "0x%*x %u %*s %*o %*d", &semid) != 1)
            continue;   // Wasn't a line with data.

        char command[100];
        sprintf(command, "ipcs -s -i %u > /dev/null 2>&1", semid);

        // Find the creator's pid for each semaphore. If the semaphore has
        // already been removed by the time we get here, then no problem.

        FILE *semdata = popen(command, "r");
        if (!semdata)
            throw runtime_error((string)"FAILURE, Can't execute \"ipcs -s -i\", semaphores won't be cleaned up.");

        while (!feof(semdata))
        {
            if (fgets(buffer, sizeof(buffer), semdata ) == nullptr)
                break;

            pid_t cpid;
            if (sscanf(buffer, "%*u %*u %*u %*u %i", &cpid) != 1 )
                continue;

            // Only deal with shared-memory that the specified process created.

            if (cpid != childPid)
                continue;

            // We found one to be removed.

            sprintf(command, "ipcrm -s %u > /dev/null 2>&1", semid);
            if (system(command) != 0)
            {
                cerr << "ut_sequencer " << getTime() << ": warning, semaphore id " << semid
                     << " could not be removed." << endl;
            }

            result = false;
        }

        pclose(semdata);
    }

    // All done.

    pclose(file);

    if (!result && !silent)
        cerr << "ut_sequencer " << getTime() << ": testcase failed due to leftover semaphores" << endl;

    return result;
}


//-----------------------------------------------------------------------------
//
// Returns true if there was nothing to do, false if something needed to be
// cleaned or if the cleanup was unsuccessful.
//
//-----------------------------------------------------------------------------

static bool CleanUp(pid_t childPid, const string &executable, bool silent)
{
    bool result = true;

    result &= CleanUpSharedMemorySegments(childPid, silent);
    result &= CleanUpSemaphores(childPid, silent);

    return result;
}


//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

static void PrintSeparator()
{
    cerr << "-------------------------------------------------------------------------------" << endl;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void PrintResourceUsage(const string &executable)
{
    struct rusage usage;
    getrusage(RUSAGE_CHILDREN, &usage);

    cerr << "ut_sequencer " << getTime() << ": " << executable
         << " occupied " << usage.ru_maxrss
         << " Kbytes of memory" << endl;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void PrintExitMessage(const string &executable, int status, int seconds)
{
    PrintSeparator();

    cerr << "ut_sequencer " << getTime() << ": " << executable;
    cerr << (status ? " failed with" : " returned");
    cerr << " exit status " << status
         << " after " << seconds << " seconds" << endl;

    PrintResourceUsage(executable);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void PrintCrashMessage(const string &executable, int signal, int seconds)
{
    PrintSeparator();

    cerr << "ut_sequencer " << getTime() << ": " << executable
         << " crashed with signal " << signal
         << " after " << seconds << " seconds" << endl;

    PrintResourceUsage(executable);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void PrintTimeoutMessage(const string &executable, int seconds)
{
    PrintSeparator();

    if (receivedExitSignal)
        cerr << "ut_sequencer " << getTime() << ": " << executable
             << " received exit signal, terminated after " << seconds
             << " seconds." << endl;
    else
        cerr << "ut_sequencer " << getTime() << ": " << executable
             << " timed out, terminated after " << seconds
             << " seconds." << endl;

    PrintResourceUsage(executable);
}


//-----------------------------------------------------------------------------
//
// Returns true if successful.
//
//-----------------------------------------------------------------------------

static bool WaitForChild(pid_t pid, const string &executable)
{
    // Loop waiting for the child to return (or crash!)

    time_t startSeconds = time(nullptr);
    time_t endSeconds = startSeconds + GetTimeout();

    while (!receivedExitSignal && time(nullptr) < endSeconds)
    {
        // Check on the child processes.

        int status = 0;
        if (TEMP_FAILURE_RETRY(waitpid(pid, &status, WNOHANG)) > 0)
        {
            // It changed state.

            if (WIFEXITED(status))
            {
                // If we exited normally, then get the return status.

                int returnValue = WEXITSTATUS(status);

                int elapsedSeconds = time(nullptr) - startSeconds;
                PrintExitMessage(executable, returnValue, elapsedSeconds);

                return (returnValue == 0);
            }

            if (WIFSIGNALED(status))
            {
                int signal = WTERMSIG(status);

                int elapsedSeconds = time(nullptr) - startSeconds;
                PrintCrashMessage(executable, signal, elapsedSeconds);

                return false;
            }

            return false;   // We don't know why it exited.
        }

        // Wait a little.

        usleep(100000);
    }

    // If we get here then we have timed out.

    cout << flush;

    // Only screendump if we time out, not if we ctrl-c
    if (!receivedExitSignal)
    {
        // Save what was on the screen, can be useful for debugging.
        stringstream command;
        command << "/usr/bin/xwd -root -out screendump-" << pid << ".xwd";
        system(command.str().c_str());
    }

    int elapsedSeconds = time(nullptr) - startSeconds;
    PrintTimeoutMessage(executable, elapsedSeconds);
    cleanupTimeout = 0;

    return false;
}


//-----------------------------------------------------------------------------
//
// Substitute special variables on the command-line if necessary.
// This follows the same variable naming convention as purify.
// %p = the process id
// %v = the program name
//
// Note, we don't actually substitute %p here because valgrind takes care of
// that itself. We also shouldn't do it because if the process execs a child
// process, we want the output to go to separate log files rather than
// overwriting the parent process's file.
//
//-----------------------------------------------------------------------------

static string createCommandLine(const string &executable, const string &args)
{
    // Valgrind sometimes gets confused with a relative path to the executable,
    // so we always make it absolute (whether we are running with valgrind or
    // not).

    string commandLine;
    if (noChangeDirectory)
        commandLine = GetPreUt() + executable + " " + args;
    else
        commandLine = GetPreUt() + get_current_dir_name() + "/" + executable + " " + args;

    size_t pos;

    while ((pos = commandLine.find("%v")) != string::npos)
    {
        commandLine.replace(pos, 2, executable);
    }

    // All done.

    return commandLine;
}


//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

static void execProcess(const string &executable, const string &args)
{
    string cmd = createCommandLine(executable, args);

    // Separate the command-line into separate arguments.

    int i;
    const char *argv[100];

    boost::char_separator<char> separators(" \t");
    boost::tokenizer<boost::char_separator<char> > tok(cmd, separators);
    boost::tokenizer<boost::char_separator<char> >::iterator it;

    for (it = tok.begin(), i = 0; ((it != tok.end()) && (i < 99)); ++it)
    {
        char *val = strdup(it->c_str());

        if ((val[0] != '-') && (strchr(val, '=') != nullptr))
            putenv(val);
        else
            argv[i++] = val;
    }
    argv[i] = 0;

    // And lets go!

    execv(argv[0], (char * const *)argv);

    // Just in case something fails (exec() does not normally return)

    char err_buf[1024];
    cerr << "FAILURE: " << strerror_r(errno, err_buf, 1024) << endl;
    cerr << "COMMAND: " << cmd << endl;
    _exit(1);
}


//-----------------------------------------------------------------------------
//
// Returns true if successful.
//
//-----------------------------------------------------------------------------

static bool backgroundExec(const string &directory,
                           const string &executable,
                           const string &args)
{
    bool result;
    pid_t pid;

    ChangeDirectory chdir(directory);

    // Fork a new process.

    std::unique_ptr<VncServer> vncServer;
    if (runVnc) vncServer.reset(new VncServer());

    {

        pid = fork();

        // Failure?

        if (pid < 0)
        {
            cerr << "ut_sequencer " << getTime() << ": cannot fork() a new process for "
                 << executable << endl;
            return false;
        }

        // Child process?

        if (pid == 0)
        {
            // Unblock signals
            threadSafeSignalHandler().unblock();

            // Try to cleanup any leftover shared memory and semaphores that
            // were left behind from previous runs that crashed. Don't bother
            // to display any error messages because leftover stuff is not the
            // fault of this testcase.

            CleanUp(getpid(), executable, true);

            // Now execute the process.

            execProcess(executable, args);
        }

        // We are the parent.

        result = WaitForChild(pid, executable);
    }

    result &= CleanUpChildProcesses(IsInstrumentedBuild(), cleanupTimeout, std::move(vncServer));
    result &= CleanUp(pid, executable, false);

    return result;
}


static void RemoveContribFiles(vector<string> &files)
{
        vector<string>::iterator fileNameIter;

        for (fileNameIter = files.begin(); fileNameIter != files.end(); )
        {
                size_t posOfContrib = fileNameIter->find(".contrib");

                if (posOfContrib != std::string::npos)
                        fileNameIter = files.erase(fileNameIter);
                else
                        ++fileNameIter;
        }

}



//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

static vector<string> ReadDir(const string &dir)
{
    vector<string> files;

    // Get the directory handle.

    DIR *dhandle = opendir(dir.c_str());
    if (!dhandle)
        throw runtime_error((string)"Cannot read directory " + dir);

    // Walk the directory appending to our list

    struct dirent *ent;

    while (true)
    {
        ent = readdir(dhandle);
        if (ent == 0)
            break;

        // Skip . and ..

        if ((strcmp(ent->d_name, ".") != 0) &&
            (strcmp(ent->d_name, ".." ) != 0))
        {
            string path = ent->d_name;
            if (dir != ".")
                path.insert(0, dir + '/');

            files.push_back(path);
        }
    }

    // Remove .contrib files

    RemoveContribFiles(files);

    // All done.

    closedir(dhandle);

    return files;
}


//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

static vector<string> FindConfigFiles(string utName)
{
    vector<string> configFiles;

    // Remove the trailing .ut

    size_t pos = utName.find(".ut");
    if (pos != string::npos)
        utName.erase(pos);

    // Search all the files in the current directory.

    vector<string> allFiles = ReadDir(".");

    // Look for <ut-name>_unison_config[.*] first.

    vector<string>::iterator it;
    for (it = allFiles.begin(); it != allFiles.end(); ++it)
    {
        if (it->find(utName + "_unison_config") == 0)
            configFiles.push_back(*it);
    }

    if (!configFiles.empty())
        return configFiles;

    // If that failed, look for unison_config[.*] files.

    for (it = allFiles.begin(); it != allFiles.end(); ++it)
    {
        if (it->find("unison_config") == 0)
            configFiles.push_back(*it);
    }

    if (!configFiles.empty())
        return configFiles;

    // If we can't find any specific config file, then just use the default.

    configFiles.push_back("unison_config");
    return configFiles;
}


//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

static void executeUnitTest(const string &args)
{
    // Separate the directory and filename.

    string utDir;
    string utName = utPath;

    size_t pos = utPath.rfind('/');
    if (!noChangeDirectory && pos != string::npos)
    {
        utDir  = utPath.substr(0, pos);
        utName = utPath.substr(pos+1);
    }

    // Now execute the test with each config file.

    vector<string> files = FindConfigFiles(utName);

    vector<string>::iterator it;
    for (it = files.begin(); it != files.end(); ++ it)
    {
        try
        {
            PrintSeparator();

            cerr << "ut_sequencer " << getTime() << ": executing test " << GetPreUt() << utPath << " " << args << endl;
            cerr << "ut_sequencer " << getTime() << ": using TARGET_NAME=" << getenv("TARGET_NAME") << endl;
            if (getenv("LTX_TESTER"))
                cerr << "ut_sequencer " << getTime() << ": with simulators " << getenv("UNIT_TEST_SIMULATORS") << endl;

            ConfigFile configFile(utDir, *it);
            ErrorFile errorFile(utDir, utName, *it);
            SerializedLock lock(serialize);

            PrintSeparator();

            // Execute the command, keeping track of pass/fail results.

            if (backgroundExec(utDir, utName, args))
                ++numPass;
            else
                ++numFail;
        }
        catch (exception &exp)
        {
            cerr << "ut_sequencer " << getTime() << ": error, " << exp.what() << endl;
            ++numFail;
        }
    }
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void scanArgs(int argc, const char *argv[])
{
    // The first argument we find without a leading '-' is the unit-test to be
    // executed. All argumensts before that are for us.

    auto usage = [](){
        cerr << "Usage: ut_sequencer [-args \"...\"]* [-long] [-release name] [-serial] [-sim] [-vnc] unit-text.exe [args]" << endl;
        cerr << "Args can be -xyz etc. or ABC=def to set an environment variable" << endl;
        exit(1);
    };

    int i;
    for (i = 1; argv[i]; ++i)
    {
        if (strcmp(argv[i], "-args") == 0)
            argGroups.push_back(argv[++i]);
        else if (strcmp(argv[i], "-long") == 0)
            longTimeout = true;
        else if (strcmp(argv[i], "-nocd") == 0)
            noChangeDirectory = true;
        else if (strcmp(argv[i], "-serial") == 0)
            serialize = true;
        else if (strcmp(argv[i], "-sim") == 0)
        {
            if (simCount == 0)
                simCount = 1;
        }
        else if (strcmp(argv[i], "-simcount") == 0)
        {
            std::string arg { argv[++i] ? : "0" };
            simCount = std::stoi(arg);
        }
        else if (strcmp(argv[i], "-vnc") == 0)
            runVnc = true;
        else if (*argv[i] != '-')
            break;
        else
        {
            usage();
        }
    }

    // Found the executable

    if (!argv[i])
        usage();

    utPath = argv[i++];

    // All other arguments are for the unit-test itself

    while (argv[i])
    {
        utArgs += argv[i++];
        utArgs += " ";
    }
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static int printSummary()
{
    PrintSeparator();

    cerr << "ut_sequencer " << getTime() << ": " << numPass << " of " << numPass+numFail << " tests passed." << endl;

    if (numFail > 0)
        cerr << "ut_sequencer " << getTime() << ": " << numFail << " tests failed. " << endl;

    PrintSeparator();

    int exitStatus = ((numFail != 0) || (numPass == 0));
    if (exitStatus)
        cerr << "Exit status is " << exitStatus << endl;

    return exitStatus;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
static void exitSignalHandler(siginfo_t const& info)
{
    // Instead of immediately exiting, we let the main thread know
    // an exit was requested
    cleanupTimeout = 0;
    receivedExitSignal = true;
}
LTXC::ThreadSafeSignalHandler & threadSafeSignalHandler()
{
    static auto * instance = new LTXC::ThreadSafeSignalHandler {exitSignalHandler, {SIGTERM, SIGINT, SIGQUIT}};
    return *instance;
}

struct ParentData {
    std::string name;
    pid_t pid;
};

ParentData getParentData (pid_t pid) {
    ParentData ret {};

    return ret;
}

void monitorClearmake(pid_t pid)
{
    while(!receivedExitSignal)
    {
        if (TEMP_FAILURE_RETRY(kill(pid, 0)) == -1 && errno == ESRCH)
        {
            cerr << "ut_sequencer " << getTime() << ": Saw clearmake exit, cleaning up children" << std::endl;
            receivedExitSignal = 1;
            break;
        }
        sleep(1);
    }
}

int main(int argc, const char *argv[])
{
    // Set a new process group so that we can easily kill all children,
    // grand-children, etc. if necessary.

    setpgrp();

    // What are we to do?

    scanArgs(argc, argv);

    // Initialize the signal handler
    threadSafeSignalHandler();
    // Make it so we get asked to exit if the parent process does
    // ie. ctrl-c'ing clearmake commands
    prctl(PR_SET_PDEATHSIG, SIGINT);
    // Make sure SIGCHLD is using the default behavior
    signal(SIGCHLD, SIG_DFL);

    // Clearmake is out parents parent
    // This likely means we're running under a shell redirect
    // ie. ut_sequencer ... >& log.txt
    // Because of this, we can't detect exit with PR_SET_PDEATHSIG
    // (have not found a way to get clearmake or bash to tell us to exit when clearmake is killed)
    // So instead we monitor the clearmake command to see when it dies.
    try
    {
        auto parentPidData = ReadProcess(getppid());
        auto parentParentData = ReadProcess(parentPidData.ppid);
        if (parentParentData.exe.find("/clearmake") != std::string::npos)
            std::thread(&monitorClearmake, parentParentData.pid).detach();
    }
    // Ignore any exceptions
    catch(std::exception&)
    {
    }

    // Execute the unit-test for each argument group

    if (argGroups.empty())
        argGroups.push_back("");

    for (const string &args : argGroups)
    {
        if (receivedExitSignal)
            break;
        std::vector<Simulator> sims;
        sims.reserve(simCount);
        for (int it = 0; it < simCount; ++it)
            sims.emplace_back(it == 0, utPath);
        executeUnitTest(utArgs + " " + args);
    }

    // Exit with a failure if any tests failed or if no tests were executed.

    return printSummary();
}

