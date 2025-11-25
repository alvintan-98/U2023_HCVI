#include "version1.h"
#include <stdlib.h>
#include <iostream>

using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);


class VersioningImpl : public Demo::VersioningServant
{
public:
    virtual string oneArgument(string&& input1) CLASS_MEMBER_OVERRIDE;
    virtual string twoArguments(string&& input1, string&& input2) CLASS_MEMBER_OVERRIDE;
};


string VersioningImpl::oneArgument(string&& input)
{
    return input;
}


string VersioningImpl::twoArguments(string&& input1, string&& input2)
{
    return input1 + input2;
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new VersioningImpl(), "top");
    server.publishService("uipc_unittest_versioning");

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();
}
