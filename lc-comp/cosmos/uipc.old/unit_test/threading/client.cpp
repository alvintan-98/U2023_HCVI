#include "threading.h"
#include <iostream>
#include <stdlib.h>
#include <thread>

using namespace std;
using namespace LTXC;
using namespace Demo;


static void threadedGet(Uipc::RemoteServer* server)
{
    {
        Get get(*server, "top");

        if (get.getIncrementingNumber() != 5)
            exit(5);
    }

    delete server;
}


static void threadedInc(Get* get)
{
    get->startAndWaitForFinish();
}


static void simpleTest(const char* address, unsigned short port, int expected)
{
    Uipc::RemoteServer server(address, port);
    Get                get(server, "top");

    if (get.getIncrementingNumber() != expected)
        exit(1);
}


static void copyConstructor(const char* address, unsigned short port)
{
    Uipc::RemoteServer server1(address, port);
    Uipc::RemoteServer server2(server1);

    Get get1(server2, "top");
    Get get2(get1);

    if (get2.getIncrementingNumber() != 2)
        exit(2);
}


static void operatorEqual(const char* address, unsigned short port)
{
    Uipc::RemoteServer server1(address, port);
    Uipc::RemoteServer server2 = server1;

    Get get1(server2, "top");
    Get get2 = get1;

    if (get2.getIncrementingNumber() != 3)
        exit(3);
}


static void withPointers(const char* address, unsigned short port)
{
    Uipc::RemoteServer* server = new Uipc::RemoteServer(address, port);
    Get*                get    = new Get(*server, "top");

    if (get->getIncrementingNumber() != 4)
        exit(4);

    delete get;
    delete server;
}


static void passToThread(const char* address, unsigned short port)
{
    // The other thread will delete the server

    Uipc::RemoteServer* server = new Uipc::RemoteServer(address, port);

    thread t(threadedGet, server);
    t.join();
}


static void twoThreads(const char* address, unsigned short port)
{
    Uipc::RemoteServer server(address, port);
    Get                get(server, "top");

    thread t(threadedInc, &get);

    // Wait for the other thread to start

    while (get.isStarted() == false)
        ;

    // Concurrently send another message to stop the other thread

    get.finish();

    // Make sure it returned from the call

    while (get.isStarted() == true)
        ;

    t.join();
}


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    try
    {
        simpleTest(address, port, 1);
        copyConstructor(address, port);
        operatorEqual(address, port);
        withPointers(address, port);
        passToThread(address, port);
        twoThreads(address, port);

        // Try one more time to make sure

        simpleTest(address, port, 6);
    }
    catch (...)
    {
        exit(7);
    }

    return 0;
}
