// *************************************************************************************
// This is an attempt to convert FUT developed by Niraj Rangwala to test Concurrent
//      Test (FUT_CTest_Rev4) features in Phoenix into EUT.
//
//      The original FUT has following files in its Application Library
//      which are copied (***AS IS***) together into single file for EUT purpose.
//      This file is compiled as Application Library (libPHXConcurrentTestFuncLIB.un.so)
//      and loaded as part of PreSetup() for EUT.
//
//      SimpleTests.cpp   CTestSampleTM.cpp   CTestWaitTM.cpp   PropertyCheck.cpp
//      SimpleLevelsTests.cpp   SimpleTimingTests.cpp   DynamicTests.cpp
//
//      ***This is needed for Test Groups in .uno(a) file to use custom methods in EUT/HUT environment***
//
// *************************************************************************************

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// *************************************************************************************
//  Module      : SimpleTests.cpp
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
#include <Unison.h>
#include <unistd.h>
#include <cstdio>

// ------------- External API which can be used by other library -------------
void AccumulateResults (TMResultM &test_result, TMResultM new_result, BoolS expect_fail) {
    // accumulates non-passing site results from new_result into passing sites in test_result
    SiteIter site_iter = ActiveSites.Begin();
    for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
        if (test_result[site_iter.GetValue()] == TM_PASS || test_result[site_iter.GetValue()] == TM_NOTEST) {
            switch (new_result[site_iter.GetValue()]) {
                case TM_PASS:
                case TM_FAIL:
                case TM_PARAM_FAIL:
                case TM_NOTEST:
                case TM_REPAIRABLE: 
                case TM_TIMEOUT: {
                    if ((expect_fail == true) && (RunTime.ConnectedToTester () == true)) {
                        if (new_result[site_iter.GetValue()] == TM_FAIL)
                            test_result[site_iter.GetValue()] = TM_PASS;
                        else if (new_result[site_iter.GetValue()] == TM_PASS)
                            test_result[site_iter.GetValue()] = TM_FAIL;
                        else
                            test_result[site_iter.GetValue()] = new_result[site_iter.GetValue()];
                    }
                    else if ((expect_fail == true) && (RunTime.ConnectedToTester () == false)) {
                        if (new_result[site_iter.GetValue()] == TM_FAIL)
                            test_result[site_iter.GetValue()] = TM_PASS;
                        else if (new_result[site_iter.GetValue()] == TM_PASS)
                            test_result[site_iter.GetValue()] = TM_FAIL;
                        else
                            test_result[site_iter.GetValue()] = new_result[site_iter.GetValue()];
                    }
                    else {
                        test_result[site_iter.GetValue()] = new_result[site_iter.GetValue()]; break;
                    }
                    break;
                }
                default:
                    break;
            }
        }
    }
}

// ------------- External API which can be used by other library -------------
TMResultM ExecBurst ()
{
    TMResultM pattern_result = TM_NOTEST;
    PatternSetup setup = RunTime.GetActivePatternSetup();
    if (setup.Valid()) {
        /* UDIG, PENDING : GetActivePatternBurst() is removed
        PatternBurst ActiveBurst = setup.GetActivePatternBurst();
        pattern_result = DIGITAL.TestPattern(ActiveBurst.GetName());
        */
    }
    return pattern_result;
}

// ------------- External API which can be used by other library -------------
void ConnectDigital (PinML Pins, BoolS connect)
{
    if (connect) {
        DIGITAL.Connect (Pins, DIGITAL_DCL_TO_DUT);
    }
    else {
        DIGITAL.Disconnect (Pins, DIGITAL_DCL_TO_DUT);
    }
}

// ------------- External API which can be used by other library -------------
void PrepDigital (PinML Pins, PinML ForceFailPins)
{
    DIGITAL.SetVil (Pins, 0V);
    DIGITAL.SetVih (Pins, 3V);
    DIGITAL.SetVol (Pins, 1.1V);
    DIGITAL.SetVoh (Pins, 1.9V);
    DIGITAL.SetVref (Pins, 1.5V);
    DIGITAL.SetIol (Pins, 4mA);
    DIGITAL.SetIoh (Pins, -4mA); 
    if (ForceFailPins != UTL_VOID) {
        DIGITAL.SetVol (ForceFailPins, -1V);
    }
}

// ------------- External API which can be used by other library -------------
TMResultM SyncConnectionOnly (const PinML &Pins, const StringS &SyncRef)
{
    VI.ConnectMeasureTrigger(Pins, VI_TRIGGER_STEP, SyncRef);
    VI.DisconnectMeasureTrigger(Pins, VI_TRIGGER_STEP);
    return TM_PASS;
}

// ------------- External API which can be used by other library -------------
TMResultM FuncBurst (PinML Pins, PinML TestPin, StringS BurstName, BoolS ExpectFuncFail) 
{   
    CallbackFunction CB(ExecBurst);             // Queue callback into system
    TMResultM test_result = TM_NOTEST, burst_result = TM_NOTEST;

    PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
    if (pattern_setup.Valid())
        pattern_setup.SetActivePins(TestPin);

    BoolS EnableDatalog = true;
    TMResultM SimResult ((ExpectFuncFail == true) ? TM_FAIL : TM_PASS);
    DigitalBurstModes Modes (DIGITAL_COLLECT_ALL_PINS, 10);
    burst_result = DIGITAL.TestPattern (BurstName, EnableDatalog, SimResult);
//    burst_result = DIGITAL.TestPattern (BurstName, Modes, EnableDatalog, SimResult);
    AccumulateResults (test_result, burst_result, ExpectFuncFail);
    
//    IntM numRecs = DIGITAL.GetNumPatternInfoRecs ();
//    DigitalPatternInfoStruct PatInfo = DIGITAL.GetPatternInfo ();
//    std::cout << "numRecs = " << numRecs << std::endl;
//    std::cout << "PatInfo = " << PatInfo.NumRecords << std::endl;
    
    IntS MinorID = RunTime.GetActiveTestBlockIndex() * 10000;
    DLOG.Functional (Pins, burst_result, UTL_VOID, UTL_VOID, UTL_VOID, MinorID, ER_PASS);

    static const char *BPName = "AfterTest";
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At FuncBurst (AfterTest) - ";
        UserStr += BurstName;
        UserStr += " Results: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff[8192];
            if (cnt++ > 0)
                UserStr += ", ";
            sprintf (buff, "SITE_%d = %s", *s1, (burst_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        }
        UserStr += "\n";
        RunTime.Breakpoint(BPName, UserStr);
    }
    return test_result;
}

// ------------- External API which can be used by other library -------------
TMResultM FuncBurstCTest (PinML Pins, PinML TestPin, StringS BurstName, IntS IgnoreCount, BoolS StopOnFail, DigitalCollectModeS CollectMode, IntS CollectSize, BoolS EnableDatalog, TMResultM ExpectedResult, IntS Phase) 
{
    if (!RunTime.ConnectedToTester())
        IgnoreCount = 0;

    TMResultM return_result = TM_NOTEST;
    if ((Phase == 0) || (Phase == 1)) {
        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        if (pattern_setup.Valid())
            pattern_setup.SetActivePins(TestPin);
        DIGITAL.StartPattern (BurstName, DigitalBurstModes(IgnoreCount, CollectMode, CollectSize), EnableDatalog);

        static const char *BPName2 = "AfterStart";
        if (RunTime.BreakpointActive(BPName2)) {
            StringS UserStr = "At FuncBurstCTest (AfterStart) - ";
            UserStr += BurstName;
            UserStr += " Results: ";
            int cnt = 0;
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                char buff[8192];
                if (cnt++ > 0)
                    UserStr += ", ";
                sprintf (buff, "SITE_%d = %s", *s1, "TM_NOTEST");
                UserStr += buff;
            }
            UserStr += "\n";
            RunTime.Breakpoint(BPName2, UserStr);
        }
    }

    if ((Phase == 0) || (Phase == 3)) {
        CallbackFunction CB(ExecBurst);             // Queue callback into system

        DIGITAL.SetTimeout (2);
        TMResultM test_result = DIGITAL.WaitForPatternResult (ExpectedResult);

        IntS MinorID = RunTime.GetActiveTestBlockIndex() * 10000;
        DLOG.Functional (Pins, test_result, UTL_VOID, UTL_VOID, UTL_VOID, MinorID, ER_PASS);

        return_result = TM_PASS;
        if (test_result != ExpectedResult) {
            std::cout << "FuncBurstCTest: BurstName = " << BurstName << std::endl;
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                if (test_result[*s1] != ExpectedResult[*s1]) {
                    std::cout << "Site " << *s1 << " Pass/Fail status = " << ((test_result[*s1] == TM_PASS) ? "TM_PASS" : ((test_result[*s1] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = " << ExpectedResult[*s1] << std::endl;
                    return_result[*s1] = TM_FAIL;
                }
            }
        }

        static const char *BPName = "AfterTest";
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At FuncBurstCTest (AfterTest) - ";
            UserStr += BurstName;
            UserStr += " Results: ";
            int cnt = 0;
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                char buff[8192];
                if (cnt++ > 0)
                    UserStr += ", ";
                sprintf (buff, "SITE_%d = %s", *s1, (return_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
                UserStr += buff;
            }
            UserStr += "\n";
            RunTime.Breakpoint(BPName, UserStr);
        }
    }
    return return_result;
}

// ------------- External API which can be used by other library -------------
TMResultM CheckFuncBurstResult (const StringS &BurstName, const TMResultM &ExpectedResult)
{
    TMResultM return_result = TM_PASS;
    FloatS cached_timeout = DIGITAL.GetTimeout ();    // cache the current timeout value
    DIGITAL.SetTimeout (2);
    TMResultM test_result = DIGITAL.WaitForPatternResult (ExpectedResult);
    DIGITAL.SetTimeout (cached_timeout);    // restore the timeout value

    if (test_result != ExpectedResult) {
        std::cout << "CheckFuncBurstResult: BurstName = " << BurstName << std::endl;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            if (test_result[*siteItr] != ExpectedResult[*siteItr]) {
                std::cout << "Site " << *siteItr << " Pass/Fail status = " << ((test_result[*siteItr] == TM_PASS) ? "TM_PASS" : ((test_result[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = " << ExpectedResult[*siteItr] << std::endl;
                return_result[*siteItr] = TM_FAIL;
            }
        }
    }
    return return_result;
}

// ------------- External API which can be used by other library -------------
TMResultM CheckFuncBurstCycleCount (const StringS& BurstName, const UnsignedM &ExpectedCount)
{
    UnsignedM cycles = 0;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, ExpectedCount);

    TMResultM return_result = TM_PASS;
    StringS DLogBurstName = "CheckFuncBurstCycleCount(" + BurstName + ")";
    return_result = DLOG.Value (cycles, ExpectedCount, ExpectedCount, UTL_VOID, DLogBurstName);

    if (cycles != ExpectedCount) {
        std::cout << "CheckFuncBurstCycleCount: BurstName = " << BurstName << std::endl;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            if (cycles[*siteItr] != ExpectedCount[*siteItr]) {
                std::cout << "Site " << *siteItr << " Cycle Count = " << cycles[*siteItr];
                std::cout << ".  Expected = " << ExpectedCount[*siteItr] << std::endl;
                return_result[*siteItr] = TM_FAIL;
            }
        }
    }
    return return_result;
}

// ------------- External API which can be used by other library -------------
TMResultM StartBurst (const StringS &BurstName, const TMResultM &SimValue)
{
    DIGITAL.StartPattern (BurstName);
    return SimValue;
}

// ------------- External API which can be used by other library -------------
TMResultM CheckAndResetFlag (const StringS &BurstName, const DigitalFlagS &Flag, const BoolM &ExpectValue)
{
    TMResultM return_result = TM_PASS;

    FloatS cached_timeout = DIGITAL.GetTimeout ();    // cache the current timeout value
    DIGITAL.SetTimeout (1);
    BoolM status = false;
    if (RunTime.ConnectedToTester ()) {
        status = DIGITAL.WaitForFlag (Flag, ExpectValue);
    }
    if (status != false) {
        std::cout << "CheckAndResetFlag 1: BurstName = " << BurstName << ", DIGITAL.WaitForFlag (" << Flag << ", " << ExpectValue << ") = " << status << std::endl;
        return_result = TM_FAIL;
    }
    DIGITAL.SetFlag (Flag, false);
    if (RunTime.ConnectedToTester ()) {
        status = DIGITAL.WaitForFlag (Flag, false);
    }
    if (status != false) {
        std::cout << "CheckAndResetFlag 2: BurstName = " << BurstName << ", DIGITAL.WaitForFlag (" << Flag << ", " << false << ") = " << status << std::endl;
        return_result = TM_FAIL;
    }
    DIGITAL.SetTimeout (cached_timeout);    // restore the timeout value

    return return_result;
}

// ------------- External API which can be used by other library -------------
TMResultM CheckFlag (const StringS &BurstName, const DigitalFlagS &Flag, const BoolM &ExpectValue)
{
    TMResultM return_result = TM_PASS;

    FloatS cached_timeout = DIGITAL.GetTimeout ();    // cache the current timeout value
    DIGITAL.SetTimeout (1);
    BoolM status = false;
    if (RunTime.ConnectedToTester ()) {
        status = DIGITAL.WaitForFlag (Flag, ExpectValue);
    }
    if (status != false) {
        std::cout << "CheckFlag 1: BurstName = " << BurstName << ", DIGITAL.WaitForFlag (" << Flag << ", " << ExpectValue << ") = " << status << std::endl;
        return_result = TM_FAIL;
    }
    DIGITAL.SetTimeout (cached_timeout);

    return return_result;
}

// ------------- External API which can be used by other library -------------
TMResultM CheckFuncBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode, const TMResultM& ExpectedResult, const UnsignedM1D& ExpectedFailCycleNumbers, const UnsignedM1D& ExpectedFailPinsCount, const BoolM2D& ExpectedPinFails, const IntM1D& ExpectedFailScanBits)
{
    if (!RunTimeCache::ConnectedToTester() || ExpectedFailCycleNumbers.GetSize() == 0)
        return TM_PASS;

    TMResultM return_result = TM_PASS;

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();

    if (patternInfo.BurstName != BurstName) {
        std::cout << BurstName << ": patternInfo.BurstName = \"" << patternInfo.BurstName;
        std::cout << "\".  Expected = \"" << BurstName << "\"." << std::endl;
        return_result = TM_FAIL;
    }
    if (patternInfo.Mode != CollectMode) {
        std::cout << BurstName << ": patternInfo.Mode = " << patternInfo.Mode;
        std::cout << ".  Expected = " << CollectMode << "." << std::endl;
        return_result = TM_FAIL;
    }

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        int nExpCycles = ExpectedFailCycleNumbers[*siteItr].GetSize();

        if (patternInfo.Result[*siteItr] != ExpectedResult[*siteItr]) {
            std::cout << BurstName << ": patternInfo.Result[" << *siteItr << "] = " << patternInfo.Result[*siteItr];
            std::cout << ".  Expected = " << ExpectedResult[*siteItr] << "." << std::endl;
            return_result[*siteItr] = TM_FAIL;
        }

        if (patternInfo.NumRecords[*siteItr] != nExpCycles) {
            std::cout << BurstName << ": patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
            std::cout << ".  Expected = " << nExpCycles << "." << std::endl;
            return_result[*siteItr] = TM_FAIL;
        }
        else {
            for (int cycIdx = 0; cycIdx < nExpCycles; cycIdx++) {
                if (patternInfo.Count[*siteItr][cycIdx] != ExpectedFailCycleNumbers[*siteItr][cycIdx]) {
                    std::cout << BurstName << ": patternInfo.Count[" << *siteItr << "][" << cycIdx << "] = ";
                    std::cout << patternInfo.Count[*siteItr][cycIdx];
                    std::cout << ".  Expected = " << ExpectedFailCycleNumbers[*siteItr][cycIdx] << "." << std::endl;
                    return_result[*siteItr] = TM_FAIL;
                }
            }
            for (int cycIdx = 0; cycIdx < nExpCycles; cycIdx++) {
                if (patternInfo.ScanBit[*siteItr][cycIdx] != ExpectedFailScanBits[*siteItr][cycIdx]) {
                    std::cout << BurstName << ": patternInfo.ScanBit[" << *siteItr << "][" << cycIdx << "] = ";
                    std::cout << patternInfo.Count[*siteItr][cycIdx];
                    std::cout << ".  Expected = " << ExpectedFailScanBits[*siteItr][cycIdx] << "." << std::endl;
                    return_result[*siteItr] = TM_FAIL;
                }
            }
        }
    }

    if (CollectMode != DIGITAL_COLLECT_PATTERN) {

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

        if (patternPinInfo.Pins != Pins) {
            std::cout << BurstName << ": patternPinInfo.Pins = " << patternPinInfo.Pins;
            std::cout << ".  Expected = " << Pins << std::endl;
            return_result = TM_FAIL;
        }

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int nExpCycles = ExpectedFailCycleNumbers[*siteItr].GetSize();

            if (patternInfo.NumRecords[*siteItr] != nExpCycles) {
                std::cout << BurstName << ": patternPinInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                std::cout << ".  Expected = " << nExpCycles << "." << std::endl;
                return_result[*siteItr] = TM_FAIL;
            }
            else {
                int nPins = Pins.GetNumPins();
                for (int cycIdx = 0; cycIdx < nExpCycles; cycIdx++) {

                    if (patternPinInfo.FailingPinsCount[*siteItr][cycIdx] != ExpectedFailPinsCount[*siteItr][cycIdx]) {
                        std::cout << BurstName << ": patternPinInfo.FailingPinsCount[" << *siteItr << "][" << cycIdx << "] = ";
                        std::cout << patternPinInfo.FailingPinsCount[*siteItr][cycIdx];
                        std::cout << ".  Expected = ";
                        std::cout << ExpectedFailPinsCount[*siteItr][cycIdx] << "." << std::endl;
                        return_result[*siteItr] = TM_FAIL;
                    }

                    for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                        if (patternPinInfo.PinStatus[*siteItr][cycIdx][pinIdx] != ExpectedPinFails[*siteItr][cycIdx][pinIdx]) {
                            std::cout << BurstName << ": patternPinInfo.PinStatus[" << *siteItr << "][" << cycIdx << "][";
                            std::cout << Pins[pinIdx] << "] = " << patternPinInfo.PinStatus[*siteItr][cycIdx][pinIdx];
                            std::cout << ".  Expected = ";
                            std::cout << ExpectedPinFails[*siteItr][cycIdx][pinIdx] << "." << std::endl;
                            return_result[*siteItr] = TM_FAIL;
                        }
                    }
                }
            }
        }
    }

    return return_result;
}

// ------------- External API which can be used by other library -------------
TMResultM AbortBurst ()
{
    TMResultM result = TM_PASS;
    DIGITAL.AbortPattern ();
    DigitalPatternStatusM status, sim_value = DIGITAL_PATTERN_IDLE;
    DIGITAL.ReadPatternStatus  (status, sim_value);
    if (status != sim_value) {
        std::cout << "Failed AbortBurst () : status = " << status << ", expected : " << sim_value << std::endl;
        result = TM_FAIL;
    }
    return result;
}

// ------------- External API which can be used by other library -------------
void BreakPointFunction (StringS DebugString)
{
    static const char *BPName = "AfterTest";
    if (RunTime.BreakpointActive (BPName)) {
        StringS UserStr = "At BreakPointFunction (AfterTest):\n";
        RunTime.Breakpoint(BPName, UserStr);
    }
}

// ------------- External API which can be used by other library -------------
TMResultM CheckDynamicPinValidation (const StringS &Param, PinML Pins)
{
    TMResultM return_result = TM_FAIL;
    if (Param == "SetVil") {
        DIGITAL.SetVil (Pins, 0V);
    }
    else if (Param == "SetVih") {
        DIGITAL.SetVih (Pins, 3V);
    }
    else if (Param == "SetupSearch") {
        DIGITAL.SetupSearch(Pins, "SecB_W0_st1", 10e-8, 30e-8);
    }
    else if (Param == "GetWaveset") {
	// UDIG, Help, Need to find replacement for get waveset. Till than return TM_PASS.
    }
    else if (Param == "GetActiveWavesets") {
	// UDIG, Help, Need to find replacement for get active waveset. Till than return TM_PASS.
    }
    else if (Param == "GetMarkerInfo_1") {
	// UDIG, Help, Need to find replacement for get marker information. Till than return TM_PASS.
    }
    else if (Param == "GetMarkerInfo_2") {
	// UDIG, Help, Need to find replacement for get marker information. Till than return TM_PASS.
    }
    else if (Param == "SetMarkerInfo_1") {
	// UDIG, Help, Need to find replacement for set marker information. Till than return TM_PASS.
    }
    else if (Param == "SetMarkerInfo_2") {
	// UDIG, Help, Need to find replacement for set marker information. Till than return TM_PASS.
	}
    else if (Param == "CaptureFailCycles") {
        DIGITAL.CaptureFailCycles(Pins, "SecB_Th2", 1, DIGITAL_PACK_BY_CYCLE, 200, 100);
    }
    else if (Param == "CaptureAllCycles") {
        DIGITAL.CaptureAllCycles(Pins, "SecB_Th2", 1, DIGITAL_PACK_BY_CYCLE, 200, 100);
    }
    else if (Param == "DefineParallelSend_1") {
        DIGITAL.DefineParallelSend(Pins, "MyParallelSend_1", 10);
    }
    else if (Param == "DefineParallelSend_2") {
        DIGITAL.DefineParallelSend(Pins, "MyParallelSend_2", "MyParallelSendRef_2", 10);
    }
    else if (Param == "DefineParallelSend_3") {
        DIGITAL.DefineParallelSend(Pins, "MyParallelSend_3", "MyParallelSendRef_3", "MyParallelSendGroup_3", 10);
    }
    else if (Param == "DefineSerialSend_1") {
        DIGITAL.DefineSerialSend(Pins[0], "MySerialSend_1", 10, 10, WORD_MSB_FIRST);
    }
    else if (Param == "DefineSerialSend_2") {
        DIGITAL.DefineSerialSend(Pins[0], "MySerialSend_2", "MySerialSendRef_2", 10, 10, WORD_MSB_FIRST);
    }
    else if (Param == "DefineSerialSend_3") {
        DIGITAL.DefineSerialSend(Pins[0], "MySerialSend_3", "MySerialSendRef_3", "MySerialSendGroup_3", 10, 10, WORD_MSB_FIRST);
    }
    else if (Param == "DefineParallelCapture_1") {
        DIGITAL.DefineParallelCapture(Pins, "MyParallelCapture_1", 10);
    }
    else if (Param == "DefineParallelCapture_2") {
        DIGITAL.DefineParallelCapture(Pins, "MyParallelCapture_2", "MyParallelCaptureRef_2", 10);
    }
    else if (Param == "DefineSerialCapture_1") {
        DIGITAL.DefineSerialCapture(Pins[0], "MySerialCapture_1", 10, 10, WORD_MSB_FIRST);
    }
    else if (Param == "DefineSerialCapture_2") {
        DIGITAL.DefineSerialCapture(Pins[0], "MySerialCapture_2", "MySerialCaptureRef_2", 10, 10, WORD_MSB_FIRST);
    }
    else if (Param == "ConnectSyncRefTrigger") {
        // execute only a single site because each board is supporting six sites and DPIN only allows one pin
        // connection per board to the sync bus at any given time
        Sites SavedSites = ActiveSites;
        SITE Site = SITE_1;
        RunTime.SetActiveSites(Site);

        PinM MyPin("P16");
        DIGITAL.ConnectSyncRefTrigger("MySyncRef", MyPin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

        RunTime.SetActiveSites(SavedSites);
    }
    else {
        std::cout << "Unknown Param value. Failed CheckDynamicPinValidation (Param = " << Param << std::endl;
        return_result = TM_FAIL;
        return return_result;
    }
    return_result = TM_PASS;
    return return_result;       
}


//
// ------------------------------------- Datalog/Collect Verification ----------------------------------
//

TMResultM CheckSecAPat2BasicBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 191);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecBPat2BasicBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 301);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecCPat2BasicBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 301);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecDPat2BasicBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 301);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecEPat2BasicBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 301);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}
TMResultM CheckSecAPat2IgnoreCountFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 191);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecBPat2IgnoreCountFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 301);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecAPat2StopOnCountFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_FAIL;
    const int nCycles = 2;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 0);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        ExpectedFailCycleNumbers[*siteItr][0] = 15;
        ExpectedFailCycleNumbers[*siteItr][1] = 20;
        if (CollectMode != DIGITAL_COLLECT_PATTERN) {
            ExpectedFailPinsCount[*siteItr][0] = 1;
            ExpectedFailPinsCount[*siteItr][1] = 1;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                if (Pins[pinIdx].GetName() == "P01")
                    ExpectedPinFails[*siteItr][0][pinIdx] = false;
                if (Pins[pinIdx].GetName() == "P07")
                    ExpectedPinFails[*siteItr][1][pinIdx] = false;
            }
        }
    }

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecBPat2StopOnCountFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 25);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecAPat2StopOnFailFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    // Enabling datalog disables StopOnFail, so this test must be run with datalog off.  So the number of
    // collected cycles will be zero.
    TMResultM ExpectedResult = TM_FAIL;
    const int nCycles = 0;
    int nPins = 0;
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 0);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecBPat2StopOnFailFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    // Enabling datalog disables StopOnFail, so this test must be run with datalog off.  So the number of
    // collected cycles will be zero.
    TMResultM ExpectedResult = TM_FAIL;
    const int nCycles = 0;
    int nPins = 0;
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 0);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecAPat2FailMaskFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 191);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecBPat2FailMaskFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 301);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecAPat2MatchPassFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 161);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecBPat2MatchPassFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 175);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecAPat2MatchFailFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    // The test results returned by WaitForPatternResult() will be TM_FAIL because of the match vector fail,
    // but the result appearing in the collect data will be TM_PASS because there were no captured fail cycles
    // in the DCM.
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 95);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

TMResultM CheckSecBPat2MatchFailFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode)
{
    // The test results returned by WaitForPatternResult() will be TM_FAIL because of the match vector fail,
    // but the result appearing in the collect data will be TM_PASS because there were no captured fail cycles
    // in the DCM.
    TMResultM ExpectedResult = TM_PASS;
    const int nCycles = 1;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 63);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

//
// ------------------------------------- Fail Log Verification ----------------------------------
//

TMResultM CheckFailLog(BoolS CaptureAllCycles, PinML Pins, StringS BurstName, DigitalPackModeS PackMode, UnsignedS StartCycle, UnsignedS MaxFailCycles, UnsignedM ExpectedCycleCount, UnsignedM1D ExpectedCycleNumbers) 
{
    if (!RunTimeCache::ConnectedToTester())
        return TM_PASS;

    // Note: not checking the return values of the Data and DataWordSize fields since these are checked
    // in the TestBurstHUT and are difficult to check again here.  Checking the cycle count and cycle numbers
    // to insure basic operation.

    TMResultM return_result = TM_PASS;

    PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
    if (pattern_setup.Valid())
        pattern_setup.SetActivePins(Pins);

    UnsignedS MaxExecs = 1;
    DigitalPackedFailsStruct cycleData;
    if (!CaptureAllCycles) {
        cycleData = DIGITAL.CaptureFailCycles(Pins, BurstName, MaxExecs, PackMode, StartCycle, MaxFailCycles);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int nExpCycles = ExpectedCycleCount[*siteItr];
            if (cycleData.CycleCount != nExpCycles) {
                std::cout << BurstName << ": cycleData.CycleCount[" << *siteItr << "] = " << cycleData.CycleCount[*siteItr];
                std::cout << ".  Expected = " << nExpCycles << "." << std::endl;
                return_result[*siteItr] = TM_FAIL;
            }
            else {
                for (int cycIdx = 0; cycIdx < nExpCycles; cycIdx++) {

                    if (cycleData.FailCycles[*siteItr][cycIdx] != ExpectedCycleNumbers[*siteItr][cycIdx]) {
                        std::cout << BurstName << ": cycleData.FailCycles[" << *siteItr << "][" << cycIdx << "] = ";
                        std::cout << cycleData.FailCycles[*siteItr][cycIdx];
                        std::cout << ".  Expected = ";
                        std::cout << ExpectedCycleNumbers[*siteItr][cycIdx] << "." << std::endl;
                        return_result[*siteItr] = TM_FAIL;
                    }
                }
            }
        }
    }
    else {
        cycleData = DIGITAL.CaptureAllCycles(Pins, BurstName, MaxExecs, PackMode, StartCycle, MaxFailCycles);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int nExpCycles = ExpectedCycleCount[*siteItr];
            if (cycleData.CycleCount != nExpCycles) {
                std::cout << BurstName << ": cycleData.CycleCount[" << *siteItr << "] = " << cycleData.CycleCount[*siteItr];
                std::cout << ".  Expected = " << nExpCycles << "." << std::endl;
                return_result[*siteItr] = TM_FAIL;
            }
        }
    }

    return return_result;
}

TMResultM TestSecAPat2PassFailLog(BoolS CaptureAllCycles, PinML Pins)
{
    StringS BurstName = "SecA_Seq2_Th12_Pass";
    DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
    UnsignedS StartCycle = 1;
    UnsignedS MaxFailCycles = 500;
    UnsignedM ExpectedCycleCount = CaptureAllCycles ? 191 : 0;
    UnsignedM1D ExpectedCycleNumbers(0);

    TMResultM return_result = CheckFailLog(CaptureAllCycles, Pins, BurstName, PackMode, StartCycle, MaxFailCycles, ExpectedCycleCount, ExpectedCycleNumbers);

    static const char *BPName = "AfterTest";
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At CheckFailLog (AfterTest) - ";
        UserStr += BurstName;
        UserStr += " Results: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff[8192];
            if (cnt++ > 0)
                UserStr += ", ";
            sprintf (buff, "SITE_%d = %s", *s1, (return_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        }
        UserStr += "\n";
        RunTime.Breakpoint(BPName, UserStr);
    }

    return return_result;
}

TMResultM TestSecBPat2PassFailLog(BoolS CaptureAllCycles, PinML Pins)
{
    StringS BurstName = "SecB_Seq2_Th12_Pass";
    DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
    UnsignedS StartCycle = 1;
    UnsignedS MaxFailCycles = 500;
    UnsignedM ExpectedCycleCount = CaptureAllCycles ? 301 : 0;
    UnsignedM1D ExpectedCycleNumbers(0);

    TMResultM return_result = CheckFailLog(CaptureAllCycles, Pins, BurstName, PackMode, StartCycle, MaxFailCycles, ExpectedCycleCount, ExpectedCycleNumbers);

    static const char *BPName = "AfterTest";
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At CheckFailLog (AfterTest) - ";
        UserStr += BurstName;
        UserStr += " Results: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff[8192];
            if (cnt++ > 0)
                UserStr += ", ";
            sprintf (buff, "SITE_%d = %s", *s1, (return_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        }
        UserStr += "\n";
        RunTime.Breakpoint(BPName, UserStr);
    }

    return return_result;
}

TMResultM TestSecAPat2FailFailLog(BoolS CaptureAllCycles, PinML Pins)
{
    StringS BurstName = "SecA_Seq2_Th13_Fail";
    DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
    UnsignedS StartCycle = 10;
    UnsignedS MaxFailCycles = 40;
    UnsignedM ExpectedCycleCount = CaptureAllCycles ? 40 : 2;
    UnsignedM1D ExpectedCycleNumbers(2);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        ExpectedCycleNumbers[*siteItr][0] = 15;
        ExpectedCycleNumbers[*siteItr][1] = 20;
    }

    TMResultM return_result = CheckFailLog(CaptureAllCycles, Pins, BurstName, PackMode, StartCycle, MaxFailCycles, ExpectedCycleCount, ExpectedCycleNumbers);

    static const char *BPName = "AfterTest";
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At CheckFailLog (AfterTest) - ";
        UserStr += BurstName;
        UserStr += " Results: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff[8192];
            if (cnt++ > 0)
                UserStr += ", ";
            sprintf (buff, "SITE_%d = %s", *s1, (return_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        }
        UserStr += "\n";
        RunTime.Breakpoint(BPName, UserStr);
    }

    return return_result;
}

TMResultM TestSecBPat2FailFailLog(BoolS CaptureAllCycles, PinML Pins)
{
    StringS BurstName = "SecB_Seq2_Th13_Fail";
    DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
    UnsignedS StartCycle = 40;
    UnsignedS MaxFailCycles = 50;
    UnsignedM ExpectedCycleCount = CaptureAllCycles ? 50 : 1;
    UnsignedM1D ExpectedCycleNumbers(1, 60);

    TMResultM return_result = CheckFailLog(CaptureAllCycles, Pins, BurstName, PackMode, StartCycle, MaxFailCycles, ExpectedCycleCount, ExpectedCycleNumbers);

    static const char *BPName = "AfterTest";
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At CheckFailLog (AfterTest) - ";
        UserStr += BurstName;
        UserStr += " Results: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff[8192];
            if (cnt++ > 0)
                UserStr += ", ";
            sprintf (buff, "SITE_%d = %s", *s1, (return_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        }
        UserStr += "\n";
        RunTime.Breakpoint(BPName, UserStr);
    }

    return return_result;
}

//
// ------------------------------------- Output Search Verification ----------------------------------
//

static const char* toString(double value)
{ 
    // Yeah, this is a hack!  But for a test case, I wanted a cheap way to convert values in printf() to
    // engineering notation strings.  It supports up to 10 calls before reusing the internal buffers.
    static char buf[10][32];
    static int bufNum = 0;
    char* curBuf;

    curBuf = &buf[bufNum][0];
    bufNum = ++bufNum % 10;
    sprintf(curBuf, (value == DIGITAL.GetInvalidFloatValue()) ? "Invalid Float" : "%fns", value * 1e9);
    return curBuf;
}

void checkEdgeResults(TMResultM& return_result, const PinML& pins, const StringS& burstName, double expect,
                             double tolerance, const FloatM1D& edgeOffsets, const FloatM& allPassOffsets,
                             const FloatM& lastPassOffsets)
{
    const int nPins = pins.GetNumPins();
    FloatM1D edgeLoc(nPins, 0);
    FloatM allPass;
    FloatM lastPass;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    edgeLoc -= edgeOffsets;
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            printf("%s: Site %d: Transition Expected At %s, Found At:\n", (const char *) burstName, (int) *siteItr, toString(expect));
            for (int pin = 0; pin < nPins; pin++) {
                printf("    Pin '%s': %s\n", (const char *) (pins[pin].GetName()), toString((double) edgeLoc[*siteItr][pin]));
            }
            if (edgeLoc[*siteItr].AnyLess(expect - tolerance) || edgeLoc[*siteItr].AnyGreater(expect + tolerance))
                return_result[*siteItr] = TM_FAIL;
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    allPass -= allPassOffsets;
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            printf("%s: Site %d: All Pass Transition Expected At %s, Found At: %s\n",
                (const char *) burstName, (int) *siteItr, toString(expect), toString((double) allPass[*siteItr]));
            if (allPass[*siteItr] < (expect - tolerance) || allPass[*siteItr] > (expect + tolerance))
                return_result[*siteItr] = TM_FAIL;
        }
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    lastPass -= lastPassOffsets;
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            printf("%s: Site %d: Last Pass Transition Expected At %s, Found At: %s\n",
                (const char *) burstName, (int) *siteItr, toString(expect), toString((double) lastPass[*siteItr]));
            if (lastPass[*siteItr] < (expect - tolerance) || lastPass[*siteItr] > (expect + tolerance))
                return_result[*siteItr] = TM_FAIL;
        }
    }
}

TMResultM PerformSearch(const PinML& Pins, const Axis& Axis, const StringS& BurstName, const DigitalSearchAlgorithmS& SearchType, const BoolS& EnableDatalog, const DigitalSearchStatusM& ExpectedResult)
{
    if (!RunTimeCache::ConnectedToTester())
        return TM_PASS;

    int nPins = Pins.GetNumPins();
    FloatM1D edgeOffsetsF2P(nPins, 0);
    FloatM   allPassOffsetsF2P(0);
    FloatM   lastPassOffsetsF2P(0);

    double tolerance = 10e-9;  // really loose; loopback adds error, as does poor calibration
    const double failToPassEdge = 20e-9;
    const double passToFailEdge = 60e-9;

    CallbackFunction CB(ExecBurst);             // Queue callback into system

    PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
    if (pattern_setup.Valid())
        pattern_setup.SetActivePins(Pins);

    TMResultM return_result = DIGITAL.TestPattern(BurstName, EnableDatalog);
    IntS MinorID = RunTime.GetActiveTestBlockIndex() * 10000;
    DLOG.Functional (Pins, return_result, UTL_VOID, UTL_VOID, UTL_VOID, MinorID, ER_PASS);

    static const char *BPName2 = "AfterBurst";
    if (RunTime.BreakpointActive(BPName2)) {
        StringS UserStr = "At PerformSearch (AfterBurst) ";
        UserStr += BurstName;
        UserStr += " Results: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff[8192];
            if (cnt++ > 0)
                UserStr += ", ";
            sprintf (buff, "SITE_%d = %s", *s1, (return_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        }
        UserStr += "\n";
        RunTime.Breakpoint(BPName2, UserStr);
    }

    if (return_result != TM_PASS) {
        std::cout << BurstName << ": Basic Burst Fails.  Can't continue with search." << std::endl;
        return return_result;
    }

    return_result = TM_PASS;

    DigitalSearchStatusM status = DIGITAL.ExecuteSearch(Pins, Axis, BurstName, SearchType);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (status[*siteItr] != ExpectedResult[*siteItr]) {
            std::cout << BurstName << ": ExecuteSearch() results[" << *siteItr << "] = " << status[*siteItr];
            std::cout << ".  Expected = " << ExpectedResult[*siteItr] << std::endl;
            return_result[*siteItr] = TM_FAIL;
        }
    }

    checkEdgeResults(return_result, Pins, BurstName, failToPassEdge, tolerance,
                                            edgeOffsetsF2P, allPassOffsetsF2P, lastPassOffsetsF2P);

    static const char *BPName3 = "AfterSearch";
    if (RunTime.BreakpointActive(BPName3)) {
        StringS UserStr = "At PerformSearch (AfterSearch) ";
        UserStr += BurstName;
        UserStr += " Results: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff[8192];
            if (cnt++ > 0)
                UserStr += ", ";
            sprintf (buff, "SITE_%d = %s", *s1, (return_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        }
        UserStr += "\n";
        RunTime.Breakpoint(BPName3, UserStr);
    }

    return return_result;
}

//
// ------------------------------------- Sync Table Verification ----------------------------------
//

TMResultM TestPinSync(const PinML& Pins, const PinML& TestPin, const StringS& BurstName, const StringS& SyncRef, const PinM& DigTrigPin, const PinML& VIPins, const IntS& NumSamples, const DigitalCollectModeS& CollectMode, const IntS& CollectSize, const BoolS& EnableDatalog, const TMResultM& ExpectedResult, const IntS& Phase)
{
    TMResultM return_result = TM_NOTEST;
    int numSamples = NumSamples;

    PatternSetup patternSetup = RunTime.GetActivePatternSetup();

    // execute only a single site because each board is supporting six sites and DPIN only allows one pin
    // connection per board to the sync bus at any given time
    Sites SavedSites = ActiveSites;
    SITE Site = SITE_1;
    RunTime.SetActiveSites(Site);

    if (Phase == 0 || Phase == 1) {

        VI.SetTimeout(1.5);
        VI.SetInvalidMeasureValue(VIPins, -1);

        VI.SetClampsI(VIPins, 100e-3, -100e-3);
        VI.ForceV(VIPins, 0, 0.5);

        DIGITAL.ConnectSyncRefTrigger(SyncRef, DigTrigPin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        VI.ConnectMeasureTrigger(VIPins, VI_TRIGGER_STEP, SyncRef);

        VI.ClearMeasurements(VIPins);
        VI.StartMeasure(VIPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 0.3, numSamples, 10.0e-6);

        usleep(10000);

        if (patternSetup.Valid())
            patternSetup.SetActivePins(TestPin);

        IntS IgnoreCount = 0;
        DIGITAL.StartPattern(BurstName, DigitalBurstModes(IgnoreCount, CollectMode, CollectSize), EnableDatalog);

        static const char *BPName2 = "AfterStart";
        if (RunTime.BreakpointActive(BPName2)) {
            StringS UserStr = "At PinSync (AfterStart) - ";
            UserStr += BurstName;
            UserStr += " Results: ";
            int cnt = 0;
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                char buff[8192];
                if (cnt++ > 0)
                    UserStr += ", ";
                sprintf (buff, "SITE_%d = %s", *s1, "TM_NOTEST");
                UserStr += buff;
            }
            UserStr += "\n";
            RunTime.Breakpoint(BPName2, UserStr);
        }
    }
    if (Phase == 0 || Phase == 3) {
        CallbackFunction CB(ExecBurst);             // Queue callback into system

        DIGITAL.SetTimeout (2);
        TMResultM test_result = DIGITAL.WaitForPatternResult(ExpectedResult);

        IntS MinorID = RunTime.GetActiveTestBlockIndex() * 10000;
        if (EnableDatalog)
            DLOG.Functional (Pins, test_result, UTL_VOID, UTL_VOID, UTL_VOID, MinorID, ER_PASS);

        return_result = TM_PASS;
        if (test_result != ExpectedResult) {
            std::cout << "TestPinSync: BurstName = " << BurstName << std::endl;
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                if (test_result[*s1] != ExpectedResult[*s1]) {
                    std::cout << "Site " << *s1 << " Pass/Fail status = " << ((test_result[*s1] == TM_PASS) ? "TM_PASS" : ((test_result[*s1] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = " << ExpectedResult[*s1] << std::endl;
                    return_result[*s1] = TM_FAIL;
                }
            }
        }

        static const char *BPName = "AfterTest";
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At PinSync (AfterTest) - ";
            UserStr += BurstName;
            UserStr += " Results: ";
            int cnt = 0;
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                char buff[8192];
                if (cnt++ > 0)
                    UserStr += ", ";
                sprintf (buff, "SITE_%d = %s", *s1, (return_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
                UserStr += buff;
            }
            UserStr += "\n";
            RunTime.Breakpoint(BPName, UserStr);
        }

        UnsignedM1D sampleCount(VIPins.GetNumPins(), -1);
        VI.ReadMeasureCount(VIPins, sampleCount, FloatM(numSamples));
        if (sampleCount != numSamples) {
            std::cout << "TestPinSync: BurstName = " << BurstName;
            std::cout << BurstName << ": VI.ReadMeasureCount() = " << sampleCount << ", Expected " << numSamples << std::endl;
            return_result = TM_FAIL;
        }

        FloatM2D measureResult(VIPins.GetNumPins(), numSamples, -1);
        VI.ReadMeasureSamples(VIPins, measureResult, FloatM(0));
        if (measureResult[0].AnyEqual(-1)) {
            std::cout << "TestPinSync: BurstName = " << BurstName;
            std::cout << BurstName << ": VI.ReadMeasureSamples() = " << measureResult << ", expected != -1" << std::endl;
            return_result = TM_FAIL;
        }

        VI.DisconnectMeasureTrigger(VIPins, VI_TRIGGER_STEP);
        DIGITAL.DisconnectSyncRefs();
    }

    RunTime.SetActiveSites(SavedSites);
    if (patternSetup.Valid())
        patternSetup.SetActivePins(UTL_VOID);

    return return_result;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// *************************************************************************************
//  Module      : CTestSampleTM.cpp
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
// Following #define are added to keep the merge of different application library files simple
#ifdef lPrintBefore
#undef lPrintBefore
#endif
#define lPrintBefore lSampleTMPrintBefore
#ifdef lPrintAfter
#undef lPrintAfter
#endif
#define lPrintAfter  lSampleTMPrintAfter

#include <Unison.h>
#include <TMFamily.h>

static bool lPrintBefore = false;
static bool lPrintAfter  = false;

void EnableTestMethodDebug (BoolS Before, BoolS After)
{
    lPrintBefore = Before;
    lPrintAfter  = After;
}

void TG1EntrySetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup1 ENTRY setup called <<<<" <<  std::endl;
    }
}

void TG1ExitSetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup1 EXIT  setup called <<<<" <<  std::endl;
    }
}

void TG2EntrySetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup2 ENTRY setup called <<<<" <<  std::endl;
    }
}

void TG2ExitSetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup2 EXIT  setup called <<<<" <<  std::endl;
    }
}

void TG3EntrySetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup3 ENTRY setup called <<<<" <<  std::endl;
    }
}

void TG3ExitSetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup3 EXIT  setup called <<<<" <<  std::endl;
    }
}

void TG4EntrySetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup4 ENTRY setup called <<<<" <<  std::endl;
    }
}

void TG4ExitSetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup4 EXIT  setup called <<<<" <<  std::endl;
    }
}

void TG5EntrySetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup5 ENTRY setup called <<<<" <<  std::endl;
    }
}

void TG5ExitSetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> TestGroup5 EXIT  setup called <<<<" <<  std::endl;
    }
}

void CTG1EntrySetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> ConcurrentTestGroup1 ENTRY setup called <<<<" <<  std::endl;
    }
}

void CTG1ExitSetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> ConcurrentTestGroup1 EXIT  setup called <<<<" <<  std::endl;
    }
}

void CTG2EntrySetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> ConcurrentTestGroup2 ENTRY setup called <<<<" <<  std::endl;
    }
}

void CTG2ExitSetup ()
{
    if ((lPrintBefore == true) || (lPrintAfter == true)) {
        std::cout << ">>>> ConcurrentTestGroup2 EXIT  setup called <<<<" <<  std::endl;
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class CTestMul6TM : public TMFamily 
{
public:
    CTestMul6TM();
    CTestMul6TM(FloatM float1) : MyFloat1(float1) {}
    virtual ~CTestMul6TM() { MyFloat1 = MyFloat2 = 0; }

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute();
    const EnumM<TM_RESULT>  ExecutePhase(int phase);
    const BoolM             ParamCheck();

private:
    FloatM  MyFloat1;
    FloatM  MyFloat2;
};

TMFAMILY_CLASS(CTestMul6TM)

TM_RETURN CTestMul6TM::DoAction(TM_ACTION action)
{
    TM_RETURN actionReturn = TM_NO_RETURN;

    switch (action) {
    case TM_INITIALIZE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;

    case TM_EXECUTE:
        actionReturn = TM_HAS_RESULT;
        if (lPrintBefore == true) std::cout << "CTestMul6TM::DoAction (EXECUTE_P0). Before: MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        SetResult(Execute());
        if (lPrintAfter  == true) std::cout << "CTestMul6TM::DoAction (EXECUTE_P0). After:  MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        break;

    case TM_EXECUTE_PHASE1:
        if (lPrintBefore == true) std::cout << "CTestMul6TM::DoAction (EXECUTE_P1). Before: MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        ExecutePhase(1);
        if (lPrintAfter  == true) std::cout << "CTestMul6TM::DoAction (EXECUTE_P1). After:  MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        break;

    case TM_EXECUTE_PHASE3:
        actionReturn = TM_HAS_VALUE_AND_RESULT;
        if (lPrintBefore == true) std::cout << "CTestMul6TM::DoAction (EXECUTE_P3). Before: MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        SetResult(ExecutePhase(3));
        if (lPrintAfter  == true) std::cout << "CTestMul6TM::DoAction (EXECUTE_P3). After:  MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        break;

    case TM_PARAMETER_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(ParamCheck());
        break;

    case TM_RTV_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    
    return actionReturn;
}

const EnumM<TM_RESULT> CTestMul6TM::Execute()
{
    MyFloat2 = MyFloat1 * 6;
    return EnumM<TM_RESULT>(TM_PASS);
}

const EnumM<TM_RESULT> CTestMul6TM::ExecutePhase(int phase)
{
    if (phase == 1) {
        MyFloat2 = MyFloat1 * 2;
    }
    else if (phase == 3) {
        MyFloat2 += (MyFloat1 * 4);
    }
    return EnumM<TM_RESULT>(TM_PASS);
}

const BoolM CTestMul6TM::ParamCheck()
{
    return BoolM(true);
}

CTestMul6TM::CTestMul6TM()
{
    SetNumPhases(3);

    AddInputParameter(MyFloat1, "MyFloat1");
    AddOutputParameter(MyFloat2, "MyFloat2");
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class CTestDiv8TM : public TMFamily 
{
public:
    CTestDiv8TM();
    CTestDiv8TM(FloatM float1) : MyFloat1(float1) {}
    virtual ~CTestDiv8TM() {}

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute();
    const EnumM<TM_RESULT>  ExecutePhase(int phase);
    const BoolM             ParamCheck();

private:
    FloatM  MyFloat1;
    FloatM  MyFloat2;
};

TMFAMILY_CLASS(CTestDiv8TM)

TM_RETURN CTestDiv8TM::DoAction(TM_ACTION action)
{
    TM_RETURN actionReturn = TM_NO_RETURN;

    switch (action) {
    case TM_INITIALIZE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;

    case TM_EXECUTE:
        actionReturn = TM_HAS_RESULT;
        if (lPrintBefore == true) std::cout << "CTestDiv8TM::DoAction (EXECUTE_P0). Before: MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        SetResult(Execute());
        if (lPrintAfter  == true) std::cout << "CTestDiv8TM::DoAction (EXECUTE_P0). After:  MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        break;

    case TM_EXECUTE_PHASE1:
        if (lPrintBefore == true) std::cout << "CTestDiv8TM::DoAction (EXECUTE_P1). Before: MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        ExecutePhase(1);
        if (lPrintAfter  == true) std::cout << "CTestDiv8TM::DoAction (EXECUTE_P1). After:  MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        break;

    case TM_EXECUTE_PHASE3:
        if (lPrintBefore == true) std::cout << "CTestDiv8TM::DoAction (EXECUTE_P3). Before: MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        ExecutePhase(3);
        if (lPrintAfter  == true) std::cout << "CTestDiv8TM::DoAction (EXECUTE_P3). After:  MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        break;

    case TM_EXECUTE_PHASE5:
        actionReturn = TM_HAS_VALUE_AND_RESULT;
        if (lPrintBefore == true) std::cout << "CTestDiv8TM::DoAction (EXECUTE_P5). Before: MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        SetResult(ExecutePhase(5));
        if (lPrintAfter  == true) std::cout << "CTestDiv8TM::DoAction (EXECUTE_P5). After:  MyFloat1 = " << MyFloat1 << ", MyFloat2 = " << MyFloat2 << std::endl;
        break;

    case TM_PARAMETER_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(ParamCheck());
        break;

    case TM_RTV_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    
    return actionReturn;
}

const EnumM<TM_RESULT> CTestDiv8TM::Execute()
{
    MyFloat2 = MyFloat1 / 8;
    return EnumM<TM_RESULT>(TM_PASS);
}

const EnumM<TM_RESULT> CTestDiv8TM::ExecutePhase(int phase)
{
    if (phase == 1) {
        MyFloat2 = MyFloat1 / 2;
    }
    else if (phase == 3) {
        MyFloat2 /= 2;
    }
    else if (phase == 5) {
        MyFloat2 /= 2;
    }
    return EnumM<TM_RESULT>(TM_PASS);
}

const BoolM CTestDiv8TM::ParamCheck()
{
    return BoolM(true);
}

CTestDiv8TM::CTestDiv8TM()
{
    SetNumPhases(5);

    AddInputParameter(MyFloat1, "MyFloat1");
    AddOutputParameter(MyFloat2, "MyFloat2");
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// *************************************************************************************
//  Module      : CTestWaitTM.cpp
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
// Following #define are added to keep the merge of different application library files simple
#define lPrint lWaitTMPrint

#include <Unison.h>
#include <TMFamily.h>

static bool lPrint = false;

void EnableWaitTestMethodDebug (BoolS print)
{
    lPrint = print;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

TMResultM CTestWait0TM (FloatS P0Duration)
{
    if (lPrint == true) std::cout << "CTestWait0TM () - P0Duration = " << P0Duration << std::endl;
    TIME.Wait (P0Duration);
    return EnumM<TM_RESULT>(TM_PASS);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class CTestWait3TM : public TMFamily 
{
public:
    CTestWait3TM();
    CTestWait3TM(StringS delay_name, FloatS p1_duration, FloatS p2_wait, FloatS p3_duration) : DelayName(delay_name), P1Duration(p1_duration), P2Wait(p2_wait), P3Duration(p3_duration) {}
    virtual ~CTestWait3TM() { DelayName = ""; P1Duration = P2Wait = P3Duration = 0; }

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute();
    const EnumM<TM_RESULT>  ExecutePhase(int phase);
    const BoolM             ParamCheck();

private:
    StringS DelayName;
    FloatS  P1Duration;
    FloatS  P2Wait;
    FloatS  P3Duration;
};

TMFAMILY_CLASS(CTestWait3TM)

TM_RETURN CTestWait3TM::DoAction(TM_ACTION action)
{
    TM_RETURN actionReturn = TM_NO_RETURN;

    switch (action) {
    case TM_INITIALIZE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;

    case TM_EXECUTE:
        actionReturn = TM_HAS_RESULT;
        if (lPrint == true) std::cout << "CTestWait3TM::DoAction (EXECUTE_P0). DelayName = " << DelayName << ", P1Duration = " << P1Duration << ", P2Wait = " << P2Wait << ", P3Duration = " << P3Duration << std::endl;
        SetResult(Execute());
        break;

    case TM_EXECUTE_PHASE1:
        if (lPrint == true) std::cout << "CTestWait3TM::DoAction (EXECUTE_P1). DelayName = " << DelayName << ", P1Duration = " << P1Duration << ", P2Wait = " << P2Wait << ", P3Duration = " << P3Duration << std::endl;
        ExecutePhase(1);
        break;

    case TM_EXECUTE_PHASE3:
        actionReturn = TM_HAS_VALUE_AND_RESULT;
        if (lPrint == true) std::cout << "CTestWait3TM::DoAction (EXECUTE_P3). DelayName = " << DelayName << ", P1Duration = " << P1Duration << ", P2Wait = " << P2Wait << ", P3Duration = " << P3Duration << std::endl;
        SetResult(ExecutePhase(3));
        break;

    case TM_PARAMETER_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(ParamCheck());
        break;

    case TM_RTV_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    
    return actionReturn;
}

const EnumM<TM_RESULT> CTestWait3TM::Execute()
{
    TIME.Wait (P1Duration);
    TIME.QueueDelay (DelayName, P2Wait);
    TIME.Wait (DelayName);
    TIME.Wait (P3Duration);
    return EnumM<TM_RESULT>(TM_PASS);
}

const EnumM<TM_RESULT> CTestWait3TM::ExecutePhase(int phase)
{
    if (phase == 1) {
        TIME.Wait (P1Duration);
        TIME.QueueDelay (DelayName, P2Wait);
    }
    else if (phase == 3) {
        TIME.Wait (DelayName);
        TIME.Wait (P3Duration);
    }
    return EnumM<TM_RESULT>(TM_PASS);
}

const BoolM CTestWait3TM::ParamCheck()
{
    return BoolM(true);
}

CTestWait3TM::CTestWait3TM()
{
    SetNumPhases(3);

    AddInputParameter(DelayName,   "DelayName");
    AddInputParameter(P1Duration,  "P1Duration");
    AddInputParameter(P2Wait,      "P2Wait");
    AddInputParameter(P3Duration,  "P3Duration");
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class CTestWait5TM : public TMFamily 
{
public:
    CTestWait5TM();
    CTestWait5TM(StringS delay_name, FloatS p1_duration, FloatS p2_wait, FloatS p3_duration, FloatS p4_wait, FloatS p5_duration) : DelayName(delay_name), P1Duration(p1_duration), P2Wait(p2_wait), P3Duration(p3_duration), P4Wait(p4_wait), P5Duration(p5_duration) {}
    virtual ~CTestWait5TM() { DelayName = ""; P1Duration = P2Wait = P3Duration = P4Wait = P5Duration = 0; }

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute();
    const EnumM<TM_RESULT>  ExecutePhase(int phase);
    const BoolM             ParamCheck();

private:
    StringS DelayName;
    FloatS  P1Duration;
    FloatS  P2Wait;
    FloatS  P3Duration;
    FloatS  P4Wait;
    FloatS  P5Duration;
};

TMFAMILY_CLASS(CTestWait5TM)

TM_RETURN CTestWait5TM::DoAction(TM_ACTION action)
{
    TM_RETURN actionReturn = TM_NO_RETURN;

    switch (action) {
    case TM_INITIALIZE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;

    case TM_EXECUTE:
        actionReturn = TM_HAS_RESULT;
        if (lPrint == true) std::cout << "CTestWait5TM::DoAction (EXECUTE_P0). DelayName = " << DelayName << ", P1Duration = " << P1Duration << ", P2Wait = " << P2Wait << ", P3Duration = " << P3Duration << ", P4Wait = " << P4Wait << ", P5Duration = " << P5Duration << std::endl;
        SetResult(Execute());
        break;

    case TM_EXECUTE_PHASE1:
        if (lPrint == true) std::cout << "CTestWait5TM::DoAction (EXECUTE_P1). DelayName = " << DelayName << ", P1Duration = " << P1Duration << ", P2Wait = " << P2Wait << ", P3Duration = " << P3Duration << ", P4Wait = " << P4Wait << ", P5Duration = " << P5Duration << std::endl;
        ExecutePhase(1);
        break;

    case TM_EXECUTE_PHASE3:
        actionReturn = TM_HAS_VALUE_AND_RESULT;
        if (lPrint == true) std::cout << "CTestWait5TM::DoAction (EXECUTE_P3). DelayName = " << DelayName << ", P1Duration = " << P1Duration << ", P2Wait = " << P2Wait << ", P3Duration = " << P3Duration << ", P4Wait = " << P4Wait << ", P5Duration = " << P5Duration << std::endl;
        ExecutePhase(3);
        break;

    case TM_EXECUTE_PHASE5:
        actionReturn = TM_HAS_VALUE_AND_RESULT;
        if (lPrint == true) std::cout << "CTestWait5TM::DoAction (EXECUTE_P5). DelayName = " << DelayName << ", P1Duration = " << P1Duration << ", P2Wait = " << P2Wait << ", P3Duration = " << P3Duration << ", P4Wait = " << P4Wait << ", P5Duration = " << P5Duration << std::endl;
        SetResult(ExecutePhase(5));
        break;

    case TM_PARAMETER_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(ParamCheck());
        break;

    case TM_RTV_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    
    return actionReturn;
}

const EnumM<TM_RESULT> CTestWait5TM::Execute()
{
    TIME.Wait (P1Duration);
    TIME.QueueDelay (DelayName+"Phase2", P2Wait);
    TIME.Wait (DelayName+"Phase2");
    TIME.Wait (P3Duration);
    TIME.QueueDelay (DelayName+"Phase4", P4Wait);
    TIME.Wait (DelayName+"Phase4");
    TIME.Wait (P5Duration);
    return EnumM<TM_RESULT>(TM_PASS);
}

const EnumM<TM_RESULT> CTestWait5TM::ExecutePhase(int phase)
{
    if (phase == 1) {
        TIME.Wait (P1Duration);
        TIME.QueueDelay (DelayName+"Phase2", P2Wait);
    }
    else if (phase == 3) {
        TIME.Wait (DelayName+"Phase2");
        TIME.Wait (P3Duration);
        TIME.QueueDelay (DelayName+"Phase4", P4Wait);
    }
    else if (phase == 5) {
        TIME.Wait (DelayName+"Phase4");
        TIME.Wait (P5Duration);
    }
    return EnumM<TM_RESULT>(TM_PASS);
}

const BoolM CTestWait5TM::ParamCheck()
{
    return BoolM(true);
}

CTestWait5TM::CTestWait5TM()
{
    SetNumPhases(5);

    AddInputParameter(DelayName,   "DelayName");
    AddInputParameter(P1Duration,  "P1Duration");
    AddInputParameter(P2Wait,      "P2Wait");
    AddInputParameter(P3Duration,  "P3Duration");
    AddInputParameter(P4Wait,      "P4Wait");
    AddInputParameter(P5Duration,  "P5Duration");
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// *************************************************************************************
//  Module      : PropertyCheck.cpp
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
// Following #define are added to keep the merge of different application library files simple
#ifdef lPrintBefore
#undef lPrintBefore
#endif
#define lPrintBefore lPropertyCheckPrintBefore
#ifdef lPrintAfter
#undef lPrintAfter
#endif
#define lPrintAfter  lPropertyCheckPrintAfter

#include <Unison.h>

static bool lPrintBefore = false;
static bool lPrintAfter  = false;

void EnablePropertyCheckDebug (BoolS Before, BoolS After)
{
    lPrintBefore = Before;
    lPrintAfter  = After;
}

TMResultM TestSetTimeoutProperty (const FloatS &Timeout)
{
    TMResultM test_result = TM_PASS;
    if (lPrintBefore == true) {
        std::cout << ">>>> Enter of TestSetTimeoutProperty (" << Timeout << ") <<<<" <<  std::endl;
    }
    DIGITAL.SetTimeout (Timeout);
    FloatS ActualTimeout = DIGITAL.GetTimeout ();
    if (ActualTimeout != Timeout) {
        test_result = TM_FAIL;
        std::cout << "TestSetTimeoutProperty() failed. SetTimeout = " << Timeout << ", GetTimeout = " << ActualTimeout << std::endl;
    }
    if (lPrintAfter == true) {
        std::cout << ">>>> Exit of TestSetTimeoutProperty (" << Timeout << "), Result = " << test_result <<  std::endl;
    }
    return (test_result);
}

TMResultM TestGetTimeoutProperty (const FloatS &ExpectedTimeout)
{
    TMResultM test_result = TM_PASS;
    if (lPrintBefore == true) {
        std::cout << ">>>> Enter of TestGetTimeoutProperty (" << ExpectedTimeout << ") <<<<" <<  std::endl;
    }
    FloatS ActualTimeout = DIGITAL.GetTimeout ();
    if (ActualTimeout != ExpectedTimeout) {
        test_result = TM_FAIL;
        std::cout << "TestGetTimeoutProperty() failed. ActualTimeout = " << ActualTimeout << ", ExpectedTimeout = " << ExpectedTimeout << std::endl;
    }
    if (lPrintAfter == true) {
        std::cout << ">>>> Exit of TestGetTimeoutProperty (" << ExpectedTimeout << "), Result = " << test_result <<  std::endl;
    }
    return (test_result);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// *************************************************************************************
//  Module      : SimpleLevelsTests.cpp
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
// Following #define are added to keep the merge of different application library files simple
#ifdef lPrint
#undef lPrint
#endif
#define lPrint lLevelsTestsPrint

#include <Unison.h>

// ---------------------------------------------------------------------------

#define LEVELS_EPSILON 0.1

// ---------------------------------------------------------------------------

static bool lPrint = false;

// ---------------------------------------------------------------------------

void EnableLevelsTestsDebug (BoolS print)
{
    lPrint = print;
}

// ---------------------------------------------------------------------------

TMResultM SetDigitalLevels (const PinML &Pins, const StringS &Param, const FloatS &NewValue, const StringS &DebugString)
{
    if (lPrint == true) std::cout << "SetDigitalLevels (Pins = " << Pins << ", Param = " << Param << ", NewValue = " << NewValue << ", DebugString = " << DebugString << std::endl;

    TMResultM return_result = TM_PASS;
    if (Param == "Vil")       { DIGITAL.SetVil  (Pins, NewValue); }
    else if (Param == "Vih")  { DIGITAL.SetVih  (Pins, NewValue); }
    else if (Param == "Vol")  { DIGITAL.SetVol  (Pins, NewValue); }
    else if (Param == "Voh")  { DIGITAL.SetVoh  (Pins, NewValue); }
    else if (Param == "Vref") { DIGITAL.SetVref (Pins, NewValue); }
    else if (Param == "Iol")  { DIGITAL.SetIol  (Pins, NewValue); }
    else if (Param == "Ioh")  { DIGITAL.SetIoh  (Pins, NewValue); }
    else {
        std::cout << "Failed SetDigitalLevels (Pins = " << Pins << ", Param = " << Param << ", NewValue = " << NewValue << "), DebugString = " << DebugString << std::endl;
        return_result = TM_FAIL;
    }
    return (return_result);
}

// ---------------------------------------------------------------------------

TMResultM CheckDigitalLevels (const PinML &Pins, const StringS &Param, const FloatS &ExpectValue, const StringS &DebugString, const BoolS Display = true)
{
    TMResultM return_result = TM_PASS;
    bool validParam = false;
    FloatM1D ActualValue (Pins.GetNumPins ());
    if (Param == "Vil")       { validParam = true; ActualValue = DIGITAL.GetVil  (Pins); }
    else if (Param == "Vih")  { validParam = true; ActualValue = DIGITAL.GetVih  (Pins); }
    else if (Param == "Vol")  { validParam = true; ActualValue = DIGITAL.GetVol  (Pins); }
    else if (Param == "Voh")  { validParam = true; ActualValue = DIGITAL.GetVoh  (Pins); }
    else if (Param == "Vref") { validParam = true; ActualValue = DIGITAL.GetVref (Pins); }
    else if (Param == "Iol")  { validParam = true; ActualValue = DIGITAL.GetIol  (Pins); }
    else if (Param == "Ioh")  { validParam = true; ActualValue = DIGITAL.GetIoh  (Pins); }

    if (validParam == true) {
        FloatM1D ExpHigh (Pins.GetNumPins (), (double)ExpectValue + LEVELS_EPSILON);
        FloatM1D ExpLow  (Pins.GetNumPins (), (double)ExpectValue - LEVELS_EPSILON);
        if ((ActualValue > ExpHigh) || (ActualValue < ExpLow)) {
            return_result = TM_FAIL;
            if (Display != false) {
                std::cout << "Failed CheckDigitalLevels () - " << DebugString << ", Param = " << Param << ", Pins = " << Pins << std::endl;
                std::cout << "    ExpectValue = " << ExpectValue << std::endl;
                std::cout << "    ActualValue = " << ActualValue << std::endl;
            }
        }
    }
    else {
        return_result = TM_FAIL;
    }

    static const char *BPName = "AfterTest";
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At CheckDigitalLevels (AfterTest) - ";
        UserStr += DebugString;
        UserStr += " Results: ";
        UserStr += (return_result == TM_FAIL) ? "TM_FAIL" : "TM_PASS";
        UserStr += "\n";
        RunTime.Breakpoint(BPName, UserStr);
    }

    if (lPrint == true) std::cout << "CheckDigitalLevels (Pins = " << Pins << ", Param = " << Param << ", ExpectValue = " << ExpectValue << ", ActualValue = " << ActualValue << ", DebugString = " << DebugString << std::endl;

    return (return_result);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// *************************************************************************************
//  Module      : SimpleTimingTests.cpp
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
// Following #define are added to keep the merge of different application library files simple
#ifdef lPrint
#undef lPrint
#endif
#define lPrint lSimpleTimingTestsPrint

#include <Unison.h>

// ---------------------------------------------------------------------------

#define TIMING_EPSILON 5.0e-9
#define FREQ_EPSILON 2e3
// ---------------------------------------------------------------------------

static bool lPrint = false;

// ---------------------------------------------------------------------------

void EnableTimingTestsDebug (BoolS print)
{
    lPrint = print;
}

// ---------------------------------------------------------------------------

TMResultM SetDigitalPeriod (const StringS &Param, const StringS &TimesetName, const FloatS &NewValue, const StringS &DebugString)
{
    if (lPrint == true) std::cout << "SetDigitalPeriod (Param = " << Param << ", TimesetName = " << TimesetName << ", NewValue = " << NewValue << ", DebugString = " << DebugString << std::endl;

    TMResultM return_result = TM_PASS;

    // UDIG, Help, Need to find replacement for period setting. Till than return TM_PASS.

    return (return_result);
} // SetDigitalPeriod ()

// ---------------------------------------------------------------------------

TMResultM CheckDigitalPeriod (const StringS &Param, const StringS &TimesetName, const FloatS &ExpectValue, const StringS &DebugString)
{
    TMResultM return_result = TM_PASS;
    bool validParam = false;
    FloatM ActualValue = -1.0;

    // UDIG, Help, Need to find replacement for period checking. Till than return TM_PASS.

    if (lPrint == true) std::cout << "CheckDigitalPeriod (Param = " << Param << ", TimesetName = " << TimesetName << ", ExpectValue = " << ExpectValue << ", ActualValue = " << ActualValue  << ", DebugString = " << DebugString << std::endl;

    return (return_result);
} // CheckDigitalPeriod ()

// ---------------------------------------------------------------------------

TMResultM SetDigitalMarkerInfo (const PinML &Pins, const StringS &TimesetName, const StringS &Alias, const FloatS &NewDriveDataValue, const FloatS &NewStrobeDataValue, const StringS &DebugString)
{
    TMResultM return_result = TM_FAIL;
    int numPins = Pins.GetNumPins ();
    char AliasChar = Alias[0];

    // UDIG, Help, Need to find replacement for maker information. Till than return TM_PASS.
    return_result = TM_PASS;

    return (return_result);
} // SetDigitalMarkerInfo ()

// ---------------------------------------------------------------------------

TMResultM CheckDigitalMarkerInfo (const PinML &Pins, const StringS &TimesetName, const StringS &Alias, const FloatS &ExpectDriveDataValue, const FloatS &ExpectStrobeDataValue, const StringS &DebugString)
{
    TMResultM return_result = TM_PASS;
    int numPins = Pins.GetNumPins ();
    char AliasChar = Alias[0];
    bool lAnyChecked = false;

    // UDIG, Help, Need to find replacement for maker information. Till than return TM_PASS.

    return (return_result);
} // CheckDigitalMarkerInfo ()

// ---------------------------------------------------------------------------

TMResultM CheckActivePeriodTimesets (const StringS &DebugString)
{

    TMResultM return_result = TM_PASS;

    // UDIG, Help, Need to find replacement for getting active period checking. Till than return TM_PASS.

    return (return_result);
} // CheckActivePeriodTimesets()

// ---------------------------------------------------------------------------

TMResultM CheckDigitalFrequency (const StringS &Param, const StringS &TimesetName, const FloatS &ExpectValue, const StringS &DebugString)
{
    TMResultM return_result = TM_PASS;
    bool validParam = false;
    FloatM ActualValue = -1.0;

    // UDIG, Help, Need to find replacement for period checking. Till than return TM_PASS.

    if (lPrint == true) {
        std::cout << "CheckDigitalFrequency (Param = " << Param << ", TimesetName = " << TimesetName << ", ExpectValue = " << ExpectValue << ", ActualValue = " << ActualValue  << ", DebugString = " << DebugString << std::endl;
        ActualValue.Print();        
    }        

    return (return_result);
} // CheckDigitalFrequency ()


// ---------------------------------------------------------------------------
//                          Miscelleneous
// ---------------------------------------------------------------------------

TMResultM ModifyCounter (const StringS &Param, const StringS &BurstName, const UnsignedM &NewValue, const StringS &DebugString)
{
    if (lPrint == true) std::cout << "ModifyCounter (Param = " << Param << ", BurstName = " << BurstName << ", NewValue = " << NewValue << ", DebugString = " << DebugString << std::endl;

    TMResultM return_result = TM_PASS;
    if (Param == "Loop") {
        DIGITAL.ModifyLoopCounter (BurstName, NewValue);
    }
    else if (Param == "Repeat") {
        DIGITAL.ModifyRepeatCounter (BurstName, NewValue);
    }
    else {
        std::cout << "Unknown Param value. Failed ModifyCounter (Param = " << Param << ", BurstName = " << BurstName << ", NewValue = " << NewValue << ", DebugString = " << DebugString << std::endl;
        return_result = TM_FAIL;
    }   
         
    return (return_result);
} // ModifyCounter ()

// ---------------------------------------------------------------------------

TMResultM CheckCounter (const StringS &Param, const UnsignedM &ExpectValue, const StringS &DebugString)
{
    TMResultM return_result = TM_PASS;
    bool validParam = false;   
    UnsignedM ActualValue = 0;    
    if (Param == "Cycle")      { validParam = true; DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, ActualValue, ExpectValue); }

    if (validParam == true) {
        if (ActualValue != ExpectValue) {
            return_result = TM_FAIL;
            std::cout << "Failed CheckCounter () - " << DebugString << ", Param = " << Param << std::endl;
            std::cout << "    ExpectValue = " << ExpectValue << std::endl;
            std::cout << "    ActualValue = " << ActualValue << std::endl;
        }
    }
    else {
        return_result = TM_FAIL;
    } 
    
    if (lPrint == true) {
        std::cout << "CheckCounter (Param = " << Param << ", DebugString = " << DebugString << std::endl;    
        ActualValue.Print();        
    }            
    
    return (return_result);
} // CheckCounter ()


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// *************************************************************************************
//  Module      : DynamicTests.cpp
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
// Following #define are added to keep the merge of different application library files simple
#ifdef lPrint
#undef lPrint
#endif
#define lPrint lDynamicTestsPrint

#include <Unison.h>

// ---------------------------------------------------------------------------

static bool lPrint = false;

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void EnableDynamicTestsDebug (BoolS print)
{
    lPrint = print;
}

// ---------------------------------------------------------------------------
// Start of DynamicTest template support
// ---------------------------------------------------------------------------

const int MAX_DYNAMIC_FUNCTIONS = 50;

static TMResultM (*FuncTable[MAX_DYNAMIC_FUNCTIONS])(int);
static const char *FuncTableDebugInfo[MAX_DYNAMIC_FUNCTIONS];
static TMResultM (*SecAFuncTable[MAX_DYNAMIC_FUNCTIONS])(int);
static const char *SecAFuncTableDebugInfo[MAX_DYNAMIC_FUNCTIONS];
static TMResultM (*SecBFuncTable[MAX_DYNAMIC_FUNCTIONS])(int);
static const char *SecBFuncTableDebugInfo[MAX_DYNAMIC_FUNCTIONS];
static TMResultM (*SecCFuncTable[MAX_DYNAMIC_FUNCTIONS])(int);
static const char *SecCFuncTableDebugInfo[MAX_DYNAMIC_FUNCTIONS];
static TMResultM (*SecDFuncTable[MAX_DYNAMIC_FUNCTIONS])(int);
static const char *SecDFuncTableDebugInfo[MAX_DYNAMIC_FUNCTIONS];
static TMResultM (*SecEFuncTable[MAX_DYNAMIC_FUNCTIONS])(int);
static const char *SecEFuncTableDebugInfo[MAX_DYNAMIC_FUNCTIONS];
struct FuncTableSetup {
    int SecIndex;
    TMResultM (*SecFuncPtr)(int);
    const char *SecFuncDebugInfo;
};

enum SectionIndex {
    SECTION_NONE,
    SECTION_A,
    SECTION_B,
    SECTION_C,
    SECTION_D,
    SECTION_E,
    MAX_DYNAMIC_SECTIONS
};

static TMResultM DFuncNoAction (int funcCode)
{
    TMResultM result = TM_PASS;
    if (lPrint == true) std::cout << "    DFuncNoAction (" << funcCode << ") called" << std::endl;
    return (result);
}

static void InitFuncTables (SectionIndex SecIndex)
{
    switch (SecIndex) {
    case SECTION_NONE:
    for (int ii = 0; ii < (sizeof (FuncTable) / sizeof (FuncTable[0])); ii++) {
        FuncTable[ii] = DFuncNoAction;
        FuncTableDebugInfo[ii] = "NoAction";
    }
    break;
    case SECTION_A:
    for (int ii = 0; ii < (sizeof (SecAFuncTable) / sizeof (SecAFuncTable[0])); ii++) {
        SecAFuncTable[ii] = DFuncNoAction;
        SecAFuncTableDebugInfo[ii] = "NoAction";
    }
    break;
    case SECTION_B:
    for (int ii = 0; ii < (sizeof (SecBFuncTable) / sizeof (SecBFuncTable[0])); ii++) {
        SecBFuncTable[ii] = DFuncNoAction;
        SecBFuncTableDebugInfo[ii] = "NoAction";
    }
    break;

    case SECTION_C:
    for (int ii = 0; ii < (sizeof (SecCFuncTable) / sizeof (SecCFuncTable[0])); ii++) {
        SecCFuncTable[ii] = DFuncNoAction;
        SecCFuncTableDebugInfo[ii] = "NoAction";
    }
    break;
    case SECTION_D:
    for (int ii = 0; ii < (sizeof (SecDFuncTable) / sizeof (SecDFuncTable[0])); ii++) {
        SecDFuncTable[ii] = DFuncNoAction;
        SecDFuncTableDebugInfo[ii] = "NoAction";
    }
    break;
    case SECTION_E:
    for (int ii = 0; ii < (sizeof (SecEFuncTable) / sizeof (SecEFuncTable[0])); ii++) {
        SecEFuncTable[ii] = DFuncNoAction;
        SecEFuncTableDebugInfo[ii] = "NoAction";
    }
    break;
    }
}

static void SetFuncTableEntry (SectionIndex SecIndex, int FuncIndex, TMResultM (*FuncPtr)(int), const char *FuncDebugInfo)
{
    if (((SecIndex >= SECTION_NONE) && (SecIndex < MAX_DYNAMIC_SECTIONS)) && ((FuncIndex >= 0) && (FuncIndex < MAX_DYNAMIC_FUNCTIONS)) && (FuncPtr != NULL)) {
        switch (SecIndex) {
        case SECTION_NONE:
            if (lPrint == true) std::cout << "Adding function in FuncTable at index : " << FuncIndex << ", FuncDebugInfo : " << ((FuncDebugInfo != NULL) ? FuncDebugInfo : "Null") << std::endl;
            FuncTable[FuncIndex] = FuncPtr;
            FuncTableDebugInfo[FuncIndex] = FuncDebugInfo;
            break;
        case SECTION_A:
            if (lPrint == true) std::cout << "Adding function in SecAFuncTable at index : " << FuncIndex << ", FuncDebugInfo : " << ((FuncDebugInfo != NULL) ? FuncDebugInfo : "Null") << std::endl;
            SecAFuncTable[FuncIndex] = FuncPtr;
            SecAFuncTableDebugInfo[FuncIndex] = FuncDebugInfo;
            break;
        case SECTION_B:
            if (lPrint == true) std::cout << "Adding function in SecBFuncTable at index : " << FuncIndex << ", FuncDebugInfo : " << ((FuncDebugInfo != NULL) ? FuncDebugInfo : "Null") << std::endl;
            SecBFuncTable[FuncIndex] = FuncPtr;
            SecBFuncTableDebugInfo[FuncIndex] = FuncDebugInfo;
            break;
        case SECTION_C:
            if (lPrint == true) std::cout << "Adding function in SecCFuncTable at index : " << FuncIndex << ", FuncDebugInfo : " << ((FuncDebugInfo != NULL) ? FuncDebugInfo : "Null") << std::endl;
            SecCFuncTable[FuncIndex] = FuncPtr;
            SecCFuncTableDebugInfo[FuncIndex] = FuncDebugInfo;
            break;
        case SECTION_D:
            if (lPrint == true) std::cout << "Adding function in SecDFuncTable at index : " << FuncIndex << ", FuncDebugInfo : " << ((FuncDebugInfo != NULL) ? FuncDebugInfo : "Null") << std::endl;
            SecDFuncTable[FuncIndex] = FuncPtr;
            SecDFuncTableDebugInfo[FuncIndex] = FuncDebugInfo;
            break;
        case SECTION_E:
            if (lPrint == true) std::cout << "Adding function in SecEFuncTable at index : " << FuncIndex << ", FuncDebugInfo : " << ((FuncDebugInfo != NULL) ? FuncDebugInfo : "Null") << std::endl;
            SecEFuncTable[FuncIndex] = FuncPtr;
            SecEFuncTableDebugInfo[FuncIndex] = FuncDebugInfo;
            break;
        default: break;
        }
    }
    else {
        if (!((SecIndex >= SECTION_NONE) && (SecIndex < MAX_DYNAMIC_SECTIONS))) {
            std::cout << "Error in SetFuncTableEntry () : Invalid Section <" << SecIndex << "> detected." << std::endl;
        }
        if (!((FuncIndex >= 0) && (FuncIndex < MAX_DYNAMIC_FUNCTIONS))) {
            std::cout << "Error in SetFuncTableEntry () : Invalid FuncIndex <" << FuncIndex << "> detected." << std::endl;
        }
        if (!(FuncPtr != NULL)) {
            std::cout << "Error in SetFuncTableEntry () : Invalid FuncPtr <" << FuncPtr << "> detected." << std::endl;
        }
    }
}

// ---------------------------------------------------------------------------

// ------------- External API which can be used by other library -------------
void SetupUTestDynamicFuncTable (int NumFuncTableSize, void *FuncTableArrayPtr)
{
    InitFuncTables (SECTION_NONE);
    FuncTableSetup *FuncTableArray = (FuncTableSetup *)FuncTableArrayPtr;
    for (int ii = 0; ii < NumFuncTableSize; ii++) {
        SetFuncTableEntry (SECTION_NONE, ii, FuncTableArray[ii].SecFuncPtr, FuncTableArray[ii].SecFuncDebugInfo);
    }
}

void SetupCTestDynamicFuncTable (int NumFuncTableSize, void *FuncTableArrayPtr)
{
    InitFuncTables (SECTION_A);
    InitFuncTables (SECTION_B);
    InitFuncTables (SECTION_C);
    InitFuncTables (SECTION_D);
    InitFuncTables (SECTION_E);
    FuncTableSetup *FuncTableArray = (FuncTableSetup *)FuncTableArrayPtr;
    int seca_func_index = 0, secb_func_index = 0, secc_func_index = 0, secd_func_index = 0, sece_func_index = 0;
    for (int ii = 0; ii < NumFuncTableSize; ii++) {
        if (FuncTableArray[ii].SecIndex == SECTION_A) {
            SetFuncTableEntry (SECTION_A, seca_func_index, FuncTableArray[ii].SecFuncPtr, FuncTableArray[ii].SecFuncDebugInfo);
            sece_func_index = seca_func_index;
	    secd_func_index = seca_func_index;
	    secc_func_index = seca_func_index;
	    secb_func_index = seca_func_index;
            seca_func_index++;
        }
        else if (FuncTableArray[ii].SecIndex == SECTION_B) {
            SetFuncTableEntry (SECTION_B, secb_func_index, FuncTableArray[ii].SecFuncPtr, FuncTableArray[ii].SecFuncDebugInfo);
            sece_func_index = secb_func_index;
	    secd_func_index = secb_func_index;
	    secc_func_index = secb_func_index;
	    secb_func_index++;
            seca_func_index = secb_func_index;
        }
        else if (FuncTableArray[ii].SecIndex == SECTION_C) {
            SetFuncTableEntry (SECTION_C, secc_func_index, FuncTableArray[ii].SecFuncPtr, FuncTableArray[ii].SecFuncDebugInfo);
            sece_func_index = secc_func_index;
	    secd_func_index = secc_func_index;
	    secc_func_index++;
	    secb_func_index = secc_func_index;
            seca_func_index = secc_func_index;
        }
        else if (FuncTableArray[ii].SecIndex == SECTION_D) {
            SetFuncTableEntry (SECTION_D, secd_func_index, FuncTableArray[ii].SecFuncPtr, FuncTableArray[ii].SecFuncDebugInfo);
            sece_func_index = secd_func_index;
	    secd_func_index++;
	    secc_func_index = secd_func_index;
	    secb_func_index = secd_func_index;
            seca_func_index = secd_func_index;
        }
        else if (FuncTableArray[ii].SecIndex == SECTION_E) {
            SetFuncTableEntry (SECTION_E, sece_func_index, FuncTableArray[ii].SecFuncPtr, FuncTableArray[ii].SecFuncDebugInfo);
            sece_func_index++;
	    secd_func_index = sece_func_index;
	    secc_func_index = sece_func_index;
	    secb_func_index = sece_func_index;
            seca_func_index = sece_func_index;
        }
    }
}

// ------------- External API which can be used by other library -------------
void DAfterTestBreakPoint (StringS FuncName, const char *FuncDebugInfo)
{
    static const char *BPName = "AfterTest";
    if (RunTime.BreakpointActive (BPName)) {
        StringS UserStr = "At DAfterTestBreakPoint (AfterTest) - FuncName: " + FuncName;
        if (FuncDebugInfo != NULL) {
            UserStr += ", DebugInfo: ";
            UserStr += FuncDebugInfo;
        }
        RunTime.Breakpoint (BPName, UserStr);
    }
}

// ---------------------------------------------------------------------------

#define FUNC_MACRO_NonCTest(x) \
TMResultM NonCTestFunc##x() \
{ \
    TMResultM result = TM_NOTEST; \
    int FuncIndex = x; \
    StringS FuncName = "NonCTestFunc" #x; \
    if (lPrint == true) std::cout << "Enter " << FuncName << " - DebugInfo: " << ((FuncTableDebugInfo[FuncIndex] != NULL) ? FuncTableDebugInfo[FuncIndex] : "No Info") << std::endl; \
    if ((FuncTable[FuncIndex] != NULL) && (FuncTable[FuncIndex] != DFuncNoAction)) { \
        result = (*FuncTable[FuncIndex])(FuncIndex); \
        DAfterTestBreakPoint (FuncName, FuncTableDebugInfo[FuncIndex]); \
    } \
    if (lPrint == true) std::cout << "Exit  " << FuncName << " - DebugInfo: " << ((FuncTableDebugInfo[FuncIndex] != NULL) ? FuncTableDebugInfo[FuncIndex] : "No Info") << ", result: " << result << std::endl; \
    return (result); \
}

#define FUNC_MACRO_SecA(x) \
TMResultM SecA_Func##x() \
{ \
    TMResultM result = TM_NOTEST; \
    int FuncIndex = x; \
    StringS FuncName = "SecA_Func" #x; \
    if (lPrint == true) std::cout << "Enter " << FuncName << " - DebugInfo: " << ((SecAFuncTableDebugInfo[FuncIndex] != NULL) ? SecAFuncTableDebugInfo[FuncIndex] : "No Info") << std::endl; \
    if ((SecAFuncTable[FuncIndex] != NULL) && (SecAFuncTable[FuncIndex] != DFuncNoAction)) { \
        result = (*SecAFuncTable[FuncIndex])(FuncIndex); \
        DAfterTestBreakPoint (FuncName, SecAFuncTableDebugInfo[FuncIndex]); \
    } \
    if (lPrint == true) std::cout << "Exit  " << FuncName << " - DebugInfo: " << ((SecAFuncTableDebugInfo[FuncIndex] != NULL) ? SecAFuncTableDebugInfo[FuncIndex] : "No Info") << ", result: " << result << std::endl; \
    return (result); \
}

#define FUNC_MACRO_SecB(x) \
TMResultM SecB_Func##x() \
{ \
    TMResultM result = TM_NOTEST; \
    int FuncIndex = x; \
    StringS FuncName = "SecB_Func" #x; \
    if (lPrint == true) std::cout << "Enter " << FuncName << " - DebugInfo: " << ((SecBFuncTableDebugInfo[FuncIndex] != NULL) ? SecBFuncTableDebugInfo[FuncIndex] : "No Info") << std::endl; \
    if ((SecBFuncTable[FuncIndex] != NULL) && (SecBFuncTable[FuncIndex] != DFuncNoAction)) { \
        result = (*SecBFuncTable[FuncIndex])(FuncIndex); \
        DAfterTestBreakPoint (FuncName, SecBFuncTableDebugInfo[FuncIndex]); \
    } \
    if (lPrint == true) std::cout << "Exit  " << FuncName << " - DebugInfo: " << ((SecBFuncTableDebugInfo[FuncIndex] != NULL) ? SecBFuncTableDebugInfo[FuncIndex] : "No Info") << ", result: " << result << std::endl; \
    return (result); \
}

#define FUNC_MACRO_SecC(x) \
TMResultM SecC_Func##x() \
{ \
    TMResultM result = TM_NOTEST; \
    int FuncIndex = x; \
    StringS FuncName = "SecC_Func" #x; \
    if (lPrint == true) std::cout << "Enter " << FuncName << " - DebugInfo: " << ((SecCFuncTableDebugInfo[FuncIndex] != NULL) ? SecCFuncTableDebugInfo[FuncIndex] : "No Info") << std::endl; \
    if ((SecCFuncTable[FuncIndex] != NULL) && (SecCFuncTable[FuncIndex] != DFuncNoAction)) { \
        result = (*SecCFuncTable[FuncIndex])(FuncIndex); \
        DAfterTestBreakPoint (FuncName, SecCFuncTableDebugInfo[FuncIndex]); \
    } \
    if (lPrint == true) std::cout << "Exit  " << FuncName << " - DebugInfo: " << ((SecCFuncTableDebugInfo[FuncIndex] != NULL) ? SecCFuncTableDebugInfo[FuncIndex] : "No Info") << ", result: " << result << std::endl; \
    return (result); \
}

#define FUNC_MACRO_SecD(x) \
TMResultM SecD_Func##x() \
{ \
    TMResultM result = TM_NOTEST; \
    int FuncIndex = x; \
    StringS FuncName = "SecD_Func" #x; \
    if (lPrint == true) std::cout << "Enter " << FuncName << " - DebugInfo: " << ((SecDFuncTableDebugInfo[FuncIndex] != NULL) ? SecDFuncTableDebugInfo[FuncIndex] : "No Info") << std::endl; \
    if ((SecDFuncTable[FuncIndex] != NULL) && (SecDFuncTable[FuncIndex] != DFuncNoAction)) { \
        result = (*SecDFuncTable[FuncIndex])(FuncIndex); \
        DAfterTestBreakPoint (FuncName, SecDFuncTableDebugInfo[FuncIndex]); \
    } \
    if (lPrint == true) std::cout << "Exit  " << FuncName << " - DebugInfo: " << ((SecDFuncTableDebugInfo[FuncIndex] != NULL) ? SecDFuncTableDebugInfo[FuncIndex] : "No Info") << ", result: " << result << std::endl; \
    return (result); \
}

#define FUNC_MACRO_SecE(x) \
TMResultM SecE_Func##x() \
{ \
    TMResultM result = TM_NOTEST; \
    int FuncIndex = x; \
    StringS FuncName = "SecE_Func" #x; \
    if (lPrint == true) std::cout << "Enter " << FuncName << " - DebugInfo: " << ((SecEFuncTableDebugInfo[FuncIndex] != NULL) ? SecEFuncTableDebugInfo[FuncIndex] : "No Info") << std::endl; \
    if ((SecEFuncTable[FuncIndex] != NULL) && (SecEFuncTable[FuncIndex] != DFuncNoAction)) { \
        result = (*SecEFuncTable[FuncIndex])(FuncIndex); \
        DAfterTestBreakPoint (FuncName, SecEFuncTableDebugInfo[FuncIndex]); \
    } \
    if (lPrint == true) std::cout << "Exit  " << FuncName << " - DebugInfo: " << ((SecEFuncTableDebugInfo[FuncIndex] != NULL) ? SecEFuncTableDebugInfo[FuncIndex] : "No Info") << ", result: " << result << std::endl; \
    return (result); \
}

FUNC_MACRO_NonCTest(0);
FUNC_MACRO_NonCTest(1);
FUNC_MACRO_NonCTest(2);
FUNC_MACRO_NonCTest(3);
FUNC_MACRO_NonCTest(4);
FUNC_MACRO_NonCTest(5);
FUNC_MACRO_NonCTest(6);
FUNC_MACRO_NonCTest(7);
FUNC_MACRO_NonCTest(8);
FUNC_MACRO_NonCTest(9);
FUNC_MACRO_NonCTest(10);
FUNC_MACRO_NonCTest(11);
FUNC_MACRO_NonCTest(12);
FUNC_MACRO_NonCTest(13);
FUNC_MACRO_NonCTest(14);
FUNC_MACRO_NonCTest(15);
FUNC_MACRO_NonCTest(16);
FUNC_MACRO_NonCTest(17);
FUNC_MACRO_NonCTest(18);
FUNC_MACRO_NonCTest(19);
FUNC_MACRO_NonCTest(20);
FUNC_MACRO_NonCTest(21);
FUNC_MACRO_NonCTest(22);
FUNC_MACRO_NonCTest(23);
FUNC_MACRO_NonCTest(24);
FUNC_MACRO_NonCTest(25);
FUNC_MACRO_NonCTest(26);
FUNC_MACRO_NonCTest(27);
FUNC_MACRO_NonCTest(28);
FUNC_MACRO_NonCTest(29);
FUNC_MACRO_NonCTest(30);
FUNC_MACRO_NonCTest(31);
FUNC_MACRO_NonCTest(32);
FUNC_MACRO_NonCTest(33);
FUNC_MACRO_NonCTest(34);
FUNC_MACRO_NonCTest(35);
FUNC_MACRO_NonCTest(36);
FUNC_MACRO_NonCTest(37);
FUNC_MACRO_NonCTest(38);
FUNC_MACRO_NonCTest(39);
FUNC_MACRO_NonCTest(40);
FUNC_MACRO_NonCTest(41);
FUNC_MACRO_NonCTest(42);
FUNC_MACRO_NonCTest(43);
FUNC_MACRO_NonCTest(44);
FUNC_MACRO_NonCTest(45);
FUNC_MACRO_NonCTest(46);
FUNC_MACRO_NonCTest(47);
FUNC_MACRO_NonCTest(48);
FUNC_MACRO_NonCTest(49);

FUNC_MACRO_SecA(0);
FUNC_MACRO_SecA(1);
FUNC_MACRO_SecA(2);
FUNC_MACRO_SecA(3);
FUNC_MACRO_SecA(4);
FUNC_MACRO_SecA(5);
FUNC_MACRO_SecA(6);
FUNC_MACRO_SecA(7);
FUNC_MACRO_SecA(8);
FUNC_MACRO_SecA(9);
FUNC_MACRO_SecA(10);
FUNC_MACRO_SecA(11);
FUNC_MACRO_SecA(12);
FUNC_MACRO_SecA(13);
FUNC_MACRO_SecA(14);
FUNC_MACRO_SecA(15);
FUNC_MACRO_SecA(16);
FUNC_MACRO_SecA(17);
FUNC_MACRO_SecA(18);
FUNC_MACRO_SecA(19);
FUNC_MACRO_SecA(20);
FUNC_MACRO_SecA(21);
FUNC_MACRO_SecA(22);
FUNC_MACRO_SecA(23);
FUNC_MACRO_SecA(24);
FUNC_MACRO_SecA(25);
FUNC_MACRO_SecA(26);
FUNC_MACRO_SecA(27);
FUNC_MACRO_SecA(28);
FUNC_MACRO_SecA(29);
FUNC_MACRO_SecA(30);
FUNC_MACRO_SecA(31);
FUNC_MACRO_SecA(32);
FUNC_MACRO_SecA(33);
FUNC_MACRO_SecA(34);
FUNC_MACRO_SecA(35);
FUNC_MACRO_SecA(36);
FUNC_MACRO_SecA(37);
FUNC_MACRO_SecA(38);
FUNC_MACRO_SecA(39);
FUNC_MACRO_SecA(40);
FUNC_MACRO_SecA(41);
FUNC_MACRO_SecA(42);
FUNC_MACRO_SecA(43);
FUNC_MACRO_SecA(44);
FUNC_MACRO_SecA(45);
FUNC_MACRO_SecA(46);
FUNC_MACRO_SecA(47);
FUNC_MACRO_SecA(48);
FUNC_MACRO_SecA(49);

FUNC_MACRO_SecB(0);
FUNC_MACRO_SecB(1);
FUNC_MACRO_SecB(2);
FUNC_MACRO_SecB(3);
FUNC_MACRO_SecB(4);
FUNC_MACRO_SecB(5);
FUNC_MACRO_SecB(6);
FUNC_MACRO_SecB(7);
FUNC_MACRO_SecB(8);
FUNC_MACRO_SecB(9);
FUNC_MACRO_SecB(10);
FUNC_MACRO_SecB(11);
FUNC_MACRO_SecB(12);
FUNC_MACRO_SecB(13);
FUNC_MACRO_SecB(14);
FUNC_MACRO_SecB(15);
FUNC_MACRO_SecB(16);
FUNC_MACRO_SecB(17);
FUNC_MACRO_SecB(18);
FUNC_MACRO_SecB(19);
FUNC_MACRO_SecB(20);
FUNC_MACRO_SecB(21);
FUNC_MACRO_SecB(22);
FUNC_MACRO_SecB(23);
FUNC_MACRO_SecB(24);
FUNC_MACRO_SecB(25);
FUNC_MACRO_SecB(26);
FUNC_MACRO_SecB(27);
FUNC_MACRO_SecB(28);
FUNC_MACRO_SecB(29);
FUNC_MACRO_SecB(30);
FUNC_MACRO_SecB(31);
FUNC_MACRO_SecB(32);
FUNC_MACRO_SecB(33);
FUNC_MACRO_SecB(34);
FUNC_MACRO_SecB(35);
FUNC_MACRO_SecB(36);
FUNC_MACRO_SecB(37);
FUNC_MACRO_SecB(38);
FUNC_MACRO_SecB(39);
FUNC_MACRO_SecB(40);
FUNC_MACRO_SecB(41);
FUNC_MACRO_SecB(42);
FUNC_MACRO_SecB(43);
FUNC_MACRO_SecB(44);
FUNC_MACRO_SecB(45);
FUNC_MACRO_SecB(46);
FUNC_MACRO_SecB(47);
FUNC_MACRO_SecB(48);
FUNC_MACRO_SecB(49);


FUNC_MACRO_SecC(0);
FUNC_MACRO_SecC(1);
FUNC_MACRO_SecC(2);
FUNC_MACRO_SecC(3);
FUNC_MACRO_SecC(4);
FUNC_MACRO_SecC(5);
FUNC_MACRO_SecC(6);
FUNC_MACRO_SecC(7);
FUNC_MACRO_SecC(8);
FUNC_MACRO_SecC(9);
FUNC_MACRO_SecC(10);
FUNC_MACRO_SecC(11);
FUNC_MACRO_SecC(12);
FUNC_MACRO_SecC(13);
FUNC_MACRO_SecC(14);
FUNC_MACRO_SecC(15);
FUNC_MACRO_SecC(16);
FUNC_MACRO_SecC(17);
FUNC_MACRO_SecC(18);
FUNC_MACRO_SecC(19);
FUNC_MACRO_SecC(20);
FUNC_MACRO_SecC(21);
FUNC_MACRO_SecC(22);
FUNC_MACRO_SecC(23);
FUNC_MACRO_SecC(24);
FUNC_MACRO_SecC(25);
FUNC_MACRO_SecC(26);
FUNC_MACRO_SecC(27);
FUNC_MACRO_SecC(28);
FUNC_MACRO_SecC(29);
FUNC_MACRO_SecC(30);
FUNC_MACRO_SecC(31);
FUNC_MACRO_SecC(32);
FUNC_MACRO_SecC(33);
FUNC_MACRO_SecC(34);
FUNC_MACRO_SecC(35);
FUNC_MACRO_SecC(36);
FUNC_MACRO_SecC(37);
FUNC_MACRO_SecC(38);
FUNC_MACRO_SecC(39);
FUNC_MACRO_SecC(40);
FUNC_MACRO_SecC(41);
FUNC_MACRO_SecC(42);
FUNC_MACRO_SecC(43);
FUNC_MACRO_SecC(44);
FUNC_MACRO_SecC(45);
FUNC_MACRO_SecC(46);
FUNC_MACRO_SecC(47);
FUNC_MACRO_SecC(48);
FUNC_MACRO_SecC(49);

FUNC_MACRO_SecD(0);
FUNC_MACRO_SecD(1);
FUNC_MACRO_SecD(2);
FUNC_MACRO_SecD(3);
FUNC_MACRO_SecD(4);
FUNC_MACRO_SecD(5);
FUNC_MACRO_SecD(6);
FUNC_MACRO_SecD(7);
FUNC_MACRO_SecD(8);
FUNC_MACRO_SecD(9);
FUNC_MACRO_SecD(10);
FUNC_MACRO_SecD(11);
FUNC_MACRO_SecD(12);
FUNC_MACRO_SecD(13);
FUNC_MACRO_SecD(14);
FUNC_MACRO_SecD(15);
FUNC_MACRO_SecD(16);
FUNC_MACRO_SecD(17);
FUNC_MACRO_SecD(18);
FUNC_MACRO_SecD(19);
FUNC_MACRO_SecD(20);
FUNC_MACRO_SecD(21);
FUNC_MACRO_SecD(22);
FUNC_MACRO_SecD(23);
FUNC_MACRO_SecD(24);
FUNC_MACRO_SecD(25);
FUNC_MACRO_SecD(26);
FUNC_MACRO_SecD(27);
FUNC_MACRO_SecD(28);
FUNC_MACRO_SecD(29);
FUNC_MACRO_SecD(30);
FUNC_MACRO_SecD(31);
FUNC_MACRO_SecD(32);
FUNC_MACRO_SecD(33);
FUNC_MACRO_SecD(34);
FUNC_MACRO_SecD(35);
FUNC_MACRO_SecD(36);
FUNC_MACRO_SecD(37);
FUNC_MACRO_SecD(38);
FUNC_MACRO_SecD(39);
FUNC_MACRO_SecD(40);
FUNC_MACRO_SecD(41);
FUNC_MACRO_SecD(42);
FUNC_MACRO_SecD(43);
FUNC_MACRO_SecD(44);
FUNC_MACRO_SecD(45);
FUNC_MACRO_SecD(46);
FUNC_MACRO_SecD(47);
FUNC_MACRO_SecD(48);
FUNC_MACRO_SecD(49);

FUNC_MACRO_SecE(0);
FUNC_MACRO_SecE(1);
FUNC_MACRO_SecE(2);
FUNC_MACRO_SecE(3);
FUNC_MACRO_SecE(4);
FUNC_MACRO_SecE(5);
FUNC_MACRO_SecE(6);
FUNC_MACRO_SecE(7);
FUNC_MACRO_SecE(8);
FUNC_MACRO_SecE(9);
FUNC_MACRO_SecE(10);
FUNC_MACRO_SecE(11);
FUNC_MACRO_SecE(12);
FUNC_MACRO_SecE(13);
FUNC_MACRO_SecE(14);
FUNC_MACRO_SecE(15);
FUNC_MACRO_SecE(16);
FUNC_MACRO_SecE(17);
FUNC_MACRO_SecE(18);
FUNC_MACRO_SecE(19);
FUNC_MACRO_SecE(20);
FUNC_MACRO_SecE(21);
FUNC_MACRO_SecE(22);
FUNC_MACRO_SecE(23);
FUNC_MACRO_SecE(24);
FUNC_MACRO_SecE(25);
FUNC_MACRO_SecE(26);
FUNC_MACRO_SecE(27);
FUNC_MACRO_SecE(28);
FUNC_MACRO_SecE(29);
FUNC_MACRO_SecE(30);
FUNC_MACRO_SecE(31);
FUNC_MACRO_SecE(32);
FUNC_MACRO_SecE(33);
FUNC_MACRO_SecE(34);
FUNC_MACRO_SecE(35);
FUNC_MACRO_SecE(36);
FUNC_MACRO_SecE(37);
FUNC_MACRO_SecE(38);
FUNC_MACRO_SecE(39);
FUNC_MACRO_SecE(40);
FUNC_MACRO_SecE(41);
FUNC_MACRO_SecE(42);
FUNC_MACRO_SecE(43);
FUNC_MACRO_SecE(44);
FUNC_MACRO_SecE(45);
FUNC_MACRO_SecE(46);
FUNC_MACRO_SecE(47);
FUNC_MACRO_SecE(48);
FUNC_MACRO_SecE(49);
// ---------------------------------------------------------------------------
// End of DynamicTest template support
// ---------------------------------------------------------------------------

TMResultM DefaultFuncTable ()
{
    SetupUTestDynamicFuncTable (0, NULL);
    SetupCTestDynamicFuncTable (0, NULL);
    return (TM_PASS);
}

// ---------------------------------------------------------------------------
// ------------- End   of API which can be used by other library -------------
// ---------------------------------------------------------------------------
