#include "alltypes.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);


class AllImpl : public Demo::AllServant
{
public:
    virtual bool             echoBool(bool input) CLASS_MEMBER_OVERRIDE;
    virtual short            echoShort(short input) CLASS_MEMBER_OVERRIDE;
    virtual int              echoInt(int input) CLASS_MEMBER_OVERRIDE;
    virtual float            echoFloat(float input) CLASS_MEMBER_OVERRIDE;
    virtual double           echoDouble(double input) CLASS_MEMBER_OVERRIDE;
    virtual string           echoString(string&& input) CLASS_MEMBER_OVERRIDE;
    virtual Color            echoColor(Color input) CLASS_MEMBER_OVERRIDE;
    virtual map<int, string> echoMap(map<int, string>&& input) CLASS_MEMBER_OVERRIDE;

    virtual int64_t        echoLong(int64_t input) CLASS_MEMBER_OVERRIDE;
    virtual signed char    echoChar(signed char input) CLASS_MEMBER_OVERRIDE;
    virtual unsigned char  echoByte(unsigned char input) CLASS_MEMBER_OVERRIDE;
    virtual unsigned short echoUshort(unsigned short input) CLASS_MEMBER_OVERRIDE;
    virtual unsigned int   echoUint(unsigned int input) CLASS_MEMBER_OVERRIDE;
    virtual uint64_t       echoUlong(uint64_t input) CLASS_MEMBER_OVERRIDE;

    virtual vector<bool>                     echoBoolArray(vector<bool>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<signed char>              echoCharArray(vector<signed char>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<unsigned char>            echoByteArray(vector<unsigned char>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<short>                    echoShortArray(vector<short>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<unsigned short>           echoUshortArray(vector<unsigned short>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<int>                      echoIntArray(vector<int>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<unsigned int>             echoUintArray(vector<unsigned int>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<int64_t>                  echoLongArray(vector<int64_t>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<uint64_t>                 echoUlongArray(vector<uint64_t>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<float>                    echoFloatArray(vector<float>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<double>                   echoDoubleArray(vector<double>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<string>                   echoStringArray(vector<string>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<Color>                    echoColorArray(vector<Color>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<map<string, InnerStruct>> echoMapArray(vector<map<string, InnerStruct>>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<vector<int>>              echoIntArrayArray(vector<vector<int>>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<vector<Color>>            echoColorArrayArray(vector<vector<Color>>&& input) CLASS_MEMBER_OVERRIDE;

    virtual vector<OuterStruct> echoStructArray(vector<OuterStruct>&& input) CLASS_MEMBER_OVERRIDE;
    virtual vector<OuterUnion>  echoUnionArray(vector<OuterUnion>&& input) CLASS_MEMBER_OVERRIDE;
};


bool AllImpl::echoBool(bool input)
{
    return input;
}


signed char AllImpl::echoChar(signed char input)
{
    return input;
}


unsigned char AllImpl::echoByte(unsigned char input)
{
    return input;
}


short AllImpl::echoShort(short input)
{
    return input;
}


unsigned short AllImpl::echoUshort(unsigned short input)
{
    return input;
}


int AllImpl::echoInt(int input)
{
    return input;
}


unsigned int AllImpl::echoUint(unsigned int input)
{
    return input;
}

// 32_to_64_porting
int64_t AllImpl::echoLong(int64_t input)
{
    return input;
}


uint64_t AllImpl::echoUlong(uint64_t input)
{
    return input;
}


float AllImpl::echoFloat(float input)
{
    return input;
}


double AllImpl::echoDouble(double input)
{
    return input;
}


string AllImpl::echoString(string&& input)
{
    return input;
}


Color AllImpl::echoColor(Color input)
{
    return input;
}


map<int, string> AllImpl::echoMap(map<int, string>&& input)
{
    return input;
}


vector<bool> AllImpl::echoBoolArray(vector<bool>&& input)
{
    return input;
}


vector<signed char> AllImpl::echoCharArray(vector<signed char>&& input)
{
    return input;
}


vector<unsigned char> AllImpl::echoByteArray(vector<unsigned char>&& input)
{
    return input;
}


vector<short> AllImpl::echoShortArray(vector<short>&& input)
{
    return input;
}


vector<unsigned short> AllImpl::echoUshortArray(vector<unsigned short>&& input)
{
    return input;
}


vector<int> AllImpl::echoIntArray(vector<int>&& input)
{
    return input;
}


vector<unsigned int> AllImpl::echoUintArray(vector<unsigned int>&& input)
{
    return input;
}


vector<int64_t> AllImpl::echoLongArray(vector<int64_t>&& input)
{
    return input;
}


vector<uint64_t> AllImpl::echoUlongArray(vector<uint64_t>&& input)
{
    return input;
}


vector<float> AllImpl::echoFloatArray(vector<float>&& input)
{
    return input;
}


vector<double> AllImpl::echoDoubleArray(vector<double>&& input)
{
    return input;
}


vector<vector<int>> AllImpl::echoIntArrayArray(vector<vector<int>>&& input)
{
    return input;
}


vector<vector<Color>> AllImpl::echoColorArrayArray(vector<vector<Color>>&& input)
{
    return input;
}


vector<string> AllImpl::echoStringArray(vector<string>&& input)
{
    return input;
}


vector<Color> AllImpl::echoColorArray(vector<Color>&& input)
{
    return input;
}


vector<map<string, InnerStruct>> AllImpl::echoMapArray(vector<map<string, InnerStruct>>&& input)
{
    return input;
}


vector<OuterStruct> AllImpl::echoStructArray(vector<OuterStruct>&& input)
{
    return input;
}


vector<OuterUnion> AllImpl::echoUnionArray(vector<OuterUnion>&& input)
{
    return input;
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new AllImpl(), "top");
    server.publishService("uipc_unittest_alltypes");

    runClient("client", server.getPort());
/*
    string archName = getenv("ARCH_NAME");
    runClient(string("../") + archName + "/client32", server.getPort());
*/

    server.requestShutdown();
    server.waitForShutdown();
}
