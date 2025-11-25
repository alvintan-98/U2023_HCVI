#include "exception.h"
#include <iostream>
#include <stdlib.h>
#include <string.h>

using namespace std;
using namespace LTXC;
using namespace Demo;


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    int exitCode = 0;

    Uipc::RemoteServer server(address, port);
    Except             except1(server, "top");

    server.ping();

    try
    {
        cout << except1.throwException("oops") << endl;
        exitCode = 1;
    }
    catch (Uipc::RemoteException& exp)
    {
        if (strcmp(exp.what(), "oops") == 0)
            cout << "Correctly caught remote exception " << exp.what() << endl;
        else
            exitCode = 2;
    }

    try
    {
        Except except2(server, "not-top");
        exitCode = 3;
    }
    catch (Uipc::CommsException& exp)
    {
        if (strcmp(exp.what(), "no object found") == 0)
            cout << "Correctly caught comms exception " << exp.what() << endl;
        else
            exitCode = 4;
    }

    Except except3 = except1.getChild();

    except3.uipcPing();
    except3.uipcDestroy();

    try
    {
        except3.uipcPing();
        exitCode = 5;
    }
    catch (Uipc::CommsException& exp)
    {
        if (strncmp(exp.what(), "unknown object", 14) == 0)
            cout << "Correctly caught exception " << exp.what() << endl;
        else
            exitCode = 6;
    }

    try
    {
        except3.uipcDestroy();
        exitCode = 7;
    }
    catch (Uipc::CommsException& exp)
    {
        if (strncmp(exp.what(), "unknown object", 14) == 0)
            cout << "Correctly caught exception " << exp.what() << endl;
        else
            exitCode = 8;
    }

    return exitCode;
}
