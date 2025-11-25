#include "auto.h"
#include "../../lib/UipcAutoObject.h"
#include "../../lib/UipcAutoRemoteServer.h"
#include "../../lib/ServerUpdateCallback.h"
#include "uxi/TesterHostImpl.h"
#include <stdlib.h>
#include <iostream>
#include <atomic>
#include <unistd.h>
#include <sys/stat.h>
#include <limits.h>
#include <thread>
#include <string.h>

using namespace std;
using namespace LTXC;
using namespace Demo;

LTXC::Uxi::TesterHostImpl testerHost;

atomic<bool> receivedCallback(false);
atomic<bool> clientIsReady(false);

static atomic<bool> serverUp(false);

void serverCallback(void* instance, const string& service, Uipc::ServerChangeType change)
{
    cout << __FUNCTION__ << " instance: 0x" << hex << instance << dec << " service:" << service << " change:" << ((change == Uipc::ServerChangeType::Created) ? "created" : "destroyed") << endl;
    if (change == Uipc::ServerChangeType::Created)
        serverUp = true;
    else if (change == Uipc::ServerChangeType::Destroyed)
        serverUp = false;
}

int runClient(const string& tester, const string& service)
{
    try
    {
        cout << "client: " << __FUNCTION__ << " " << tester << " " << service << endl
             << flush;

        Uipc::AutoRemoteServer server(tester, service);
        Uipc::AutoObject<Echo> echo(server, "top");
        server.subscribe(NULL, serverCallback);

        cout << "client: flagging ready" << endl;
        clientIsReady = true;

        // wait for server to create the RemoteServer
        if (echo)
            cout << "server was already up" << endl;
        else
        {
            cout << "waiting for server to come up" << endl;
            while (!serverUp)
                usleep(100000);
        }

        // This request will trigger the server to exit
        cout << "client: sending request" << endl
             << flush;
        cout << echo.get().echo("hello") << endl;

        // wait for server to take down the RemoteServer
        while (serverUp)
            usleep(100000);
    }
    catch (std::exception& e)
    {
        cerr << "Unit test failed: " << e.what() << endl;
        return 2;
    }
    return 0;
}

class EchoImpl : public Demo::EchoServant
{
public:
    virtual string echo(string&& input);
};


string EchoImpl::echo(string&& input)
{
    cout << __PRETTY_FUNCTION__ << endl
         << flush;
    receivedCallback = true;
    return input + " " + input;
}


int main(int, const char* [])
{
    cout << "server: server running" << endl
         << flush;
    // generate server path
    char*        tgName   = getenv("TARGET_NAME");
    char*        archName = getenv("ARCH_NAME");
    string       simdir_path;
    string       tester;
    if (tgName && archName)
    {
        char buffer[PATH_MAX];
        getcwd(buffer, PATH_MAX);
        string current_path(buffer);
        simdir_path      = string("/opt/ltx/releases/") + tgName + "/working/" + archName + "/test_logs" + current_path.substr(strlen("/vobs"));
        tester = testerHost.MakeUnitTestSimulator("" , std::move(simdir_path), "", "");
    }
    else
    {
        cerr << "TARGET_NAME and ARCH_NAME must be defined" << endl;
        exit(1);
    }

    cout << "tester=" << tester << endl;

    const string service = "uipc_unittest_auto";

    cout << "server: starting client" << endl
         << flush;

    thread clientThread(runClient, tester, service);

    // wait for the client to be ready
    while (!clientIsReady)
        usleep(100000);

    cout << "server: back from client" << endl
         << flush;
    cout << "server: starting server" << endl
         << flush;

    // Serving this should trigger the client to instantiate the
    // AutoRemoteServer and AutoObject instances.
    Uipc::LocalServer server;
    server.serve(new EchoImpl(), "top");
    server.publishService(tester, service);

    cout << "server: waiting for call" << endl
         << flush;
    while (!receivedCallback)
        usleep(100000);

    cout << "server: shutdown" << endl
         << flush;

    server.requestShutdown();
    server.waitForShutdown();

    clientThread.join();
}
