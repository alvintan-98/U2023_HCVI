// ****************************** Unison ***************************************
// IDESupportTest.cpp
// Unit test code for IDESupport
// ****************************** Unison ***************************************

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>             // global definitions

#include "VarInternals.h"
#include <boost/typeof/typeof.hpp>

using namespace std;


// *****************************************************************************

void ShowVar(const char *type, const BasicVar &var)
{
    cout << "Var = " << var << endl;
    unsigned arr[sizeof(hdr_handle) / sizeof(unsigned)] = {0};
    utl_SVHdr hd = utl_BackDoor(var).GetHdr();
    memcpy(arr, &(hd.HD), sizeof(hdr_handle));
    cout << "Ptr: " << hd.RD.GetPtr() << endl;
    cout << "Type: " << hd.RD.Type << endl;
    cout << "Cfg: " << hd.RD.Cfg << endl;
    //cout << "HD: " << hd.HD << endl;
    fprintf(stdout, "%20s : %u %u\n", type, arr[0], arr[1]);
}

TEST(SVTest)
{
  /* diana, 3/2010: there is no AD_bus pin so this generates and expr error
   * Sean says this entire unit test can probably be removed
   * for now I am just going to comment this part out
    PinML AD_bus = "AD_bus";
    ShowVar("PinML", AD_bus);
  */

    IntM im1(20);
    ShowVar("IntM", im1);
    IntM1D im1d1(20, 30);
    ShowVar("IntM1D", im1d1);

    FloatS fs1 = 2 /*V*/;
    ShowVar("FloatS", fs1);
    FloatS1D fs1d1(32, 3 /*V*/);
    ShowVar("FloatS1D", fs1d1);

    BoolM bm1(true);
    ShowVar("BoolM", bm1);
    BoolM1D bm1d1(8, false);
    ShowVar("BoolM1D", bm1d1);

    StringS ss1 = "Hello world";
    ShowVar("StringS", ss1);

    StringM sm1("Hello world");
    ShowVar("StringM", sm1);

    StringS1D s1d1(5,"Hello world");
    ShowVar("StringS1D", s1d1);

    UnsignedS2D us2d(4, 6, 10);
    ShowVar("UnsignedS2D", us2d);
}

enum MyEnum { Zero };

template<class T>
void TestScalar(T var)
{
    typedef Common<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> COMMON;
    utl_StdHdr & hd = COMMON::GetHdr(var);
    BOOST_AUTO_TPL(ptr,COMMON::GetPtr(var));

    std::cout << __PRETTY_FUNCTION__ << std::endl;
    std::cout << UTL_GetVirtualMemorySize(hd) << std::endl;
}

TEST(TestSVScalar)
{
    TestScalar(IntS(0));
    TestScalar(UnsignedS(0));
    TestScalar(BoolS(false));
    TestScalar(FloatS(0));
    TestScalar(StringS("Blah"));
    const BasicEnumS & es = EnumS<MyEnum>(Zero);
    TestScalar(es);
}

TEST(Test1)
{
    StringS str1 = "Hello World";
    StringS1D str2(2);
    str2[0] = "Hello 0";
    str2[1] = "Hello 1";
    StringS2D str3(2,2);
    str3[0][0] = "Hello 0-0";
    str3[0][1] = "Hello 0-1";
    str3[1][0] = "Hello 1-0";
    str3[1][1] = "Hello 1-1";
    utl_StringS   & str1ptr = *(utl_StringS*)utl_BackDoor(str1).GetPtr(SV_STRING,SV_SCALAR_S);
    utl_StringS1D & str2ptr = *(utl_StringS1D*)utl_BackDoor(str2).GetPtr(SV_STRING,SV_ARRAY_S1D);
    utl_StringS2D & str3ptr = *(utl_StringS2D*)utl_BackDoor(str3).GetPtr(SV_STRING,SV_ARRAY_S2D);
    utl_SVHdr & hdr1 = *(utl_SVHdr*)&str1;
    utl_SVHdr & hdr2 = *(utl_SVHdr*)&str2;
    utl_SVHdr & hdr3 = *(utl_SVHdr*)&str3;
/*
    std::string *start1 = NULL, *stop1 = NULL;
    if (str1ptr.GetPointers(start1, stop1))
        cout << (stop1 - start1) << endl;

    StringS *start2 = NULL, *stop2 = NULL;
    if (str2ptr.GetPointers(start2, stop2))
        cout << (stop2 - start2) << endl;

    StringS *start3 = NULL, *stop3 = NULL;
    if (str3ptr.GetPointers(start3, stop3))
        cout << (stop3 - start3) << endl;

    cout << UTL_GetVirtualMemorySize(hdr1) << endl;
    cout << UTL_GetVirtualMemorySize(hdr2) << endl;
    cout << UTL_GetVirtualMemorySize(hdr3) << endl;

    SharedString arr1[1],arr2[2],arr3[4];
    UTL_GetVirtualMemory(hdr1,arr1,4);
    UTL_GetVirtualMemory(hdr2,arr2,8);
    UTL_GetVirtualMemory(hdr3,arr3,16);

    cout << arr1[0].GetString() << endl << endl;

    cout << arr2[0].GetString() << endl;
    cout << arr2[1].GetString() << endl << endl;

    cout << arr3[0].GetString() << endl;
    cout << arr3[1].GetString() << endl;
    cout << arr3[2].GetString() << endl;
    cout << arr3[3].GetString() << endl;
    */
}

SIMPLE_RUN_ALL()

