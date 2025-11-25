#include "example.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    Uipc::RemoteServer server(address, port);
    server.resetBuffers();

    Echo echo(server, "top");
    cout << echo.echo("hello") << endl;
}
