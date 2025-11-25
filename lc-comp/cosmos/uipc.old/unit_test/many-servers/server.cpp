#include "simple.h"
#include <iostream>
#include <unistd.h>

using namespace std;
using namespace LTXC;


class SimpleImpl : public Test::SimpleServant
{
public:
    virtual int  getPid() CLASS_MEMBER_OVERRIDE;
    virtual void quit() CLASS_MEMBER_OVERRIDE;
};


int SimpleImpl::getPid()
{
    return getpid();
}


void SimpleImpl::quit()
{
    uipcGetServer()->requestShutdown();
}


static void daemonize()
{
    pid_t pid = fork();

    if (pid < 0)
        exit(1);

    // The parent process just goes away

    if (pid > 0)
        exit(0);

    // And the child lives on as a daemon.
    // We don't need any open file descriptors that we
    // may have inherited from the calling process.

    int maxFd = sysconf(_SC_OPEN_MAX);
    for (int i = 3; i < maxFd; ++i)
        close(i);
}


int main(int, const char*[])
{
    daemonize();

    Uipc::LocalServer server;
    server.serve(new SimpleImpl(), "top");
    server.publishService("uipc_unittest_many-servers");

    // Let the client know who we are

    cout << Uipc::getHostname() << " " << server.getPort() << endl;
    close(STDOUT_FILENO);

    server.waitForShutdown();
}
