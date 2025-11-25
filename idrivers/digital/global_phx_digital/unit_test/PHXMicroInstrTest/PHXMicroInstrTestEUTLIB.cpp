/////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Tom Lamson
// Module:      PHXMicroInstrTestEUTLIB.cpp
//
// Description:
//      External unit test for testing Diamond PatternBurst operation.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class


#include <unit_test/LtxUtso.h>


// ---------------------------------------------------------------------------
TEST(PHXTestMicroInstr)
{
    cout << "----------------------------------" << endl;
    cout << "  Start of Micro Instructions tests" << std::endl;
    cout << "----------------------------------" << endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid() == false) return;

    PinML pins("AllPins");
    DIGITAL.SetTimeout(2);

    TMResultM results;
    BoolM flags;
    BoolM status;

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    cout << "----------------------------------" << endl;
    cout << "  Testing micro instructions: RPT" << endl;
    cout << "----------------------------------" << endl;

    // Test for <RPT 1>, <RPT 10000>, <RPT 10000000>,
    // Test fpr RPT command on first and last line of pattern.
    // NOte that RPT on last line of pattern will act like no-op
    // TODO: Note that currently I cannot test a repeat count of greater than
    // 12,000 consistently

    results = DIGITAL.TestPattern(StringS("InstrRpt1_Burst"), true, UTL_VOID); // Simulated value == UTL_VOID will force it to call the physical driver
    CHECK(results == TM_PASS); // should always pass in simulation

    cout << "------------------------------------" << endl;
    cout << "  Testing micro instruction RPT_CPU" << endl;
    cout << "------------------------------------" << endl;

    // test for RPT 1, RPT midrange, and RPT max

    DIGITAL.StartPattern(StringS("InstrRptCPU_Burst"));
    results = DIGITAL.WaitForPatternResult(UTL_VOID); // Simulated value == UTL_VOID will force it to call the digital driver
    CHECK(results == TM_PASS); // should always pass in simulation

    // wait for the CPU flag to be set, clear it, and wait for it to be clear
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
    CHECK(status == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
    CHECK(status == false);

    results = DIGITAL.WaitForPatternResult(UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "------------------------------------------------------------------" << endl;
    cout << "  Testing micro instructions: CLOOPA, CENDLOOPA, Flags F1, F2, F3 " << endl;
    cout << "------------------------------------------------------------------" << endl;

    // wait for F1 to be set, then clear it and wait for F1 to be clear
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
    CHECK(flags == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
    CHECK(flags == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
    CHECK(flags == false);

    DIGITAL.ExecutePattern(StringS("InstrFlags_Burst"));

    cout << "-------------------------------------------------------------" << endl;
    cout << " Testing micro instructions: LOOPA, ENDLOOPA, LOOPB, ENDLOOPB" << endl;
    cout << "----------------------------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrLoopAB_Burst"), true, UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "---------------------------------------------------" << endl;
    cout << " Testing micro instructions: LOOP_CPU, ENDLOOP_CPU" << endl;
    cout << "---------------------------------------------------" << endl;

    const int maxFails = 10;
    const bool enableDlog = true;

    results = DIGITAL.TestPattern(StringS("InstrLoopCPU_Burst"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, UTL_VOID);
    CHECK(results == TM_PASS);

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    CHECK(patternInfo.NumRecords == 1);
    CHECK(patternInfo.Burst != UTL_VOID);
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.BurstName != UTL_VOID);
    CHECK(patternInfo.Mode != UTL_VOID);
    CHECK(patternInfo.Result == TM_PASS);
    CHECK(patternInfo.Count != UTL_VOID);
    CHECK(patternInfo.VecOffset != UTL_VOID);
    CHECK(patternInfo.SourceFile != UTL_VOID);
    CHECK(patternInfo.SourceLine != UTL_VOID);
    CHECK(patternInfo.ScanRegister != UTL_VOID);
    CHECK(patternInfo.ScanBit != UTL_VOID);

    // check that datalog pin results are empty because of early exit due to "Loop on CPU flag"
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
    CHECK(patternPinInfo.NumRecords == 1);
    CHECK(patternPinInfo.Pins != UTL_VOID);
    CHECK(patternPinInfo.FailingPinsCount != UTL_VOID);
    CHECK(patternPinInfo.PinStatus != UTL_VOID);

    // advance past the LOOP_CPU pattern loop
    DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
    CHECK(status == false);

    // wait for pattern to complete, which should also perform delayed datalogging
    results = DIGITAL.WaitForPatternResult(UTL_VOID);
    CHECK(results == TM_PASS);

    // check that datalog results contain two fail records
    IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    CHECK(numPatInfoRecs == 1);

    // check that datalog pattern results contain two fail records
    patternInfo = DIGITAL.GetPatternInfo();
    CHECK(patternInfo.Burst != UTL_VOID);
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.BurstName == "InstrLoopCPU_Burst");
    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

    cout << "---------------------------------------------------------------------------------------" << endl;
    cout << "  Testing micro instructions: CLOOPA,CLOOPB,CENDLOOPA,CENDLOOPB,SETFLAG,F1/F2/F3 flags " << endl;
    cout << "---------------------------------------------------------------------------------------" << endl;

    DIGITAL.SetTimeout(1);
    DIGITAL.StartPattern(StringS("InstrCLoopAB_Burst"));

    // wait for F2 to be set, then clear it and wait for F2 to be clear
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
    CHECK(status == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
    CHECK(status == false);

    // wait for F2 to be set, then clear it and wait for F2 to be clear
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
    CHECK(status == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
    CHECK(status == false);

    results = DIGITAL.WaitForPatternResult(UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "------------------------------------------------------------" << endl;
    cout << " Testing micro instructions: COND,CJMP,F1/F2/F3 flags" << endl;
    cout << "------------------------------------------------------------" << endl;

    DIGITAL.StartPattern(StringS("InstrCJump_Burst"));

    // wait for F1 to be set, then clear it and wait for F1 to be clear
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(status == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
    CHECK(status == false);

    // wait for F2 to be set, then clear it and wait for F2 to be clear
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
    CHECK(status == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
    CHECK(status == false);

    // wait for F3 to be set, then clear it and wait for F3 to be clear
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
    CHECK(status == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
    CHECK(status == false);

    results = DIGITAL.WaitForPatternResult(UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "-----------------------------------------" << endl;
    cout << " Testing micro instructions: JMP (local)" << endl;
    cout << "-----------------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrJumpLocal_Burst"), true, UTL_VOID);
    CHECK(results == TM_PASS);

    // test "JMP ."
    DIGITAL.SetTimeout(2);
    DigitalPatternStatusM Status;

    DIGITAL.StartPattern(StringS("InstrJumpToDot_Burst"));
    TIME.Wait(1e-3);
    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_RUNNING);
    CHECK(Status == DIGITAL_PATTERN_RUNNING);

    DIGITAL.AbortPattern();
    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_IDLE);
    CHECK(Status == DIGITAL_PATTERN_IDLE);

    cout << "---------------------------------------------" << endl;
    cout << " Testing micro instructions: JUMP (external)" << endl;
    cout << "---------------------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrJumpExt_Burst"), true, UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "--------------------------------------" << endl;
    cout << " Testing micro instructions: STOP_IDLE" << endl;
    cout << "--------------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrStopIdle_Burst"), true, UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "------------------------------------------" << endl;
    cout << " Testing micro instructions: TC_ON, TC_OFF" << endl;
    cout << "------------------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrTcOnOff_Burst"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 10), true, UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "------------------------------------------" << endl;
    cout << " Testing micro instructions: FAIL_ON, FAIL_OFF" << endl;
    cout << "------------------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrFailOnOff_Burst"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 10), true, UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "----------------------------------------" << endl;
    cout << " Testing micro instructions: MatchVector" << endl;
    cout << "----------------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrMatchVector_Burst"), true, UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "-------------------------------------------------" << endl;
    cout << "Testing micro instructions: NEXT <Serial SendRef>" << endl;
    cout << "-------------------------------------------------" << endl;

    PinML ser_send_pin ("P0005");
    PinML ser_capt_pins ("P0005");

    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    // DEFINE
    UnsignedS SendMaxWords = 8;
    UnsignedS WordSize = 8;
    DIGITAL.DefineSerialSend(ser_send_pin, "ser_send", "serial_send_ref", SendMaxWords, WordSize, WORD_MSB_FIRST);

    //LOAD
    UnsignedM1D data(128);
    for(int i = 0; i< 8; i++) {
        data.SetValue(i,i);
    }
    DIGITAL.LoadSend ("ser_send", data);

    //START
    StringS1D DSPNames(1);
    DSPNames = "ser_send";
    DIGITAL.StartSend (DSPNames);

    results = DIGITAL.TestPattern(StringS("InstrNextSerialSend_Burst"), false, UTL_VOID);
    CHECK(results == TM_PASS);

    cout << "------------------------------------------------------" << endl;
    cout << "Testing micro instructions: NEXT <Parallel CaptureRef>" << endl;
    cout << "------------------------------------------------------" << endl;

    {
        PinML par_capt_pins ("P0027+P0028+P0029+P0030+P0031");

        DIGITAL.SetTimeout(2);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        UnsignedS MaxWords = 16;
        DIGITAL.DefineParallelCapture (par_capt_pins, "ParCapt", MaxWords);

        DIGITAL.StartCapture ("ParCapt");

        results = DIGITAL.TestPattern(StringS("InstrNextParCapt_Burst"), false, UTL_VOID);
        CHECK(results == TM_PASS);

        BoolM TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");
        CHECK(TimeoutStatus.AnyEqual(true) == false);

        TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");
        CHECK(TimeoutStatus.AnyEqual(true) == false);
    }

    cout << "----------------------------------------------------" << endl;
    cout << "Testing micro instructions: NEXT <Serial CaptureRef>" << endl;
    cout << "----------------------------------------------------" << endl;

    {
        UnsignedM1D expected_capture_data(8);

        expected_capture_data.SetValue(0, 0x0);
        expected_capture_data.SetValue(1, 0x1);
        expected_capture_data.SetValue(2, 0x2);
        expected_capture_data.SetValue(3, 0x3);
        expected_capture_data.SetValue(4, 0xfb);
        expected_capture_data.SetValue(5, 0xfa);
        expected_capture_data.SetValue(6, 0xf9);
        expected_capture_data.SetValue(7, 0xf8);

        PinML ser_capt_pins ("P0005");

        DIGITAL.SetTimeout(2);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        // DEFINE
        UnsignedS CaptMaxWords = 8;
        UnsignedS WordSize = 8;
        DIGITAL.DefineSerialCapture (ser_capt_pins, "serial_capture", "serial_capture_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);

        //START
        StringS1D DSPNames(1);

        DSPNames = "serial_capture";
        DIGITAL.StartCapture (DSPNames);

        //EXECUTE
        DIGITAL.ExecutePattern (StringS("InstrNextSerialCapt_Burst"));

        BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");
        CHECK(TimeoutStatus.AnyEqual(true) == false);

        //WAIT SERIAL CAPTURE
        TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");
        CHECK(TimeoutStatus.AnyEqual(true) == false);

        //READ SERIAL CAPTURE
        UnsignedM1D Capture;
        DIGITAL.ReadCapture ("serial_capture", Capture, expected_capture_data);

        for(int i = 0; i< 8; i++) {
            CHECK(Capture[i] == expected_capture_data[i]);
        }
    }


    cout << "----------------------------------" << endl;
    cout << "Testing micro instructions: HOLD  " << endl;
    cout << "----------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrHold_Burst"), true, UTL_VOID); // Simulated value == UTL_VOID will force it to call the physical driver
    CHECK(results == TM_PASS); // should always pass in simulation


    cout << "----------------------------------" << endl;
    cout << "  Testing micro instructions: TRIG" << endl;
    cout << "----------------------------------" << endl;

    results = DIGITAL.TestPattern(StringS("InstrTrig_Burst"), true, UTL_VOID);
    CHECK(results == TM_PASS); // should always pass in simulationresults = DIGITAL.TestPattern(StringS("InstrTrig_Burst"), true, UTL_VOID); // Simulated value == UTL_VOID will force it to call the physical driver



}

namespace {

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};

TEST(ResourceReportTest)
{
    cout << "---------------------------------------------" << endl;
    cout << " Start of Resource Report Test" << endl;
    cout << "---------------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    CheckReport("DigSetup");
}
