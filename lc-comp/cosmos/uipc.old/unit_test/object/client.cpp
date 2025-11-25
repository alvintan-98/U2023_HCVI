#include "object.h"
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
        Parent             parent(server, "top");

        Child child1 = parent.getUniqueChild();
        Child child2 = parent.getUniqueChild();
        Child child3 = parent.getSharedChild();
        Child child4 = parent.getSharedChild();

        // If the counters are correct, then it implies that we
        // are talking to the correct child on the server side.

        if ((child1.getNumber() != 1)
            || (child2.getNumber() != 1)
            || (child3.getNumber() != 1)
            || (child4.getNumber() != 2)
            || (child1.getNumber() != 2)
            || (child2.getNumber() != 2)
            || (child3.getNumber() != 3)
            || (child4.getNumber() != 4))
            exit(1);

        Child child5(child1);

        if ((child5.getNumber() != 3)
            || (child1.getNumber() != 4))
            exit(2);

        child5 = child2;

        if ((child5.getNumber() != 3)
            || (child2.getNumber() != 4)
            || (child1.getNumber() != 5))
            exit(3);
    }
    catch (std::exception& exp)
    {
        cerr << exp.what() << endl;
        exit(5);
    }
    catch (...)
    {
        exit(4);
    }

    return 0;
}
