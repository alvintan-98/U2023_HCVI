#include "runtime.h"
#include "tool.h"
#include <iostream>

//-----------------------------------------------------------------------------
//
// This source file implements an example tool process.
// Tools can invoke runtime methods to get things done.
//
//-----------------------------------------------------------------------------

using namespace std;
using namespace LTXC;


//-----------------------------------------------------------------------------
//
// As well as being a runtime client, a tool is also a server for callbacks.
// So we inherit from the generated ToolCallbackServant and declare the
// methods that we support.
//
//-----------------------------------------------------------------------------

class ToolCallbackImpl : public Demo::ToolCallbackServant
{
public:
    virtual void flowStarted(string&& input) CLASS_MEMBER_OVERRIDE;
    virtual void flowFinished(string&& input) CLASS_MEMBER_OVERRIDE;
};


//-----------------------------------------------------------------------------
//
// The runtime will call this method to notify
// us whenever a flow has started executing.
//
//-----------------------------------------------------------------------------

void ToolCallbackImpl::flowStarted(string&& name)
{
    cout << "The flow named " << name << " has started" << endl;
}


//-----------------------------------------------------------------------------
//
// The runtime will call this method to notify
// us whenever a flow has finished executing.
//
//-----------------------------------------------------------------------------

void ToolCallbackImpl::flowFinished(string&& name)
{
    cout << "The flow named " << name << " has finished" << endl;
}


//-----------------------------------------------------------------------------
//
// Our tool code.
//
//-----------------------------------------------------------------------------

int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    // Connect to the remote runtime server.

    Uipc::RemoteServer server(address, port);
    Demo::Runtime      runtime(server, "top");

    // To receive callback notifications, we have to start our own local
    // un-named server. We also create a ToolCallback object, to handle
    // the callbacks, and tell our server about it.

    Uipc::LocalServer localServer;
    ToolCallbackImpl* tool = new ToolCallbackImpl();
    localServer.serve(tool);

    // Now pass the ToolCallback object to the server so that it knows
    // about us and it will be able to invoke our callbacks.

    runtime.subscribe(*tool);

    // Now start a flow. This will trigger the runtime to call our callbacks.

    runtime.executeFlow("nominal");

    // Be nice to the server and tell it that we are no longer interested
    // in callbacks.

    runtime.unsubscribe(*tool);
}
