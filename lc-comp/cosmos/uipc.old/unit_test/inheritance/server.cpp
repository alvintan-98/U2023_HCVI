#include "inheritance.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);


class EchoImpl : public Demo::EchoServant
{
public:
    virtual Child  echoChild(Child&& input);
    virtual Parent echoParent(Child&& input);

    virtual vector<Child>  echoChildArray(vector<Child>&& input);
    virtual vector<Parent> echoParentArray(vector<Child>&& input);

    virtual Demo::Top getTop();
    virtual Demo::Top getBottom();
};


class TopImpl : virtual public Demo::TopServant
{
public:
    virtual string getType();
    virtual bool   topAndBottom();
};


class BottomImpl : virtual public Demo::BottomServant, virtual public TopImpl
{
public:
    virtual string getType();
    virtual bool   bottomOnly();
};


Child EchoImpl::echoChild(Child&& input)
{
    return input;
}


Parent EchoImpl::echoParent(Child&& input)
{
    return input;
}


vector<Child> EchoImpl::echoChildArray(vector<Child>&& input)
{
    return input;
}


vector<Parent> EchoImpl::echoParentArray(vector<Child>&& input)
{
    vector<Parent> result;

    for (size_t i = 0; i < input.size(); ++i)
        result.push_back(input[i]);

    return result;
}


Demo::Top EchoImpl::getTop()
{
    TopImpl* impl = new TopImpl();
    uipcGetServer()->serve(impl);
    return *impl;
}


Demo::Top EchoImpl::getBottom()
{
    BottomImpl* impl = new BottomImpl();
    uipcGetServer()->serve(impl);
    return *impl;
}


string TopImpl::getType()
{
    return "top";
}


bool TopImpl::topAndBottom()
{
    return true;
}


string BottomImpl::getType()
{
    return "bottom";
}


bool BottomImpl::bottomOnly()
{
    return false;
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new EchoImpl(), "top");
    server.publishService("uipc_unittest_inheritance");

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();
}
