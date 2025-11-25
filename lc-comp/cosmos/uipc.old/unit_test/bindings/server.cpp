#include "alltypes.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runCommand(const string& executable);


class AllImpl : public Demo::AllServant
{
public:
    virtual bool             echoBool(bool input) override;
    virtual short            echoShort(short input) override;
    virtual int              echoInt(int input) override;
    virtual float            echoFloat(float input) override;
    virtual double           echoDouble(double input) override;
    virtual string           echoString(string&& input) override;
    virtual Color            echoColor(Color input) override;
    virtual map<int, string> echoMap(map<int, string>&& input) override;

    virtual int64_t        echoLong(int64_t input) override;
    virtual signed char    echoChar(signed char input) override;
    virtual unsigned char  echoByte(unsigned char input) override;
    virtual unsigned short echoUshort(unsigned short input) override;
    virtual unsigned int   echoUint(unsigned int input) override;
    virtual uint64_t       echoUlong(uint64_t input) override;

    virtual vector<bool>                     echoBoolArray(vector<bool>&& input) override;
    virtual vector<signed char>              echoCharArray(vector<signed char>&& input) override;
    virtual vector<unsigned char>            echoByteArray(vector<unsigned char>&& input) override;
    virtual vector<short>                    echoShortArray(vector<short>&& input) override;
    virtual vector<unsigned short>           echoUshortArray(vector<unsigned short>&& input) override;
    virtual vector<int>                      echoIntArray(vector<int>&& input) override;
    virtual vector<unsigned int>             echoUintArray(vector<unsigned int>&& input) override;
    virtual vector<int64_t>                  echoLongArray(vector<int64_t>&& input) override;
    virtual vector<uint64_t>                 echoUlongArray(vector<uint64_t>&& input) override;
    virtual vector<float>                    echoFloatArray(vector<float>&& input) override;
    virtual vector<double>                   echoDoubleArray(vector<double>&& input) override;
    virtual vector<string>                   echoStringArray(vector<string>&& input) override;
    virtual vector<Color>                    echoColorArray(vector<Color>&& input) override;
    virtual vector<map<string, InnerStruct>> echoMapArray(vector<map<string, InnerStruct>>&& input) override;
    virtual vector<vector<int>>              echoIntArrayArray(vector<vector<int>>&& input) override;
    virtual vector<vector<Color>>            echoColorArrayArray(vector<vector<Color>>&& input) override;

    virtual vector<OuterStruct> echoStructArray(vector<OuterStruct>&& input) override;
    virtual vector<OuterUnion>  echoUnionArray(vector<OuterUnion>&& input) override;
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
    return std::move(input);
}


Color AllImpl::echoColor(Color input)
{
    return input;
}


map<int, string> AllImpl::echoMap(map<int, string>&& input)
{
    return std::move(input);
}


vector<bool> AllImpl::echoBoolArray(vector<bool>&& input)
{
    return std::move(input);
}


vector<signed char> AllImpl::echoCharArray(vector<signed char>&& input)
{
    return std::move(input);
}


vector<unsigned char> AllImpl::echoByteArray(vector<unsigned char>&& input)
{
    return std::move(input);
}


vector<short> AllImpl::echoShortArray(vector<short>&& input)
{
    return std::move(input);
}


vector<unsigned short> AllImpl::echoUshortArray(vector<unsigned short>&& input)
{
    return std::move(input);
}


vector<int> AllImpl::echoIntArray(vector<int>&& input)
{
    return std::move(input);
}


vector<unsigned int> AllImpl::echoUintArray(vector<unsigned int>&& input)
{
    return std::move(input);
}


vector<int64_t> AllImpl::echoLongArray(vector<int64_t>&& input)
{
    return std::move(input);
}


vector<uint64_t> AllImpl::echoUlongArray(vector<uint64_t>&& input)
{
    return std::move(input);
}


vector<float> AllImpl::echoFloatArray(vector<float>&& input)
{
    return std::move(input);
}


vector<double> AllImpl::echoDoubleArray(vector<double>&& input)
{
    return std::move(input);
}


vector<vector<int>> AllImpl::echoIntArrayArray(vector<vector<int>>&& input)
{
    return std::move(input);
}


vector<vector<Color>> AllImpl::echoColorArrayArray(vector<vector<Color>>&& input)
{
    return std::move(input);
}


vector<string> AllImpl::echoStringArray(vector<string>&& input)
{
    return std::move(input);
}


vector<Color> AllImpl::echoColorArray(vector<Color>&& input)
{
    return std::move(input);
}


vector<map<string, InnerStruct>> AllImpl::echoMapArray(vector<map<string, InnerStruct>>&& input)
{
    return std::move(input);
}


vector<OuterStruct> AllImpl::echoStructArray(vector<OuterStruct>&& input)
{
    return std::move(input);
}


vector<OuterUnion> AllImpl::echoUnionArray(vector<OuterUnion>&& input)
{
    return std::move(input);
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new AllImpl(), "top");
    server.publishService("uipc_unittest_alltypes");

    int retCode = 0;

    setenv("PYTHONDONTWRITEBYTECODE", "1", 1);

    int status = system("client.py -q");
    if (WIFSIGNALED(status))
    {
        cout << "Client exited due to signal " << WTERMSIG(status) << endl;
        retCode = WTERMSIG(status);
    }
    else if (WEXITSTATUS(status) != 0)
    {
        cout << "Client returned status " << WEXITSTATUS(status) << endl;
        retCode = WEXITSTATUS(status);
    }

    server.requestShutdown();
    server.waitForShutdown();

    return retCode;
}
