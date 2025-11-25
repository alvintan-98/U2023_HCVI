#include "simple.h"
#include <iostream>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

using namespace std;
using namespace LTXC;

static int previousPid = 0;

// Returns ip-address:port

static string startServer()
{
    FILE* pipe = popen("server", "r");
    if (!pipe)
        exit(1);

    // Read all its output

    string result;
    char   buffer[1024];

    while (!feof(pipe))
    {
        if (fgets(buffer, sizeof(buffer), pipe))
            result += buffer;
    }

    // All done with the pipe

    if (pclose(pipe) != 0)
        exit(1);

    return result;
}


static void runServer()
{
    Uipc::RemoteServer server(startServer());
    Test::Simple       simple(server, "top");

    if (simple.getPid() == previousPid)
    {
        cerr << "Error: reconnected to old server" << endl;
        exit(1);
    }

    previousPid = simple.getPid();
    simple.quit();
}


static int getHighestSocketNumber()
{
    int fd = open("/dev/null", O_RDONLY);
    close(fd);

    return fd;
}


int main(int, const char* argv[])
{
    int sock = getHighestSocketNumber(); // Should be 3, but we don't want to hard-code it

    for (int i = 0; i < 10; ++i)
    {
        runServer();
        if (getHighestSocketNumber() != sock)
        {
            cerr << "Error: leaking sockets" << endl;
            exit(1);
        }
    }
}
