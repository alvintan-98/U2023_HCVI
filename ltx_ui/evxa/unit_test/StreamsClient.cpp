#include "StreamsClient.h"
#include "evxa/TestheadConnection.hxx"
#include <iostream>
#include <thread>
#include <string.h>
#include <unistd.h>
#include <sstream>
#include "Fixtures.h"

using namespace std;

BasicEvxioStreamClient::BasicEvxioStreamClient(std::shared_ptr<TestheadConnection> connection)
    : EvxioStreamsClient(const_cast<char*>(connection->getName()), 1)
    , connection(connection)
    , isEvxioConnected(false)
    , isErrorConnected(false)
{
    ConnectIOStream();
    ConnectErrorStream();
    // start server loop in another thread
    pollingThread = std::shared_ptr<std::thread>(new std::thread(&BasicEvxioStreamClient::mainLoop, this));
}

BasicEvxioStreamClient::~BasicEvxioStreamClient()
{
    signalStop();
    pollingThread->join();
}
// This function is called when there is data available from the evxio process.
// responseNeeded is a flag that is set when data is expected back.
// responseNeeded = 1 when data is expected back on the socket.
// responseNeeded = 0 when no data is expected back.
// responseAquired is a flag that is set when the response has been sent to
// evxio.  Since multiple processes can send a response, a flag is used.
// responseAquired = 1 when response has been received by evxio.
// responseAauired = 0 when a respsonse has not been received yet.
// Typically the application will set a variable if responseNeeded and unset
// the variable when responseAquired is set.
void BasicEvxioStreamClient::EvxioMessage(int responseNeeded, int responseAquired, const char* evxio_msg)
{
}

void BasicEvxioStreamClient::EvxioMessageWithType(int responseNeeded, int responseAquired, const char* evxioMsg, MsgDeviceType devType)
{
}

void BasicEvxioStreamClient::EvxioMessageWithTypeAndModule(int responseNeeded, int responseAquired, const char* evxio_msg, MsgDeviceType devType, int moduleNum)
{
    cout << ">> " << evxio_msg << flush;
    string copy = evxio_msg;
    for (auto it = copy.begin(); it != copy.end(); ++it)
    {
        if (*it == '\n')
            *it = ' ';
    }

    ostringstream strm;
    strm << "[" << devType.Name() << " " << responseNeeded << "] " << copy << endl;
    {
        std::lock_guard<std::mutex> lck(mtx);
        log += strm.str();
    }
    messageReceived(move(copy));
    lastModuleNum = moduleNum;

    if (responseNeeded)
        EvxioResponseAndModule("1\n", moduleNum);
}

// This function is called when there is an error available from the evxio process.
void BasicEvxioStreamClient::ErrorMessage(evx_err_msgrec errMsg)
{
}

void BasicEvxioStreamClient::ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum)
{
    string copy = errMsg.error_msg;
    for (auto it = copy.begin(); it != copy.end(); ++it)
    {
        if (*it == '\n')
            *it = ' ';
    }
    ostringstream strm;
    strm << "[" << errMsg.severity << "] " << copy << endl;
    {
        std::lock_guard<std::mutex> lck(mtx);
        log += strm.str();
    }
    cout << ">>! " << strm.str() << endl;
    messageReceived(move(copy));
    lastModuleNum = moduleNum;

    switch (errMsg.severity)
    {
    // An advisory. No dialog. No focus. No program termination.
    case EVX_ERR_ADVISORY:
        break;
    // A warning in focus. No dialog. No program termination.
    case EVX_ERR_WARNING:
        //   EVXAStatus ErrorResponseAndModule(err_AckButton, moduleNum);
        break;

    // A recoverable fault (e.g. parameter check fault) in focus. No
    // dialog. Terminate program with soft reset.
    case EVX_ERR_CRITICAL:
        //   EVXAStatus ErrorResponseAndModule(ErrorResponseType type, int moduleNum);
        break;

    // A system fault. Confirmation dialog. Terminate program with hard reset.
    case EVX_ERR_FATAL:
        if (ErrorResponseAndModule(err_ResetButton, moduleNum) != EVXAStatus::OK)
            throw runtime_error("BasicEvxioStreamClient::ErrorMessageAndModule error in ErrorResponse");
        break;

    // A yes/no/reset dialog. Reset will terminate program with a soft reset.
    case EVX_ERR_DIALOG_YES_NO:
        if (ErrorResponseAndModule(err_YesButton, moduleNum) != EVXAStatus::OK)
            throw runtime_error("BasicEvxioStreamClient::ErrorMessageAndModule error in ErrorResponse");
        break;

    // A OK dialog
    case EVX_ERR_DIALOG_OK:
        if (ErrorResponseAndModule(err_AckButton, moduleNum) != EVXAStatus::OK)
            throw runtime_error("BasicEvxioStreamClient::ErrorMessageAndModule error in ErrorResponse");
        break;
    default: break;
    }
}
//  This funciton is called when the response to an error is available from the evxio process.
void BasicEvxioStreamClient::ErrorResponseMessage(evx_err_recv_rec reply)
{
}

void BasicEvxioStreamClient::ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum)
{
}

bool BasicEvxioStreamClient::ConnectIOStream()
{
    cout << "Attempting to connect to evxio." << endl;
    bool rval = true;
    int  pid = getpid();
    char name[50];
    sprintf(name, "client_%d", pid);
    clientName = name;
    if (ConnectEvxioStreams(connection.get(), name) != EVXA::OK)
    {
        cout << "ERROR Connecting to evxio: " << getStatusBuffer() << endl;
        rval = false;
    }
    else
    {
        isEvxioConnected = true;
        cout << "Successfully connected to evxio, client:" << clientName << endl;
    }
    return rval;
}

bool BasicEvxioStreamClient::ConnectErrorStream()
{
    cout << "Attempting to connect to error stream." << endl;
    bool rval = true;
    if (ConnectEvxioError() != EVXA::OK)
    {
        cout << "ERROR Connecting to evxio Error: " << getStatusBuffer() << endl;
        rval = false;
    }
    else
    {
        isErrorConnected = true;
        cout << "Successfully connected to error stream" << endl;
    }
    return rval;
}

void BasicEvxioStreamClient::mainLoop()
{
    exitLoop  = false;
    reconnect = true;
    while (!exitLoop)
    {
        fd_set read_fd;
        int    evxioSockId = getEvxioSocketId();
        int    errorSockId = getErrorSocketId();
        FD_ZERO(&read_fd);
        FD_SET(evxioSockId, &read_fd); // add evxio notifications to select
        FD_SET(errorSockId, &read_fd); // add error notifications to select

        int num_fds = max(evxioSockId, errorSockId) + 1;

        int            num_ready;
        struct timeval timeout;
        timeout.tv_sec  = 1;
        timeout.tv_usec = 0;
        if ((num_ready = select(num_fds, &read_fd, NULL, NULL, &timeout)) < 0)
            cout << "ERROR: " << strerror(errno) << endl;

        if (isEvxioConnected && FD_ISSET(evxioSockId, &read_fd))
        {
            if (streamsRespond() != EVXA::OK)
            {
                isEvxioConnected = false;
                cout << "Error in streamsRespond: " << getStatusBuffer() << endl;
                sleep(5);
            }
        }
        if (!isEvxioConnected && reconnect)
            if (ConnectIOStream() == false)
                sleep(1);

        if (isErrorConnected && FD_ISSET(errorSockId, &read_fd))
        {
            if (ErrorRespond() != EVXA::OK)
            {
                isErrorConnected = false;
                cout << "Error in ErrorRespond: " << getStatusBuffer() << endl;
                sleep(5);
            }
        }
        if (!isErrorConnected && reconnect)
            if (ConnectErrorStream() == false)
                sleep(1);
    }
}

void BasicEvxioStreamClient::signalStop()
{
    exitLoop = true;
}

void BasicEvxioStreamClient::stopReconnect()
{
    reconnect = false;
}
