#include "exception.h"
#include <iostream>
#include <stdexcept>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);


class ExceptImpl : public Demo::ExceptServant
{
public:
    ExceptImpl();
    virtual ~ExceptImpl();

    virtual string       throwException(string&& what);
    virtual Demo::Except getChild();
    virtual void         uipcDestroy();
};


ExceptImpl::ExceptImpl()
{
    cout << "ExceptImpl created" << endl;
}


ExceptImpl::~ExceptImpl()
{
    cout << "ExceptImpl " << uipcGetObjectId() << " deleted" << endl;
}


string ExceptImpl::throwException(string&& what)
{
    throw std::runtime_error(what);
}


Demo::Except ExceptImpl::getChild()
{
    ExceptImpl* impl = new ExceptImpl();
    uipcGetServer()->serve(impl);
    return *impl;
}


void ExceptImpl::uipcDestroy()
{
    uipcGetServer()->unregisterServant(this);
}


static void checkDuplicateObject(Uipc::LocalServer& server)
{
    try
    {
        server.serve(new ExceptImpl(), "top");
    }
    catch (Uipc::CommsException& exp)
    {
        cout << "Corectly caught exception " << exp.what() << endl;
        return;
    }

    exit(1);
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new ExceptImpl(), "top");
    server.publishService("uipc_unittest_exception");

    checkDuplicateObject(server);

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();
}
