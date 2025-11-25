#include "alltypes.h"
#include <iostream>
#include <functional>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;


static bool TestBool(All& all)
{
    cout << "TestBool" << endl;

    bool result;

    result = all.echoBool(false);
    if (result != false)
        return false;

    result = all.echoBool(true);
    if (result != true)
        return false;

    return true;
}


static bool TestChar(All& all)
{
    cout << "TestChar" << endl;

    signed char result;

    result = all.echoChar((int8_t)10);

    return (result == 10);
}


static bool TestByte(All& all)
{
    cout << "TestByte" << endl;

    unsigned char result;

    result = all.echoByte((uint8_t)10);

    return (result == 10);
}


static bool TestShort(All& all)
{
    cout << "TestShort" << endl;

    short result;

    result = all.echoShort((int16_t)1000);

    return (result == 1000);
}


static bool TestUshort(All& all)
{
    cout << "TestUshort" << endl;

    unsigned short result;

    result = all.echoUshort((uint16_t)1000);

    return (result == 1000);
}


static bool TestInt(All& all)
{
    cout << "TestInt" << endl;

    int result;

    result = all.echoInt(1000000);

    return (result == 1000000);
}


static bool TestUint(All& all)
{
    cout << "TestUint" << endl;

    unsigned int result;

    result = all.echoUint(1000000);

    return (result == 1000000);
}


static bool TestLong(All& all)
{
    cout << "TestLong" << endl;

    int64_t result;

    result = all.echoLong(10000000000ll);

    return (result == 10000000000ll);
}


static bool TestUlong(All& all)
{
    cout << "TestUlong" << endl;

    uint64_t result;

    result = all.echoUlong(10000000000llu);

    return (result == 10000000000llu);
}


static bool TestFloat(All& all)
{
    cout << "TestFloat" << endl;

    float result;

    result = all.echoFloat(10.0f);

    return (result == 10.0);
}


static bool TestDouble(All& all)
{
    cout << "TestDouble" << endl;

    double result;

    result = all.echoDouble(10.0);

    return (result == 10.0);
}


static bool TestString(All& all)
{
    cout << "TestString" << endl;

    string result;

    result = all.echoString(std::string("goodbye world"));

    return (result == "goodbye world");
}


static bool TestEnum(All& all)
{
    cout << "TestEnum" << endl;

    Demo::Color result;

    result = all.echoColor(Demo::Color::Green);

    return (result == Demo::Color::Green);
}


static bool TestMap(All& all)
{
    cout << "TestMap" << endl;

    map<int, string> input, result;

    input[1000000] = "goodbye world";

    result = all.echoMap(input);

    return ((result.size() == 1)
            && (result[1000000] == "goodbye world"));
}


static bool TestArrayOfBool(All& all)
{
    cout << "TestArrayOfBool" << endl;

    vector<bool> input, result;

    for (int i = 0; i < 31; ++i)
        input.push_back(0);
    input.push_back(1);

    result = all.echoBoolArray(input);

    return ((result.size() == 32)
            && (result[30] == 0)
            && (result[31] == 1));
}


static bool TestArrayOfChar(All& all)
{
    cout << "TestArrayOfChar" << endl;

    vector<signed char> input, result;
    input.push_back(-1);
    input.push_back(-2);
    input.push_back(-3);
    input.push_back(-4);
    input.push_back(-5);

    result = all.echoCharArray(input);

    return ((result[0] == -1)
            && (result[1] == -2)
            && (result[2] == -3)
            && (result[3] == -4)
            && (result[4] == -5));
}


static bool TestArrayOfByte(All& all)
{
    cout << "TestArrayOfByte" << endl;

    vector<unsigned char> input, result;
    input.push_back(1);
    input.push_back(2);
    input.push_back(3);
    input.push_back(4);
    input.push_back(5);

    result = all.echoByteArray(input);

    return ((result[0] == 1)
            && (result[1] == 2)
            && (result[2] == 3)
            && (result[3] == 4)
            && (result[4] == 5));
}


static bool TestArrayOfShort(All& all)
{
    cout << "TestArrayOfShort" << endl;

    vector<short> input, result;
    input.push_back(-1);
    input.push_back(-2);
    input.push_back(-3);
    input.push_back(-4);
    input.push_back(-5);

    result = all.echoShortArray(input);

    return ((result[0] == -1)
            && (result[1] == -2)
            && (result[2] == -3)
            && (result[3] == -4)
            && (result[4] == -5));
}


static bool TestArrayOfUshort(All& all)
{
    cout << "TestArrayOfUshort" << endl;

    vector<unsigned short> input, result;
    input.push_back(1);
    input.push_back(2);
    input.push_back(3);
    input.push_back(4);
    input.push_back(5);

    result = all.echoUshortArray(input);

    return ((result[0] == 1)
            && (result[1] == 2)
            && (result[2] == 3)
            && (result[3] == 4)
            && (result[4] == 5));
}


static bool TestArrayOfInt(All& all)
{
    cout << "TestArrayOfInt" << endl;

    vector<int> input, result;
    input.push_back(-1);
    input.push_back(-2);
    input.push_back(-3);
    input.push_back(-4);
    input.push_back(-5);

    result = all.echoIntArray(input);

    return ((result[0] == -1)
            && (result[1] == -2)
            && (result[2] == -3)
            && (result[3] == -4)
            && (result[4] == -5));
}


static bool TestArrayOfUint(All& all)
{
    cout << "TestArrayOfUint" << endl;

    vector<unsigned int> input, result;
    input.push_back(1);
    input.push_back(2);
    input.push_back(3);
    input.push_back(4);
    input.push_back(5);

    result = all.echoUintArray(input);

    return ((result[0] == 1)
            && (result[1] == 2)
            && (result[2] == 3)
            && (result[3] == 4)
            && (result[4] == 5));
}


static bool TestArrayOfLong(All& all)
{
    cout << "TestArrayOfLong" << endl;

    // 32_to_64_porting
    vector<int64_t> input, result;
    input.push_back(-1);
    input.push_back(-2);
    input.push_back(-3);
    input.push_back(-4);
    input.push_back(-5);

    result = all.echoLongArray(input);

    return ((result[0] == -1)
            && (result[1] == -2)
            && (result[2] == -3)
            && (result[3] == -4)
            && (result[4] == -5));
}


static bool TestArrayOfUlong(All& all)
{
    cout << "TestArrayOfUlong" << endl;

    // 32_to_64_porting
    vector<uint64_t> input, result;
    input.push_back(1);
    input.push_back(2);
    input.push_back(3);
    input.push_back(4);
    input.push_back(5);

    result = all.echoUlongArray(input);

    return ((result[0] == 1)
            && (result[1] == 2)
            && (result[2] == 3)
            && (result[3] == 4)
            && (result[4] == 5));
}


static bool TestArrayOfFloat(All& all)
{
    cout << "TestArrayOfFloat" << endl;

    vector<float> input, result;
    input.push_back(1);
    input.push_back(2);
    input.push_back(3);
    input.push_back(4);
    input.push_back(5);

    result = all.echoFloatArray(input);

    return ((result[0] == 1)
            && (result[1] == 2)
            && (result[2] == 3)
            && (result[3] == 4)
            && (result[4] == 5));
}


static bool TestArrayOfDouble(All& all)
{
    cout << "TestArrayOfDouble" << endl;

    vector<double> input, result;
    input.push_back(1);
    input.push_back(2);
    input.push_back(3);
    input.push_back(4);
    input.push_back(5);

    result = all.echoDoubleArray(input);

    return ((result[0] == 1)
            && (result[1] == 2)
            && (result[2] == 3)
            && (result[3] == 4)
            && (result[4] == 5));
}


static bool TestArrayOfString(All& all)
{
    cout << "TestArrayOfString" << endl;

    vector<string> input, result;
    input.push_back("goodbye");
    input.push_back("cruel");
    input.push_back("world");

    result = all.echoStringArray(input);

    return ((result[0] == "goodbye")
            && (result[1] == "cruel")
            && (result[2] == "world"));
}


static bool TestArrayOfEnum(All& all)
{
    cout << "TestArrayOfEnum" << endl;

    vector<Color> input, result;
    input.push_back(Demo::Color::Red);
    input.push_back(Demo::Color::Green);

    result = all.echoColorArray(input);

    return ((result[0] == Demo::Color::Red)
            && (result[1] == Demo::Color::Green));
}


static bool TestArrayOfMap(All& all)
{
    cout << "TestArrayOfMap" << endl;

    InnerStruct                      is;
    map<string, InnerStruct>         m;
    vector<map<string, InnerStruct>> input, result;

    is.ints.push_back(1);
    m["one"] = is;
    input.push_back(m);

    is.ints.push_back(2);
    m["two"] = is;
    input.push_back(m);

    result = all.echoMapArray(input);

    return ((result.size() == 2)
            && (result[0].size() == 1)
            && (result[0]["one"].ints.size() == 1)
            && (result[0]["one"].ints[0] == 1)
            && (result[1].size() == 2)
            && (result[1]["two"].ints.size() == 2)
            && (result[1]["two"].ints[1] == 2));
}


static bool TestArrayOfArrayOfInt(All& all)
{
    cout << "TestArrayOfArrayOfInt" << endl;

    vector<int> v1;
    v1.push_back(1);
    vector<int> v2;
    vector<int> v3;
    v3.push_back(3);

    vector<vector<int>> input, result;

    input.push_back(v1);
    input.push_back(v2);
    input.push_back(v3);

    result = all.echoIntArrayArray(input);

    return ((result[0][0] == 1)
            && (result[2][0] == 3));
}


static bool TestArrayOfArrayOfEnum(All& all)
{
    cout << "TestArrayOfArrayOfEnum" << endl;

    vector<Color> v1;
    v1.push_back(Demo::Color::Red);
    vector<Color> v2;
    vector<Color> v3;
    v3.push_back(Demo::Color::Green);

    vector<vector<Color>> input, result;

    input.push_back(v1);
    input.push_back(v2);
    input.push_back(v3);

    result = all.echoColorArrayArray(input);

    return ((result[0][0] == Demo::Color::Red)
            && (result[2][0] == Demo::Color::Green));
}


static bool TestArrayOfStructOfStructOfArray(All& all)
{
    cout << "TestArrayOfStructOfStructOfArray" << endl;

    OuterStruct outer;
    outer.nested.ints.resize(1);

    vector<OuterStruct> input, result;
    outer.nested.ints[0] = 11;
    input.push_back(outer);
    outer.nested.ints[0] = 22;
    input.push_back(outer);

    result = all.echoStructArray(input);

    return ((result[0].nested.ints[0] == 11)
            && (result[1].nested.ints[0] == 22));
}


static bool TestArrayOfUnionOfUnionOfArray(All& all)
{
    cout << "TestArrayOfUnionOfUnionOfArray" << endl;

    InnerUnion inner0;
    inner0.bigger(vector<int>(0));
    inner0.bigger().push_back(5);
    inner0.bigger().push_back(6);

    InnerUnion        inner1;
    const vector<int> vec = {7, 8};
    inner1.bigger(vec);

    InnerUnion inner2;
    inner2.smaller(59);

    OuterUnion outer0;
    OuterUnion outer1;
    OuterUnion outer2;
    OuterUnion outer3;

    outer0.nested(inner0);
    outer1.nested(inner1);
    outer2.nested(inner2);
    outer3.medium(1.1);

    vector<OuterUnion> input, result;

    input.push_back(outer0);
    input.push_back(outer1);
    input.push_back(outer2);
    input.push_back(outer3);

    result = all.echoUnionArray(input);

	const InnerUnion result1 = result[1].nested();

	if ((result1.uipcGetWhichMember() != InnerUnion::UipcMember::bigger)
        || (result1.bigger().size() != 2)
        || (result1.bigger()[0] != 7)
        || (result1.bigger()[1] != 8))
		return false;

    return ((result.size() == 4)
            && (result[0].uipcGetWhichMember() == OuterUnion::UipcMember::nested)
            && (result[0].nested().uipcGetWhichMember() == InnerUnion::UipcMember::bigger)
            && (result[0].nested().bigger().size() == 2)
            && (result[0].nested().bigger()[0] == 5)
            && (result[0].nested().bigger()[1] == 6)
            && (result[2].uipcGetWhichMember() == OuterUnion::UipcMember::nested)
            && (result[2].nested().smaller() == 59)
            && (result[3].uipcGetWhichMember() == OuterUnion::UipcMember::medium)
            && (result[3].medium() == 1.1));
}


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    try
    {
        bool pass = true;

        Uipc::RemoteServer server(address, port);
        All                all(server, "top");

        std::vector<std::function<bool(All&)>> tests {
            TestBool,
            TestChar,
            TestByte,
            TestShort,
            TestUshort,
            TestInt,
            TestUint,
            TestLong,
            TestUlong,
            TestFloat,
            TestDouble,
            TestString,
            TestEnum,
            TestMap,
            TestArrayOfBool,
            TestArrayOfChar,
            TestArrayOfByte,
            TestArrayOfShort,
            TestArrayOfUshort,
            TestArrayOfInt,
            TestArrayOfUint,
            TestArrayOfLong,
            TestArrayOfUlong,
            TestArrayOfFloat,
            TestArrayOfDouble,
            TestArrayOfString,
            TestArrayOfEnum,
            TestArrayOfMap,
            TestArrayOfArrayOfInt,
            TestArrayOfArrayOfEnum,
            TestArrayOfStructOfStructOfArray,
            TestArrayOfUnionOfUnionOfArray};
        for (auto it = tests.begin(); it != tests.end(); ++it)
        {
            bool result = (*it)(all);
            if (!result)
            {
                std::cout << "    Failed\n";
                pass = false;
            }
        }

        return (pass ? 0 : 1);
    }
    catch (...)
    {
        return 2;
    }
}
