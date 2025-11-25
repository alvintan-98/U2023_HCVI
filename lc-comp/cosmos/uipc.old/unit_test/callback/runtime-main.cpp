//-----------------------------------------------------------------------------
//
// This source file implements an example runtime process.
// Runtime methods are invoked by tools to get things done.
//
//-----------------------------------------------------------------------------

#include "runtime.h"
#include "tool.h"
#include <iostream>
#include <set>
#include <stdlib.h>

using namespace std;
using namespace LTXC;

extern void runClient(const string& executable, uint16_t port);


//-----------------------------------------------------------------------------
//
// Inherit from the generated RuntimeServant and declare the methods that
// we support.
//
//-----------------------------------------------------------------------------

class RuntimeImpl : public Demo::RuntimeServant
{
public:
    virtual ~RuntimeImpl();

    virtual void subscribe(const Demo::ToolCallback& tool) CLASS_MEMBER_OVERRIDE;
    virtual void executeFlow(string&& name) CLASS_MEMBER_OVERRIDE;
    virtual void unsubscribe(const Demo::ToolCallback& tool) CLASS_MEMBER_OVERRIDE;

private:
    set<Demo::ToolCallback*> tools;
};


//-----------------------------------------------------------------------------
//
// Delete all subscribed tools when we are going away.
//
//-----------------------------------------------------------------------------

RuntimeImpl::~RuntimeImpl()
{
    set<Demo::ToolCallback*>::iterator it;

    for (it = tools.begin(); it != tools.end(); ++it)
        delete *it;
}


//-----------------------------------------------------------------------------
//
// This method can be invoked from a tool. Many tools can subscribe for
// notification callbacks, so we keep them all in a set.
//
//-----------------------------------------------------------------------------

void RuntimeImpl::subscribe(const Demo::ToolCallback& tool)
{
    tools.insert(new Demo::ToolCallback(tool));
}


//-----------------------------------------------------------------------------
//
// This method can be invoked from a tool. Whenever a tools calls executeFlow,
// we tell all the tools that a flow has started. Then we tell them all that
// the flow has finished.
//
//-----------------------------------------------------------------------------

void RuntimeImpl::executeFlow(string&& name)
{
    set<Demo::ToolCallback*>::iterator it;

    for (it = tools.begin(); it != tools.end(); ++it)
        (*it)->flowStarted(name);

    for (it = tools.begin(); it != tools.end(); ++it)
        (*it)->flowFinished(name);
}


//-----------------------------------------------------------------------------
//
// This method can be invoked from a tool. Tools can un-subscribe at any time.
//
//-----------------------------------------------------------------------------

void RuntimeImpl::unsubscribe(const Demo::ToolCallback& tool)
{
    set<Demo::ToolCallback*>::iterator it;

    for (it = tools.begin(); it != tools.end(); ++it)
    {
        Uipc::Object o = **it;

        if (o == tool)
        {
            delete *it;
            tools.erase(it);
            break;
        }
    }
}


//-----------------------------------------------------------------------------
//
// Our runtime server code.
//
//-----------------------------------------------------------------------------

int main()
{
    // Start a local server.

    Uipc::LocalServer server;

    // Create a named RuntimeImpl object to handle
    // requests and tell the server about it.

    server.serve(new RuntimeImpl, "top");
    server.publishService("uipc_unittest_callback");

    // Now start the client.

    runClient("client", server.getPort());

    // Keep serving until we are shut down.

    server.requestShutdown();
    server.waitForShutdown();
}
