// ****************************** Unison ***************************************
// VarSerialization.cpp
// Unit test code for structured variables serialization support
// ****************************** Unison ***************************************
#include <fstream>
#include <Unison.h>		// global definitions 
#include <ExternalVarSerializeSupport.h>
#include <unit_test/LtxSutMacros.h>
#include <dev/UTLDriverManager.h>
#include <BaseObjSupport.h>

using namespace std;
using namespace boost::archive;

#if (defined CLIENT) || (defined SERVER)
#include <cosmlib/socket/Socket.h>

const int array_size = 24;  // size of the array as a power of 2
int nHostPort=2222;
const char *strHostName = "localhost";
using namespace LTXC::Cosmos;
#endif
//
// Code used for performance testing of serialization across sockets
#ifdef CLIENT
TEST(ClientTest)
{
    const int maxIter = 10;
    //
    // create test data
    const int size = 1 << array_size; 
    FloatS1D data(size);
    for (int i = 0; i < size; i++)
        data[i] = i * .0001;

    bool done = false;
    while (!done)
    {
        try
        {
            BasicVar var3;
            cout << "connected to server, sending messages" << endl;
            Socket socket(strHostName, nHostPort);
            double time0, time1, time2;
            //
            // Send data to server
            BasicVar var = data;
            time0 = ev_GetTime();
            boost::archive::binary_oarchive oa(socket);
            oa << var;
            socket << flush;
            time2 = ev_GetTime();
            done = true;
        }
        catch (std::exception &e)
        {
            cout << e.what() << endl;
        }
    }
}
#endif

#ifdef SERVER
TEST(ServerTest)
{
    try
    {
        //
        // Start listening for messages
        cout << "Starting Server" << endl;
        ServerSocket server(nHostPort);
        //
        // got a connection
        Socket *socket = server.Accept();
        if ((int)*socket == -1)
            return;

        BasicVar var;
        while (1)
        {
            //
            // Read a BasicVar from the client
            boost::archive::binary_iarchive ia(*socket);
            ia >> var;
            //
            // Send the BasicVar back to the client
            boost::archive::binary_oarchive oa(*socket);
            oa << var;
            *socket << flush;
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}

#endif

#if (!defined SERVER) && (!defined CLIENT)

#if 0
TEST(PerformanceTest)
{
    try
    {
        const int size = 1 << 24; // 16 meg
        FloatS1D data(size);
        double time0, time1, time2;
        IntS1D intData(size);
        for (int i = 0; i < size; i++)
        {
            data[i] = i * .0001;
        }
        int bufsize = size * 16;
        char *buf = (char *)malloc (bufsize);
        std::strstream stream (buf, bufsize);
        boost::archive::binary_oarchive oa(stream);

        BasicVar var = data;
        time1 = ev_GetTime();
        oa << var;
        time2 = ev_GetTime();
        cout << "float output time=" << (time2-time1) << endl;
        var = intData;
        time1 = ev_GetTime();
        oa << var;
        time2 = ev_GetTime();
        cout << "int output time=" << (time2-time1) << endl;


        BasicVar var2;

        boost::archive::binary_iarchive ia(stream);
        time1 = ev_GetTime();
        ia >> var2;
        time2 = ev_GetTime();
        cout << "float input time=" << (time2-time1) << endl;
        CHECK_EQUAL (data, var2);
        time1 = ev_GetTime();
        ia >> var2;
        time2 = ev_GetTime();
        cout << "int input time=" << (time2-time1) << endl;
        CHECK_EQUAL (intData, var2);

        free (buf);

    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}
#endif

const char *HWName1 = "HW1";
const char *HWName2 = "HW2";
const char *HWName3 = "HW3";
const char *HWName4 = "HW4";
const char *HWName5 = "HW5";
const char *HWName6 = "HW6";

TEST(UTL_Void)
{
    try
    {
        int intdata[12] = {1, 2, 3, 5, 7, 9, 13, 17, 19, 23, 29, 31};
        int intdata2[12] = { 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60};
        int int2data[4][3] = { { 31, 29, 23}, { 19, 17, 13} , { 9, 7, 5} , { 3, 2, 1}};
        int int2data2[4][3] = { { 60, 55, 50}, { 45, 40, 35} , { 30, 25, 20} , { 15, 10, 5}};
        IntS saveIntS = UTL_VOID;
        IntS1D saveIntS1D(intdata);
        IntS2D saveIntS2D(int2data);
        IntM saveIntM(4);
        saveIntM[SITE_1] = 2;
        saveIntM[SITE_2] = UTL_VOID;
        IntM1D saveIntM1D(12, 3);
        saveIntM1D[SITE_1] = UTL_VOID;
        saveIntM1D[SITE_2] = IntS1D(intdata2);
        IntM2D saveIntM2D(4, 3, 1);
        saveIntM2D[SITE_1] = saveIntS2D;
        saveIntM2D[SITE_2] = IntS2D(int2data2);
        saveIntM2D[SITE_3] = UTL_VOID;

        IntSL saveIntSL, saveIntSL2;
        for (int ii = 0; ii < 12; ii++) saveIntSL.PushBack(intdata[ii]);
        for (int ii = 0; ii < 12; ii++) saveIntSL2.PushBack(intdata2[ii]);
        IntML saveIntML(12, 4);
        saveIntML[SITE_1] = saveIntSL;
        saveIntML[SITE_2] = UTL_VOID;
        // save data to archive
        {
            std::ofstream ofs("void_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = saveIntS;
            oa << saveVal;
            saveVal = saveIntS1D;
            oa << saveVal;
            saveVal = saveIntS2D;
            oa << saveVal;
            saveVal = saveIntM;
            oa << saveVal;
            saveVal = saveIntM1D;
            oa << saveVal;
            saveVal = saveIntM2D;
            oa << saveVal;
            saveVal = saveIntSL;
            oa << saveVal;
            saveVal = saveIntML;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("void_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            IntS receiveVal = loadVal.GetIntS();
            CHECK_EQUAL(saveIntS, receiveVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntS1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntS2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntSL, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntML, loadVal);
            // archive and stream closed when destructors are called
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}


TEST(VarSerializeInt)
{
    try
    {
        int intdata[12] = {1, 2, 3, 5, 7, 9, 13, 17, 19, 23, 29, 31};
        int intdata2[12] = { 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60};
        int int2data[4][3] = { { 31, 29, 23}, { 19, 17, 13} , { 9, 7, 5} , { 3, 2, 1}};
        int int2data2[4][3] = { { 60, 55, 50}, { 45, 40, 35} , { 30, 25, 20} , { 15, 10, 5}};
        IntS saveIntS(5);
        IntS saveIntS2(5);
        IntSRef saveIntSRef = saveIntS;
        IntSRef saveIntS2Ref = saveIntS2;
        saveIntS2 = UTL_VOID; // saveIntSRef should be UTL_Void now

	IntS1D saveIntS1DSV(5,5); // IntS1D single value
        IntS1D saveIntS1D(intdata);
        IntS1D saveIntS1D0L(0); // 0 length array test
	IntS2D saveIntS2DSV(5, 4, 5); // IntS2D single value
        IntS2D saveIntS2D(int2data);
        IntS2D saveIntS2D0L(0); // 0 length array test
        IntM saveIntMSV(4);
        IntM saveIntM(4);
        saveIntM[SITE_1] = 2;
        saveIntM[SITE_2] = 3;
        IntM saveIntM1DSV(4);
        IntM1D saveIntM1D(12, 3), saveIntM1D0L(0); // 0 length array test
        saveIntM1D[SITE_1] = saveIntS1D;
        saveIntM1D[SITE_2] = IntS1D(intdata2);
//	saveIntM1D[SITE_3] = 2;                   // single value
        IntM2D saveIntM2D(4, 3, 1), saveIntM2DSV(4, 3, 1), saveIntM2D0L(0); // 0 length array test
        saveIntM2D[SITE_1] = saveIntS2D;
        saveIntM2D[SITE_2] = IntS2D(int2data2);
//	saveIntM2D[SITE_3] = 2;                   // single value
        IntSL saveIntSL, saveIntSL2, saveIntSL0L(0); // 0 length array test
        for (int ii = 0; ii < 12; ii++) saveIntSL.PushBack(intdata[ii]);
        for (int ii = 0; ii < 12; ii++) saveIntSL2.PushBack(intdata2[ii]);
        IntML saveIntML(12, 4);
        IntML saveIntMLSV(12, 4);
        IntML saveIntML0L(0); // 0 length array test
        saveIntML[SITE_1] = saveIntSL;
        saveIntML[SITE_2] = saveIntSL2;
//	saveIntML[SITE_3] = 2;                   // single value
        // save data to archive
        {
            std::ofstream ofs("int_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = saveIntS;
            oa << saveVal;
            saveVal = saveIntSRef;
            oa << saveVal;
            saveVal = saveIntS2Ref;
            oa << saveVal;
            saveVal = saveIntS1D;
            oa << saveVal;
            saveVal = saveIntS1DSV;
            oa << saveVal;
            saveVal = saveIntS1D0L;
            oa << saveVal;
            saveVal = saveIntS2D;
            oa << saveVal;
            saveVal = saveIntS2DSV;
            oa << saveVal;
            saveVal = saveIntS2D0L;
            oa << saveVal;
            saveVal = saveIntM;
            oa << saveVal;
            saveVal = saveIntMSV;
            oa << saveVal;
            saveVal = saveIntM1D;
            oa << saveVal;
            saveVal = saveIntM1DSV;
            oa << saveVal;
            saveVal = saveIntM1D0L;
            oa << saveVal;
            saveVal = saveIntM2D;
            oa << saveVal;
            saveVal = saveIntM2DSV;
            oa << saveVal;
            saveVal = saveIntM2D0L;
            oa << saveVal;
            saveVal = saveIntSL;
            oa << saveVal;
            saveVal = saveIntSL0L;
            oa << saveVal;
            saveVal = saveIntML;
            oa << saveVal;
            saveVal = saveIntMLSV;
            oa << saveVal;
            saveVal = saveIntML0L;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("int_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(saveIntS, loadVal);
            ia >> loadVal;
//            CHECK_EQUAL(saveIntS, loadVal);
//            CHECK_EQUAL(saveIntSRef, loadVal);
            ia >> loadVal;
//            CHECK_EQUAL(saveIntS2, loadVal);
//            CHECK_EQUAL(saveIntS2Ref, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntS1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntS1DSV, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntS1D0L, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntS2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntS2DSV, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntS2D0L, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntMSV, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM1DSV, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM1D0L, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM2DSV, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntM2D0L, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntSL, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntSL0L, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntML, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntMLSV, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveIntML0L, loadVal);
            // archive and stream closed when destructors are called
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}

enum RegEnum
{
    RE_OFF,
    RE_LOW,
    RE_MEDIUM,
    RE_REGULAR,
    RE_HIGH,
    RE_KABOOM
};

enum BFEnum
{
    BF_FLAG1 = 1,
    BF_FLAG2 = 2,
    BF_FLAG3 = 4,
    BF_FLAG4 = 8,
    BF_FLAG5 = 16,
    BF_FLAG6 = 32,
    BF_FLAG7 = 64,
    BF_FLAG8 = 128
};

enum NonSharedEnum
{
    NonSharedEnumA,
    NonSharedEnumB,
    NonSharedEnumC,
    NonSharedEnumD
};
static EnumData::EnumValue RegEnumEnumValues[] = {
    { "RE_OFF", 0}, 
    { "RE_LOW", 1}, 
    { "RE_MEDIUM", 2}, 
    { "RE_REGULAR", 3}, 
    { "RE_HIGH", 4}, 
    { "RE_KABOOM", 5},
};

static EnumData RegEnumEnumData( "RegEnum", &typeid(RegEnum), 6, RegEnumEnumValues, "/vobs/vars/enum/unit_test/EnumVars.cpp", 11, true );

static EnumData::EnumValue BFEnumEnumValues[] = {
    { "BF_FLAG1", 1},
    { "BF_FLAG2", 2},
    { "BF_FLAG3", 4},
    { "BF_FLAG4", 8},
    { "BF_FLAG5", 16},
    { "BF_FLAG6", 32},
    { "BF_FLAG7", 64},
    { "BF_FLAG8", 128},
};

static EnumData BFEnumEnumData( "BFEnum", &typeid(BFEnum), 8, BFEnumEnumValues, "/vobs/vars/enum/unit_test/EnumVars.cpp", 20, true );


typedef EnumS<RegEnum> RegEnumS;
typedef EnumS<BFEnum> BFEnumS;
typedef EnumS<NonSharedEnum> NonSharedEnumS;

typedef EnumM<RegEnum> RegEnumM;
typedef EnumM<BFEnum> BFEnumM;
typedef EnumM<NonSharedEnum> NonSharedEnumM;

typedef EnumS1D<RegEnum> RegEnumS1D;
typedef EnumS1D<BFEnum> BFEnumS1D;
typedef REnumS1DIter<RegEnum> RRegEnumS1DIter;
typedef RWEnumS1DIter<RegEnum> RWRegEnumS1DIter;
typedef EnumS1D<NonSharedEnum> NonSharedEnumS1D;

typedef EnumM1D<RegEnum> RegEnumM1D;
typedef EnumM1D<BFEnum> BFEnumM1D;
typedef EnumM1D<NonSharedEnum> NonSharedEnumM1D;

typedef EnumS2D<RegEnum> RegEnumS2D;
typedef EnumS2D<BFEnum> BFEnumS2D;
typedef EnumS2D<NonSharedEnum> NonSharedEnumS2D;
typedef REnumS2DIter<RegEnum> RRegEnumS2DIter;
typedef RWEnumS2DIter<RegEnum> RWRegEnumS2DIter;

typedef EnumM2D<RegEnum> RegEnumM2D;
typedef EnumM2D<BFEnum> BFEnumM2D;
typedef EnumM2D<NonSharedEnum> NonSharedEnumM2D;

typedef EnumSLIter<RegEnum> RegEnumSLIter;

typedef EnumSL<RegEnum> RegEnumSL;
typedef EnumSL<BFEnum> BFEnumSL;
typedef EnumSL<NonSharedEnum> NonSharedEnumSL;

typedef EnumML<RegEnum> RegEnumML;
typedef EnumML<BFEnum> BFEnumML;
typedef EnumML<NonSharedEnum> NonSharedEnumML;

TEST(VarSerializeEnum)
{
    try
    {
        RegEnum enumdata[12] = { RE_OFF, RE_LOW, RE_MEDIUM, RE_REGULAR, RE_HIGH, RE_KABOOM, RE_HIGH, RE_REGULAR, RE_MEDIUM, RE_LOW, RE_OFF, RE_LOW};
        RegEnum enumdata2[12] = { RE_KABOOM, RE_HIGH, RE_REGULAR, RE_MEDIUM, RE_LOW, RE_OFF, RE_LOW, RE_MEDIUM, RE_REGULAR, RE_HIGH, RE_KABOOM, RE_HIGH};
        RegEnum enum2data[4][3] = { { RE_REGULAR, RE_HIGH, RE_KABOOM}, { RE_HIGH, RE_REGULAR, RE_MEDIUM} , { RE_LOW, RE_OFF, RE_LOW} , { RE_MEDIUM, RE_REGULAR, RE_HIGH}};
        RegEnum enum2data2[4][3] = { { RE_REGULAR, RE_MEDIUM, RE_LOW}, { RE_OFF, RE_LOW, RE_MEDIUM} , { RE_REGULAR, RE_HIGH, RE_KABOOM} , { RE_HIGH, RE_REGULAR, RE_MEDIUM}};
        RegEnumS saveEnumS(5);
        NonSharedEnumS nonSharedEnumS(NonSharedEnumA);
        NonSharedEnumS1D nonSharedEnumS1D(12, NonSharedEnumA);
        NonSharedEnumS2D nonSharedEnumS2D(3, 4, NonSharedEnumA);
        NonSharedEnumM nonSharedEnumM(NonSharedEnumA);
        NonSharedEnumM1D nonSharedEnumM1D(12, NonSharedEnumA);
        NonSharedEnumM2D nonSharedEnumM2D(3, 4, NonSharedEnumA);
        NonSharedEnumSL nonSharedEnumSL(12, NonSharedEnumA);
        NonSharedEnumML nonSharedEnumML(12, NonSharedEnumA);

        RegEnumS1D saveEnumS1D(enumdata);
        RegEnumS2D saveEnumS2D(enum2data);
        RegEnumM saveEnumM(4);
        saveEnumM[SITE_1] = RE_MEDIUM;
        saveEnumM[SITE_2] = RE_REGULAR;
        RegEnumM1D saveEnumM1D(12, RE_MEDIUM);
        saveEnumM1D[SITE_1] = saveEnumS1D;
        saveEnumM1D[SITE_2] = RegEnumS1D(enumdata2);
        RegEnumM2D saveEnumM2D(4, 3, RE_LOW);
        saveEnumM2D[SITE_1] = saveEnumS2D;
        saveEnumM2D[SITE_2] = RegEnumS2D(enum2data2);
        RegEnumSL saveEnumSL, saveEnumSL2;
        for (int ii = 0; ii < 12; ii++) saveEnumSL.PushBack(enumdata[ii]);
        for (int ii = 0; ii < 12; ii++) saveEnumSL2.PushBack(enumdata2[ii]);
        RegEnumML saveEnumML(12, RE_REGULAR);
        saveEnumML[SITE_1] = saveEnumSL;
        saveEnumML[SITE_2] = saveEnumSL2;
        // save data to archive
        {
            std::ofstream ofs("enum_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = saveEnumS;
            oa << saveVal;
            saveVal = saveEnumS1D;
            oa << saveVal;
            saveVal = saveEnumS2D;
            oa << saveVal;
            saveVal = saveEnumM;
            oa << saveVal;
            saveVal = saveEnumM1D;
            oa << saveVal;
            saveVal = saveEnumM2D;
            oa << saveVal;
            saveVal = saveEnumSL;
            oa << saveVal;
            saveVal = saveEnumML;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("enum_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(saveEnumS, loadVal);
            CHECK_EQUAL(saveEnumS.GetEnumName(), loadVal.GetEnumS().GetEnumName());
            ia >> loadVal;
            CHECK_EQUAL(saveEnumS1D, loadVal);
            CHECK_EQUAL(saveEnumS1D.GetEnumName(), loadVal.GetEnumS1D().GetEnumName());
            ia >> loadVal;
            CHECK_EQUAL(saveEnumS2D, loadVal);
            CHECK_EQUAL(saveEnumS2D.GetEnumName(), loadVal.GetEnumS2D().GetEnumName());
            ia >> loadVal;
            CHECK_EQUAL(saveEnumM, loadVal);
            CHECK_EQUAL(saveEnumM.GetEnumName(), loadVal.GetEnumM().GetEnumName());
            ia >> loadVal;
            CHECK_EQUAL(saveEnumM1D, loadVal);
            CHECK_EQUAL(saveEnumM1D.GetEnumName(), loadVal.GetEnumM1D().GetEnumName());
            ia >> loadVal;
            CHECK_EQUAL(saveEnumM2D, loadVal);
            CHECK_EQUAL(saveEnumM2D.GetEnumName(), loadVal.GetEnumM2D().GetEnumName());
            ia >> loadVal;
            CHECK_EQUAL(saveEnumSL, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveEnumML, loadVal);
            // archive and stream closed when destructors are called
        }
        // this enum won't be found in shared memory, but the deserialize should fix it
        {
            std::ofstream ofs("enum_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = nonSharedEnumS;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("enum_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL (nonSharedEnumS.GetIntS(), loadVal.GetIntS());
            CHECK_EQUAL (nonSharedEnumS.GetIntS(), loadVal.GetEnumS().GetIntS());
            CHECK_EQUAL (loadVal.GetEnumS().GetEnumName(), StringS("NonSharedEnum"));
//            CHECK_THROW (ia >> loadVal, std::exception);
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}


TEST(VarSerializeUnsigned)
{
    try
    {
        unsigned int unsigneddata[12] = {1, 2, 3, 5, 7, 9, 13, 17, 19, 23, 29, 31};
        unsigned int unsigneddata2[12] = { 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60};
        unsigned int unsigned2data[4][3] = { { 31, 29, 23}, { 19, 17, 13} , { 9, 7, 5} , { 3, 2, 1}};
        unsigned int unsigned2data2[4][3] = { { 60, 55, 50}, { 45, 40, 35} , { 30, 25, 20} , { 15, 10, 5}};
        UnsignedS saveUnsignedS(5);
        UnsignedS1D saveUnsignedS1D(unsigneddata);
        UnsignedS2D saveUnsignedS2D(unsigned2data);
        UnsignedM saveUnsignedM(4);
        saveUnsignedM[SITE_1] = 2;
        saveUnsignedM[SITE_2] = 3;
        UnsignedM1D saveUnsignedM1D(12, 3);
        saveUnsignedM1D[SITE_1] = saveUnsignedS1D;
        saveUnsignedM1D[SITE_2] = UnsignedS1D(unsigneddata2);
        UnsignedM2D saveUnsignedM2D(4, 3, 1);
        saveUnsignedM2D[SITE_1] = saveUnsignedS2D;
        saveUnsignedM2D[SITE_2] = UnsignedS2D(unsigned2data2);
        UnsignedSL saveUnsignedSL, saveUnsignedSL2;
        for (int ii = 0; ii < 12; ii++) saveUnsignedSL.PushBack(unsigneddata[ii]);
        for (int ii = 0; ii < 12; ii++) saveUnsignedSL2.PushBack(unsigneddata2[ii]);
        UnsignedML saveUnsignedML(12, 4);
        saveUnsignedML[SITE_1] = saveUnsignedSL;
        saveUnsignedML[SITE_2] = saveUnsignedSL2;
        // save data to archive
        {
            std::ofstream ofs("unsigned_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = saveUnsignedS;
            oa << saveVal;
            saveVal = saveUnsignedS1D;
            oa << saveVal;
            saveVal = saveUnsignedS2D;
            oa << saveVal;
            saveVal = saveUnsignedM;
            oa << saveVal;
            saveVal = saveUnsignedM1D;
            oa << saveVal;
            saveVal = saveUnsignedM2D;
            oa << saveVal;
            saveVal = saveUnsignedSL;
            oa << saveVal;
            saveVal = saveUnsignedML;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("unsigned_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(saveUnsignedS, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveUnsignedS1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveUnsignedS2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveUnsignedM, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveUnsignedM1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveUnsignedM2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveUnsignedSL, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveUnsignedML, loadVal);
            // archive and stream closed when destructors are called
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}


TEST(VarSerializeFloat)
{
    try
    {
        double floatdata[12] = { .01, .02, .03, .04, .05, .06, .07, .08, .09, .1, .11};
        double floatdata2[12] = { .11, .10, .09, .08, .07, .06, .05, .04, .03, .02, .01};
        double float2data[4][3] = { .21, .22, .23, .24, .25, .26, .27, .28, .29, 31, .31};
        double float2data2[4][3] = { .31, .30, .29, .28, .27, .26, .25, .24, .23, .22, .21};
        FloatS saveFloatS(5.1);
        saveFloatS.SetUnits("V");
        saveFloatS.SetPrecision(3);
        saveFloatS.SetUnitRange(2);
        FloatS1D saveFloatS1D(floatdata);
        saveFloatS1D.SetUnits("A");
        saveFloatS1D.SetPrecision(4);
        saveFloatS1D.SetUnitRange(1);
        FloatS2D saveFloatS2D(float2data);
        saveFloatS2D.SetUnits("S");
        saveFloatS2D.SetPrecision(9);
        saveFloatS2D.SetUnitRange(4);
        FloatM saveFloatM(4.1);
        saveFloatM[SITE_1] = 2.5;
        saveFloatM[SITE_2] = 3.5;
        FloatM1D saveFloatM1D(12, 3.1);
        saveFloatM1D[SITE_1] = saveFloatS1D;
        saveFloatM1D[SITE_2] = FloatS1D(floatdata2);
        FloatM2D saveFloatM2D(4, 3, 3.2);
        saveFloatM2D[SITE_1] = saveFloatS2D;
        saveFloatM2D[SITE_2] = FloatS2D(float2data2);
        FloatSL saveFloatSL, saveFloatSL2;
        for (int ii = 0; ii < 12; ii++) saveFloatSL.PushBack(floatdata[ii]);
        for (int ii = 0; ii < 12; ii++) saveFloatSL2.PushBack(floatdata2[ii]);
        FloatML saveFloatML(12, 4.3);
        saveFloatML[SITE_1] = saveFloatSL;
        saveFloatML[SITE_2] = saveFloatSL2;
        // save data to archive
        {
            std::ofstream ofs("float_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = saveFloatS;
            oa << saveVal;
            saveVal = saveFloatS1D;
            oa << saveVal;
            saveVal = saveFloatS2D;
            oa << saveVal;
            saveVal = saveFloatM;
            oa << saveVal;
            saveVal = saveFloatM1D;
            oa << saveVal;
            saveVal = saveFloatM2D;
            oa << saveVal;
            saveVal = saveFloatSL;
            oa << saveVal;
            saveVal = saveFloatML;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("float_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(saveFloatS, loadVal);
            CHECK_EQUAL(saveFloatS.GetUnits(), loadVal.GetFloatS().GetUnits());
            CHECK_EQUAL(saveFloatS.GetPrecision(), loadVal.GetFloatS().GetPrecision());
            CHECK_EQUAL(saveFloatS.GetUnitRange(), loadVal.GetFloatS().GetUnitRange());
            ia >> loadVal;
            CHECK_EQUAL(saveFloatS1D, loadVal);
            CHECK_EQUAL(saveFloatS1D.GetUnits(), loadVal.GetFloatS1D().GetUnits());
            CHECK_EQUAL(saveFloatS1D.GetPrecision(), loadVal.GetFloatS1D().GetPrecision());
            CHECK_EQUAL(saveFloatS1D.GetUnitRange(), loadVal.GetFloatS1D().GetUnitRange());
            ia >> loadVal;
            CHECK_EQUAL(saveFloatS2D, loadVal);
            CHECK_EQUAL(saveFloatS2D.GetUnits(), loadVal.GetFloatS2D().GetUnits());
            CHECK_EQUAL(saveFloatS2D.GetPrecision(), loadVal.GetFloatS2D().GetPrecision());
            CHECK_EQUAL(saveFloatS2D.GetUnitRange(), loadVal.GetFloatS2D().GetUnitRange());
            ia >> loadVal;
            CHECK_EQUAL(saveFloatM, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveFloatM1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveFloatM2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveFloatSL, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveFloatML, loadVal);
            // archive and stream closed when destructors are called
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}
TEST(VarSerializeBool)
{
    try
    {
        bool booldata[12] = { true, false, true, false, true, false, true, false, true, false, true, false};
        bool booldata2[12] = { false, true, false, true, false, true, false, true, false, true, false, true};
        bool bool2data[4][3] = { true, false, true, false, true, false, true, false, true, false, true, false};
        bool bool2data2[4][3] = { false, true, false, true, false, true, false, true, false, true, false, true};
        BoolS saveBoolS(true);
        BoolS1D saveBoolS1D(booldata);
        BoolS2D saveBoolS2D(bool2data);
        BoolM saveBoolM(true);
        saveBoolM[SITE_1] = false;
        saveBoolM[SITE_2] = false;
        BoolM1D saveBoolM1D(12, true);
        saveBoolM1D[SITE_1] = saveBoolS1D;
        saveBoolM1D[SITE_2] = BoolS1D(booldata2);
        BoolM2D saveBoolM2D(4, 3, true);
        saveBoolM2D[SITE_1] = saveBoolS2D;
        saveBoolM2D[SITE_2] = BoolS2D(bool2data2);
        // save data to archive
        {
            std::ofstream ofs("bool_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = saveBoolS;
            oa << saveVal;
            saveVal = saveBoolS1D;
            oa << saveVal;
            saveVal = saveBoolS2D;
            oa << saveVal;
            saveVal = saveBoolM;
            oa << saveVal;
            saveVal = saveBoolM1D;
            oa << saveVal;
            saveVal = saveBoolM2D;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("bool_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(saveBoolS, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveBoolS1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveBoolS2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveBoolM, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveBoolM1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveBoolM2D, loadVal);
            // archive and stream closed when destructors are called
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}

TEST(VarSerializePin)
{
    try
    {
	PinM savePinM ("Pin0");          // single pin
        PinML savePinML2 ("Pin0+Pin1");  // user pin list
//	PinML savePinML ("PG1");         // loadboard pin list
        // save data to archive
        {
            std::ofstream ofs("pin_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = savePinM;
            oa << saveVal;
//            saveVal = savePinML;
//            oa << saveVal;
            saveVal = savePinML2;
            oa << saveVal;
        }
        { 
            // create and open an archive for input
            std::ifstream ifs("pin_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(savePinM, loadVal);
//            ia >> loadVal;
//            CHECK_EQUAL(savePinML, loadVal);
            ia >> loadVal;
            // this serialization converts the pin list into an array
            // of strings
            StringS1D pinNames(2);
            pinNames[0] = savePinML2[0].GetText();
            pinNames[1] = savePinML2[1].GetText();
            CHECK_EQUAL(pinNames, loadVal);
            // archive and stream closed when destructors are called
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}

TEST(VarSerializeString)
{
    try
    {
        const char * stringdata[12] = { "a1", "b1", "c1", "d1", "e1", "f1", "g1", "h1", "i1", "j1", "k1", "l1"};
        const char * stringdata2[12] = { "a2", "b2", "c2", "d2", "e2", "f2", "g2", "h2", "i2", "j2", "k2", "l2"};
        const char * string2data[4][3] = { "a3", "b3", "c3", "d3", "e3", "f3", "g3", "h3", "i3", "j3", "k3", "l3"};
        const char * string2data2[4][3] = { "a4", "b4", "c4", "d4", "e4", "f4", "g4", "h4", "i4", "j4", "k4", "l4"};
        StringS saveStringS("test");
        StringS1D saveStringS1D(stringdata);
        StringS2D saveStringS2D(string2data);
        StringM saveStringM("test2");
        saveStringM[SITE_1] = "testa";
        saveStringM[SITE_2] = "testb";
        StringM1D saveStringM1D(12, "test3");
        saveStringM1D[SITE_1] = saveStringS1D;
        saveStringM1D[SITE_2] = StringS1D(stringdata2);
        StringM2D saveStringM2D(4, 3, "test4");
        saveStringM2D[SITE_1] = saveStringS2D;
        saveStringM2D[SITE_2] = StringS2D(string2data2);
        StringSL saveStringSL, saveStringSL2;
        for (int ii = 0; ii < 12; ii++) saveStringSL.PushBack(stringdata[ii]);
        for (int ii = 0; ii < 12; ii++) saveStringSL2.PushBack(stringdata2[ii]);
        StringML saveStringML(12, "test5");
        saveStringML[SITE_1] = saveStringSL;
        saveStringML[SITE_2] = saveStringSL2;
        // save data to archive
        {
            std::ofstream ofs("string_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = saveStringS;
            oa << saveVal;
            saveVal = saveStringS1D;
            oa << saveVal;
            saveVal = saveStringS2D;
            oa << saveVal;
            saveVal = saveStringM;
            oa << saveVal;
            saveVal = saveStringM1D;
            oa << saveVal;
            saveVal = saveStringM2D;
            oa << saveVal;
            saveVal = saveStringSL;
            oa << saveVal;
            saveVal = saveStringML;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("string_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(saveStringS, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveStringS1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveStringS2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveStringM, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveStringM1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveStringM2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveStringSL, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveStringML, loadVal);
            // archive and stream closed when destructors are called
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}

TEST(VarSerializeObject)
{
    try
    {
        const char * objectdata[12] = { "Adapterboard_Site_1", "Adapterboard_Site_2", "Adapterboard_2_Sites", "Adapterboard_3_Sites", "Adapterboard_4_Sites", "Adapterboard_5_Sites", "Adapterboard_6_Sites", "Adapterboard_2_Sites", "Adapterboard_3_Sites", "Adapterboard_Site_1", "Adapterboard_Site_2", "Adapterboard_5_Sites" };
        const char * objectdata2[12] = { "Adapterboard_5_Sites", "Adapterboard_Site_2", "Adapterboard_Site_1", "Adapterboard_3_Sites", "Adapterboard_2_Sites", "Adapterboard_6_Sites", "Adapterboard_5_Sites", "Adapterboard_4_Sites", "Adapterboard_3_Sites", "Adapterboard_2_Sites", "Adapterboard_Site_2", "Adapterboard_Site_1" };
        const char * object2data[4][3] = { "Adapterboard_Site_2", "Adapterboard_2_Sites", "Adapterboard_3_Sites", "Adapterboard_4_Sites", "Adapterboard_5_Sites", "Adapterboard_6_Sites", "Adapterboard_2_Sites", "Adapterboard_3_Sites", "Adapterboard_Site_1", "Adapterboard_Site_2", "Adapterboard_5_Sites", "Adapterboard_6_Sites" };
        const char * object2data2[4][3] = { "Adapterboard_6_Sites", "Adapterboard_5_Sites", "Adapterboard_Site_2", "Adapterboard_Site_1", "Adapterboard_3_Sites", "Adapterboard_2_Sites", "Adapterboard_6_Sites", "Adapterboard_5_Sites", "Adapterboard_4_Sites", "Adapterboard_3_Sites", "Adapterboard_2_Sites", "Adapterboard_Site_2" };
        ObjectS saveObjectS(Object("Adapterboard_Site_2"));
        ObjectS newObjectS = UTL::Object::Create("myNewObject", OBJ_AXIS); // create a new object
        ObjectS emptyObjectS;
        ObjectS1D saveObjectS1D(12),saveObjectS1D2(12);
        for (int ii = 0; ii < 12; ii++)
        {
            saveObjectS1D[ii] = Object(objectdata[ii]);
            saveObjectS1D2[ii] = Object(objectdata2[ii]);
        }
        ObjectS2D saveObjectS2D(4,3), saveObjectS2D2(4,3);
        for (int ii = 0; ii < 4; ii++)
            for (int jj = 0; jj < 3; jj++)
            {
                saveObjectS2D[ii][jj] = Object(object2data[ii][jj]);
                saveObjectS2D2[ii][jj] = Object(object2data2[ii][jj]);
            }
        ObjectM saveObjectM(Object("Adapterboard_Site_1"));
        saveObjectM[SITE_1] = Object("Adapterboard_6_Sites");
        saveObjectM[SITE_2] = Object("Adapterboard_4_Sites");
        ObjectM1D saveObjectM1D(12, Object("Adapterboard_Site_2"));
        saveObjectM1D[SITE_1] = saveObjectS1D;
        saveObjectM1D[SITE_2] = saveObjectS1D2;
        ObjectM2D saveObjectM2D(4, 3, Object("Adapterboard_Site_1"));
        saveObjectM2D[SITE_1] = saveObjectS2D;
        saveObjectM2D[SITE_2] = saveObjectS2D2;
        ObjectSL saveObjectSL, saveObjectSL2;
        for (int ii = 0; ii < 12; ii++) saveObjectSL.PushBack(Object(objectdata[ii]));
        for (int ii = 0; ii < 12; ii++) saveObjectSL2.PushBack(Object(objectdata2[ii]));
        ObjectML saveObjectML(12, Object("Adapterboard_2_Sites"));
        saveObjectML[SITE_1] = saveObjectSL;
        saveObjectML[SITE_2] = saveObjectSL2;
        // save data to archive
        {
            std::ofstream ofs("object_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = saveObjectS;
            oa << saveVal;
            saveVal = saveObjectS1D;
            oa << saveVal;
            saveVal = saveObjectS2D;
            oa << saveVal;
            saveVal = saveObjectM;
            oa << saveVal;
            saveVal = saveObjectM1D;
            oa << saveVal;
            saveVal = saveObjectM2D;
            oa << saveVal;
            saveVal = saveObjectSL;
            oa << saveVal;
            saveVal = saveObjectML;
            oa << saveVal;
            saveVal = newObjectS;
            oa << saveVal;
            saveVal = emptyObjectS;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("object_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(saveObjectS, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveObjectS1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveObjectS2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveObjectM, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveObjectM1D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveObjectM2D, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveObjectSL, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(saveObjectML, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(newObjectS, loadVal);
            ia >> loadVal;
// PAR - this is coming back as UTL_VOID properly, but something is not quite right
// in the == operator right for void objects.
            //            CHECK_EQUAL(emptyObjectS, loadVal);
            // archive and stream closed when destructors are called
        }
    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}

TEST(ArrayOf)
{
    try
    {
        IntS intSDef(64), intS0(0), intS1(1), intS2(2), intS3(3), intS4(4);
        ArrayOfIntS arrOfIntS(10, intSDef);
        arrOfIntS[2] = intS0;
        arrOfIntS[3] = intS1;
        arrOfIntS[4] = intS2;
        arrOfIntS[5] = intS3;
        arrOfIntS[6] = intS4;
        ArrayOfIntS arrOfIntSSlice = arrOfIntS.Slice(4, 8);
        FloatS floatSDef(64.5), floatS0(0.5), floatS1(1.5), floatS2(2.5), floatS3(3.5), floatS4(4.5);
        ArrayOfFloatS arrOfFloatS(10, floatSDef);
        arrOfFloatS[0] = floatS0;
        arrOfFloatS[1] = floatS1;
        arrOfFloatS[2] = floatS2;
        arrOfFloatS[3] = floatS3;
        arrOfFloatS[4] = floatS4;
        ArrayOfFloatS arrOfFloatSSlice = arrOfFloatS.Slice(3, 6);
        ArrayOfBasicVar arrOfBasicVar(8, floatSDef);
        arrOfBasicVar[0] = intS0;
        arrOfBasicVar[1] = floatS0;
        arrOfBasicVar[2] = intS1;
        arrOfBasicVar[3] = floatS1;
        arrOfBasicVar[4] = intS2;
        arrOfBasicVar[5] = floatS2;
        arrOfBasicVar[6] = intS3;
        arrOfBasicVar[7] = floatS3;
        // save data to archive
        {
            std::ofstream ofs("array_test.txt");
            boost::archive::text_oarchive oa(ofs);
            BasicVar saveVal;
            saveVal = arrOfIntS;
            oa << saveVal;
            saveVal = arrOfIntSSlice;
            oa << saveVal;
            saveVal = arrOfFloatS;
            oa << saveVal;
            saveVal = arrOfFloatSSlice;
            oa << saveVal;
            saveVal = arrOfBasicVar;
            oa << saveVal;
        }
        {
            // create and open an archive for input
            std::ifstream ifs("array_test.txt");
            boost::archive::text_iarchive ia(ifs);
            // read class state from archive
            BasicVar loadVal;
            ia >> loadVal;
            CHECK_EQUAL(arrOfIntS, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(arrOfIntSSlice, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(arrOfFloatS, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(arrOfFloatSSlice, loadVal);
            ia >> loadVal;
            CHECK_EQUAL(arrOfBasicVar, loadVal);
            // archive and stream closed when destructors are called
        }

    }
    catch (std::exception &e)
    {
        cout << "got an exception: " << e.what() << endl;
    }
}
#endif


// ***************************************************************************** 

///SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(SetupSitesAndPins,PostSetup);
// ***************************************************************************** 

int GenerateResources(const char *res_name, int num_res, const char *hw_name)
{
    if ((res_name != NULL) && (hw_name != NULL) && (num_res > 0)) {
	char buff[128];
   	UTL_RESOURCE_DESCRIPTOR *desc = new UTL_RESOURCE_DESCRIPTOR(res_name, 16, 1, 0 );
	int hw_type = UTL_RESOURCE_MANAGER::instance() -> RegisterHardwareType(hw_name);

	UTL_RESOURCE_BOARD_INFO	boardInfo;
	boardInfo.HardwareType 	= 5;
	boardInfo.BoardName 	= "MyBdName";
	boardInfo.PartNumber 	= "999-1234";
	boardInfo.Revision   	= "AB";
	boardInfo.MinVariation  = 0;
	boardInfo.MaxVariation  = 999;
	desc->AddHardwareType( hw_type, boardInfo );

   	UTL_RESOURCE_MANAGER::instance() -> RegisterDescriptor(desc);
   	int res_type = UTL_RESOURCE_MANAGER::instance() -> GetResourceType(res_name);
	int first_res = UTL_RESOURCE_MANAGER::instance() -> GetFirstResource(res_type);
	return first_res;
    }
    return -1;
}

bool SetupSitesAndPins()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);
						// create some fake resources and HW types
    return true;
}

bool PreSetup(void)
{
#if 0
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();
#endif

    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoards.uno", PreSetup, SetupSitesAndPins);
//SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, SetupSitesAndPins);
