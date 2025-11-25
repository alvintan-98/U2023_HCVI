#include "filetest.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    try
    {
        Uipc::RemoteServer server(address, port);
        FileNameServer     fileServer(server, "top");

        fileServer.TempFunc();
    }
    catch (std::exception& exp)
    {
        cerr << exp.what() << endl;
        exit(5);
    }

    return 0;
}
