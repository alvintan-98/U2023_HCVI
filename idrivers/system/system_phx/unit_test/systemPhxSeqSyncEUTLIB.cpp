#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>

namespace {

    //--------------------------------------------------------------------------
    // Global Test Constants
    //--------------------------------------------------------------------------

    const PinM GXSlot4Pin0("GXSlot4Pin0");
    const PinM GXSlot4Pin1("GXSlot4Pin1");
    const PinM GXSlot4Pin2("GXSlot4Pin2");

    const PinM GXSlot5Pin0("GXSlot5Pin0");
    const PinM GXSlot5Pin1("GXSlot5Pin1");
    const PinM GXSlot5Pin2("GXSlot5Pin2");

    const PinM GXSlot6Pin0("GXSlot6Pin0");
    const PinM GXSlot6Pin1("GXSlot6Pin1");
    const PinM GXSlot6Pin2("GXSlot6Pin2");
    const PinM GXSlot6Pin3("GXSlot6Pin3");

    const PinM SysTrigOutPin1("SysTrigOutPin1");
    const PinM SysTrigOutPin2("SysTrigOutPin2");
    const PinM SysTrigOutPin3("SysTrigOutPin3");
    const PinM SysTrigOutPin4("SysTrigOutPin4");
    const PinM SysTrigOutPin5("SysTrigOutPin5");
    const PinM SysTrigOutPin6("SysTrigOutPin6");
    const PinM SysTrigOutPin7("SysTrigOutPin7");
    const PinM SysTrigOutPin8("SysTrigOutPin8");
    const PinM SysTrigOutPin9("SysTrigOutPin9");
    const PinM SysTrigOutPin10("SysTrigOutPin10");

    const PinM SysTrigInPin1("SysTrigInPin1");
    const PinM SysTrigInPin2("SysTrigInPin2");
    const PinM SysTrigInPin3("SysTrigInPin3");
    const PinM SysTrigInPin4("SysTrigInPin4");
    const PinM SysTrigInPin5("SysTrigInPin5");
    const PinM SysTrigInPin6("SysTrigInPin6");
    const PinM SysTrigInPin7("SysTrigInPin7");
    const PinM SysTrigInPin8("SysTrigInPin8");
    const PinM SysTrigInPin9("SysTrigInPin9");
    const PinM SysTrigInPin10("SysTrigInPin10");

    //--------------------------------------------------------------------------
    // Global Test Methods
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    bool PrepSyncTable(const char *Name) {
        bool ret = false;
        BaseSymbol *symb = TR_FindSymbol(Name);
        if (symb)
            ret = ((EVO_SyncReference *) symb)->Execute();
        return ret;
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
    class TestMsg 
    {
    private:
        const std::string _test;

    public:
        TestMsg(const std::string &test) : _test(test) 
        {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() 
        {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };
}

//------------------------------------------------------------------------------
// Test initialization
//------------------------------------------------------------------------------

TEST(Init)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    CHECK(GXSlot4Pin0.Valid());
    CHECK(GXSlot4Pin1.Valid());
    CHECK(GXSlot4Pin2.Valid());
    CHECK(GXSlot5Pin0.Valid());
    CHECK(GXSlot5Pin1.Valid());
    CHECK(GXSlot5Pin2.Valid());
    CHECK(GXSlot6Pin0.Valid());
    CHECK(GXSlot6Pin1.Valid());
    CHECK(GXSlot6Pin2.Valid());
    CHECK(GXSlot6Pin3.Valid());

    CHECK(SysTrigOutPin1.Valid());
    CHECK(SysTrigOutPin2.Valid());
    CHECK(SysTrigOutPin3.Valid());
    CHECK(SysTrigOutPin4.Valid());
    CHECK(SysTrigOutPin5.Valid());
    CHECK(SysTrigOutPin6.Valid());
    CHECK(SysTrigOutPin7.Valid());
    CHECK(SysTrigOutPin8.Valid());
    CHECK(SysTrigOutPin9.Valid());
    CHECK(SysTrigOutPin10.Valid());

    CHECK(SysTrigInPin1.Valid());
    CHECK(SysTrigInPin2.Valid());
    CHECK(SysTrigInPin3.Valid());
    CHECK(SysTrigInPin4.Valid());
    CHECK(SysTrigInPin5.Valid());
    CHECK(SysTrigInPin6.Valid());
    CHECK(SysTrigInPin7.Valid());
    CHECK(SysTrigInPin8.Valid());
    CHECK(SysTrigInPin9.Valid());
    CHECK(SysTrigInPin10.Valid());
}

//------------------------------------------------------------------------------
// Test SYS.GenerateTrigger without hardware
//------------------------------------------------------------------------------

TEST(SeqGenerateTriggerWithoutHW)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    //--------------------------------------------------------------------------
    // Setup
    //--------------------------------------------------------------------------
    CHECK(PrepSyncTable("SyncTable1"));

    SYS.ConnectSyncRef(SysTrigOutPin1, "SyncRow1");
    SYS.ConnectSyncRef(SysTrigOutPin2, "SyncRow2");
    SYS.ConnectSyncRef(SysTrigOutPin3, "SyncRow3");
    SYS.ConnectSyncRef(SysTrigOutPin4, "SyncRow4");
    SYS.ConnectSyncRef(SysTrigOutPin5, "SyncRow5");
    SYS.ConnectSyncRef(SysTrigOutPin6, "SyncRow6");
    SYS.ConnectSyncRef(SysTrigOutPin7, "SyncRow7");
    SYS.ConnectSyncRef(SysTrigOutPin8, "SyncRow8");
    SYS.ConnectSyncRef(SysTrigOutPin9, "SyncRow9");
    SYS.ConnectSyncRef(SysTrigOutPin10, "SyncRow10");

    //--------------------------------------------------------------------------
    // Try without using data sequencer
    //--------------------------------------------------------------------------
    
    SYS.GenerateTrigger(SysTrigOutPin1);
    SYS.GenerateTrigger(SysTrigOutPin2);
    SYS.GenerateTrigger(SysTrigOutPin3);
    SYS.GenerateTrigger(SysTrigOutPin4);
    SYS.GenerateTrigger(SysTrigOutPin5);
    SYS.GenerateTrigger(SysTrigOutPin6);
    SYS.GenerateTrigger(SysTrigOutPin7);
    SYS.GenerateTrigger(SysTrigOutPin8);
    SYS.GenerateTrigger(SysTrigOutPin9);
    SYS.GenerateTrigger(SysTrigOutPin10);

    //--------------------------------------------------------------------------
    // Record and start sequence
    //--------------------------------------------------------------------------
    StringS seqName("SeqGenerateTriggerWithoutHW");

    SEQ.BeginRecording(seqName);
    SYS.GenerateTrigger(SysTrigOutPin1);
    SYS.GenerateTrigger(SysTrigOutPin2);
    SYS.GenerateTrigger(SysTrigOutPin3);
    SYS.GenerateTrigger(SysTrigOutPin4);
    SYS.GenerateTrigger(SysTrigOutPin5);
    SYS.GenerateTrigger(SysTrigOutPin6);
    SYS.GenerateTrigger(SysTrigOutPin7);
    SYS.GenerateTrigger(SysTrigOutPin8);
    SYS.GenerateTrigger(SysTrigOutPin9);
    SYS.GenerateTrigger(SysTrigOutPin10);
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK_EQUAL(false, SEQ.Wait());
    SEQ.Stop();
}

//------------------------------------------------------------------------------
// Test SEQ.WaitForTrigger without hardware
//------------------------------------------------------------------------------

TEST(SeqWaitForTriggerWithoutHW)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    //--------------------------------------------------------------------------
    // Setup
    //--------------------------------------------------------------------------
    CHECK(PrepSyncTable("SyncTable1"));

    SYS.ConnectSyncRef(SysTrigInPin1, "SyncRow1");
    SYS.ConnectSyncRef(SysTrigInPin2, "SyncRow2");
    SYS.ConnectSyncRef(SysTrigInPin3, "SyncRow3");
    SYS.ConnectSyncRef(SysTrigInPin4, "SyncRow4");
    SYS.ConnectSyncRef(SysTrigInPin5, "SyncRow5");
    SYS.ConnectSyncRef(SysTrigInPin6, "SyncRow6");
    SYS.ConnectSyncRef(SysTrigInPin7, "SyncRow7");
    SYS.ConnectSyncRef(SysTrigInPin8, "SyncRow8");
    SYS.ConnectSyncRef(SysTrigInPin9, "SyncRow9");
    SYS.ConnectSyncRef(SysTrigInPin10, "SyncRow10");

    SEQ.SetTimeout(0.5);

    //--------------------------------------------------------------------------
    // Record and start sequence
    //--------------------------------------------------------------------------
    StringS seqName("SeqWaitForTriggerWithoutHW");

    SEQ.BeginRecording(seqName);
    SEQ.WaitForTrigger(SysTrigInPin1);
    SEQ.WaitForTrigger(SysTrigInPin2);
    SEQ.WaitForTrigger(SysTrigInPin3);
    SEQ.WaitForTrigger(SysTrigInPin4);
    SEQ.WaitForTrigger(SysTrigInPin5);
    SEQ.WaitForTrigger(SysTrigInPin6);
    SEQ.WaitForTrigger(SysTrigInPin7);
    SEQ.WaitForTrigger(SysTrigInPin8);
    SEQ.WaitForTrigger(SysTrigInPin9);
    SEQ.WaitForTrigger(SysTrigInPin10);
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK_EQUAL(false, SEQ.Wait());
    SEQ.Stop();
}

//------------------------------------------------------------------------------
// Test SYS.GenerateTrigger with hardware
//------------------------------------------------------------------------------

TEST(SeqGenerateTriggerWithHW)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    //--------------------------------------------------------------------------
    // Setup
    //--------------------------------------------------------------------------
    CHECK(PrepSyncTable("SyncTable1"));

    SYS.ConnectSyncRef(SysTrigOutPin1, "SyncRow1");
    SYS.ConnectSyncRef(SysTrigOutPin2, "SyncRow2");
    SYS.ConnectSyncRef(SysTrigOutPin3, "SyncRow3");
    SYS.ConnectSyncRef(SysTrigOutPin4, "SyncRow4");
    SYS.ConnectSyncRef(SysTrigOutPin5, "SyncRow5");
    SYS.ConnectSyncRef(SysTrigOutPin6, "SyncRow6");
    SYS.ConnectSyncRef(SysTrigOutPin7, "SyncRow7");
    SYS.ConnectSyncRef(SysTrigOutPin8, "SyncRow8");
    SYS.ConnectSyncRef(SysTrigOutPin9, "SyncRow9");
    SYS.ConnectSyncRef(SysTrigOutPin10, "SyncRow10");

    StringS seqName;

    //--------------------------------------------------------------------------
    // Record SetDriveMode first
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeFirst";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin1); // SyncB from Slot4 Seg1
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // Record SetDriveMode second to exercise cache/retrieve
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModSecond";
    SEQ.BeginRecording(seqName);
    SYS.GenerateTrigger(SysTrigOutPin1); // cache and then use SyncB from Slot4 Seg1
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // 1 segment can provide 3 syncs
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeGenerateTrigger1Seg";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin1); // SyncB from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin2); // SyncC from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin3); // SyncD from Slot4 Seg1
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // Intentionally run out of EventGens
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeGenerateTrigger1SegBad";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin1); // SyncB from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin2); // SyncC from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin3); // SyncD from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin4); // error no more Syncs are available
    SEQ.EndRecording();

    //--------------------------------------------------------------------------
    // 3 segments can provide 9 syncs
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeGenerateTrigger3Segs";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode (GXSlot5Pin0, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode (GXSlot6Pin0, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin1); // SyncB from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin2); // SyncC from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin3); // SyncD from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin4); // SyncB from Slot5 Seg1
    SYS.GenerateTrigger(SysTrigOutPin5); // SyncC from Slot5 Seg1
    SYS.GenerateTrigger(SysTrigOutPin6); // SyncD from Slot5 Seg1
    SYS.GenerateTrigger(SysTrigOutPin7); // SyncB from Slot6 Seg1
    SYS.GenerateTrigger(SysTrigOutPin8); // SyncC from Slot6 Seg1
    SYS.GenerateTrigger(SysTrigOutPin9); // SyncD from Slot6 Seg1
    SYS.GenerateTrigger(SysTrigOutPin1); // Reuses the SyncB from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin8); // Reuses the SyncC from Slot6 Seg1
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // Intentionally run out of syncs
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeGenerateTrigger3SegsBad";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode (GXSlot5Pin0, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode (GXSlot6Pin0, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin1); // SyncB from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin2); // SyncC from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin3); // SyncD from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin4); // SyncB from Slot5 Seg1
    SYS.GenerateTrigger(SysTrigOutPin5); // SyncC from Slot5 Seg1
    SYS.GenerateTrigger(SysTrigOutPin6); // SyncD from Slot5 Seg1
    SYS.GenerateTrigger(SysTrigOutPin7); // SyncB from Slot6 Seg1
    SYS.GenerateTrigger(SysTrigOutPin8); // SyncC from Slot6 Seg1
    SYS.GenerateTrigger(SysTrigOutPin9); // SyncD from Slot6 Seg1
    SYS.GenerateTrigger(SysTrigOutPin10); // error no more Syncs are available
    SEQ.EndRecording();

    //--------------------------------------------------------------------------
    // Different segments interlaced with SYS.GenerateTrigger
    //--------------------------------------------------------------------------
    seqName = "SeqInterlacedSetDriveModeGenerateTrigger3Segs";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin1); // SyncB from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin2); // SyncC from Slot4 Seg1
    SYS.GenerateTrigger(SysTrigOutPin3); // SyncD from Slot4 Seg1
    DIGITAL.SetDriveMode (GXSlot5Pin0, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin4); // SyncB from Slot5 Seg1
    SYS.GenerateTrigger(SysTrigOutPin5); // SyncC from Slot5 Seg1
    SYS.GenerateTrigger(SysTrigOutPin6); // SyncD from Slot5 Seg1
    DIGITAL.SetDriveMode (GXSlot6Pin0, DIGITAL_DRV_MODE_PATTERN);
    SYS.GenerateTrigger(SysTrigOutPin7); // SyncB from Slot6 Seg1
    SYS.GenerateTrigger(SysTrigOutPin8); // SyncC from Slot6 Seg1
    SYS.GenerateTrigger(SysTrigOutPin9); // SyncD from Slot6 Seg1
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();
}

//------------------------------------------------------------------------------
// Test SEQ.WaitForTrigger with hardware
//------------------------------------------------------------------------------

TEST(SeqWaitForTriggerWithHW)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    //--------------------------------------------------------------------------
    // Setup
    //--------------------------------------------------------------------------

    CHECK(PrepSyncTable("SyncTable1"));

    SYS.ConnectSyncRef(SysTrigInPin1, "SyncRow1");
    SYS.ConnectSyncRef(SysTrigInPin2, "SyncRow2");
    SYS.ConnectSyncRef(SysTrigInPin3, "SyncRow3");
    SYS.ConnectSyncRef(SysTrigInPin4, "SyncRow4");
    SYS.ConnectSyncRef(SysTrigInPin5, "SyncRow5");
    SYS.ConnectSyncRef(SysTrigInPin6, "SyncRow6");
    SYS.ConnectSyncRef(SysTrigInPin7, "SyncRow7");
    SYS.ConnectSyncRef(SysTrigInPin8, "SyncRow8");
    SYS.ConnectSyncRef(SysTrigInPin9, "SyncRow9");
    SYS.ConnectSyncRef(SysTrigInPin10, "SyncRow10");

    SEQ.SetTimeout(0.5);
    StringS seqName;

    //--------------------------------------------------------------------------
    // Record SetDriveMode first
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeFirst";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin1); // SyncB
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // Record SetDriveMode second to exercise cache/retrieve
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModSecond";
    SEQ.BeginRecording(seqName);
    SEQ.WaitForTrigger(SysTrigInPin1); // cache and then use SyncB
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // 1 segment can provide 3 syncs
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeWaitForTrigger1Seg";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin1); // SyncB from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin2); // SyncC from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin3); // SyncD from Slot4 Seg1
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // Intentionally run out of EventWaits
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeWaitForTrigger1SegBad";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin1); // SyncB from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin2); // SyncC from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin3); // SyncD from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin4); // error no more Syncs are available 
    SEQ.EndRecording();

    //--------------------------------------------------------------------------
    // 3 segments can provide 9 syncs
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeWaitForTrigger3Segs";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode (GXSlot5Pin0, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode (GXSlot6Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin1); // SyncB from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin2); // SyncC from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin3); // SyncD from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin4); // SyncB from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin5); // SyncC from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin6); // SyncD from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin7); // SyncB from Slot6 Seg1
    SEQ.WaitForTrigger(SysTrigInPin8); // SyncC from Slot6 Seg1
    SEQ.WaitForTrigger(SysTrigInPin9); // SyncD from Slot6 Seg1
    SEQ.WaitForTrigger(SysTrigInPin4); // Resuses SyncB from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin1); // Resuses SyncB from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin8); // Resuses SyncC from Slot6 Seg1
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();

    //--------------------------------------------------------------------------
    // Intentionally run out of syncs
    //--------------------------------------------------------------------------
    seqName = "SeqSetDriveModeWaitForTrigger3SegsBad";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode (GXSlot5Pin0, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode (GXSlot6Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin1); // SyncB from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin2); // SyncC from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin3); // SyncD from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin4); // SyncB from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin5); // SyncC from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin6); // SyncD from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin7); // SyncB from Slot6 Seg1
    SEQ.WaitForTrigger(SysTrigInPin8); // SyncC from Slot6 Seg1
    SEQ.WaitForTrigger(SysTrigInPin9); // SyncD from Slot6 Seg1
    SEQ.WaitForTrigger(SysTrigInPin10); // error no more Syncs are available
    SEQ.EndRecording();

    //--------------------------------------------------------------------------
    // Different segments interlaced with SEQ.WaitForTrigger
    //--------------------------------------------------------------------------
    seqName = "SeqInterlacedSetDriveModeWaitForTrigger3Segs";
    SEQ.BeginRecording(seqName);
    DIGITAL.SetDriveMode (GXSlot4Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin1); // SyncB from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin2); // SyncC from Slot4 Seg1
    SEQ.WaitForTrigger(SysTrigInPin3); // SyncD from Slot4 Seg1
    DIGITAL.SetDriveMode (GXSlot5Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin4); // SyncB from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin5); // SyncC from Slot5 Seg1
    SEQ.WaitForTrigger(SysTrigInPin6); // SyncD from Slot5 Seg1
    DIGITAL.SetDriveMode (GXSlot6Pin0, DIGITAL_DRV_MODE_PATTERN);
    SEQ.WaitForTrigger(SysTrigInPin7); // SyncB from Slot6 Seg1
    SEQ.WaitForTrigger(SysTrigInPin8); // SyncC from Slot6 Seg1
    SEQ.WaitForTrigger(SysTrigInPin9); // SyncD from Slot6 Seg1
    SEQ.EndRecording();

    SEQ.Start(seqName);
    CHECK(SEQ.Wait() == false);
    SEQ.Stop();
}
