// Copyright (C) LTX-Credence Corporation 2015
//               ALL RIGHTS RESERVED

#include <TestProg.hxx> // TR_FindSymbol and EV_CURTP
#include <Unison.h>
#include <dev/UTLDigitalSupport.h>
#include <unit_test/LtxUtso.h>
#include <bitset>

extern bool IsTmbdSupportSyncbus(const EV_Pgid &pins);

namespace {

    //----------------------------------------------------------------------------
    // Constants
    const PinML AllPins = "AllPins";

    const PinML OVI_1 = "OVI_1";

    const PinML SysTrigIn1 = "SysTrigIn1";
    const PinML SysTrigIn2 = "SysTrigIn2";
    const PinML SysTrigIn3 = "SysTrigIn3";
    const PinML SysTrigIn4 = "SysTrigIn4";
    const PinML SysTrigIn5 = "SysTrigIn5";
    const PinML SysTrigIn6 = "SysTrigIn6";
    const PinML SysTrigIn7 = "SysTrigIn7";
    const PinML SysTrigIn8 = "SysTrigIn8";
    const PinML EvnSysTrigIn = "EvnSysTrigIn";
    const PinML OddSysTrigIn = "OddSysTrigIn";
    const PinML AllSysTrigIn = "AllSysTrigIn";

    const PinML SysTrigOut1 = "SysTrigOut1";

    const BoolM1D simTBoolM1D(1, true);
    const BoolM1D simFBoolM1D(1, false);

    const StringS SyncRefPat = "SyncRefPat";
   
    //----------------------------------------------------------------------------
    // Initialized in TEST(InitializeAdapterBoard)
    int nFX1, nFX2, nFXHV, nFXHS;

    //----------------------------------------------------------------------------
    // Initialized in InitGlobals()
    std::string InstrType;
    PinML P00;
    PinML P01;
    PinML P02;

    StringS SyncRefPin0;
    StringS SyncRefPin1;
    StringS SyncRefPin2;
    StringS SyncRefPin3;
    StringS SyncRefPin4;
    StringS SyncRefPin5;
    StringS SyncRefPin6;
    StringS SyncRefPin7;

    StringS SyncRef1;
    StringS SyncRefPin;

    //----------------------------------------------------------------------------
    bool InitGlobals(int type)
    {
        switch (type) {
        case 0 :
            if(nFX1 == 0) return false;

            InstrType = "FX1";
            P00 = "FX1_0"; // trigger pin
            P01 = "FX1_1"; // trigger pin
            P02 = "FX1_2"; // clk pin

            SyncRefPin0 = "SyncRefPin0_FX1";
            SyncRefPin1 = "SyncRefPin1_FX1";
            SyncRefPin2 = "SyncRefPin2_FX1";
            SyncRefPin3 = "SyncRefPin3_FX1";
            SyncRefPin4 = "SyncRefPin4_FX1";
            SyncRefPin5 = "SyncRefPin5_FX1";
            SyncRefPin6 = "SyncRefPin6_FX1";
            SyncRefPin7 = "SyncRefPin7_FX1";

            SyncRef1 = "SyncRef1_FX1";
            SyncRefPin = "SyncRefPin_FX1";
            break;

        case 1 :
            if(nFX2 == 0) return false;

            InstrType = "FX2";
            P00 = "FX2_0"; // trigger pin
            P01 = "FX2_1"; // trigger pin
            P02 = "FX2_2"; // clk pin

            SyncRefPin0 = "SyncRefPin0_FX2";
            SyncRefPin1 = "SyncRefPin1_FX2";
            SyncRefPin2 = "SyncRefPin2_FX2";
            SyncRefPin3 = "SyncRefPin3_FX2";
            SyncRefPin4 = "SyncRefPin4_FX2";
            SyncRefPin5 = "SyncRefPin5_FX2";
            SyncRefPin6 = "SyncRefPin6_FX2";
            SyncRefPin7 = "SyncRefPin7_FX2";

            SyncRef1 = "SyncRef1_FX2";
            SyncRefPin = "SyncRefPin_FX2";
            break;

        case 2 :
            if(nFXHV == 0) return false;

            InstrType = "FXHV";
            P00 = "FXHV_0"; // trigger pin
            P01 = "FXHV_1"; // trigger pin
            P02 = "FXHV_2"; // clk pin

            SyncRefPin0 = "SyncRefPin0_FXHV";
            SyncRefPin1 = "SyncRefPin1_FXHV";
            SyncRefPin2 = "SyncRefPin2_FXHV";
            SyncRefPin3 = "SyncRefPin3_FXHV";
            SyncRefPin4 = "SyncRefPin4_FXHV";
            SyncRefPin5 = "SyncRefPin5_FXHV";
            SyncRefPin6 = "SyncRefPin6_FXHV";
            SyncRefPin7 = "SyncRefPin7_FXHV";

            SyncRef1 = "SyncRef1_FXHV";
            SyncRefPin = "SyncRefPin_FXHV";
            break;

        case 3 :
            if(nFXHS == 0) return false;

            InstrType = "FXHS";
            P00 = "FXHS_0"; // trigger pin
            P01 = "FXHS_1"; // trigger pin
            P02 = "FXHS_2"; // clk pin

            SyncRefPin0 = "SyncRefPin0_FXHS";
            SyncRefPin1 = "SyncRefPin1_FXHS";
            SyncRefPin2 = "SyncRefPin2_FXHS";
            SyncRefPin3 = "SyncRefPin3_FXHS";
            SyncRefPin4 = "SyncRefPin4_FXHS";
            SyncRefPin5 = "SyncRefPin5_FXHS";
            SyncRefPin6 = "SyncRefPin6_FXHS";
            SyncRefPin7 = "SyncRefPin7_FXHS";

            SyncRef1 = "SyncRef1_FXHS";
            SyncRefPin = "SyncRefPin_FXHS";
            break;
        }
        return true;
    }

    //----------------------------------------------------------------------------
    class TestMsg 
    {
    public:
        TestMsg(std::string msg) : _msg(msg) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _msg << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
        }
    private:
        std::string _msg;
    };

    //----------------------------------------------------------------------------
    class SubTestMsg 
    {
    public:
        SubTestMsg(std::string msg, std::string subMsg = "") : _msg(msg), _subMsg(subMsg) {
            std::cout << "  Entering " << _msg << " " << _subMsg << std::endl;
        }

        ~SubTestMsg() {
            std::cout << "  Exiting  " << _msg << " " << _subMsg << std::endl;
        }
    private:
        std::string _msg, _subMsg;
    };

    //----------------------------------------------------------------------------
    void Breakpoint (const std::string BPName)
    {
        if (RunTime.BreakpointActive(BPName.c_str())) { 
            StringS UserStr = "At Breakpoint: "; 
            UserStr += BPName.c_str(); 
            RunTime.Breakpoint(BPName.c_str(), UserStr); 
        }
    }

    //----------------------------------------------------------------------------
    bool HwSupportPinBasedTriggers()
    {
        EV_Pgid pgid = UTL_GetInternalPinML(AllPins).GetPgid();
        return IsTmbdSupportSyncbus(pgid);
    }

}; // namespace

//------------------------------------------------------------------------------
// class definitions begin here
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Test Suite 1 GlobalFlagTriggerTest
//
// The basis of this test suite is a pattern that goes into an infinite loop waiting on the Global Flag to go true.
//
// The test verifies that it exits the infinite loop if and only if 
// - a sync ref trigger is correctly connected such that the Global Flag goes true during the pattern execution
// - or the pattern is aborted.
// 
// It verifies this using pin based triggers, pattern based triggers, and CPU triggers.
//
// It verifies use of both the system clock and a user provided clock as the sync clock.
//------------------------------------------------------------------------------

class GlobalFlagTriggerTest
{
private:
    FloatS m_timeout;
protected:
    GlobalFlagTriggerTest()
    {
        m_timeout = DIGITAL.GetTimeout ();
        DIGITAL.SetTimeout(2.0);
        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);
        DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
        DIGITAL.DisconnectSyncRefs();
    }

    ~GlobalFlagTriggerTest()
    {
        DIGITAL.SetTimeout(m_timeout); // restore timeout
        DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
        DIGITAL.DisconnectSyncRefs();
    }

    void CheckPatternRunningAndAbort(unsigned int line)
    {
        IMPORT_UT_CONTEXT();

        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status); 
        if(status != DIGITAL_PATTERN_RUNNING) {
            std::stringstream msg;
            msg << " CheckPatternRunningAndAbort failed. Called from line " << line << std::endl;
            std:: cout << msg.str();
        }
        DIGITAL.AbortPattern();
    }
    
    void CheckPatternRunningWithoutAbort(unsigned int line)
    {
        IMPORT_UT_CONTEXT();

        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status); 
        if(status != DIGITAL_PATTERN_RUNNING) {
            std::stringstream msg;
            msg << " CheckPatternRunningWithoutAbort failed. Called from line " << line << std::endl;
            std:: cout << msg.str();
        }
    }

    void CheckPatternIdle(unsigned int line)
    {
        IMPORT_UT_CONTEXT();

        TMResultM result(DIGITAL.WaitForPatternResult(TM_PASS));
        CHECK_EQUAL(TM_PASS, result); 
        if(result != TM_PASS) {
            DIGITAL.AbortPattern();
            std::stringstream msg;
            msg << "CheckPatternIdle failed. Expected TM_PASS but was " << result << ". Called from line " << line << std::endl;
            std::cout << msg.str();
        }
    }
};

class GlobalFlag_PinType_TriggerTest01 : public GlobalFlagTriggerTest
{
public:

    // Verify that the pattern stays in an infinite loop 
    // if the pin-controlled SyncRef is not connected to the Global Flag.
    // Note: selecting TRIGGER_EDGE mode automatically selects the system clock // (33MHz) as the sync clock.
    GlobalFlag_PinType_TriggerTest01(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest01", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb1" : "Pat1_X2.lb1");
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
            DIGITAL.StartPattern(burst);
            CheckPatternRunningAndAbort(__LINE__);
        }
    }
};

class GlobalFlag_PinType_TriggerTest02 : public GlobalFlagTriggerTest
{
public:

    // Verify that the pattern exits the infinite loop 
    // when the pin-controlled SyncRef is connected to the Global Flag.
    GlobalFlag_PinType_TriggerTest02(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest02", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb1" : "Pat1_X2.lb1");
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
            DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternIdle(__LINE__);
        }
    }
};

class GlobalFlag_PinType_TriggerTest03 : public GlobalFlagTriggerTest
{
public:

    // Verify that DisconnectFlag works correctly with a pin-controlled SyncRef.
    GlobalFlag_PinType_TriggerTest03(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest03", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb1" : "Pat1_X2.lb1");
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
            DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternIdle(__LINE__);
            DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
            DIGITAL.StartPattern(burst);
            CheckPatternRunningAndAbort(__LINE__);
        }
    }
};

class GlobalFlag_PinType_TriggerTest06 : public GlobalFlagTriggerTest
{
public:

    // Verify that connecting a flat line user clock is harmless when 
    // the SyncRef trigger uses the system clock (33MHz) by using DIGITAL_TRIGGER_EDGE.
    GlobalFlag_PinType_TriggerTest06(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest06", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb1" : "Pat1_X2.lb1");
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
            DIGITAL.ConnectSyncRefClock(SyncRef1, P02[0], DIGITAL_CMP_VOH, EDGE_RISING);
            DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternIdle(__LINE__);
            std::stringstream bp;
            bp << "AfterBurst_GlobalFlag_Pat1_flatline_clock_" << burst;
            Breakpoint(bp.str());
        }
    }
};

class GlobalFlag_PinType_TriggerTest07 : public GlobalFlagTriggerTest
{
public:

    // Verify that the pattern stays in an infinite loop if:
    //   the pin-controlled SyncRef is connected to the Global Flag 
    //   the SyncRef trigger is connected using TRIGGER_PULSE mode 
    //   a flat line user sync clock is connected
    // Note: selecting TRIGGER_PULSE mode requires that a user sync clock 
    // be connected or the trigger will not pass through the TMBD 
    // and onto the SyncBus. Use of the 33MHz clock is not a hardware 
    // option in this mode.
    GlobalFlag_PinType_TriggerTest07(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest07", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb1" : "Pat1_X2.lb1");
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
            DIGITAL.ConnectSyncRefClock(SyncRef1, P02[0], DIGITAL_CMP_VOH, EDGE_RISING);
            DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternRunningAndAbort(__LINE__);
        }
    }
};

class GlobalFlag_PinType_TriggerTest08 : public GlobalFlagTriggerTest
{
public:

    // Verify that the pattern exits the infinite loop if:
    //	 the pin-controlled SyncRef is connected to the Global Flag
    //	 the SyncRef trigger is connected in TRIGGER_PULSE mode 
    //	 a toggling user sync clock is connected
    GlobalFlag_PinType_TriggerTest08(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest08", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb2" : "Pat1_X2.lb2");
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
            DIGITAL.ConnectSyncRefClock(SyncRef1, P02[0], DIGITAL_CMP_VOH, EDGE_RISING);
            DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternIdle(__LINE__);
            std::stringstream bp;
            bp << "AfterBurst_GlobalFlag_Pat1_toggling_clock_" << burst;
            Breakpoint(bp.str());
        }
    }
};

class GlobalFlag_PinType_TriggerTest10 : public GlobalFlagTriggerTest
{
public:

    // Verify that there is no order dependency 
    // between ConnectSyncRefTrigger and ConnectSyncRefClock
    GlobalFlag_PinType_TriggerTest10(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest10", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb2" : "Pat1_X2.lb2");
            DIGITAL.ConnectSyncRefClock(SyncRef1, P02[0], DIGITAL_CMP_VOH, EDGE_RISING);
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
            DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternIdle(__LINE__);
        }
    }
};

class GlobalFlag_PinType_TriggerTest11 : public GlobalFlagTriggerTest
{
public:

    // Verify that ConnectSyncRefTrigger(...DIGITAL_TRIGGER_LATCH) internally performs the behavior of 
    // DIGITAL.ClearSyncRefTriggerLatch() so that the user is not required to clear the latch before 
    // executing the first pattern burst but is required for subsequent bursts
    GlobalFlag_PinType_TriggerTest11(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest11", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb1" : "Pat1_X2.lb1");
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_LATCH);
            DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternIdle(__LINE__);
            DIGITAL.StartPattern(burst);
            CheckPatternRunningAndAbort(__LINE__);
            DIGITAL.ClearSyncRefTriggerLatch(SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternIdle(__LINE__);
        }
    }
};

class GlobalFlag_PinType_TriggerTest12 : public GlobalFlagTriggerTest
{
public:

    // Verify that connecting a flat line user clock is harmless when the SyncRef 
    // trigger uses the system clock (33MHz) by using DIGITAL_TRIGGER_LATCH.
    GlobalFlag_PinType_TriggerTest12(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;
            SubTestMsg stm("GlobalFlag_PinType_TriggerTest12", InstrType);
            const StringS burst(evx1 ? "Pat1_X1.lb1" : "Pat1_X2.lb1");
            DIGITAL.ConnectSyncRefTrigger(SyncRef1, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_LATCH);
            DIGITAL.ConnectSyncRefClock(SyncRef1, P02[0], DIGITAL_CMP_VOH, EDGE_RISING);
            DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef1);
            DIGITAL.StartPattern(burst);
            CheckPatternIdle(__LINE__);
        }
    }
};

class GlobalFlag_PatType_TriggerTest01 : public GlobalFlagTriggerTest
{
public:

    // Verify that the pattern stays in an infinite loop if the 
    // pattern-controlled SyncRef is not connected to the Global Flag.
    GlobalFlag_PatType_TriggerTest01(bool evx1)
    {
        SubTestMsg stm("GlobalFlag_PatType_TriggerTest01");
        const StringS burst(evx1 ? "Pat2_X1" : "Pat2_X2");
        DIGITAL.ConnectSyncRefs(burst);
        DIGITAL.StartPattern(burst);
        CheckPatternRunningAndAbort(__LINE__);
        Breakpoint("AfterBurst_GlobalFlag_PatType_TriggerTest01");
    }
};

class GlobalFlag_PatType_TriggerTest02 : public GlobalFlagTriggerTest
{
public:

    // Verify that the pattern exits the infinite loop 
    // when the pattern-controlled SyncRef is connected to the Global Flag.
    GlobalFlag_PatType_TriggerTest02(bool evx1)
    {
        SubTestMsg stm("GlobalFlag_PatType_TriggerTest02");
        const StringS burst(evx1 ? "Pat2_X1" : "Pat2_X2");
        DIGITAL.ConnectSyncRefs(burst);
        DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRefPat);
        DIGITAL.StartPattern(burst);
        CheckPatternIdle(__LINE__);
        Breakpoint("AfterBurst_GlobalFlag_PatType_TriggerTest02");
    }
};

class GlobalFlag_PatType_TriggerTest03 : public GlobalFlagTriggerTest
{
public:

    // Verify that DisconnectFlag works correctly with a pattern-controlled SyncRef.
    GlobalFlag_PatType_TriggerTest03(bool evx1)
    {
        SubTestMsg stm("GlobalFlag_PatType_TriggerTest03");
        const StringS burst(evx1 ? "Pat2_X1" : "Pat2_X2");
        DIGITAL.ConnectSyncRefs(burst);
        DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRefPat);
        DIGITAL.StartPattern(burst);
        CheckPatternIdle(__LINE__);
        Breakpoint("AfterBurst_GlobalFlag_PatType_TriggerTest03");

        DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
        DIGITAL.StartPattern(burst);
        CheckPatternRunningAndAbort(__LINE__);
    }
};

class GlobalFlag_Cpu_TriggerTest01 : public GlobalFlagTriggerTest
{
public:

    // Verify that the pattern exits the infinite loop 
    // when receiving a CPU trigger from a SYSTRIGOUT pin.
    GlobalFlag_Cpu_TriggerTest01(bool evx1)
    {
        SubTestMsg stm("GlobalFlag_Cpu_TriggerTest01");
        const StringS SyncRef3 = "SyncRef3";
        const StringS burst(evx1 ? "Pat3_X1" : "Pat3_X2");
        SYS.ConnectSyncRef(SysTrigOut1, SyncRef3);
        DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef3);
        DIGITAL.StartPattern(burst);
        CheckPatternRunningWithoutAbort(__LINE__);

        SYS.GenerateTrigger(SysTrigOut1);
        CheckPatternIdle(__LINE__);

        SYS.DisconnectSyncRef(SysTrigOut1);
    }
};

//------------------------------------------------------------------------------
// Test Suite 2: SysDestPinTriggerTest
//
// The purpose of this Test Suite is to validate SyncRefs with SYSTRIGIN destination pins. 
//
// The test uses the 8 SYSTRIGIN pins which are available on all systems. 
//
// The test verifies that the destination pin is triggered if and only if 
// it is connected correctly and a trigger occurs via a pattern execution.
//
// It verifies both pin based and pattern based triggers.
//------------------------------------------------------------------------------

class SysDestPin_PinType_TriggerTest
{
public:
    SysDestPin_PinType_TriggerTest(bool evx1, unsigned int trigBitField) 
        : m_trigBitField(trigBitField), m_currTrigBitField(0)
    {
        IMPORT_UT_CONTEXT();

        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;

            std::stringstream subtest;
            subtest << "SysDestPin_PinType_TriggerTest " << std::bitset<8>(trigBitField) << " evx" << (evx1 ? "1" : "2");
            SubTestMsg stm(subtest.str(), InstrType);

            Init(type);
            for(auto itr(m_bursts.begin()), etr(m_bursts.end()); itr != etr; ++itr) {
                unsigned int burstNum(*itr);
                std::stringstream burst;
                if(evx1)
                    burst << "PatternBurst_Pat4_X1_" << std::bitset<8>(burstNum);
                else
                    burst << "PatternBurst_Pat4_X2_" << std::bitset<8>(burstNum);

                SYS.ClearTrigger(AllSysTrigIn);

                CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn1, simFBoolM1D));
                CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn2, simFBoolM1D));
                CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn3, simFBoolM1D));
                CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn4, simFBoolM1D));
                CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn5, simFBoolM1D));
                CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn6, simFBoolM1D));
                CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn7, simFBoolM1D));
                CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn8, simFBoolM1D));

                DIGITAL.TestPattern(StringS(burst.str().c_str()), true, TM_PASS);
                CheckTriggerState(burstNum);

                std::stringstream bp;
                bp << "AfterBurst_SysDestPin_PinType_" << burst.str();
                Breakpoint(bp.str().c_str());
            }
            Disconnect();
        }
    }

private:
    unsigned int m_trigBitField;
    unsigned int m_currTrigBitField;
    bool m_EvnTrigs;
    bool m_OddTrigs;
    std::vector<unsigned int> m_bursts;

    void Init(int type)
    {
        IMPORT_UT_CONTEXT();

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);
        DIGITAL.DisconnectSyncRefs();
        m_bursts.clear();
        // Check the burst with no triggers and the 2 bursts with a single trigger for each of the SYSTRIGIN pins
        m_bursts.push_back(0); // 00000000
        m_currTrigBitField = 0;
        switch(type) {
        case 0 : // FX1 pins
            m_bursts.push_back(0x01); // 00000001
            m_bursts.push_back(0x02); // 00000010
            m_currTrigBitField = m_trigBitField & 0x03;
            break;
        case 1 : // FX2 pins
            m_bursts.push_back(0x04); // 00000100
            m_bursts.push_back(0x08); // 00001000
            m_currTrigBitField = m_trigBitField & 0x0c;
            break;
        case 2 : // FXHV pins
            m_bursts.push_back(0x10); // 00010000
            m_bursts.push_back(0x20); // 00100000
            m_currTrigBitField = m_trigBitField & 0x30;
            break;
        case 3 : // FXHS pins
            m_bursts.push_back(0x40); // 01000000
            m_bursts.push_back(0x80); // 10000000
            m_currTrigBitField = m_trigBitField & 0xc0;
            break;
        }

        // ConnectSyncRefTrigger for only the trigger(s) being tested
        m_EvnTrigs = m_OddTrigs = false;
        for(int trig(0); trig<8; ++trig) {
            if((1 << trig) & m_currTrigBitField) { // 0x00 .. 0xFF
                if (trig%2 == 0)
                    m_EvnTrigs = true;
                else
                    m_OddTrigs = true;
            }
        }

        if(m_EvnTrigs) {
            DIGITAL.ConnectSyncRefTrigger(SyncRefPin0, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
            SYS.ConnectSyncRef(EvnSysTrigIn, SyncRefPin0);
        }

        if(m_OddTrigs) {
            DIGITAL.ConnectSyncRefTrigger(SyncRefPin1, P01[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);
            SYS.ConnectSyncRef(OddSysTrigIn, SyncRefPin1);
        }
    }

    void Disconnect()
    {
        SYS.DisconnectSyncRef(SysTrigIn1);
        SYS.DisconnectSyncRef(SysTrigIn2);
        SYS.DisconnectSyncRef(SysTrigIn3);
        SYS.DisconnectSyncRef(SysTrigIn4);
        SYS.DisconnectSyncRef(SysTrigIn5);
        SYS.DisconnectSyncRef(SysTrigIn6);
        SYS.DisconnectSyncRef(SysTrigIn7);
        SYS.DisconnectSyncRef(SysTrigIn8);

        DIGITAL.DisconnectSyncRefs();
    }

    void CheckTriggerState(unsigned int burstNum)
    {
        IMPORT_UT_CONTEXT();

        bool burstOnCurPins(burstNum & m_currTrigBitField);
        bool burstOnEvnPins(burstNum & 0x55);

        bool expStateEvnSysTrig(burstOnCurPins &&  burstOnEvnPins);
        bool expStateOddSysTrig(burstOnCurPins && !burstOnEvnPins);

        UTL::BoolM1D actState1(SYS.ReadTriggerState(SysTrigIn1, (expStateOddSysTrig ? simTBoolM1D : simFBoolM1D) ));
        UTL::BoolM1D actState2(SYS.ReadTriggerState(SysTrigIn2, (expStateEvnSysTrig ? simTBoolM1D : simFBoolM1D) ));
        UTL::BoolM1D actState3(SYS.ReadTriggerState(SysTrigIn3, (expStateOddSysTrig ? simTBoolM1D : simFBoolM1D) ));
        UTL::BoolM1D actState4(SYS.ReadTriggerState(SysTrigIn4, (expStateEvnSysTrig ? simTBoolM1D : simFBoolM1D) ));
        UTL::BoolM1D actState5(SYS.ReadTriggerState(SysTrigIn5, (expStateOddSysTrig ? simTBoolM1D : simFBoolM1D) ));
        UTL::BoolM1D actState6(SYS.ReadTriggerState(SysTrigIn6, (expStateEvnSysTrig ? simTBoolM1D : simFBoolM1D) ));
        UTL::BoolM1D actState7(SYS.ReadTriggerState(SysTrigIn7, (expStateOddSysTrig ? simTBoolM1D : simFBoolM1D) ));
        UTL::BoolM1D actState8(SYS.ReadTriggerState(SysTrigIn8, (expStateEvnSysTrig ? simTBoolM1D : simFBoolM1D) ));

        CHECK_EQUAL(expStateOddSysTrig, actState1);
        CHECK_EQUAL(expStateEvnSysTrig, actState2);
        CHECK_EQUAL(expStateOddSysTrig, actState3);
        CHECK_EQUAL(expStateEvnSysTrig, actState4);
        CHECK_EQUAL(expStateOddSysTrig, actState5);
        CHECK_EQUAL(expStateEvnSysTrig, actState6);
        CHECK_EQUAL(expStateOddSysTrig, actState7);
        CHECK_EQUAL(expStateEvnSysTrig, actState8);
    }
};

class SysDestPin_PatType_TriggerTest
{
public:

    // Verify that the SyncRef destination pin is triggered 
    // if and only if the pattern execution generates a pattern trigger for that pin.
    SysDestPin_PatType_TriggerTest(bool evx1)
    {
        IMPORT_UT_CONTEXT();

        SubTestMsg stm("SysDestPin_PatType_TriggerTest 00000001");
        const StringS burst(evx1 ? "Pat5_X1" : "Pat5_X2");

        DIGITAL.ConnectSyncRefs(burst);
        SYS.ConnectSyncRef(SysTrigIn1, SyncRefPat);
        SYS.ClearTrigger(SysTrigIn1);
        CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn1, simFBoolM1D));

        DIGITAL.TestPattern(burst, true, TM_PASS);

        CHECK_EQUAL(true, SYS.ReadTriggerState(SysTrigIn1, simTBoolM1D));

        DIGITAL.DisconnectSyncRefs();
        SYS.DisconnectSyncRef(SysTrigIn1);
    }
};

//------------------------------------------------------------------------------
// Test Suite 3: OviDestPinTriggerTest
//
// The purpose of this Test Suite is to validate SyncRefs with ovi destination pins. 
//
// The test verifies that the destination pin is triggered if and only if 
// it is connected correctly and a trigger occurs via a pattern execution.
//
// It verifies pin and pattern based triggers.
//------------------------------------------------------------------------------

class OviDestPin_PinType_TriggerTest
{
public:
    
    OviDestPin_PinType_TriggerTest(bool evx1)
    {
        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;

            SubTestMsg stm("OviDestPin_PinType_TriggerTest", InstrType);
            for(int numTrigs(1); numTrigs<=4; ++numTrigs) {
                CheckPinTypeTriggers(evx1, numTrigs, __LINE__);
            }
        }
    }

protected:

    void CheckPinTypeTriggers(bool evx1, int numTrigs, unsigned int line)
    {
        IMPORT_UT_CONTEXT();

        std::stringstream burst;
        if(evx1)
            burst << "PatternBurst_Pat6_X1_" << numTrigs << "_pin_trig";
        else
            burst << "PatternBurst_Pat6_X2_" << numTrigs << "_pin_trig";

        DIGITAL.SetTimeout(1.5);

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);
        DIGITAL.ConnectSyncRefTrigger(SyncRefPin, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);

        VI.SetInvalidMeasureValue(OVI_1, -1);
        VI.SetTimeout(1.5);
        VI.SetClampsI(OVI_1, 100 mA, -100 mA);
        VI.ForceV(OVI_1, 2 V);
        VI.Gate(OVI_1, VI_GATE_ON);
        VI.ConnectMeasureTrigger(OVI_1, VI_TRIGGER_STEP, SyncRefPin);
        VI.ClearMeasurements(OVI_1);
        VI.StartMeasure(OVI_1, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5.0, numTrigs, UTL_VOID);

        DIGITAL.TestPattern(StringS(burst.str().c_str()), true, TM_PASS);

		UnsignedM1D actCount;
        VI.ReadMeasureCount(OVI_1, actCount, FloatM(numTrigs));
        CHECK_EQUAL(numTrigs, actCount);

        FloatM2D measureResult(OVI_1.GetNumPins(), numTrigs);
        VI.ReadMeasureSamples(OVI_1, measureResult, FloatM(0));
        CHECK(measureResult[0].AllNotEqual(-1));

        std::stringstream bp;
        bp << "AfterBurst_CheckPinTypeTriggers_" << burst.str();
        Breakpoint(bp.str().c_str());

        VI.ClearMeasurements(OVI_1);
        VI.DisconnectMeasureTrigger(OVI_1, VI_TRIGGER_STEP);
        VI.Gate(OVI_1, VI_GATE_OFF_LOZ);
        VI.ForceV (OVI_1, 0 V);
        VI.Disconnect(OVI_1);

        DIGITAL.DisconnectSyncRefs();
    }
};

class OviDestPin_PatType_TriggerTest
{
public:
    
    OviDestPin_PatType_TriggerTest(bool evx1)
    {
        SubTestMsg stm("OviDestPin_PatType_TriggerTest");
        for(int numTrigs(1); numTrigs<=4; ++numTrigs) {
            CheckPatTypeTriggers(evx1, numTrigs, __LINE__);
        }
    }

protected:

    void CheckPatTypeTriggers(bool evx1, int numTrigs, unsigned int line)
    {
        IMPORT_UT_CONTEXT();

        std::stringstream burst;
        if(evx1)
            burst << "PatternBurst_Pat6_X1_" << numTrigs << "_pat_trig";
        else
            burst << "PatternBurst_Pat6_X2_" << numTrigs << "_pat_trig";

        DIGITAL.SetTimeout(1.5);

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);
        DIGITAL.ConnectSyncRefs(StringS(burst.str().c_str()));

        VI.SetInvalidMeasureValue(OVI_1, -1);
        VI.SetTimeout(1.5);
        VI.SetClampsI(OVI_1, 100 mA, -100 mA);
        VI.ForceV(OVI_1, 2 V);
        VI.Gate(OVI_1, VI_GATE_ON);
        VI.ConnectMeasureTrigger(OVI_1, VI_TRIGGER_STEP, SyncRefPat);
        VI.ClearMeasurements(OVI_1);
        VI.StartMeasure(OVI_1, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5.0, numTrigs, UTL_VOID);

        DIGITAL.TestPattern(StringS(burst.str().c_str()), true, TM_PASS);

		UnsignedM1D actCount;
        VI.ReadMeasureCount(OVI_1, actCount, FloatM(numTrigs));
        CHECK_EQUAL(numTrigs, actCount);

        FloatM2D measureResult(OVI_1.GetNumPins(), numTrigs);
        VI.ReadMeasureSamples(OVI_1, measureResult, FloatM(0));
        CHECK(measureResult[0].AllNotEqual(-1));

        VI.ClearMeasurements(OVI_1);
        VI.DisconnectMeasureTrigger(OVI_1, VI_TRIGGER_STEP);
        VI.Gate(OVI_1, VI_GATE_OFF_LOZ);
        VI.ForceV (OVI_1, 0 V);
        VI.Disconnect(OVI_1);

        DIGITAL.DisconnectSyncRefs();
    }
};

//------------------------------------------------------------------------------
// Test Suite 4: MixDestPin_MixType_TriggerTest
//
// The purpose of this Test Suite is to validate SyncRefs with ovi and systrigin destination pins. 
//
// The test verifies that the destination pin is triggered if and only if 
// it is connected correctly and a trigger occurs via a pattern execution.
//
// It verifies pin and pattern based triggers executed from a single pattern burst.
//------------------------------------------------------------------------------

class MixDestPin_MixType_TriggerTest
{
public:
    
    MixDestPin_MixType_TriggerTest(bool evx1)
    {
        IMPORT_UT_CONTEXT();

        for(int type(0); type<4; ++type) { // FX1, FX2, FXHV, FXHS
            if(!InitGlobals(type))
                continue;

            SubTestMsg stm("MixDestPin_MixType_TriggerTest", InstrType);

            const StringS burst(evx1 ? "Pat7_X1" : "Pat7_X2");
            const unsigned int numTrigs(2);

            DIGITAL.SetTimeout(1.5);

            DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
            DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);
            DIGITAL.ConnectSyncRefs(burst);
            DIGITAL.ConnectSyncRefTrigger(SyncRefPin, P00[0], DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);

            SYS.ConnectSyncRef(SysTrigIn1, SyncRefPin);

            VI.SetInvalidMeasureValue(OVI_1, -1);
            VI.SetTimeout(1.5);
            VI.SetClampsI(OVI_1, 100 mA, -100 mA);
            VI.ForceV(OVI_1, 2 V);
            VI.Gate(OVI_1, VI_GATE_ON);
            VI.ConnectMeasureTrigger(OVI_1, VI_TRIGGER_STEP, SyncRefPat);
            VI.ClearMeasurements(OVI_1);
            VI.StartMeasure(OVI_1, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5.0, numTrigs, UTL_VOID);

            SYS.ClearTrigger(SysTrigIn1);
            CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn1, simFBoolM1D));

            DIGITAL.TestPattern(burst, true, TM_PASS);

            UnsignedM1D actCount;
            VI.ReadMeasureCount(OVI_1, actCount, FloatM(numTrigs));
            CHECK_EQUAL(numTrigs, actCount);

            FloatM2D measureResult(OVI_1.GetNumPins(), numTrigs);
            VI.ReadMeasureSamples(OVI_1, measureResult, FloatM(0));
            CHECK(measureResult[0].AllNotEqual(-1));

            CHECK_EQUAL(true, SYS.ReadTriggerState(SysTrigIn1, simTBoolM1D));

            std::stringstream bp;
            bp << "AfterBurst_MixDestPin_MixType_" << burst;
            Breakpoint(bp.str());

            VI.ClearMeasurements(OVI_1);
            VI.DisconnectMeasureTrigger(OVI_1, VI_TRIGGER_STEP);
            VI.Gate(OVI_1, VI_GATE_OFF_LOZ);
            VI.ForceV (OVI_1, 0 V);
            VI.Disconnect(OVI_1);

            SYS.DisconnectSyncRef(SysTrigIn1);

            DIGITAL.DisconnectSyncRefs();
        }
    }
};

//------------------------------------------------------------------------------
// HUT Tests begin here
//------------------------------------------------------------------------------

// This must be the first test
TEST (LoadBoardCheck)
{
    UT_LoadBoardInfo(); // print installed load board
}

// This must be the second test
TEST(InitializeBoardCount)
{
    TestMsg tm("InitializeBoardCount");

    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };

    BoolS slot_valid;
    nFX1 = 0; nFX2 = 0; nFXHV = 0; nFXHS = 0;
    for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
        BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
        if (slot_valid == true) {
            if      (bd.PartName == "TH_PECFX")  { ++nFX1; }
            else if (bd.PartName == "TH_PECFX2") { ++nFX2; }
            else if (bd.PartName == "TH_PECHV")  { ++nFXHV; }
            else if (bd.PartName == "TH_PECHS")  { ++nFXHS; }
        }
    }
    CHECK(nFX1+nFX2+nFXHV+nFXHS > 1);
}

TEST(GlobalFlag_PinType_TriggerTest_X1)
{
    OpVar var("EnaGlobalFlag_PinType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("GlobalFlag_PinType_TriggerTest_X1");

    if (!HwSupportPinBasedTriggers()) {
        std::cout << "Error: Tester lacks version of TMBD to check pin-based triggers." << std::endl;
        CHECK(false);
        return;
    }

    UnitTestSetupObjects setupObjects("TestGroup1_X1", "DCMask", "ACMask", "FuncLevel","PatternSetup1_X1","SyncTable1");
    CHECK(setupObjects.Valid());

    GlobalFlag_PinType_TriggerTest01(true);
    GlobalFlag_PinType_TriggerTest02(true);
    GlobalFlag_PinType_TriggerTest03(true);
    GlobalFlag_PinType_TriggerTest06(true);
    GlobalFlag_PinType_TriggerTest07(true);
    GlobalFlag_PinType_TriggerTest08(true);
    GlobalFlag_PinType_TriggerTest10(true);
    GlobalFlag_PinType_TriggerTest11(true);
    GlobalFlag_PinType_TriggerTest12(true);
}

TEST(GlobalFlag_PinType_TriggerTest_X2)
{
    OpVar var("EnaGlobalFlag_PinType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("GlobalFlag_PinType_TriggerTest_X2");

    if (!HwSupportPinBasedTriggers()) {
        std::cout << "Error: Tester lacks version of TMBD to check pin-based triggers." << std::endl;
        CHECK(false);
        return;
    }

    UnitTestSetupObjects setupObjects("TestGroup1_X2", "DCMask", "ACMask", "FuncLevel","PatternSetup1_X2","SyncTable1");
    CHECK(setupObjects.Valid());

    GlobalFlag_PinType_TriggerTest01(false);
    GlobalFlag_PinType_TriggerTest02(false);
    GlobalFlag_PinType_TriggerTest03(false);
    GlobalFlag_PinType_TriggerTest06(false);
    GlobalFlag_PinType_TriggerTest07(false);
    GlobalFlag_PinType_TriggerTest08(false);
    GlobalFlag_PinType_TriggerTest10(false);
    GlobalFlag_PinType_TriggerTest11(false);
    GlobalFlag_PinType_TriggerTest12(false);
}

TEST(GlobalFlag_PatType_TriggerTest_X1)
{
    OpVar var("EnaGlobalFlag_PatType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("GlobalFlag_PatType_TriggerTest_X1");

    UnitTestSetupObjects setupObjects("TestGroup6_X1", "DCMask", "ACMask", "FuncLevel","PatternSetup6_X1","SyncTable6");
    CHECK(setupObjects.Valid());

    GlobalFlag_PatType_TriggerTest01(true);
    GlobalFlag_PatType_TriggerTest02(true);
    GlobalFlag_PatType_TriggerTest03(true);
}

TEST(GlobalFlag_PatType_TriggerTest_X2)
{
    OpVar var("EnaGlobalFlag_PatType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("GlobalFlag_PatType_TriggerTest_X2");

    UnitTestSetupObjects setupObjects("TestGroup6_X2", "DCMask", "ACMask", "FuncLevel","PatternSetup6_X2","SyncTable6");
    CHECK(setupObjects.Valid());

    GlobalFlag_PatType_TriggerTest01(false);
    GlobalFlag_PatType_TriggerTest02(false);
    GlobalFlag_PatType_TriggerTest03(false);
}

TEST(GlobalFlag_Cpu_TriggerTest_X1)
{
    OpVar var("EnaGlobalFlag_Cpu_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("GlobalFlag_Cpu_TriggerTest_X1");

    UnitTestSetupObjects setupObjects("TestGroup1_X1", "DCMask", "ACMask", "FuncLevel","PatternSetup1_X1","SyncTable1");
    CHECK(setupObjects.Valid());

    GlobalFlag_Cpu_TriggerTest01(true);
}

TEST(GlobalFlag_Cpu_TriggerTest_X2)
{
    OpVar var("EnaGlobalFlag_Cpu_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("GlobalFlag_Cpu_TriggerTest_X2");

    UnitTestSetupObjects setupObjects("TestGroup1_X2", "DCMask", "ACMask", "FuncLevel","PatternSetup1_X2","SyncTable1");
    CHECK(setupObjects.Valid());

    GlobalFlag_Cpu_TriggerTest01(false);
}

TEST(SysDestPin_PinType_TriggerTest_X1)
{
    OpVar var("EnaSysDestPin_PinType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("SysDestPin_PinType_TriggerTest_X1");

    if (!HwSupportPinBasedTriggers()) {
        std::cout << "Error: Tester lacks version of TMBD to check pin-based triggers." << std::endl;
        CHECK(false);
        return;
    }

    UnitTestSetupObjects setupObjects("TestGroup2_X1", "DCMask", "ACMask", "FuncLevel","PatternSetup2_X1", "SyncTable2");
    CHECK(setupObjects.Valid());

    SysDestPin_PinType_TriggerTest(true, 0x00);
    SysDestPin_PinType_TriggerTest(true, 0x01);
    SysDestPin_PinType_TriggerTest(true, 0x02);
    SysDestPin_PinType_TriggerTest(true, 0x04);
    SysDestPin_PinType_TriggerTest(true, 0x08);
    SysDestPin_PinType_TriggerTest(true, 0x10);
    SysDestPin_PinType_TriggerTest(true, 0x20);
    SysDestPin_PinType_TriggerTest(true, 0x40);
    SysDestPin_PinType_TriggerTest(true, 0x80);
}

TEST(SysDestPin_PinType_TriggerTest_X2)
{
    OpVar var("EnaSysDestPin_PinType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("SysDestPin_PinType_TriggerTest_X2");

    if (!HwSupportPinBasedTriggers()) {
        std::cout << "Error: Tester lacks version of TMBD to check pin-based triggers." << std::endl;
        CHECK(false);
        return;
    }

    UnitTestSetupObjects setupObjects("TestGroup2_X2", "DCMask", "ACMask", "FuncLevel","PatternSetup2_X2", "SyncTable2");
    CHECK(setupObjects.Valid());

    SysDestPin_PinType_TriggerTest(false, 0x00);
    SysDestPin_PinType_TriggerTest(false, 0x01);
    SysDestPin_PinType_TriggerTest(false, 0x02);
    SysDestPin_PinType_TriggerTest(false, 0x04);
    SysDestPin_PinType_TriggerTest(false, 0x08);
    SysDestPin_PinType_TriggerTest(false, 0x10);
    SysDestPin_PinType_TriggerTest(false, 0x20);
    SysDestPin_PinType_TriggerTest(false, 0x40);
    SysDestPin_PinType_TriggerTest(false, 0x80);
}

TEST(SysDestPin_PatType_TriggerTest_X1)
{
    OpVar var("EnaSysDestPin_PatType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("SysDestPin_PatType_TriggerTest_X1");

    UnitTestSetupObjects setupObjects("TestGroup3_X1", "DCMask", "ACMask", "FuncLevel","PatternSetup3_X1", "SyncTable3");
    CHECK(setupObjects.Valid());

    SysDestPin_PatType_TriggerTest(true);
}

TEST(SysDestPin_PatType_TriggerTest_X2)
{
    OpVar var("EnaSysDestPin_PatType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("SysDestPin_PatType_TriggerTest_X2");

    UnitTestSetupObjects setupObjects("TestGroup3_X2", "DCMask", "ACMask", "FuncLevel","PatternSetup3_X2", "SyncTable3");
    CHECK(setupObjects.Valid());

    SysDestPin_PatType_TriggerTest(false);
}

TEST(OviDestPin_PinType_TriggerTest_X1)
{
    OpVar var("EnaOviDestPin_PinType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("OviDestPin_PinType_TriggerTest_X1");

    if (!HwSupportPinBasedTriggers()) {
        std::cout << "Error: Tester lacks version of TMBD to check pin-based triggers." << std::endl;
        CHECK(false);
        return;
    }

    UnitTestSetupObjects setupObjects("TestGroup4_X1", "DCMask", "ACMask", "FuncLevel","PatternSetup4_X1", "SyncTable4");
    CHECK(setupObjects.Valid());

    OviDestPin_PinType_TriggerTest(true);
}

TEST(OviDestPin_PinType_TriggerTest_X2)
{
    OpVar var("EnaOviDestPin_PinType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("OviDestPin_PinType_TriggerTest_X2");

    if (!HwSupportPinBasedTriggers()) {
        std::cout << "Error: Tester lacks version of TMBD to check pin-based triggers." << std::endl;
        CHECK(false);
        return;
    }

    UnitTestSetupObjects setupObjects("TestGroup4_X2", "DCMask", "ACMask", "FuncLevel","PatternSetup4_X2", "SyncTable4");
    CHECK(setupObjects.Valid());

    OviDestPin_PinType_TriggerTest(false);
}

TEST(OviDestPin_PatType_TriggerTest_X1)
{
    OpVar var("EnaOviDestPin_PatType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("OviDestPin_PatType_TriggerTest_X1");

    UnitTestSetupObjects setupObjects("TestGroup4_X1", "DCMask", "ACMask", "FuncLevel","PatternSetup4_X1", "SyncTable4");
    CHECK(setupObjects.Valid());

    OviDestPin_PatType_TriggerTest(true);
}

TEST(OviDestPin_PatType_TriggerTest_X2)
{
    OpVar var("EnaOviDestPin_PatType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("OviDestPin_PatType_TriggerTest_X2");

    UnitTestSetupObjects setupObjects("TestGroup4_X2", "DCMask", "ACMask", "FuncLevel","PatternSetup4_X2", "SyncTable4");
    CHECK(setupObjects.Valid());

    OviDestPin_PatType_TriggerTest(false);
}

TEST(MixDestPin_MixType_TriggerTest_X1)
{
    OpVar var("EnaMixDestPin_MixType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("MixDestPin_MixType_TriggerTest_X1");

    if (!HwSupportPinBasedTriggers()) {
        std::cout << "Error: Tester lacks version of TMBD to check pin-based triggers." << std::endl;
        CHECK(false);
        return;
    }

    UnitTestSetupObjects setupObjects("TestGroup5_X1", "DCMask", "ACMask", "FuncLevel","PatternSetup5_X1", "SyncTable5");
    CHECK(setupObjects.Valid());

    MixDestPin_MixType_TriggerTest(true);
}

TEST(MixDestPin_MixType_TriggerTest_X2)
{
    OpVar var("EnaMixDestPin_MixType_TriggerTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestMsg tm("MixDestPin_MixType_TriggerTest_X2");

    if (!HwSupportPinBasedTriggers()) {
        std::cout << "Error: Tester lacks version of TMBD to check pin-based triggers." << std::endl;
        CHECK(false);
        return;
    }

    UnitTestSetupObjects setupObjects("TestGroup5_X2", "DCMask", "ACMask", "FuncLevel","PatternSetup5_X2", "SyncTable5");
    CHECK(setupObjects.Valid());

    MixDestPin_MixType_TriggerTest(false);
}
