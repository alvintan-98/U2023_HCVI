#include "TesterHostImpl.h"
#include "LicensingManagerImpl.h"
#include "string.h"
#include "cosmlib/process/ProcessInfo.h"
#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

using namespace std;
using namespace LTXC;


static void errorExit()
{
    char message[1024];
    strerror_r(errno, message, 1024);

    cerr << "Error: " << message << endl;
    exit(1);
}


static void daemonize()
{
    pid_t pid = fork();

    if (pid < 0)
        errorExit();

    // The parent process just goes away

    if (pid > 0)
        exit(0);

    // And the child lives on as a daemon.
    // We don't need any open file descriptors that we
    // may have inherited from the calling process.

    int maxFd = sysconf(_SC_OPEN_MAX);
    for (int i = 3; i < maxFd; ++i)
        close(i);
}


static void waitOnStart()
{
    // We'll hang here waiting for a debugger to connect
    // that can reset the value of wait_on_start to 0.

    bool wait_on_start = 0;

    if (getenv("UTLLAUNCHER_WAIT_ON_START") != NULL)
        wait_on_start = true;
    
    while (wait_on_start)
    {
        fprintf(stderr, "UTLLAUNCHER_WAIT_ON_START in process %d file %s line %d\n", getpid(), __FILE__, __LINE__);
        fflush(stderr);
        sleep(15);
    }
}


//-----------------------------------------------------------------------------
//
// As well as redirecting stdout, etc., this method also causes the original
// file descriptors to be closed. This is required so that the rsh caller
// can return and doesn't end up waiting forever on this process.
//
//-----------------------------------------------------------------------------

static void redirectStdPorts()
{
    // Make sure we'll never have any input

    int fd = open ("/dev/null", O_RDONLY);
    dup2(fd, STDIN_FILENO);

    // Redirect the other streams to a log file.

    string logName = "/tmp/utllauncher-"
                    + Cosmos::ProcessInfo::getUserName() + ".txt";

    fd = creat(logName.c_str(), 0666);
    dup2(fd, STDOUT_FILENO);
    dup2(fd, STDERR_FILENO);
}


//-----------------------------------------------------------------------------
//
// The uxi library is supposed to start the utllauncher and then immediately
// connect to it. But if something goes wrong and the client never connects,
// the we will go away after a while to to avoid leaving an orphan process
// running.
//
//-----------------------------------------------------------------------------

static void shutdownTimer(Uipc::LocalServer *server)
{
    bool instrumentedBuild = getenv("DO_VALGRIND")
                          || getenv("DO_HELGRIND")
                          || getenv("DO_CALLGRIND")
                          || getenv("DO_GCOV")
                          || getenv("PRE_UT");

    // Sleep for 10 minutes (longer if we are in an instrumented build)

    if (instrumentedBuild)
        sleep(1000*60);
    else
        sleep(10*60);

    // If a client connected and then disconnected, the server would have shut
    // itself down. So the only way for the number of connected clients to be
    // zero is if no clients connected.

    if (server->getNumConnectedClients() == 0)
        Uipc::LocalServer::requestShutdownAllServers();
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

int main(int argc, const char *argv[])
{
    daemonize();
    waitOnStart();

    WebServer webServer;
    webServer.run();

    Uipc::LocalServer server(true);
    TesterHostImpl* testerHost = new TesterHostImpl(webServer);
	server.serve(testerHost, "TesterHost");

    LicensingManagerImpl *licensingManager = new LicensingManagerImpl();
    server.serve(licensingManager, "LicensingManager");

    server.publishService("UtlLauncher");

    // Start the shutdown timer in case no client connects

    thread(shutdownTimer, &server).detach();

    // Let our caller know who we are

    cout << Uipc::getHostname() << " " << server.getPort() << endl;

    // Redirect stdout, etc. to a log file

    redirectStdPorts();

    // But we keep running until we shutdown when
    // the last client connection goes away

    server.waitForShutdown();
}
