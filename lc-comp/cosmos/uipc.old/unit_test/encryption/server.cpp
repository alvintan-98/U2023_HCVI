#include "example.h"
#include <stdlib.h>
#include <iostream>

using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);


class EchoImpl : public Demo::EchoServant
{
public:
    virtual string echo(string&& input);
};


string EchoImpl::echo(string&& input)
{
    return input + " " + input;
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new EchoImpl(), "top");
    server.publishService("uipc_unittest_encryption");

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();
}
