#include "datarate.h"
#include <stdlib.h>
#include <iostream>


using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);


class DataRateImpl : public Demo::DataRateServant
{
public:
    virtual void send(int input) CLASS_MEMBER_OVERRIDE;
    virtual void sendInts(vector<int>&& input) CLASS_MEMBER_OVERRIDE;
    virtual void sendStrings(vector<string>&& input) CLASS_MEMBER_OVERRIDE;
    virtual void sendNoWait(int input) CLASS_MEMBER_OVERRIDE;
    virtual void sendIntsNoWait(vector<int>&& input) CLASS_MEMBER_OVERRIDE;
    virtual void sendStringsNoWait(vector<string>&& input) CLASS_MEMBER_OVERRIDE;
};


void DataRateImpl::send(int)
{
}


void DataRateImpl::sendInts(vector<int>&&)
{
}


void DataRateImpl::sendStrings(vector<string>&&)
{
}


void DataRateImpl::sendNoWait(int)
{
}


void DataRateImpl::sendIntsNoWait(vector<int>&&)
{
}


void DataRateImpl::sendStringsNoWait(vector<string>&&)
{
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new DataRateImpl(), "top");
    server.publishService("uipc_unittest_datarate");

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();
}
