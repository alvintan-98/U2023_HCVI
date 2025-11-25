#include "CommandNotification.h"
#include <iostream>
#include <thread>
#include "string.h"
#include "Fixtures.h"

using namespace std;

BasicCommandNotification::BasicCommandNotification(const TestheadConnection& thc)
    : CommandNotification(thc)
{
    // start server loop in another thread
    commandNotificationThread = std::shared_ptr<std::thread>(new std::thread(&BasicCommandNotification::commandNotificationMainLoop, this));
    isConnected = true;
}

BasicCommandNotification::~BasicCommandNotification()
{
    BasicCommandNotification::commandNotificationSignalStop();
    commandNotificationThread->join();
}

bool BasicCommandNotification::Connect()
{
    bool rval = true;
    if (StartUnisonFixture::isU4Release() == false)
    {
        if (reconnectNotification(5, 1) != EVXA::OK)
        {
            cout << "ERROR Connecting to CommandNotification: " << getStatusBuffer() << endl;
            rval = false;
        }
        else
        {
            isConnected = true;
            cout << "Successfully connected to CommandNotification" << endl;
        }
    }
    else
    {
        isConnected = false;
        sleep(5);
    }
    return rval;
}

void BasicCommandNotification::commandNotificationMainLoop()
{
    exitLoop  = false;
    reconnect = true;
    while (!exitLoop)
    {
        fd_set read_fd;
        int    commandSockId = getSocketId();
        FD_ZERO(&read_fd);
        FD_SET(commandSockId, &read_fd); // add notifications to select

        int num_fds = commandSockId + 1;

        int            num_ready;
        struct timeval timeout;
        timeout.tv_sec  = 1;
        timeout.tv_usec = 0;
        if ((num_ready = select(num_fds, &read_fd, NULL, NULL, &timeout)) < 0)
            perror("main_serverLoop select failed ");

        if (num_ready < 0)
            cout << "ERROR: " << strerror(errno) << endl;

        if (isConnected && FD_ISSET(commandSockId, &read_fd))
        {
            if (respond(commandSockId) != EVXA::OK)
            {
                isConnected = false;
                cout << "Error in CommandNotification::respond: " << getStatusBuffer() << endl;
                sleep(5); // wait a bit after we lose connection before trying to reconnect
            }
        }
        if (!isConnected && reconnect)
            Connect();
    }
}

void BasicCommandNotification::commandNotificationSignalStop()
{
    exitLoop = true;
}

void BasicCommandNotification::stopReconnect()
{
    reconnect = false;
}