#ifndef RUNTIMEDATA_HXX
#define RUNTIMEDATA_HXX
#endif


#include "UnisonDriver.h"
#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(TriggerTest)
{
    UnitTestSetupObjects setupObjects("PatSetup1", "Levels1", "SyncTbl1");
    CHECK(setupObjects.Valid());
    // Setup the DPIN -> SYSTRIGIN sync ref
    DIGITAL.ConnectSyncRefTrigger("DigSource", "DPin", DIGITAL_CMP_VOH, 
                                   EDGE_RISING, DIGITAL_TRIGGER_EDGE);
    SYS.ConnectSyncRef("SYSTrigInPin", "DigSource", SYNC_REF_SOURCE_CPU);
    
    // Setup the SYSTRIGOUT -> Global Flag (GF) sync ref
    SYS.ConnectSyncRef("SYSTrigOutPin", "SysSource", SYNC_REF_SOURCE_SEQUENCE);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, "SysSource");
    
    // ------------------- Test capturing a trigger outside a sequence -------------
    IO.Print(IO.Stdout, "\n\nCapture trigger test\n");
    SYS.ClearTrigger("SYSTrigInPin");
    BoolM1D state, sim_state(1, false);
    state = SYS.ReadTriggerState("SYSTrigInPin", sim_state);
    CHECK(state == false);
    DIGITAL.ExecutePattern("BurstThrough");
    
    state = SYS.ReadTriggerState("SYSTrigInPin", sim_state);
    CHECK(state == true);
    // ----------------------- Test sequence/pattern handshake ---------------------
    IO.Print(IO.Stdout, "\nPattern/sequence handshake test\n");
    SEQ.SetTimeout(0.95);    
    SEQ.BeginRecording("Seq1");
    SYS.GenerateTrigger("SYSTrigOutPin");     // Tell the digital to go
    SEQ.WaitForTrigger(PinM("SYSTrigInPin")); // Wait for digital to send a trigger
    SEQ.EndRecording();
    
    SYS.ClearTrigger("SYSTrigInPin");
    state = SYS.ReadTriggerState("SYSTrigInPin", sim_state);
    CHECK(state == false);
    DIGITAL.StartPattern("BurstHandshake");
    DigitalPatternStatusM status;
    DIGITAL.ReadPatternStatus(status);
    //IO.Print(IO.Stdout, "* Pattern waiting for sequence: %s\n", 
    //        StringS((status == DIGITAL_PATTERN_RUNNING) ? "PASS": "FAIL"));
    CHECK(status == DIGITAL_PATTERN_RUNNING);

    SEQ.SetTimeout(2.0);
    SEQ.Start("Seq1");
    BoolS timeout = SEQ.Wait();
    //IO.Print(IO.Stdout, "* Sequence complete: %s\n", 
    //        StringS((timeout == false) ? "PASS": "FAIL"));
    CHECK(!timeout);
    DIGITAL.WaitForPattern();
    DIGITAL.ReadPatternStatus(status);
    //IO.Print(IO.Stdout, "* Pattern complete: %s\n", 
    //        StringS((status == DIGITAL_PATTERN_RUNNING) ? "FAIL": "PASS"));
    CHECK(!(status == DIGITAL_PATTERN_RUNNING));
    
    SYS.DisconnectSyncRef("SYSTrigOutPin");
    SYS.DisconnectSyncRef("SYSTrigInPin");
}

