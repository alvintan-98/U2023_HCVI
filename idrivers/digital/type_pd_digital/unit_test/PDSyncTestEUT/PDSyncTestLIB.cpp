////////////////////////////////////////////////////////////////////////////////
//
// Description:
//      EUT for testing PD instrument SyncRef operations in DiamondX.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <unit_test/LtxUtso.h>

using namespace UTL;

////////////////////////////////////////////////////////////////////////////////
#define ENABLE_PDTestSyncTypeNoConnect (1)  // EUT OK
#define ENABLE_PDTestSyncTypePin       (1)  // EUT OK
#define ENABLE_PDTestSyncTypePattern   (1)  // EUT OK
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
TEST(PDTestSyncInit)
{
    PrintEntryExitMessage();
}

////////////////////////////////////////////////////////////////////////////////
// SyncType:NoConnect not supported
#if ENABLE_PDTestSyncTypeNoConnect
TEST(PDTestSyncTypeNoConnect)
{
    PrintEntryExitMessage();
 
    UnitTestSetupObjects setupObjects("SyncTableNoConnect");
    CHECK(setupObjects.Valid());

    // Expect "Invalid SyncType" error
    DIGITAL.ConnectSyncRefTrigger("SyncRowNoConnect", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE); // -ve

    // Expect "Invalid SyncRef" error
    DIGITAL.DisconnectSyncRef("SyncRowNoConnect"); // -ve
}
#endif // ENABLE_PDTestSyncTypeNoConnect

////////////////////////////////////////////////////////////////////////////////
// Check successful SyncTable sync line allocation
#if ENABLE_PDTestSyncTypePin
TEST(PDTestSyncTypePin)
{
    PrintEntryExitMessage();

    UnitTestSetupObjects setupObjects("TestGroupSyncPin", "SyncTablePin");
    CHECK(setupObjects.Valid());

    // should be silently ignored because no connections have been made
    DIGITAL.DisconnectSyncRefs();

    DIGITAL.ConnectSyncRefTrigger("Sync1", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    // should be silently ignored because it's making the same connection as above
    DIGITAL.ConnectSyncRefTrigger("Sync1", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    // should report an error because it tries to use a different pin on the same instrument
    // without first disconnecting the first SyncRef.  It should not make a connection.
    DIGITAL.ConnectSyncRefTrigger("Sync2", "P001", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE); // -ve

    DIGITAL.DisconnectSyncRef("Sync1");
    // A second disconnect request should be silently ignored
    DIGITAL.DisconnectSyncRef("Sync1");

    // should be OK after disconnect of Sync1 (P000)
    DIGITAL.ConnectSyncRefTrigger("Sync2", "P001", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
    // should be allowed because it uses the same source pin for more destination pins
    DIGITAL.ConnectSyncRefTrigger("Sync3", "P001", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
    
    // should report an error because only TriggerMode of DIGITAL_TRIGGER_PULSE is supported
    DIGITAL.ConnectSyncRefTrigger("Sync3", "P001", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_EDGE); // -ve
    DIGITAL.ConnectSyncRefTrigger("Sync3", "P001", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_LATCH); // -ve

    // check GetSycRefPinInfo()
    DigitalSyncRefInfoStruct syncInfo = DIGITAL.GetSyncRefPinInfo("Sync2");

    CHECK(syncInfo.ClockPin == UTL_VOID);
    CHECK(syncInfo.ClockCmpPath == DIGITAL_CMP_VOH);
    CHECK(syncInfo.ClockEdgeType == EDGE_RISING);
    CHECK(syncInfo.TriggerPin == "P001");
    CHECK(syncInfo.TriggerMode == DIGITAL_TRIGGER_PULSE);
    CHECK(syncInfo.TriggerCmpPath == DIGITAL_CMP_VOH);
    CHECK(syncInfo.ClockEdgeType == EDGE_RISING);

    DIGITAL.DisconnectSyncRefs();
    // A second disconnect request should be silently ignored
    DIGITAL.DisconnectSyncRefs();
}
#endif // ENABLE_PDTestSyncTypePin

////////////////////////////////////////////////////////////////////////////////
#if ENABLE_PDTestSyncTypePattern
TEST(PDTestSyncTypePattern)
{
    PrintEntryExitMessage();

    UnitTestSetupObjects setupObjects("TestGroupSyncPattern","PatternSetupNegConnect", "SyncTablePattern" );
    CHECK(setupObjects.Valid());
    
    StringS const BurstName1("PatternBurstNegConnect1");
    StringS const BurstName2("PatternBurstNegConnect2");
    StringS const PatternName1("PatternNegConnect1");
    StringS const PatternName2("PatternNegConnect2");

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // should report an error because it tries to connect SyncRefs with a different burst without disconnecting the previous burst
    DIGITAL.ConnectSyncRefs(BurstName2); // -ve

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Execute burst with SyncRefs connected to burst.
    DIGITAL.TestPattern(BurstName1, false, TM_PASS);

    // should report an error because it tries to execute a burst with SyncRefs still connected to previous burst.
    DIGITAL.TestPattern(BurstName2, false, TM_FAIL); // -ve
    DIGITAL.StartPattern(BurstName2); // -ve
    DIGITAL.ExecutePattern(BurstName2); // -ve

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Should be OK after disconnect
    DIGITAL.TestPattern(BurstName2, false, TM_PASS);
    DIGITAL.StartPattern(BurstName2);
    DIGITAL.ExecutePattern(BurstName2);

    // Connect SyncRefs with pattern
    DIGITAL.ConnectSyncRefs(PatternName1);

    // should report an error because it tries to connect SyncRefs with a different pattern without disconnecting the previous pattern
    DIGITAL.ConnectSyncRefs(PatternName2); // -ve

    // check GetSynRefs()
    StringS1D syncRefs = DIGITAL.GetSyncRefs(PatternName1);
    StringS1D expSyncRefs(2);
    expSyncRefs[0] = "SyncRowNegConnect1";
    expSyncRefs[1] = "SyncRowNegConnect2";
    CHECK (expSyncRefs == syncRefs);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Connect SyncRefs with pattern
    DIGITAL.ConnectSyncRefs(PatternName1);

    // Execute pattern with connected pattern. expect pass
    DIGITAL.TestPattern(PatternName1, false, TM_PASS);

    // should report an error because it tries to execute a pattern with SyncRefs still connected to previous pattern.
    DIGITAL.TestPattern(PatternName2, false, TM_FAIL); // -ve
    DIGITAL.StartPattern(PatternName2); // -ve
    DIGITAL.ExecutePattern(PatternName2); // -ve

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Should be OK after disconnect
    DIGITAL.TestPattern(PatternName2, false, TM_PASS);
    DIGITAL.StartPattern(PatternName2);
    DIGITAL.ExecutePattern(PatternName2);
}
#endif // ENABLE_PDTestSyncTypePattern 