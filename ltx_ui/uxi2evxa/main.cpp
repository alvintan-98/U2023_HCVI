#include "common.h"
#include "BridgeStateNotification.h"
#include "IOStreamManagerImpl.h"
#include "StatePublisherImpl.h"
#include "StreamPublisherImpl.h"
#include "ErrorPublisherImpl.h"
#include "TesterSessionImpl.h"
#include "ProgramEventsPublisherImpl.h"
#include "FaprocImpl.h"
#include "evxa/ProgramControl.hxx"
#include <mtplib/generate_notification.hxx>

#undef CR

#include <dlfcn.h>
#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>

#include "crash_handler/CrashHandler.h"
#include <signal.h>
#include <ucontext.h>

#ifdef __x86_64__
#define REG_EIP REG_RIP
#endif

using namespace std;
using namespace LTXC;
using CrashHandler = stgcore::CommUtils::CrashHandler;

//LICENSE_CHECK_TYPE(PROD_ENG);


TestheadConnection*      testheadConnection;
ProgramControl*          programControl;
BridgeStateNotification* stateNotification;
StatePublisherImpl*  statePublisher;
StreamPublisherImpl* streamPublisher;
ErrorPublisherImpl*  errorPublisher;
GenerateStateNotification* generateStateNotification;


//-----------------------------------------------------------------------------
//
// If something goes wrong the best we can do is print a message
// and exit with a non-zero status.
//
//-----------------------------------------------------------------------------

void errorExit(const char* file, int line, const string& message)
{
    cerr << "Uxi2evxa - "
         << " file: " << file
         << " line: " << line
         << " error: " << message << endl;
    exit(1);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool isInstrumentedBuild()
{
    return getenv("DO_VALGRIND")
           || getenv("DO_HELGRIND")
           || getenv("DO_CALLGRIND")
           || getenv("DO_GCOV")
           || getenv("PRE_UT");
}


//-----------------------------------------------------------------------------
//
// Use EVXA to connect to a running tester session.
//
//-----------------------------------------------------------------------------

static void connectToTester(const string& testerName)
{
    const int TimeOut = 60; // Seconds.
    string    errorMsg;

    // The EVXA timeout doesn't seem to work, so do it ourselves.

    for (int i = 0; i < TimeOut * 10; ++i)
    {
        testheadConnection = new TestheadConnection(testerName.c_str(), 1, 1);

        if (testheadConnection->getStatus() == EVXA::OK)
        {
			STS sts;
            generateStateNotification = new GenerateStateNotification(testerName.c_str(), -1, sts);
            return;
        }
        errorMsg = testheadConnection->getStatusBuffer();

        delete testheadConnection;
        usleep(100000);

        // Never timeout if we are being run in an instrumented build

        if (isInstrumentedBuild())
            i = 0;
    }

    // Timed-out
    errorExit(__FILE__, __LINE__, errorMsg);
}


//-----------------------------------------------------------------------------
//
// Instantiate the remaining EVXA classes that we need.
//
//-----------------------------------------------------------------------------

static void initializeEvxa(const string& testerName)
{
    const int TimeOut = 600; // 60 Seconds.
    string    errorMsg;
    int       i = 0;

    for (i = 0; i < TimeOut; ++i)
    {
        programControl = new ProgramControl(*testheadConnection);
        if (programControl->getStatus() == EVXA::OK)
            break;

        errorMsg = programControl->getStatusBuffer();

        delete programControl;
        usleep(100000);

        // Never timeout if we are being run in an instrumented build

        if (isInstrumentedBuild())
            i = 0;
    }

    if (i >= TimeOut)
        errorExit(__FILE__, __LINE__, errorMsg);

    for (i = 0; i < TimeOut; ++i)
    {
        stateNotification = new BridgeStateNotification(*testheadConnection);
        if (stateNotification->getStatus() == EVXA::OK)
            break;

        errorMsg = stateNotification->getStatusBuffer();

        delete stateNotification;
        usleep(100000);

        // Never timeout if we are being run in an instrumented build

        if (isInstrumentedBuild())
            i = 0;
    }

    if (i >= TimeOut)
        errorExit(__FILE__, __LINE__, errorMsg);
}


static void merge(fd_set& fds, const fd_set& extra)
{
    for (int i = 0; i < FD_SETSIZE; ++i)
    {
        if (FD_ISSET(i, &extra))
            FD_SET(i, &fds);
    }
}


static int maxFd(const fd_set& fds)
{
    int i;

    for (i = FD_SETSIZE - 1; i >= 0; --i)
    {
        if (FD_ISSET(i, &fds))
            break;
    }

    return i; // May be -1 if not bits are set in the fds
}


//-----------------------------------------------------------------------------
//
// Wait for notification messages back from EVXA and propagate them.
//
//-----------------------------------------------------------------------------

static void stateNotificationLoop()
{
    while (1)
    {
        int    stateSockId  = stateNotification->getSocketId();
        fd_set evxioSockets = streamPublisher->getSockets();
        fd_set errorSockets = errorPublisher->getSockets();

        fd_set readFds;
        FD_ZERO(&readFds);
        FD_SET(stateSockId, &readFds);

        merge(readFds, evxioSockets);
        merge(readFds, errorSockets);

        int num_fds = maxFd(readFds) + 1;
        int ready   = select(num_fds, &readFds, 0, 0, 0);

        if (ready >= 1)
        {
            // Something arrived from EVXA.

            EVXAStatus status = EVXA::OK;

            if (FD_ISSET(stateSockId, &readFds))
            {
                // Handle requests for state notifications.

                if ((status = stateNotification->respond(stateSockId)) != EVXA::OK)
                {
                    // Give up if the connection goes away.

                    if (status == EVXA::CONNECTION_RESET)
                        break;
                }
            }

            streamPublisher->handleSockets(readFds);
            errorPublisher->handleSockets(readFds);
        }

        // If select reports a problem, then just give up.

        else if ((ready == -1) && (errno != EINTR))
            errorExit(__FILE__, __LINE__, "disconnected from utlmon");
    }
}


//-----------------------------------------------------------------------------
//
// Waits when starting in order to give time to attach a debugger.
//
//-----------------------------------------------------------------------------

static void waitOnStart()
{
    volatile bool wait_on_start = true; // Set this to false in the debugger

    while (getenv("UXI2EVXA_WAIT_ON_START") && wait_on_start)
        sleep(1);
}

//-----------------------------------------------------------------------------
//
// Called when it's impossible to continue the exception handling process.
//
//-----------------------------------------------------------------------------
static mutex terminator_mutex;
void         terminateHandler()
{
    //Only allow one thread into the terminate function
    lock_guard<mutex> lock(terminator_mutex);
    signal(SIGSEGV, SIG_DFL);
    signal(SIGABRT, SIG_DFL);
    ucontext_t context;
    getcontext(&context);
    void* caller_address = (void*)(context.uc_mcontext.gregs[REG_EIP]);
    CrashHandler::getInstance()->addAction("terminateHandler");
    try
    {
        throw;
    }
    catch (const std::exception& exception)
    {
        CrashHandler::getInstance()->addAction(exception.what());
    }
    catch (...)
    {
        CrashHandler::getInstance()->addAction("catch(...)");
    }
    CrashHandler::getInstance()->dumpCrashLog(caller_address);
    abort();
}

//-----------------------------------------------------------------------------
//
// Starts up and hangs around.
//
//-----------------------------------------------------------------------------

int main(int argc, const char** argv)
{
    waitOnStart();

    CrashHandler::getInstance()->setToolName("uxi2evxa");
    CrashHandler::getInstance()->enableCrashReporting(true);
    set_terminate(terminateHandler);
    signal(SIGCHLD, SIG_IGN);

    // Check the command-line arguments

    if (argc != 3)
        errorExit(__FILE__, __LINE__, "usage is \"uxi2evxa -tester testername\"");

    string testerName = argv[2];
    CrashHandler::getInstance()->setTesterName(testerName);

    
    signal(SIGCHLD, SIG_IGN);
    try
    {
        // Establish EVXA connections to the Unison processes.

        connectToTester(testerName);
        initializeEvxa(testerName);
        connectToUbi(testerName); // esablish connection to ubi server
        ProgramEventsRemoteServerConnection::instance()->connectToRemote(testerName);

        // Start up the Uxi servers.

        Uipc::LocalServer testerServer;
        testerServer.serve(new TesterSessionImpl(testerName), "TesterSession");

        statePublisher = new StatePublisherImpl;
        testerServer.serve(statePublisher, "StatePublisher");

        streamPublisher = new StreamPublisherImpl(testerName, testheadConnection);
        testerServer.serve(streamPublisher, "StreamPublisher");
        testerServer.serve(new IOStreamManagerImpl(testerName, testheadConnection), "IOStreamManager");

        errorPublisher = new ErrorPublisherImpl(testerName, testheadConnection);
        testerServer.serve(errorPublisher, "ErrorPublisher");

        Uipc::LocalServer famoduleServer;
        famoduleServer.serve(new FaprocImpl, "Famodule");

        // get the current state of the system
        statePublisher->InitHistories();
        testerServer.publishService("UxiTesterSession");
        famoduleServer.publishService("UxiFamoduleServer");

        if (testheadConnection->isProgramLoaded())
        {
            // if program already loaded, register for TestProgData notifications
            stateNotification->registerObject("TestProgData");
            stateNotification->createProgramServer();
        }
        // Lets get to work.

        stateNotificationLoop();
    }
    catch (exception& exp)
    {
        errorExit(__FILE__, __LINE__, exp.what());
    }

    return 0;
}
