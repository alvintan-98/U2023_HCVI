////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009-2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Description:
//      Hardware unit test for testing DiamondX SyncRef operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <stdio.h>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <unit_test/LtxUtso.h>

using namespace UTL;

#undef PinML

////////////////////////////////////////////////////////////////////////////////
#define CHECK_FALSE(x) CHECK(!(x))
#define CHECK_NOEQUAL(x,y) CHECK(!((x)==(y)))

////////////////////////////////////////////////////////////////////////////////
#define ENABLE_EUT                     (1)

#define ENABLE_GXTestSync              (1)  // EUT OK
#define ENABLE_GXTestSyncNegative      (1)  // EUT OK
#define ENABLE_GXTestSyncNegConnect    (1)  // EUT OK  Contains Redundant lines
#define ENABLE_GXTestSyncIllegalCalls  (1)  // EUT OK

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
/*
setenv GX_SYNC_DEBUG    # ALL
*/

enum
{
    PRINT_ENTRY_OBJECTS = 0x00000008,
    ALL = 0xFF,
};

// debug
static uint32_t debugFlags = 0;

bool debugFlagSet(uint32_t flags = 0)
{
    return debugFlags & flags;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos)
        return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

//------------------------------------------------------------------------------
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "

////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string functionName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mFunctionName = functionName;
        cout <<"================================================================"<< std::endl;
        cout <<mFileName << ":" << mLineNo << " begin " << mFunctionName << std::endl;
    }

    ~EntryExitMessage() {
        cout <<mFileName << ":" << mLineNo << " end   " << mFunctionName << std::endl;
    }
private:
    string mFileName;
    uint32_t mLineNo;
    string mFunctionName;
};

#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
bool IsSim()
{
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
}

////////////////////////////////////////////////////////////////////////////////
bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
TEST(GXTestSyncInit)
{
}

////////////////////////////////////////////////////////////////////////////////
// Check successful SyncTable sync line allocation
#if ENABLE_GXTestSync
TEST(GXTestSync)
{
    PrintEntryExitMessage();

    ////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroupSync1", "SyncTable1");
    CHECK(setupObjects.Valid());

    ////////////////////////////////////////////////////////////////////////////
    // this call should be silently ignored because no connections have been made
    DIGITAL.DisconnectSyncRefs();


    DIGITAL.ConnectSyncRefTrigger("Sync1", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    ////////////////////////////////////////////////////////////////////////////
    // this call should be silently ignored because it's making the same connection as above
    DIGITAL.ConnectSyncRefTrigger("Sync1", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    ////////////////////////////////////////////////////////////////////////////
    // this call should report an error because it tries to use a different pin on the same instrument
    // without first disconnecting the first SyncRef.  It should not make a connection.
    DIGITAL.ConnectSyncRefTrigger("Sync2", "P001", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);


    ////////////////////////////////////////////////////////////////////////////
    // A second disconnect request should be silently ignored.fs
    DIGITAL.DisconnectSyncRef("Sync1");
    DIGITAL.DisconnectSyncRef("Sync1");

    ////////////////////////////////////////////////////////////////////////////
    // this call should be allowed because it uses the same source pin to drive more destination pins
    DIGITAL.ConnectSyncRefTrigger("Sync2", "P001", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectSyncRefTrigger("Sync3", "P001", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);


    ////////////////////////////////////////////////////////////////////////////
    // A second disconnect request should be silently ignored.fs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs();



}
#endif

//------------------------------------------------------------------------------
#if ENABLE_GXTestSyncNegative
TEST(GXTestSyncNegative)
{
    PrintEntryExitMessage();

    UnitTestSetupObjects setupObjects("SyncTableNoConnect");
    CHECK(setupObjects.Valid());

    // Expect "Invalid SyncRef or Pin" error
    DIGITAL.ConnectSyncRefTrigger("SyncRowNoConnect", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    // Expect "No digital pin connections" error
    DigitalSyncRefInfoStruct syncInfo = DIGITAL.GetSyncRefPinInfo("SyncRowNoConnect");
    // OK to disconnect
    DIGITAL.DisconnectSyncRef("SyncRowNoConnect");


}
#endif

//------------------------------------------------------------------------------
#if ENABLE_GXTestSyncNegConnect
TEST(GXTestSyncNegConnect)
{

    PrintEntryExitMessage();

    ////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroupSyncNegConnect","PatternSetupNegConnect", "SyncTableNegConnect" );
    CHECK(setupObjects.Valid());

    ////////////////////////////////////////////////////////////////////////////
    StringS const BurstName1("PatternBurstNegConnect1");
    StringS const BurstName2("PatternBurstNegConnect2");
    StringS const PatternName1("PatternNegConnect1");
    StringS const PatternName2("PatternNegConnect2");

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Connect SyncRefs with a different burst without a disconnect. expect error.
    DIGITAL.ConnectSyncRefs(BurstName2);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Execute pattern with connected burst. expect pass
    DIGITAL.TestPattern(BurstName1, false, TM_PASS);

    // Use incorrect burst. expect error
    DIGITAL.TestPattern(BurstName2, false, TM_FAIL);
    DIGITAL.StartPattern(BurstName2);
    DIGITAL.ExecutePattern(BurstName2);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Should be OK after disconnect
    DIGITAL.TestPattern(BurstName2, false, TM_PASS);
    DIGITAL.StartPattern(BurstName2);
    DIGITAL.ExecutePattern(BurstName2);

    // Connect SyncRefs with pattern
    DIGITAL.ConnectSyncRefs(PatternName1);

    // Connect SyncRefs with a different pattern without a disconnect. expect error.
    DIGITAL.ConnectSyncRefs(PatternName2);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Connect SyncRefs with pattern
    DIGITAL.ConnectSyncRefs(PatternName1);

    // Execute pattern with connected pattern. expect pass
    DIGITAL.TestPattern(PatternName1, false, TM_PASS);

    // Use incorrect pattern. expect error
    DIGITAL.TestPattern(PatternName2, false, TM_FAIL);
    DIGITAL.StartPattern(PatternName2);
    DIGITAL.ExecutePattern(PatternName2);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Should be OK after disconnect
    DIGITAL.TestPattern(PatternName2, false, TM_PASS);
    DIGITAL.StartPattern(PatternName2);
    DIGITAL.ExecutePattern(PatternName2);



}
#endif

//------------------------------------------------------------------------------
#if ENABLE_GXTestSyncIllegalCalls
TEST(GXTestSyncIllegalCalls)
{
    PrintEntryExitMessage();

    ////////////////////////////////////////////////////////////////////////////
    // GX unsupported APIs

    UnitTestSetupObjects setupObjects("SyncTablePin");
    CHECK(setupObjects.Valid());

    StringS const sync1("SyncRowPin1");

    ////////////////////////////////////////////////////////////////////////////
    // Expect "Only a CmpPath of DIGITAL_CMP_VOH is allowed on ConnectSyncRefTrigger()."
    DIGITAL.ConnectSyncRefTrigger(sync1, "P000", DIGITAL_CMP_VOL, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);

    ////////////////////////////////////////////////////////////////////////////
    // Expect "Only a TriggerMode of DIGITAL_TRIGGER_PULSE is allowed on ConnectSyncRefTrigger()."
    DIGITAL.ConnectSyncRefTrigger(sync1, "P000", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_EDGE);
    DIGITAL.ConnectSyncRefTrigger(sync1, "P000", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_LATCH);

 
}
#endif
