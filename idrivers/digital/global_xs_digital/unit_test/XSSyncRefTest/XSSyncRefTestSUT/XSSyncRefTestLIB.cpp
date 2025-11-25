// Copyright (C) LTX Corporation  2015
//               ALL RIGHTS RESERVED

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <TIPattern.hxx>             // Needed by CheckSyncRef()
#include <cmath>

#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"

#include <unit_test/LtxUtso.h>
#include <unistd.h>

using namespace std;

namespace {

    //----------------------------------------------------------------------------
    class TestMsg 
    {
    public:
        TestMsg(const char* msg) : _msg(msg) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _msg << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
        }
    private:
        const char* _msg;
    };

    //----------------------------------------------------------------------------
    bool IsDebug() {
        static bool debug = !!::getenv("XS_SYNCREF_TEST_DEBUG");
        return debug;
    }

    //----------------------------------------------------------------------------
    int NumValsExpected(const PinML &pins)
    {
        int nsites = 0;
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
            nsites++;
        return nsites * pins.GetNumPins();
    }

    //----------------------------------------------------------------------------
    PinML P0;           // P0, used for SyncRef pin mode with Pin P0
    PinML P2;           // P2, used for SyncRef pin mode with Clock Pin P2
    PinML P3;           // P3, used for SyncRef pin mode with Trigger Pin P3
    PinML P16;          // P16, used for SyncRef pin mode with Clock Pin P16
    PinML OVI_pin;      // OVI_Pin(OVI2, Pwrtyp), used for ovi measure triggered by SyncRef

    //----------------------------------------------------------------------------
    void CheckSyncRef()
    {
        EVO_SyncReference *syncref_ptr = ev_RunTime.GetSyncRef ();
        if (syncref_ptr != NULL) {
            const EV_SyncRefRow *SyncRefRowPtr = NULL;
            int numRows = syncref_ptr -> NumSyncRefRows();
            cout << "++++ Checking SyncRefTable: SyncRef " << syncref_ptr  -> GetName() << "[" << numRows << "]:" << endl;
            for (int rowIndex = 0; rowIndex < numRows; rowIndex++) {
                SyncRefRowPtr = syncref_ptr -> GetSyncRefRow (rowIndex); 
                const char *SyncRefName = (SyncRefRowPtr != NULL)? SyncRefRowPtr -> GetName () : "NULL";
                // Get Type
                const ev_SyncRefTypes refType =(SyncRefRowPtr != NULL)? SyncRefRowPtr -> GetType () : EVSR_NoConnect;
                const char *groupID =(SyncRefRowPtr != NULL)? SyncRefRowPtr -> GetGroupId () 
                    : (char *) EVs_SYNC_REF_DEFAULT_GROUP_ID;
                if ((SyncRefName != NULL) && (refType == EVSR_Pattern)) {
                    // can only have Destinate Pgid
                    const EV_Pgid desPgid = SyncRefRowPtr -> GetDestinationPgid ();
                    cout << "SyncRef[" << rowIndex << "] =" << SyncRefName 
                         << ", type is = " << refType << "(Pattern Mode), Dest Pin is "
                         << EV_NS(desPgid.GetName()) << ", GroupId = \'" << groupID << "\'" << endl;
                }
                else if ((SyncRefName != NULL) && (refType == EVSR_Pin)) {
                    const EV_Pgid srcPgid = SyncRefRowPtr -> GetSourcePgid ();
                    const EV_Pgid desPgid = SyncRefRowPtr -> GetDestinationPgid ();
                    cout << "SyncRef[" << rowIndex << "] =" << SyncRefName 
                         << ", type is = " << refType << "(Pin Mode)"
                         << ", Source Pin is " << srcPgid.GetName() 
                         << ", Dest Pin is " << EV_NS(desPgid.GetName()) 
                         << ", GroupId = \'" << groupID  << "\'" << endl;
                }
                else if ((SyncRefName != NULL) && (refType == EVSR_NoConnect)) {
                    cout << "SyncRef[" << rowIndex << "] =" << SyncRefName << " = " << refType << "(NoConnect)" << endl;
                }
            }
        }
        else {
            cout << " No Sync Ref Trigger defined!!!!!" << endl;
        }

        // From Pattern Set up side
        EVO_PatSetup *patSetupPtr = EV_CURTP->GetActivePatSetup();
        if (patSetupPtr != NULL) {
            EV_Cpgid cpgid = patSetupPtr -> GetCpgid ();
            if (cpgid.Valid ()) {
                int numPatRows = patSetupPtr->GetNumPatternListRows()  ;
                bool found = false;
                cout << "++++ Checking PatternSetup SyncRef : Active pattern setup " << patSetupPtr->GetName() 
                     << " numPatRows " << numPatRows << endl;
                for ( int rowIndex = 0; rowIndex < numPatRows; rowIndex++) {
                    EVO_TIPattern *ptrTIPat = (EVO_TIPattern *)patSetupPtr->GetPatternListRowObject(rowIndex);
                    if (ptrTIPat != NULL) {
                        PatternLV* patlv =  ptrTIPat-> GetGenericPatternLVI();
                        cout << "index " << rowIndex << ",  Pattern " << ptrTIPat -> GetName() << endl;
                    }
                }
            }
        }
    }

    //----------------------------------------------------------------------------
    void ReadRegisters(const char *msg)
    {
        IMPORT_UT_CONTEXT();

        std::cout << "ReadRegisters " << msg << std::endl;
        
        // Inputs
        unsigned int line(1);
        unsigned int slot(1);

        // Address
        unsigned int offset(0x00000041); // SSBA_BP_SYN_CTRL
        unsigned int slotAddress(0x00000200); // GetSlotAddress (slot);
        unsigned int pinAddress(slotAddress + offset);
        unsigned int shadowReg(0xaa55); // GetShadowedRegister (slot, offset);

        // Expected result
        unsigned int bitMask = 0x0100;
        bitMask <<= line;
        shadowReg |= bitMask;

#if FIXME
        // Object that has the register write values
        StiTestHeadBoard* testHeadBoard = g_instrumentConfig->GetTHBoardPtr(slot);
        unsigned int data(0);
        if (testHeadBoard)
            data = testHeadBoard->GetShadowedRegister(pinAddress);
        CHECK_EQUAL(shadowReg, data);
#else
        CHECK_EQUAL(shadowReg, 0xaa55);
#endif
    }

}; // namespace

// *********************************************************************************************

#define _XSPreSetup                    1
#define _XSSyncRefTest_Pin_MSDI        1
#define _XSSyncRefTest_Pin_LATCH_MSDI  1
#define _XSSyncRefTest_Pat_MSDI        1
#define _XSSyncRefTest_PatOvi_MSDI     1
#define _XSSyncRefTest_CPUPat_MSDI     1
#define _XSSyncRefTest_API_ONLY_MSDI   1
#define _XSSyncRefTest_A0Period        1

#if _XSPreSetup
TEST(XSPreSetup)
{
    TestMsg tm("XSPreSetup");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML All_Pins = "All_Pins";
    CHECK(All_Pins.Valid());
    int N_All_Pins = NumValsExpected(All_Pins);
    CHECK_EQUAL(18, N_All_Pins);

    // single pin
    P0 = "P0";
    CHECK(P0.Valid());
    P2 = "P2";
    CHECK(P2.Valid());
    P3 = "P3";
    CHECK(P3.Valid());
    int N_P0= NumValsExpected(P0);
    CHECK_EQUAL(1, N_P0);
    P16 = "P16";
    CHECK(P16.Valid());
    OVI_pin = "OVI_pin";
    CHECK(OVI_pin.Valid());

    // single pin
    int N_SITES = 0;
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
        N_SITES++;

    CHECK((N_SITES !=0));
}
#endif

// *****************************************************************************
// The following test focuses on Pin-based SyncRefs.  It verifies that the pattern
// sequencer can be triggered from a self-generated pin-based sync ref routed back
// to itself via the global flag (GF).  It is converted from the similar Cadence
// procedure T01_SyncRef_Tmbd3_Sys33MHzWithCHTrg, found in tmbd3syncbus_test.tp,
// in directory /vobs/auto_sqa/LTX/Eng_Testcase/3_SYNCBUStest_ex/0_V0_MSD_VLSI_MSDI.
//
// Checks: DIGITAL.ConnectSyncRefTrigger(SyncRef, ...),
//         DIGITAL.DisconnectSyncRef(SyncRef),
//         DIGITAL.DisconnectSyncRefs(),
//         DIGITAL.GetSyncRefPinInfo(SyncRef),
//         DIGITAL.ConnectFlag(SyncRef, Flag),
//         DIGITAL.DisconnectFlag(Flag),
//         DIGITAL.GetFlagSyncRef(Flag)
// *****************************************************************************

#if _XSSyncRefTest_Pin_MSDI
TEST(XSSyncRefTest_Pin_MSDI)
{
    TestMsg tm("XSSyncRefTest_Pin_MSDI");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MSDITmbd3SyncBusTest", "DCMask", "ACMask", "FuncLevel","SBPatSetup","SyncTablePin");
    CHECK(setupObjects.Valid());

    CHECK(RunTime.GetActivePatternSetup().Valid());

    DIGITAL.SetTimeout(1.5);
    DIGITAL.Connect("All_Pins", DIGITAL_DCL_TO_DUT);

    if(IsDebug()) CheckSyncRef();

    StringS pin00_sr("pin00_sr");
    StringS pin04_sr("pin04_sr");
    StringS pin08_sr("pin08_sr");
    StringS pin12_sr("pin12_sr");

    DIGITAL.DisconnectSyncRef(pin00_sr);
    DIGITAL.DisconnectSyncRef(pin04_sr);
    DIGITAL.DisconnectSyncRef(pin08_sr);
    DIGITAL.DisconnectSyncRef(pin12_sr);
    DIGITAL.DisconnectSyncRef(pin00_sr);
    DIGITAL.DisconnectSyncRefs();

    // Cadence: connect digital pin pin0  sys clock to drive syncref "pin00_sr" clock
    // Cadence: connect digital pin pin0  vol rising edge to drive syncref "pin00_sr" trigger
    DIGITAL.ConnectSyncRefTrigger(pin00_sr, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
    ReadRegisters("After ConnectSyncRefTrigger(pin00_sr, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE");
    // Note: selecting TRIGGER_EDGE mode automatically selects the system clock (33MHz) as the sync clock

    // Check trigger/clock readback
    DigitalSyncRefInfoStruct pinInfo = DIGITAL.GetSyncRefPinInfo(pin00_sr);
    CHECK_EQUAL(P0[0], pinInfo.TriggerPin);
    CHECK_EQUAL(DIGITAL_CMP_VOL, pinInfo.TriggerCmpPath);
    CHECK_EQUAL(EDGE_RISING, pinInfo.TriggerEdgeType);
    CHECK_EQUAL(DIGITAL_TRIGGER_EDGE, pinInfo.TriggerMode);
    CHECK_EQUAL(UTL_VOID, pinInfo.ClockPin);
    CHECK_EQUAL(DIGITAL_CMP_VOH, pinInfo.ClockCmpPath);
    CHECK_EQUAL(EDGE_RISING, pinInfo.ClockEdgeType);

    // Cadence: connect pattern on site last_active_site_no global flag for syncref "pin00_sr"
    CHECK_EQUAL(UTL_VOID, DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF));
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin00_sr);
    StringS GF_SyncRef = DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF);
    CHECK_EQUAL(pin00_sr, GF_SyncRef);

    // Cadence: execute pattern "MSDISyncBusPat" at label "Sys33MhzWithCh0Trg"  start only
    // Execute pattern; it will not complete if sync is not sent and received
    DIGITAL.StartPattern("MSDISyncBusPat.Sys33MhzWithCh0Trg", DigitalBurstModes(IntS(0)));

    DigitalPatternStatusM status;
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Cadence: disconnect digital pin pin0  from syncref "pin00_sr"
    // Disconnect global flag from sync ref.  This should put the pattern sequencer in an infinite loop.
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
    GF_SyncRef = DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF);
    CHECK_EQUAL(UTL_VOID, GF_SyncRef);

    // Cadence: execute pattern "MSDISyncBusPat" at label "Sys33MhzWithCh0Trg"  start only
    // Execute pattern; it should not complete because the sync is now disconnected from GF
    DIGITAL.StartPattern("MSDISyncBusPat.Sys33MhzWithCh0Trg", DigitalBurstModes(IntS(0)));

    // Expect pattern execution to be in a continuous loop
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status);

    DIGITAL.AbortPattern();

    // Cadence: disconnect digital pin pin0  from syncref "pin00_sr"
    DIGITAL.DisconnectSyncRef(pin00_sr);

    // Check trigger/clock readback
    pinInfo = DIGITAL.GetSyncRefPinInfo(pin00_sr);
    CHECK_EQUAL(UTL_VOID, pinInfo.TriggerPin);
    CHECK_EQUAL(DIGITAL_CMP_VOH, pinInfo.TriggerCmpPath);
    CHECK_EQUAL(EDGE_RISING, pinInfo.TriggerEdgeType);
    CHECK_EQUAL(DIGITAL_TRIGGER_PULSE, pinInfo.TriggerMode);
    CHECK_EQUAL(UTL_VOID, pinInfo.ClockPin);
    CHECK_EQUAL(DIGITAL_CMP_VOH, pinInfo.ClockCmpPath);
    CHECK_EQUAL(EDGE_RISING, pinInfo.ClockEdgeType);

    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.Disconnect("All_Pins", DIGITAL_DCL_TO_DUT);
}
#endif

// *****************************************************************************
// The following test focuses on Pin-based SyncRefs.  It verifies that the pattern
// sequencer can be triggered from a self-generated pin-based sync ref routed back
// to itself via the global flag (GF).  It is converted from the similar Cadence
// procedure T10_SyncRefSyncBusTrgPulseEdgeLatchTest, found in syncbus_test.tp,
// in directory /vobs/auto_sqa/LTX/Eng_Testcase/3_SYNCBUStest_ex/0_V0_MSD_VLSI_MSDI.
//
// Checks: DIGITAL.ConnectSyncRefTrigger(SyncRef, ...),
//         DIGITAL.ConnectSyncRefClock(SyncRef, ...),
//         DIGITAL.ClearSyncRefTriggerLatch(SyncRef),
//         DIGITAL.DisconnectSyncRef(SyncRef),
//         DIGITAL.DisconnectSyncRefs(),
//         DIGITAL.GetSyncRefPinInfo(SyncRef),
//         DIGITAL.ConnectFlag(SyncRef, Flag),
//         DIGITAL.DisconnectFlag(Flag),
//         DIGITAL.GetFlagSyncRef(Flag)
// *****************************************************************************

#if _XSSyncRefTest_Pin_LATCH_MSDI
TEST(XSSyncRefTest_Pin_LATCH_MSDI)
{
    TestMsg tm("XSSyncRefTest_Pin_LATCH_MSDI");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MSDISyncBusLatchTest", "DCMask", "ACMask", "FuncLevel","SBPatSetup","SyncTableLatch");
    CHECK(setupObjects.Valid());

    CHECK(RunTime.GetActivePatternSetup().Valid());

    DIGITAL.SetTimeout(1.5);
    DIGITAL.Connect("All_Pins", DIGITAL_DCL_TO_DUT);

    if(IsDebug()) CheckSyncRef();

    StringS pin_pat_trig0("pin_pat_trig0");
    DIGITAL.DisconnectSyncRef(pin_pat_trig0);
    DIGITAL.DisconnectSyncRefs();

    // --------------------------------------------------------------------------------------
    // Part 1: based on the "SysClock + Inst Trig Pulse" test from the Cadence procedure.
    //         (Pulse mode with a user sync clock)
    // --------------------------------------------------------------------------------------

    // Cadence: connect digital pin pin0 vol rising to drive syncref "pin_pat_trig0" clock
    // Cadence: connect digital pin pin0 vol rising pulse to drive syncref "pin_pat_trig0" trigger
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    // Note: a user sync clock MUST be provided in TRIGGER_PULSE mode or the trigger will not pass
    // through the TMBD and onto the SyncBus.  Use of the 33MHz clock is not a hardware option in
    // TRIGGER_PULSE mode.
    // Try first without a sync clock just to verify that the burst will not complete.
    // DIGITAL.ConnectSyncRefClock (pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING);

    // Cadence: connect pattern on site last_active_site_no global flag for syncref "pin_pat_trig0"
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig0);
    StringS GF_SyncRef = DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF);
    CHECK_EQUAL(pin_pat_trig0, GF_SyncRef);

    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgPulse", DigitalBurstModes(IntS(0)));

    DigitalPatternStatusM status;
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status);

    DIGITAL.AbortPattern(); // must manually stop the pattern

    // Now provide a sync clock and check that the burst completes
    DIGITAL.ConnectSyncRefClock (pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING);

    // Cadence: execute pattern "MSDISyncBusPat" at label "SysClkTrgPulse" start only
    // Execute pattern; it will not complete if sync is not sent and received
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgPulse", DigitalBurstModes(IntS(0)));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Added: not in original Cadence test case
    DIGITAL.DisconnectSyncRef(pin_pat_trig0);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // Verify that the clock pin does not need to be the same as the trigger pin as long as it is in the same crate
    // and that the order of the ConnectSyncRefClock and ConnectSyncRefTrigger commands does not matter.
    //
    // Note: There is no order dependancy between the ConnectSyncRefTrigger and ConnectSyncRefClock commands
    // if the trigger pin edge occurs at least 10ns before the clock pin edge.
    // See "TMBD3 to SyncBus Timing Relationships > Pulse Mode Triggering" in the Unison API Documentation.
    // For customers who use the clock pin for clocking and the trigger pin for triggering
    // this timing relationship must be met and therefore the clock pin and trigger cannot be the same pin.
    // This requirement is impossible to meet if the clock pin and trigger pin are the same pin
    // but this is allowed for customers who use the clock pin for triggering and don't care about the trigger pin.
    // Unlike in Envision, those customers MUST call ConnectSyncRefTrigger with DIGITAL_TRIGGER_PULSE 
    // in order to disconnect the system clock.

    StringS pin_pat_trig3("pin_pat_trig3");
    DIGITAL.DisconnectSyncRef(pin_pat_trig3);
    DIGITAL.DisconnectSyncRefs();

    DIGITAL.ConnectSyncRefClock  (pin_pat_trig3, P2[0], DIGITAL_CMP_VOL, EDGE_RISING);
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig3, P3[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig3);
    DIGITAL.StartPattern("MSDISyncBusPat.Pin2And3Start", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Check trigger/clock readback
    DigitalSyncRefInfoStruct pinInfoTrig1 = DIGITAL.GetSyncRefPinInfo(pin_pat_trig3);
    CHECK_EQUAL(P3[0], pinInfoTrig1.TriggerPin);
    CHECK_EQUAL(DIGITAL_CMP_VOL, pinInfoTrig1.TriggerCmpPath);
    CHECK_EQUAL(EDGE_RISING, pinInfoTrig1.TriggerEdgeType);
    CHECK_EQUAL(DIGITAL_TRIGGER_PULSE, pinInfoTrig1.TriggerMode);
    CHECK_EQUAL(P2[0], pinInfoTrig1.ClockPin);
    CHECK_EQUAL(DIGITAL_CMP_VOL, pinInfoTrig1.ClockCmpPath);
    CHECK_EQUAL(EDGE_RISING, pinInfoTrig1.ClockEdgeType);

    DIGITAL.DisconnectSyncRef(pin_pat_trig3);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // #1 Verify that there is no order dependancy between ConnectSyncRefTrigger and ConnectSyncRefClock
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig3, P3[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig3, P2[0], DIGITAL_CMP_VOL, EDGE_RISING);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig3);
    DIGITAL.StartPattern("MSDISyncBusPat.Pin2And3Start", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // just in case it did not finish
    DIGITAL.DisconnectSyncRef(pin_pat_trig3);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // #2 Verify that there is no order dependancy between ConnectSyncRefTrigger and ConnectSyncRefClock
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig3, P3[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig3, P2[0], DIGITAL_CMP_VOL, EDGE_RISING);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig3);
    DIGITAL.StartPattern("MSDISyncBusPat.Pin2And3Start", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // just in case it did not finish
    DIGITAL.DisconnectSyncRef(pin_pat_trig3);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // #3 Verify that there is no order dependancy between ConnectSyncRefTrigger and ConnectSyncRefClock
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig3, P2[0], DIGITAL_CMP_VOL, EDGE_RISING);
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig3, P3[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig3);
    DIGITAL.StartPattern("MSDISyncBusPat.Pin2And3Start", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // just in case it did not finish
    DIGITAL.DisconnectSyncRef(pin_pat_trig3);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // Verify that ConnectSyncRefClock can use a pin on a different PEC in the same crate.
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig3, P16[0], DIGITAL_CMP_VOL, EDGE_RISING);
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig3, P3 [0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig3);
    DIGITAL.StartPattern("MSDISyncBusPat.Pin16And3Start", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // just in case it did not finish
    DIGITAL.DisconnectSyncRef(pin_pat_trig3);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // Verify that using a clock pin in a different PEC did not disrupt using it on the same PEC.
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig3, P2[0], DIGITAL_CMP_VOL, EDGE_RISING);
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig3, P3[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig3);
    DIGITAL.StartPattern("MSDISyncBusPat.Pin2And3Start", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // just in case it did not finish
    DIGITAL.DisconnectSyncRef(pin_pat_trig3);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // --------------------------------------------------------------------------------------
    // Part 2: based on the "SysClock + Inst Trig Edge" test from the Cadence procedure.
    //         (Edge mode with a user sync clock)
    // --------------------------------------------------------------------------------------

    // Cadence: connect digital pin pin0 sys clock to drive syncref "pin_pat_trig0" clock
    // Cadence: connect digital pin pin0 vol rising edge to drive syncref "pin_pat_trig0" trigger
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
    // Note: selecting TRIGGER_EDGE mode automatically selects the system clock (33MHz) as the sync clock
    // but specifying a clock is harmless since it does not override use of the system clock.
    DIGITAL.ConnectSyncRefClock(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_FALLING);

    // Cadence: connect pattern on site last_active_site_no global flag for syncref "pin_pat_trig0"
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig0);
    GF_SyncRef = DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF);
    CHECK_EQUAL(pin_pat_trig0, GF_SyncRef);

    // Cadence: execute pattern "MSDISyncBusPat" at label "SysClkTrgEdge" start only  
    // Execute pattern; it will not complete if sync is not sent and received
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgEdge", DigitalBurstModes(IntS(0)));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Added: not in original Cadence test case
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
    DIGITAL.DisconnectSyncRef(pin_pat_trig0);

    // #1 Verify that there is no order dependancy for ConnectSyncRefTrigger and ConnectSyncRefClock.
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_FALLING);
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig0);
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgEdge", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // just in case it did not finish
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
    DIGITAL.DisconnectSyncRef(pin_pat_trig0);

    // #2 Verify that there is no order dependancy for ConnectSyncRefTrigger and ConnectSyncRefClock.
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_FALLING);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig0);
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgEdge", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // just in case it did not finish
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
    DIGITAL.DisconnectSyncRef(pin_pat_trig0);

    // --------------------------------------------------------------------------------------
    // Part 3: based on the "SysClock + Inst Trig Latch" test from the Cadence procedure.
    //         (Latch mode with a user sync clock)
    // --------------------------------------------------------------------------------------

    // Cadence: connect digital pin pin0 sys clock to drive syncref "pin_pat_trig0" clock
    // Cadence: connect digital pin pin0 vol rising latch to drive syncref "pin_pat_trig0" trigger
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_LATCH);
    DIGITAL.ConnectSyncRefClock (pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_FALLING);

    // Cadence: connect pattern on site last_active_site_no global flag for syncref "pin_pat_trig0"
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig0);
    GF_SyncRef = DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF);
    CHECK_EQUAL(pin_pat_trig0, GF_SyncRef);

    // Cadence: execute pattern "MSDISyncBusPat" at label "SysClkTrgEdge" start only  
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgLatch", DigitalBurstModes(IntS(0)));

    // ConnectSyncRefTrigger(...DIGITAL_TRIGGER_LATCH) internally performs the behavior of 
    // DIGITAL.ClearSyncRefTriggerLatch() so that the user is not required to clear the 
    // latch before executing the first pattern burst. He will still need to call 
    // ClearSyncRefTriggerLatch() before running each subsequent burst as long as the latch mode is in effect.
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // terminate looping pattern

    // Without having called ClearSyncRefTriggerLatch() before starting the next burst, the pin trigger will
    // not be propagated through the TMBD and will not bring the pattern sequencer out of its loop.
    // DIGITAL.ClearSyncRefTriggerLatch(pin_pat_trig0);    
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgLatch", DigitalBurstModes(IntS(0)));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status);
    DIGITAL.AbortPattern();     // terminate looping pattern

    // Cadence: clear digital pin pin0 syncref "pin_pat_trig0" trigger latch
    // This must be called after a latch has occurred and before a subsequent burst to "re-arm" the latch.
    DIGITAL.ClearSyncRefTriggerLatch(pin_pat_trig0);    

    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgLatch", DigitalBurstModes(IntS(0)));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Cadence: disconnect digital pin pin0 from syncref "pin_pat_trig0"
    // Cadence: disconnect digital pattern global flag from syncref
    DIGITAL.DisconnectSyncRefs();    // this includes the functionality of DisconnectSyncRef(syncRef)
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // #1 Verify that there is no order dependancy for ConnectSyncRefTrigger and ConnectSyncRefClock.
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_FALLING);
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_LATCH);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig0);
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgLatch", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // terminate looping pattern
    DIGITAL.DisconnectSyncRefs();    // this includes the functionality of DisconnectSyncRef(syncRef)
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // #2 Verify that there is no order dependancy for ConnectSyncRefTrigger and ConnectSyncRefClock.
    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_LATCH);
    DIGITAL.ConnectSyncRefClock  (pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_FALLING);
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig0);
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgLatch", DigitalBurstModes(IntS(0)));
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    DIGITAL.AbortPattern();     // terminate looping pattern
    DIGITAL.DisconnectSyncRefs();    // this includes the functionality of DisconnectSyncRef(syncRef)
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // --------------------------------------------------------------------------------------
    // Part 4: Latch mode without a user sync clock (uses system 33MHz sync clock)
    // --------------------------------------------------------------------------------------

    DIGITAL.ConnectSyncRefTrigger(pin_pat_trig0, P0[0], DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_LATCH);

    // Cadence: connect pattern on site last_active_site_no global flag for syncref "pin_pat_trig0"
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, pin_pat_trig0);
    GF_SyncRef = DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF);
    CHECK_EQUAL(pin_pat_trig0, GF_SyncRef);

    // Cadence: execute pattern "MSDISyncBusPat" at label "SysClkTrgEdge" start only  
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgLatch", DigitalBurstModes(IntS(0)));

    // ConnectSyncRefTrigger(...DIGITAL_TRIGGER_LATCH) internally performs the behavior of 
    // DIGITAL.ClearSyncRefTriggerLatch() so that the user is not required to clear the 
    // latch before executing the first pattern burst. He will still need to call 
    // ClearSyncRefTriggerLatch() before running each subsequent burst as long as the latch mode is in effect.
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // terminate looping pattern

    // Without having called ClearSyncRefTriggerLatch() before starting the next burst, the pin trigger will
    // not be propagated through the TMBD and will not bring the pattern sequencer out of its loop.
    // DIGITAL.ClearSyncRefTriggerLatch(pin_pat_trig0);    
    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgLatch", DigitalBurstModes(IntS(0)));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status);

    DIGITAL.AbortPattern();     // terminate looping pattern

    // Cadence: clear digital pin pin0 syncref "pin_pat_trig0" trigger latch
    // This must be called after a latch has occurred and before a subsequent burst to "re-arm" the latch.
    DIGITAL.ClearSyncRefTriggerLatch(pin_pat_trig0);    

    DIGITAL.StartPattern("MSDISyncBusPat.SysClkTrgLatch", DigitalBurstModes(IntS(0)));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Cadence: disconnect digital pin pin0 from syncref "pin_pat_trig0"
    // Cadence: disconnect digital pattern global flag from syncref
    DIGITAL.DisconnectSyncRefs();    // this includes the functionality of DisconnectSyncRef(syncRef)
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    // Check trigger/clock readback
    DigitalSyncRefInfoStruct pinInfo = DIGITAL.GetSyncRefPinInfo(pin_pat_trig0);
    CHECK_EQUAL(UTL_VOID, pinInfo.TriggerPin);
    CHECK_EQUAL(DIGITAL_CMP_VOH, pinInfo.TriggerCmpPath);
    CHECK_EQUAL(EDGE_RISING, pinInfo.TriggerEdgeType);
    CHECK_EQUAL(DIGITAL_TRIGGER_PULSE, pinInfo.TriggerMode);
    CHECK_EQUAL(UTL_VOID, pinInfo.ClockPin);
    CHECK_EQUAL(DIGITAL_CMP_VOH, pinInfo.ClockCmpPath);
    CHECK_EQUAL(EDGE_RISING, pinInfo.ClockEdgeType);

    DIGITAL.Disconnect("All_Pins", DIGITAL_DCL_TO_DUT);
}
#endif

// *****************************************************************************
// The following test uses a pattern-based trigger fed back to itself via the GlobalFlag.
// The pattern loops until the GlobalFlag is received, then immediately stops.
//
// This test is converted from the similar Cadence procedure msdithsyncbus() in syncbus_test.tp
// in directory /vobs/auto_sqa/LTX/Eng_Testcase/3_SYNCBUStest_ex/0_V0_MSD_VLSI_MSDI.
//
// Checks: DIGITAL.GetSyncRefs(pattern),
//         DIGITAL.ConnectSyncRefs(pattern),
//         DIGITAL.ConnectFlag(),
//         DIGITAL.DisconnectFlag(),
//         DIGITAL.DisconnectSyncRefs().
// *****************************************************************************

#if _XSSyncRefTest_Pat_MSDI
TEST(XSSyncRefTest_Pat_MSDI)
{
    TestMsg tm("XSSyncRefTest_Pat_MSDI");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MSDIThreadSyncBusTest", "DCMask", "ACMask", "FuncLevel","THSBPatSetup","ThreadSyncRef");
    CHECK(setupObjects.Valid());

    CHECK(RunTime.GetActivePatternSetup().Valid());

    DIGITAL.SetTimeout(1.5);
    DIGITAL.Connect("All_Pins", DIGITAL_DCL_TO_DUT);

    if(IsDebug()) CheckSyncRef();

    // check GetSyncRefs() API
    StringS1D userSyncRefs = DIGITAL.GetSyncRefs("MSDIThSyncBusPat");
    CHECK_EQUAL(3, userSyncRefs.GetSize());
    CHECK_EQUAL(StringS("thsyncref0"), userSyncRefs[0]);
    CHECK_EQUAL(StringS("thsyncref1"), userSyncRefs[1]);
    CHECK_EQUAL(StringS("thovisr0"), userSyncRefs[2]);

    // ==================================================================================
    // Test # 1, no OVI measurement.  Uses pattern-based trigger fed back to itself via the
    //   GlobalFlag.  Pattern loops until the GlobalFlag is received, then immediately stops.
    //
    //     Adapted from Check_syncbus.eva / syncbus_test.tp: function msdithsyncbus() - first burst test
    // ==================================================================================

    // Cadence: connect digital pattern "MSDIThSyncBusPat" to drive syncref
    DIGITAL.ConnectSyncRefs("MSDIThSyncBusPat");

    // Cadence: connect pattern on site last_active_site_no global flag for syncref "thsyncref0"
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, "thsyncref0");

    // Cadence: execute digital pattern pat_name at label "msdist0" start only
    DIGITAL.StartPattern("MSDIThSyncBusPat.msdist0", DigitalBurstModes(IntS(0)));

    // Cadence: wait(5ms)
    usleep(5000);

    // Cadence: read digital pattern running into running_m
    DigitalPatternStatusM status;
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Cadence: disconnect digital pattern from syncref
    // Cadence: disconnect pattern global flag from syncref
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    DIGITAL.Disconnect("All_Pins", DIGITAL_DCL_TO_DUT);
}
#endif

// *****************************************************************************
// The following test checks Pattern-based SyncRefs used to trigger OVI measurements.
// It is converted from msdithsyncbusovi() in ovi_syncbus_test.tp in directory
// /vobs/auto_sqa/LTX/Eng_Testcase/3_SYNCBUStest_ex/0_V0_MSD_VLSI_MSDI.
//
// Checks: DIGITAL.ConnectSyncRefs(pattern),
//         DIGITAL.DisconnectSyncRefs().
// *****************************************************************************

#if _XSSyncRefTest_PatOvi_MSDI
TEST(XSSyncRefTest_PatOvi_MSDI)
{
    TestMsg tm("XSSyncRefTest_PatOvi_MSDI");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MSDIThreadSyncBusTest", "DCMask", "ACMask", "FuncLevel","THOviSBPatSetup","ThreadSyncRef");
    CHECK(setupObjects.Valid());

    CHECK(RunTime.GetActivePatternSetup().Valid());

    DIGITAL.SetTimeout(1.5);
    DIGITAL.Connect("All_Pins", DIGITAL_DCL_TO_DUT);

    if(IsDebug()) CheckSyncRef();

    // ==================================================================================
    // Test # 2, with OVI measurement.  Uses a pattern-based trigger fed back to itself via the
    //   GlobalFlag.  The pattern loops until the GlobalFlag is received, which will never happen
    //   because the ConnectFlag() statement is deliberately not executed.  The OVI is setup
    //   to make 3 measurements at 10us intervals starting after the trigger arrives.  The
    //   pattern is manually aborted after a 10ms delay.
    //
    //     Adapted from Check_syncbus_ovi.eva / ovi_syncbus_test.tp: function msdithsyncbusovi()
    //          - first burst test
    // ==================================================================================

    VI.SetInvalidMeasureValue(OVI_pin, -1);
    VI.SetTimeout(1.5);

    // Cadence: set ovi chan ovi_pin to fv 0.0v measure i max 0.5V clamp imax 100mA imin -100mA
    VI.SetClampsI(OVI_pin, 100 mA, -100 mA);
    VI.ForceV(OVI_pin, 0 V, 0.5 V);

    // Cadence: connect digital pattern "MSDIThSyncBusOviPat" to drive syncref
    DIGITAL.ConnectSyncRefs("MSDIThSyncBusOviPat");

    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, "thovisr0");

    int numSamples = 3;

    // -- Setup OVI to measure the current after it receives the trg from "thovisr0"
    // Cadence: measure ovi i on chan ovi_pin for 3 samples every 10us trigger on syncref "thovisr0" into memory
    VI.ConnectMeasureTrigger  (OVI_pin, VI_TRIGGER_START,  "thovisr0");
    VI.ClearMeasurements(OVI_pin);
    VI.StartMeasure(OVI_pin, VI_MEASURE_I, VI_MEASURE_SAMPLES, 1.0 A, numSamples, 10.0 usec);

    // Cadence: wait(10ms)
    usleep(10000);

    // Cadence: execute digital pattern "MSDIThSyncBusOviPat" at label "msdist0" start only
    DIGITAL.StartPattern("MSDIThSyncBusOviPat.msdist0", DigitalBurstModes(IntS(0)));

    // Cadence: wait(10ms)
    usleep(10000);

    DigitalPatternStatusM status;
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    // Cadence: read ovi chan ovi_pin sample count into sample_count
    UnsignedM1D sampleCount(OVI_pin.GetNumPins(), -1);
    VI.ReadMeasureCount(OVI_pin, sampleCount, FloatM(numSamples));
    CHECK_EQUAL(numSamples, sampleCount);

    // Cadence: read ovi chan ovi_pin for 3 points into read_arrs
    FloatM2D measureResult(OVI_pin.GetNumPins(), numSamples, -1);
    VI.ReadMeasureSamples(OVI_pin, measureResult, FloatM(0));
    CHECK(measureResult[0].AllNotEqual(-1));

    DIGITAL.AbortPattern();     // just in case it did not finish

    // ==================================================================================
    // Test # 3, with OVI measurement - The OVI is setup to make 5 measurements, once every time
    //                                  a trigger is generated by the pattern.  The pattern is
    //                                  setup to generate exactly 5 triggers.
    //
    //     Adapted from Check_syncbus_ovi.eva / ovi_syncbus_test.tp: function msdithsyncbusovi()
    //          - second burst test
    // ==================================================================================

    // -- OVI uses "sampled" mode in this test.  OVI will receive 5 triggers and should collect 5 samples.
    // -- Setup OVI to measure the current after it receives 5 sample pulses from "thovisr0"
    // Cadence: measure ovi i on chan ovi_pin for 10 samples every 10us sampled on syncref "thovisr0" into memory
    numSamples = 5;
    VI.ConnectMeasureTrigger  (OVI_pin, VI_TRIGGER_STEP,  "thovisr0");  // measurement taken on each trigger
    VI.ClearMeasurements(OVI_pin);
    VI.StartMeasure(OVI_pin, VI_MEASURE_I, VI_MEASURE_SAMPLES, 1.0 A, numSamples, 10.0 usec);

    // Cadence: wait(10ms)
    usleep(10000);

    // Cadence: execute digital pattern "MSDIThSyncBusOviPat" at label "ovist0" start only
    DIGITAL.StartPattern("MSDIThSyncBusOviPat.ovist0", DigitalBurstModes(IntS(0)));

    // Cadence: wait(10ms)
    usleep(10000);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    // Cadence: read ovi chan ovi_pin sample count into sample_count
    UnsignedM1D sampleCount2(OVI_pin.GetNumPins(), -1);
    VI.ReadMeasureCount(OVI_pin, sampleCount2, FloatM(numSamples));
    CHECK_EQUAL(numSamples, sampleCount2);

    // Cadence: read ovi chan ovi_pin for 5 points into read_arrs5
    FloatM2D measureResult2(OVI_pin.GetNumPins(), numSamples, -1);
    VI.ReadMeasureSamples(OVI_pin, measureResult2, FloatM(0));
    CHECK(measureResult2[0].AllNotEqual(-1));

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Cadence: disconnect digital pattern from syncref
    DIGITAL.DisconnectSyncRefs();

    // Verify that VI.ConnectMeasureTrigger fails after DIGITAL.DisconnectSyncRefs()
    VI.ConnectMeasureTrigger  (OVI_pin, VI_TRIGGER_STEP,  "thovisr0");

    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

    DIGITAL.Disconnect("All_Pins", DIGITAL_DCL_TO_DUT);
}
#endif

#if _XSSyncRefTest_CPUPat_MSDI
TEST(XSSyncRefTest_CPUPat_MSDI)
{
    TestMsg tm("XSSyncRefTest_CPUPat_MSDI");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MSDIThreadSyncBusTest", "DCMask", "ACMask", "FuncLevel","THOviSBPatSetup","ThreadSyncRef");
    CHECK(setupObjects.Valid());

    CHECK(RunTime.GetActivePatternSetup().Valid());

    DIGITAL.SetTimeout(1.5);
    DIGITAL.Connect("All_Pins", DIGITAL_DCL_TO_DUT);

    if(IsDebug()) CheckSyncRef();

    VI.SetTimeout(1.5);

    // connect CPU trigger to syncref "cpusr0"
    SYS.ConnectSyncRef("CPU_trig", "cpusr0");

    // connect digital Global Flag to syncref "cpusr0"
    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, "cpusr0");

    DIGITAL.StartPattern("MSDIThSyncBusOviPat.msdist0", DigitalBurstModes(IntS(0)));

    DigitalPatternStatusM status;
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status);

    // issue CPU trigger
    SYS.GenerateTrigger("CPU_trig");

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);

    DIGITAL.AbortPattern();     // just in case it did not finish

    // Cadence: disconnect digital pattern from syncref
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
    SYS.DisconnectSyncRef("CPU_trig");

    DIGITAL.Disconnect("All_Pins", DIGITAL_DCL_TO_DUT);
}
#endif

// *********************************************************************************************
// The following test checks a few additional Set/Get APIs, but mostly checks that error
// conditions are caught and reported, and that API return values are set correctly in the
// presence of errors.
// *********************************************************************************************

#if _XSSyncRefTest_API_ONLY_MSDI
TEST(XSSyncRefTest_API_ONLY_MSDI)
{
    TestMsg tm("XSSyncRefTest_API_ONLY_MSDI");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MSDIMixSync", "DCMask", "ACMask", "FuncLevel","SBTestOnlyPatSetup","SyncTable_Pattern");
    CHECK(setupObjects.Valid());

    CHECK(RunTime.GetActivePatternSetup().Valid());

    // check GetSyncRefs() API
    StringS1D userSyncRefs = DIGITAL.GetSyncRefs("MSDISyncRefTestOnly");
    CHECK_EQUAL(4, userSyncRefs.GetSize());
    CHECK_EQUAL(StringS("MySyncRef1"), userSyncRefs[0]);
    CHECK_EQUAL(StringS("MySyncRef2"), userSyncRefs[1]);
    CHECK_EQUAL(StringS("PinSyncRef1"), userSyncRefs[2]);
    CHECK_EQUAL(StringS("PinSyncRef2"), userSyncRefs[3]);

    //
    // Check deliberate error conditions
    //

    DIGITAL.ConnectSyncRefs("Illegal Pattern Name");                    // illegal pattern name
    StringS1D syncRefs = DIGITAL.GetSyncRefs("Illegal Pattern Name");   // illegal pattern name
    CHECK_EQUAL(0, syncRefs.GetSize());

    DIGITAL.ConnectSyncRefTrigger("Illegal Sync Name", "P0", DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE); // illegal sync name
    DIGITAL.ConnectSyncRefTrigger("MySyncRef1", "P0", DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE);        // illegal sync type - NoConnect
    DIGITAL.ConnectSyncRefTrigger("Ppin00_sr", UTL_VOID,DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE);      // illegal pin
    DIGITAL.ConnectSyncRefTrigger("Ppin00_sr", "P1",DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_EDGE);          // illegal pin - not same as syncref source pin

    DIGITAL.ConnectSyncRefClock("Illegal Sync Name", "P0", DIGITAL_CMP_VOL, EDGE_RISING);  // illegal sync name
    DIGITAL.ConnectSyncRefClock("MySyncRef1", "P0", DIGITAL_CMP_VOL, EDGE_RISING);         // illegal sync type
    DIGITAL.ConnectSyncRefClock("Ppin00_sr", UTL_VOID, DIGITAL_CMP_VOL, EDGE_RISING);      // illegal pin

    DIGITAL.ClearSyncRefTriggerLatch("Illegal Sync Name");              // illegal sync name
    DIGITAL.ClearSyncRefTriggerLatch("MySyncRef1");                     // illegal sync type - NoConnect

    DIGITAL.DisconnectSyncRefs();                                       // no connections active

    DIGITAL.DisconnectSyncRef("Illegal Sync Name");                     // illegal sync name
    DIGITAL.DisconnectSyncRef("MySyncRef1");                            // illegal sync type - NoConnect
    DIGITAL.DisconnectSyncRef("MySyncRef2");                            // unsupported sync type for MSDI

    DigitalSyncRefInfoStruct pinInfo;
    pinInfo = DIGITAL.GetSyncRefPinInfo("Illegal Sync Name");           // illegal sync name
    CHECK_EQUAL(UTL_VOID, pinInfo.TriggerPin);
    pinInfo = DIGITAL.GetSyncRefPinInfo("MySyncRef1");                  // illegal sync type - NoConnect
    CHECK_EQUAL(UTL_VOID, pinInfo.TriggerPin);
    pinInfo = DIGITAL.GetSyncRefPinInfo("Ppin00_sr");                   // sync not connected
    CHECK_EQUAL(UTL_VOID, pinInfo.TriggerPin);

    DIGITAL.ConnectFlag(DIGITAL_FLAG_TA0, "Illegal Sync Name");         // illegal sync name and flag
    DIGITAL.ConnectFlag(DIGITAL_FLAG_TA0, "MySyncRef1");                // illegal sync type and flag

    DIGITAL.DisconnectFlag(DIGITAL_FLAG_TA0);                           // illegal flag

    StringS syncRef = DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_TA0);         // illegal flag
    CHECK_EQUAL(StringS(""), syncRef);
}
#endif

#if _XSSyncRefTest_A0Period
TEST(XSSyncRefTest_A0Period)
{
    TestMsg tm("XSSyncRefTest_A0Period");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    {
        UnitTestSetupObjects setupObjects("TestGroupA0Period1", "DCMask", "ACMask", "FuncLevel","PatternSetupA0Period1","SyncTableA0Period");
        CHECK(setupObjects.Valid());
        CHECK(RunTime.GetActivePatternSetup().Valid());
        DIGITAL.ConnectSyncRefs("PatA0Period1"); // expect A0Period errors
    }

    {
        UnitTestSetupObjects setupObjects("TestGroupA0Period2", "DCMask", "ACMask", "FuncLevel","PatternSetupA0Period2","SyncTableA0Period");
        CHECK(setupObjects.Valid());
        CHECK(RunTime.GetActivePatternSetup().Valid());
        DIGITAL.ConnectSyncRefs("PatA0Period2"); // expect A0Period errors
    }

    {
        UnitTestSetupObjects setupObjects("TestGroupA0Period3", "DCMask", "ACMask", "FuncLevel","PatternSetupA0Period3","SyncTableA0Period");
        CHECK(setupObjects.Valid());
        CHECK(RunTime.GetActivePatternSetup().Valid());
        DIGITAL.ConnectSyncRefs("PatA0Period3"); // expect A0Period errors
    }
}
#endif

TEST(XSaddSyncRef)//added because of SPR185990
{

    TestMsg tm("XSaddSyncRef");
    UnitTestSetupObjects setupObjects("addTrigger", "DCMask", "ACMask", "FuncLevel", "TriggerTest", "SyncTablePat");
    CHECK(setupObjects.Valid());
    
    PinM destPin("OVI_pin");
    StringS whichPat("TrigPat"), whichSyncRef("patTrig");
    
    DIGITAL.DisconnectSyncRefs();
    VI.DisconnectMeasureTrigger(destPin,VI_TRIGGER_START);
    
    DIGITAL.ConnectSyncRefs(whichPat);
    VI.ConnectMeasureTrigger(destPin,VI_TRIGGER_START,whichSyncRef);
    
    
    VI.DisconnectMeasureTrigger(destPin,VI_TRIGGER_START);
    
    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(whichPat, EV_TI_PATTERN);
    CHECK(tipat!= NULL);
    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    
    generic_patlv->SetTriggerRefName(0, whichSyncRef);
    generic_patlv->SetSyncRefs(7,"T");
    DIGITAL.TestPattern(whichPat, false, TM_PASS);
    
    DIGITAL.ConnectSyncRefs(whichPat);
    VI.ConnectMeasureTrigger(destPin,VI_TRIGGER_START,whichSyncRef);
    
    
    VI.DisconnectMeasureTrigger(destPin,VI_TRIGGER_START);
    
    DIGITAL.DisconnectSyncRefs();

}
