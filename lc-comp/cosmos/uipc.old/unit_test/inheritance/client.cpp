#include "inheritance.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;


static bool TestChildStruct(Echo& echo)
{
    cout << "TestChildStruct" << endl;

    Demo::Child input;

    input.first  = 10;
    input.second = 20;

    Demo::Child result = echo.echoChild(input);

    return ((result.first == 10) && (result.second == 20));
}


static bool TestParentStruct(Echo& echo)
{
    cout << "TestParentStruct" << endl;

    Demo::Child input;

    input.first  = 30;
    input.second = 40;

    Demo::Parent result = echo.echoParent(input);

    return (result.first == 30);
}


static bool TestArrayOfChildStruct(Echo& echo)
{
    cout << "TestArrayOfChildStruct" << endl;

    Child         child;
    vector<Child> input;

    child.first  = 1;
    child.second = 11;
    input.push_back(child);
    child.first  = 2;
    child.second = 22;
    input.push_back(child);

    vector<Child> result = echo.echoChildArray(input);

    return ((result.size() == 2)
            && (result[0].first == 1)
            && (result[0].second == 11)
            && (result[1].first == 2)
            && (result[1].second == 22));
}

static bool TestArrayOfParentStruct(Echo& echo)
{
    cout << "TestArrayOfParentStruct" << endl;

    Child         child;
    vector<Child> input;

    child.first  = 1;
    child.second = 11;
    input.push_back(child);
    child.first  = 2;
    child.second = 22;
    input.push_back(child);

    vector<Parent> result = echo.echoParentArray(input);

    return ((result.size() == 2)
            && (result[0].first == 1)
            && (result[1].first == 2));
}


static bool TestTop(Echo& echo)
{
    cout << "TestTop" << endl;

    Demo::Top top = echo.getTop();

    if ((top.getType() != "top")
        || (top.topAndBottom() != true))
        return false;

    // These should all throw an exception

    try
    {
        Demo::Bottom downcast(top);
        return false;
    }
    catch (...)
    {
    }

    try
    {
        Demo::Bottom downcast = top;
        return false;
    }
    catch (...)
    {
    }

    try
    {
        Demo::Bottom downcast;
        downcast = top;
        return false;
    }
    catch (...)
    {
    }

    return true;
}


static bool TestBottom(Echo& echo)
{
    cout << "TestBottom" << endl;

    // Check interface inheritance

    Demo::Top top = echo.getBottom();
    if ((top.getType() != "bottom")
        || (top.topAndBottom() != true))
        return false;

    Demo::Bottom bottom = echo.getBottom();
    if ((bottom.getType() != "bottom")
        || (bottom.topAndBottom() != true)
        || (bottom.bottomOnly() != false))
        return false;

    Demo::Bottom downcast(top);
    if (downcast.getType() != "bottom")
        return false;

    Demo::Top upcast(bottom);
    if (upcast.getType() != "bottom")
        return false;

    return true;
}


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    bool pass = true;

    Uipc::RemoteServer server(address, port);
    Echo               echo(server, "top");

    try
    {
        pass &= TestChildStruct(echo);
        pass &= TestParentStruct(echo);
        pass &= TestArrayOfChildStruct(echo);
        pass &= TestArrayOfParentStruct(echo);
        pass &= TestTop(echo);
        pass &= TestBottom(echo);
    }
    catch (std::exception& ex)
    {
        std::cerr << "Client error: " << ex.what() << "\n";
        return 1;
    }


    return (pass ? 0 : 1);
}
