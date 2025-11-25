#include <iostream>
#include "UnisonPlugin.h"
#include "InternalToolManager.h"
#include "boost/filesystem/config.hpp"
#include "boost/filesystem/convenience.hpp"
#include "boost/filesystem/string_file.hpp"
#include <string>
#include "boost/filesystem/operations.hpp"


#include <fstream>
#include <sstream>

// fork/execlp/pipes:
#include <fcntl.h>
#include <errno.h>
#include <string.h>
// waitpid
#include <sys/types.h>
#include <sys/wait.h>

#include <time.h>

#include <signal.h>
#include <cpuid.h>

#include <boost/filesystem.hpp>
namespace fs = boost::filesystem;

// For GetTesterSubdirPath
using namespace ToolManagerHelpers;


// Note that while TEMP_FAILURE_RETRY() should not be required
// as we're not changing signals, use it anyway.

const int signals[] = { SIGINT, SIGTERM, SIGQUIT };

pid_t childPid = 0;

void cpuid(int info[4], int InfoType)
{
    __cpuid_count(InfoType, 0, info[0], info[1], info[2], info[3]);
}

std::string GetVncSubDir()
{
    // return sub directory name based on the cpu id
    int info[4];
    cpuid(info, 0);
    int nIds = info[0];
    if (nIds >= 0x00000001) {
        cpuid(info, 0x00000001);

        if ((info[2] & ((int)1 << 28)) != 0) // AVX
            return "avx";

        if ((info[2] & ((int)1 << 20)) != 0) // SSE4.2
            return "sse4";
    }

    return "ssse3"; // SSSE3
}

void SetEnvForMesaGLVNC()
{
    std::string display(getenv("DISPLAY") ? : "");
    size_t pos = display.find(":");
    
    // not a valid display
    if (pos == std::string::npos)
        return;

    std::string displayNum(display.substr(pos + 1));
    std::stringstream strm(displayNum);

    double displayVal = 0;
    strm >> displayVal;

    // not a vnc
    if (displayVal == 0)
        return;

    std::string customerDir(getenv("CUSTOMER_DIR") ? : "");
    if (customerDir.empty())
        return;

    std::string oldLibPath(getenv("LD_LIBRARY_PATH") ? : "");
    std::string vncLibPath(customerDir + "/$LIB/vnc/" + GetVncSubDir());
    std::string ldLibPath = vncLibPath;
    if (!oldLibPath.empty())
        ldLibPath += ":" + oldLibPath;

    setenv("LD_LIBRARY_PATH", ldLibPath.c_str(), 1);
    setenv("LIBGL_DRIVERS_PATH", vncLibPath.c_str(), 1);
}

void Exec(const char * cmd)
{
    const char *new_argv[4];
    new_argv[0] = "sh";
    new_argv[1] = "-c";
    new_argv[2] = cmd;
    new_argv[3] = NULL;

    // See the accepted answer of: http://stackoverflow.com/questions/1584956/how-to-handle-execvp-errors-after-fork
    // for an example of the pipe usage
    int pipefds[2] = {0};

    if (TEMP_FAILURE_RETRY(pipe(pipefds)))
    {
        throw std::runtime_error("Pipe creation failed");
    }
    if (TEMP_FAILURE_RETRY(fcntl(pipefds[1], F_SETFD, TEMP_FAILURE_RETRY(fcntl(pipefds[1], F_GETFD)) | FD_CLOEXEC)))
    {
        TEMP_FAILURE_RETRY(close(pipefds[0]));
        TEMP_FAILURE_RETRY(close(pipefds[1]));
        throw std::runtime_error("Pipe setup failed");
    }

    childPid = 0;
    switch((childPid = TEMP_FAILURE_RETRY(fork())))
    {
        // Error
        case -1:
        {
            throw std::runtime_error("vfork failed");
        }
        // Child
        case 0:
        {
            for(int sig : signals)
            {
                signal(sig, SIG_DFL);
            }
            TEMP_FAILURE_RETRY(close(pipefds[0]));
            setpgid(0, 0);
            SetEnvForMesaGLVNC(); 
            execvp("/bin/sh", const_cast<char *const *>(new_argv));
            TEMP_FAILURE_RETRY(write(pipefds[1], &errno, sizeof(int))); // tell the pipe there was an error
            exit(127); // _exit, vfork requires immediately exiting
        }
        // Parent
        default:
        {
            TEMP_FAILURE_RETRY(close(pipefds[1]));
            ssize_t count = 0;
            int err = 0;

            while ((count = TEMP_FAILURE_RETRY(read(pipefds[0], &err, sizeof(errno)))) == -1)
                if (errno != EAGAIN && errno != EINTR) break;

            TEMP_FAILURE_RETRY(close(pipefds[0]));

            if (count)
            {
                exit(err);
            }
        }
    }
}

struct LogPid
{
    LogPid(pid_t pid, std::string const & suffix, const char * argv0) : pid(pid), file()
    {
        fs::path dir = GetTesterSubdirPath("pid");
        std::stringstream strm;
        strm << pid << suffix;

        file = dir / strm.str();
        std::ofstream pidStrm(file.c_str());
        if (pidStrm)
        {
            pidStrm << argv0;
        }
        else
        {
            throw std::runtime_error(std::string("Could not create pid file: ") + file.string());
        }
    }
    ~LogPid()
    {
        if (fs::is_regular_file(file))
        {
            fs::remove(file);
        }
    }

    pid_t pid;
    fs::path file;
};


void SignalHandler(int val)
{
    std::stringstream strm;
    strm << "Signal caught: " << strsignal(val) << "(" << val << ")";
    throw std::runtime_error(strm.str());
}

int main(int argc, char * argv[])
{
    try
    {
        for(int sig : signals)
        {
            if (signal(sig, SignalHandler) == SIG_ERR)
            {
                throw std::runtime_error("Could not initialize signal handlers");
            }
        }
        // Store our (launch_3p_tool) pid for receiving the kill from ToolManager
        // The PID file for the launcher is what ToolManager will look at, so do not add a suffix to the filename
        LogPid myPidHolder(getpid(),std::string(),argv[0]);
        if (argc < 3)
        {
            //Cosmos::TraceLog::error("launch-tool") << argv[0] << " expected at least 2 arguments.";
            exit(1);
        }

        std::string path = argv[1];
        std::string PATH = getenv("PATH") ? getenv("PATH") : "";
        std::string newPATH = path + (PATH.empty() ? std::string("") : std::string(":") + PATH);

        setenv("PATH",newPATH.c_str(), 1);

        std::string cmd;
        for(int it = 2; it < argc; ++it)
        {
            if (it != 2)
                cmd += " ";
            cmd += argv[it];
        }
        Exec(cmd.c_str());

        // Store the child pid in case the launch tool is killed with SIGKILL, so restart_tester can clean up the pid later.
        // Add a suffix to the pid file to make it easier to determine in the kill_3p_tools utility which was the launcher
        // and which was the tool
        LogPid childPidHolder(childPid,"_tool",cmd.c_str());

        int status = 0;
        if (TEMP_FAILURE_RETRY (waitpid (childPid, &status, 0)) != childPid)
            return 0;
    }
    catch(std::exception & ex)
    {

        // We caught a signal of some sort - handle it by killing off the tool

        // Ignore any further signals during this
        for(int sig : signals)
        {
            signal(sig, SIG_IGN);
        }

        //Cosmos::TraceLog::info("launch-tool") << getpid() << " Exception seen: " << ex.what();
        if (childPid != 0)
        {
            struct sigaction sa;
            sa.sa_handler = SIG_DFL;
            sa.sa_flags = SA_NOCLDWAIT;
            sigemptyset(&sa.sa_mask);
            sigaction(SIGCHLD, &sa, NULL);

            //Cosmos::TraceLog::info("launch-tool") << getpid() << " Sending SIGTERM to -" << childPid;
            TEMP_FAILURE_RETRY(kill(-childPid, SIGTERM));

            // Sleep for 1/10th of a second first
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 100000000L; 
            TEMP_FAILURE_RETRY (nanosleep (&ts, &ts));

            // If the process is still alive, wait 2 seconds
            if (TEMP_FAILURE_RETRY(kill(-childPid,0)) == 0)
            {

                for(size_t it = 0; it < 5 && (TEMP_FAILURE_RETRY(kill(-childPid,0)) == 0); ++it)
                {
                    ts.tv_sec = 1;
                    ts.tv_nsec = 0;
                    TEMP_FAILURE_RETRY (nanosleep (&ts, &ts));
                    TEMP_FAILURE_RETRY(kill(-childPid, SIGTERM));
                }

                // If the process is still alive, try SIGKILL
                if (TEMP_FAILURE_RETRY(kill(-childPid,0)) == 0)
                {
                    //Cosmos::TraceLog::error("launch-tool") << getpid() << " Sending SIGKILL to -" << childPid;
                    TEMP_FAILURE_RETRY(kill(-childPid, SIGKILL));
                }
            }
            // At this point, if the process is still running... there's not much we can do to kill it
        }
    }

    // Send our process group a final SIGTERM just in case
    signal(SIGTERM, SIG_IGN);
    TEMP_FAILURE_RETRY(kill(-getpid(), SIGTERM));

    return 0;
}
