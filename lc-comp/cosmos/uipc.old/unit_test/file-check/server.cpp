#include "filetest.h"
#include <iostream>
#include <stdlib.h>
#include "uipc/lib/UipcPortsDir.h"
#include <unistd.h>
using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);

class FileNameServerImpl : public Demo::FileNameServerServant
{
public:
    FileNameServerImpl();
    virtual void TempFunc();
};


FileNameServerImpl::FileNameServerImpl()
    : Demo::FileNameServerServant()
{
}

void FileNameServerImpl::TempFunc()
{
}

int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new FileNameServerImpl(), "top");

    const string uipcFile = "file_check_uipc_unittest_object";

    server.publishService(uipcFile);

    // Verify that uipc file exists for published server
    string testUipcFile = LTXC::Uipc::PortsDir::getFilename("", uipcFile);

    if (access(testUipcFile.c_str(), F_OK) != 0)
    {
        cerr << "File does not exists when it should exist" << endl;
        exit(1);
    }
    // End of test

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();

    //After server shutdown, verify that uipc file no longer exists
    if (access(testUipcFile.c_str(), F_OK) == 0)
    {
        cerr << "File exists when it should not exist" << endl;
        exit(1);
    }
}
