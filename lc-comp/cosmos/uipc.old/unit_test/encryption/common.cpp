#include <iostream>
#include <sstream>
#include <stdlib.h>
#ifdef __linux__
#include <sys/wait.h>
#endif
#include "uipc/lib/UipcRawSocket.h"

using namespace std;


void runClient(const string& executable, uint16_t port)
{
    stringstream command;
    command << executable << " " << LTXC::Uipc::getHostname() << " " << port;
    int status = system(command.str().c_str());

    // Was it successful?

#ifdef __linux__
    if (WIFSIGNALED(status))
    {
        cout << "Client exited due to signal " << WTERMSIG(status) << endl;
        exit(WTERMSIG(status));
    }

    if (WEXITSTATUS(status) != 0)
    {
        cout << "Client returned status " << WEXITSTATUS(status) << endl;
        exit(WEXITSTATUS(status));
    }
#else
    if (status != 0)
    {
        cout << "Client failed, exited with " << status << endl;
        exit(status);
    }
#endif
}


void runClient(const string& executable, const string& tester, const string& service)
{
    stringstream command;
    command << executable << " " << tester << " " << service;
    int status = system(command.str().c_str());

    // Was it successful?

#ifdef __linux__
    if (WIFSIGNALED(status))
    {
        cout << "Client exited due to signal " << WTERMSIG(status) << endl;
        exit(WTERMSIG(status));
    }

    if (WEXITSTATUS(status) != 0)
    {
        cout << "Client returned status " << WEXITSTATUS(status) << endl;
        exit(WEXITSTATUS(status));
    }
#else
    if (status != 0)
    {
        cout << "Client failed, exited with " << status << endl;
        exit(status);
    }
#endif
}
