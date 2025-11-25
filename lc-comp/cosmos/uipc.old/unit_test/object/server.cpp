#include "object.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);


class ChildImpl : public Demo::ChildServant
{
public:
    ChildImpl();
    virtual int32_t getNumber();

private:
    int count;
};


ChildImpl::ChildImpl()
    : Demo::ChildServant()
{
    count = 0;
}


int32_t ChildImpl::getNumber()
{
    return ++count;
}


class ParentImpl : public Demo::ParentServant
{
public:
    ParentImpl();
    virtual Demo::Child getUniqueChild();
    virtual Demo::Child getSharedChild();

private:
    ChildImpl* shared;
};


ParentImpl::ParentImpl()
    : Demo::ParentServant()
{
    shared = 0;
}


Demo::Child ParentImpl::getUniqueChild()
{
    ChildImpl* impl = new ChildImpl();
    uipcGetServer()->serve(impl);
    return *impl;
}


Demo::Child ParentImpl::getSharedChild()
{
    if (shared == 0)
    {
        shared = new ChildImpl();
        uipcGetServer()->serve(shared);
    }

    return *shared;
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new ParentImpl(), "top");
    server.publishService("uipc_unittest_object");

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();
}
