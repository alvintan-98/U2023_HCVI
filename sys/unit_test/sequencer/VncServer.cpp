#include "VncServer.h"
#include <iostream>
#include <sstream>
#include <signal.h>
#include <stdexcept>
#include <string.h>
#include <unistd.h>
#include <sys/file.h>
#include <sys/wait.h>
#include "include/ThreadSafeSignalHandler.h"

using namespace std;

extern string getTime();
extern LTXC::ThreadSafeSignalHandler & threadSafeSignalHandler();

//-----------------------------------------------------------------------------
//
// Starts a VNC server if enabled.
// The destructor will stop the server.
//
//-----------------------------------------------------------------------------

VncServer::VncServer()
    : vncPid(-1)
    , vncPipe(0)
{
    // Try to start a VNC server on an available display. If we can't start
    // one, wait a while and then keep trying for up to 10 minutes.

    for (int i = 0; i < 10; ++i)
    {
        for (int display = 50; display < 100; ++display)
        {
            if (startVnc(display))
            {
                return;
            }
        }
        sleep(60);
    }
}


//-----------------------------------------------------------------------------
//
// If we started a vnc server, then stop it now.
//
//-----------------------------------------------------------------------------

VncServer::~VncServer()
{
    cerr << "ut_sequencer " << getTime() << ": shutting down VNC" << endl;
    killPid(vncPid);

    if (vncPipe)
        fclose(vncPipe);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool VncServer::startVnc(int display)
{
    displayStr = ":" + to_string(display);

    int fd[2];
    if (pipe(fd) != 0)
    {
        cerr << "ut_sequencer " << getTime() << ": cannot start a VncServer, pipe failed" << endl;
        return false;
    }

    vncPid = fork();
    if (vncPid == -1)
    {
        cerr << "ut_sequencer " << getTime() << ": cannot start a VncServer, fork failed" << endl;
        return false;
    }

    if (vncPid == 0)
    {
        threadSafeSignalHandler().unblock();
        // We are the child, so exec the vnc server process

        dup2(fd[1], STDOUT_FILENO);
        dup2(fd[1], STDERR_FILENO);

        close(fd[0]);
        close(fd[1]);

        execl("/usr/bin/Xvnc",
              "/usr/bin/Xvnc",
              displayStr.c_str(),
              "-geometry",
              "2560x1440",
              "-SecurityTypes=None",
              nullptr);

        cerr << "ut_sequencer " << getTime() << ": cannot start a VncServer, exec failed" << endl;
        _exit(1);
    }

    // If we get here, then we are the parent
    // Read the output from the vnc server to see if it started up or not


    close(fd[1]);   // Close the write end

    vncPipe = fdopen(fd[0], "r");
    if (vncPipe == 0)
    {
        cerr << "ut_sequencer " << getTime() << ": fdopen failed" << endl;
        return false;
    }
    else
    {
        char buffer[1024];
        while (fgets(buffer, 1024, vncPipe))
        {
            // Did we get the expected output? If the vnc server starts up
            // correctly, then it will print something like:
            // Xvnc TigerVNC 1.3.1 - built Nov 20 2015 20:53:05

            if ((strncmp(buffer, "Xvnc ", 5) == 0)
            && (strstr(buffer, " - built ") != 0))
            {
                setenv("DISPLAY", displayStr.c_str(), true);
                cerr << "ut_sequencer " << getTime() << ": Using display " << displayStr << endl;
                return true; // Started
            }
        }
    }

    // The vnc server must have exited

    TEMP_FAILURE_RETRY(waitpid(vncPid, 0, 0));
    vncPid = 0;

    // The caller will have to try again with a different display

    return false;
}

//-----------------------------------------------------------------------------
//
// Kill a process, nicely at first.
//
//-----------------------------------------------------------------------------

void VncServer::killPid(pid_t pid)
{
    if (pid == -1)
        return;

    if (TEMP_FAILURE_RETRY(kill(pid, 0)) == -1 && errno == ESRCH)
        return;

    cerr << "ut_sequencer " << getTime() << ": sending SIGTERM to Xvnc process" << endl;
    TEMP_FAILURE_RETRY(kill(pid, SIGTERM));

    // Wait up to 60 seconds for it to go away
    for (int limit = 0; limit < 60; ++limit)
    {
        if (TEMP_FAILURE_RETRY(waitpid(pid, 0, WNOHANG)) == pid)
            return;

        if (TEMP_FAILURE_RETRY(kill(pid, 0)) == -1 && errno == ESRCH)
            return;

        sleep(1);
    }

    cerr << "ut_sequencer " << getTime() << ": sending SIGKILL to Xvnc process" << endl;
    // If it still hasn't gone away, then kill it for sure
    TEMP_FAILURE_RETRY(kill(pid, SIGKILL));
    TEMP_FAILURE_RETRY(waitpid(pid, 0, 0));
}

