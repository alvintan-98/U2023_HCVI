#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"

namespace {

    //--------------------------------------------------------------------------
    // Global Test Constants
    //--------------------------------------------------------------------------

    const PinM GXPin_0_64("GXPin_0_64");
    const PinM GXPin_1_65("GXPin_1_65");

    const PinM SysTrigOutPin_1_2("SysTrigOutPin_1_2");
    const PinM SysTrigOutPin_3_4("SysTrigOutPin_3_4");

    const PinM SysTrigInPin_1_2("SysTrigInPin_1_2");
    const PinM SysTrigInPin_3_4("SysTrigInPin_3_4");

    const PinML SysTrigInPins("SysTrigInPins");

    BoolM1D simTrue (1, true);
    BoolM1D simFalse(1, false);

    //--------------------------------------------------------------------------
    // Global Test Variables
    //--------------------------------------------------------------------------
    bool isOnTester(true);
    bool doDisplayEventsAfterSeqWait(false);

    //--------------------------------------------------------------------------
    // Global Test Methods
    //--------------------------------------------------------------------------

    //----------------------------------------------------------------------------
    bool GetBoolVariable(const char* name)
    {
        BoolM result(false);
        OpVar OpVar = OpVar::Find(name);
        if (OpVar.Valid()) {
            result = OpVar.GetContent().GetBoolValue();
        }
        return result[ActiveSites.Begin().GetValue()];
    }


    //--------------------------------------------------------------------------
    bool isSim() {
        static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
        return isSim;
    }

    //--------------------------------------------------------------------------
    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t end = colons - begin;
        return prettyFunction.substr(begin, end);
    }

    //--------------------------------------------------------------------------
    void BreakPointAfterTest(const std::string &testName, StringS msg, bool failed=false)
    {
        if ((RunTime.BreakpointActive("OnFail") && failed) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            StringS commentStr = StringS(testName.c_str()) + StringS(" ") + msg + StringS(" - BreakPointAfterTest");
            RunTime.Breakpoint(eventStr, commentStr);
        }
    }
    //----------------------------------------------------------------------------
    class KillCout
    {
    public:
        KillCout() { std::cout.setstate(std::ios_base::badbit); }
        ~KillCout() { std::cout.clear(); }
    };

    //----------------------------------------------------------------------------
    void ClearEvents()
    {
        KillCout kc;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }

    //--------------------------------------------------------------------------
    void DisplayEvents(const std::string &msg)
    {
        std::cout << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }

    //--------------------------------------------------------------------------
    class TestMsg 
    {
    private:
        const std::string _test;
        bool _skip;

    public:
        TestMsg(const std::string &test, bool allowSkip=true) : _test(test), _skip(false) {
            std::ostringstream opVarStr;
            opVarStr << "Enable" << _test;
            if(allowSkip)
                _skip = !GetBoolVariable(opVarStr.str().c_str());

            std::cout << "-----------------------------" << std::endl;
            std::cout << (_skip ? "Skipping" : "Entering") << " TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            if(_skip) {
                std::cout << std::endl;
                std::cout << std::endl;
            }
            else {
                std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
                std::cout << "-----------------------------" << std::endl;
            }
        }

        bool Skip() { 
            return _skip; 
        }
    };
}

//------------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    UT_LoadBoardInfo(); // print installed load board
}

//------------------------------------------------------------------------------
// Test initialization
//------------------------------------------------------------------------------

TEST(Init)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName, false); // false -> Never skip this test

    isOnTester = evc_RunTime::ConnectedToTester();
    doDisplayEventsAfterSeqWait = GetBoolVariable("EnableDisplayEventsAfterSeqWait");

    CHECK(GXPin_0_64.Valid());
    CHECK(GXPin_1_65.Valid());

    CHECK(SysTrigOutPin_1_2.Valid());
    CHECK(SysTrigOutPin_3_4.Valid());

    CHECK(SysTrigInPin_1_2.Valid());
    CHECK(SysTrigInPin_3_4.Valid());
}

//------------------------------------------------------------------------------
// Test SYS.GenerateTrigger
//------------------------------------------------------------------------------

TEST(SeqGenerateTrigger)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    //--------------------------------------------------------------------------
    // Setup
    //--------------------------------------------------------------------------
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    SYS.ConnectSyncRef(SysTrigOutPin_1_2, "SyncRow_1_2");
    SYS.ConnectSyncRef(SysTrigOutPin_3_4, "SyncRow_3_4");
    SYS.ConnectSyncRef(SysTrigInPin_1_2, "SyncRow_1_2");
    SYS.ConnectSyncRef(SysTrigInPin_3_4, "SyncRow_3_4");

    SEQ.SetTimeout(0.5);
    ClearEvents();

    StringS seqName;
    BoolS timedOut;

    //--------------------------------------------------------------------------
    // Record SetDriveMode first
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeFirst1Gen";

    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXPin_0_64, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin_1_2); // SyncB
    SEQ.EndRecording();

    SYS.ClearTrigger(SysTrigInPins);
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_1_2, simFalse));
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_3_4, simFalse));

    SEQ.Start(seqName);
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ")"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ")"), timedOut);
    SEQ.Stop();

    CHECK_EQUAL(true,  SYS.ReadTriggerState(SysTrigInPin_1_2, simTrue));
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_3_4, simFalse));

    //--------------------------------------------------------------------------
    // Record SetDriveMode second to exercise cache/retrieve
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeSecond1Gen";

    SEQ.BeginRecording(seqName);
    SYS.GenerateTrigger(SysTrigOutPin_3_4); // cache and then use SyncB
    DIGITAL.SetDriveMode (GXPin_0_64, DIGITAL_DRV_MODE_PATTERN);
    SEQ.EndRecording();

    SYS.ClearTrigger(SysTrigInPins);
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_1_2, simFalse));
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_3_4, simFalse));

    SEQ.Start(seqName);
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ")"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ")"), timedOut);
    SEQ.Stop();

    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_1_2, simFalse));
    CHECK_EQUAL(true,  SYS.ReadTriggerState(SysTrigInPin_3_4, simTrue));

    //--------------------------------------------------------------------------
    // Test multiple gens
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeGenerateTrigger3Gens";

    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXPin_0_64, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin_1_2); // SyncB
    SYS.GenerateTrigger(SysTrigOutPin_3_4); // SyncC
    SEQ.EndRecording();

    SYS.ClearTrigger(SysTrigInPins);
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_1_2, simFalse));
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_3_4, simFalse));

    SEQ.Start(seqName);
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ")"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ")"), timedOut);
    SEQ.Stop();

    CHECK_EQUAL(true, SYS.ReadTriggerState(SysTrigInPin_1_2, simTrue));
    CHECK_EQUAL(true, SYS.ReadTriggerState(SysTrigInPin_3_4, simTrue));

    SYS.DisconnectSyncRef(SysTrigOutPin_1_2);
    SYS.DisconnectSyncRef(SysTrigOutPin_3_4);
    SYS.DisconnectSyncRef(SysTrigInPin_1_2);
    SYS.DisconnectSyncRef(SysTrigInPin_3_4);
}

//------------------------------------------------------------------------------
// Test SEQ.WaitForTrigger
//------------------------------------------------------------------------------

TEST(SeqWaitForTrigger)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    //--------------------------------------------------------------------------
    // Setup
    //--------------------------------------------------------------------------
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    SYS.ConnectSyncRef(SysTrigOutPin_1_2, "SyncRow_1_2");
    SYS.ConnectSyncRef(SysTrigOutPin_3_4, "SyncRow_3_4");

    SEQ.SetTimeout(0.5);
    ClearEvents();

    StringS seqName;
    BoolS timedOut;
    BoolS expTimeOut;

    //--------------------------------------------------------------------------
    // Record SetDriveMode first
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeFirst1Wait";

    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXPin_0_64, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin_1_2); // SyncB
    SEQ.EndRecording();

    SYS.ClearTrigger(SysTrigInPins);
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_1_2, simFalse));
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_3_4, simFalse));

    // Should timeout 
    SEQ.Start(seqName);
    TIME.Wait(0.01); // SPR170119
    SYS.GenerateTrigger(SysTrigOutPin_3_4); // not our triggers
    timedOut = SEQ.Wait();
    expTimeOut = isSim() ? false : true;
    CHECK(timedOut == expTimeOut); 
    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ") without trigger"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ") without trigger"), (timedOut != expTimeOut));
    SEQ.Stop();

    SYS.ClearTrigger(SysTrigInPins);
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_1_2, simFalse));
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_3_4, simFalse));

    // Should not timeout
    SEQ.Start(seqName);
    TIME.Wait(0.01); // SPR170119
    SYS.GenerateTrigger(SysTrigOutPin_1_2);
    timedOut = SEQ.Wait();
    expTimeOut = false;
    CHECK(timedOut == expTimeOut); 
    if(timedOut != expTimeOut)
        UTL_DataSeqManager::getInstance().display();

    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ") without trigger"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ") without trigger"), (timedOut != expTimeOut));
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // Record SetDriveMode second to exercise cache/retrieve
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModSecond1Wait";

    SEQ.BeginRecording(seqName);
    SEQ.WaitForTrigger(SysTrigInPin_3_4); // cache and then use SyncB
    DIGITAL.SetDriveMode (GXPin_0_64, DIGITAL_DRV_MODE_PATTERN);
    SEQ.EndRecording();

    SYS.ClearTrigger(SysTrigInPins);
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_1_2, simFalse));
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_3_4, simFalse));

    // Should timeout on hardware 
    SEQ.Start(seqName);
    TIME.Wait(0.01); // SPR170119
    SYS.GenerateTrigger(SysTrigOutPin_1_2); // not our triggers
    timedOut = SEQ.Wait();
    expTimeOut = isSim() ? false : true;
    CHECK(timedOut == expTimeOut); 
    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ") without trigger"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ") without trigger"), (timedOut != expTimeOut));
    SEQ.Stop();

    // Should not timeout
    SEQ.Start(seqName);
    TIME.Wait(0.01); // SPR170119
    SYS.GenerateTrigger(SysTrigOutPin_3_4);
    timedOut = SEQ.Wait();
    expTimeOut = false;
    CHECK(timedOut == expTimeOut); 
    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ") without trigger"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ") without trigger"), (timedOut != expTimeOut));
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // Test multiple waits
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeWaitForTrigger3Waits";

    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXPin_0_64, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin_1_2); // SyncB
    SEQ.WaitForTrigger(SysTrigInPin_3_4); // SyncC
    SEQ.EndRecording();

    SYS.ClearTrigger(SysTrigInPins);
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_1_2, simFalse));
    CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigInPin_3_4, simFalse));

    // Should timeout on hardware
    SEQ.Start(seqName);
    timedOut = SEQ.Wait();
    expTimeOut = isSim() ? false : true;
    CHECK(timedOut == expTimeOut); 
    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ") without trigger"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ") without trigger"), (timedOut != expTimeOut));
    SEQ.Stop();

    // Should not timeout
    SEQ.Start(seqName);
    TIME.Wait(0.01); // SPR170119
    SYS.GenerateTrigger(SysTrigOutPin_1_2);
    SYS.GenerateTrigger(SysTrigOutPin_3_4);
    timedOut = SEQ.Wait();
    expTimeOut = false;
    CHECK(timedOut == expTimeOut); 
    if(doDisplayEventsAfterSeqWait)
        DisplayEvents(std::string("After SEQ.Start(" + seqName + ") without trigger"));
    BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqName + ") without trigger"), (timedOut != expTimeOut));
    SEQ.Stop();

    SYS.DisconnectSyncRef(SysTrigOutPin_1_2);
    SYS.DisconnectSyncRef(SysTrigOutPin_3_4);
}
