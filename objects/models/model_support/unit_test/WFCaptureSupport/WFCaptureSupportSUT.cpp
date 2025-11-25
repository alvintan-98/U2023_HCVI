////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Pete Reiter
// Module:  WFCaptureSupportSUT.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include "PatternDebug.hxx"
#include "dev/UTLWFCaptureSupport.h"
#include <algorithm>
#include <stdexcept>
#undef TC
#include "boost/foreach.hpp"

const char *Setup1 = "PS_DR1122";
const char *Setup2 = "PS_DR2288";

TEST(WFCapture)
{   
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return;

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK (setup != NULL);
    if (!setup) return;
    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst

    EVW_WFCapture *capture = (EVW_WFCapture *)TR_FindSymbol("capDebug");
    CHECK (capture != NULL);
    if (!capture) return;
    EVW_WFDataLog *dlog = new (BASE_SHMINFO) EVW_WFDataLog();
    capture->SetResultDatalog (dlog); // the tool usually does this
    capture->Execute(); // execute the capture. This is necessary to interpret the capture params

    int captureId = capture->GetID();
    UTLWFCaptureSupport wfcap(captureId);
    CHECK (wfcap.Valid());
    if (!wfcap.Valid()) return;

    vector<UTLDigitalSlice> slices = setup->GetDigitalSliceArray();
    int numSlices = slices.size();
    CHECK_EQUAL (2, numSlices);

    UTL::SITE expectSite(UTL::SITE_1);
    UTLWFCaptureTriggerType expectStartTrigger = UTLWFCaptureTriggerCount;
    UTLWFCaptureTriggerType expectStopTrigger = UTLWFCaptureTriggerCount;
    int expectStartCycle[] = { 1, 1 };
    int expectStopCycle[] = { 91, 182 }; 
    int expectStartPlid[] = { -1, -1 };
    int expectStopPlid[] = { -1, -1 };
    int expectNumVoltageSteps = 15;
    double expectResolution = 2e-9;
    double expectRefTime = 0.0;

    UTLWFCaptureGlobalParams globalParams = wfcap.GetGlobalParams ();
    CHECK_EQUAL (expectSite, globalParams.site);
    CHECK_EQUAL (expectNumVoltageSteps, globalParams.numberVoltageSteps);
    CHECK_EQUAL (expectResolution, globalParams.resolution);

    for (int sliceIndex = 0; sliceIndex < numSlices; sliceIndex++)
    {
        UTLDigitalSlice slice = slices[sliceIndex];
        UTLWFCaptureSliceParams params = wfcap.GetSliceParams (slice);
        
        CHECK_EQUAL (slice.GetDomainId(), params.slice.GetDomainId());
        CHECK_EQUAL (slice.GetDataRatio(), params.slice.GetDataRatio());
        CHECK_EQUAL (expectStartTrigger, params.startTriggerType);
        CHECK_EQUAL (expectStopTrigger, params.stopTriggerType);
        CHECK_EQUAL (expectStartCycle[sliceIndex], params.startCycle);
        CHECK_EQUAL (expectStopCycle[sliceIndex], params.cycleCount);
        CHECK_EQUAL (expectStartPlid[sliceIndex], params.startPlid);
        CHECK_EQUAL (expectStopPlid[sliceIndex], params.stopPlid);
        CHECK_CLOSE (expectRefTime, params.refTime, 1e-9);
    }

    for (int sliceIndex = 0; sliceIndex < numSlices; sliceIndex++)
    {
        UTLDigitalSlice slice = slices[sliceIndex];
        double refTime = 1725e-9; // moves the start by 12 cycles in the middle of cycle 13
        double expectRefTime = 1700e-9; // this is the actual start of the cycle
        UTLWFCaptureSliceParams params = wfcap.GetSliceParams (slice, refTime);
        int expectOffset = 6 * slice.GetDataRatio();

        CHECK_EQUAL (expectStartCycle[sliceIndex] + expectOffset, params.startCycle);
        CHECK_EQUAL (expectStopCycle[sliceIndex] - expectOffset, params.cycleCount);
        CHECK_CLOSE (expectRefTime, params.refTime, 1e-9);
    }

    int expectNumRows = 5;
    UTL::PinML expectPins[] = { UTL::PinML("AllPins"), UTL::PinML("AllPinsSorted"), UTL::PinML("AllIns"), 
        UTL::PinML("AllOuts"), UTL::PinML("AllBids") };
    UTLWFCaptureRowType expectRowType[] = { UTLWFCaptureRowScope, UTLWFCaptureRowTrilevel, UTLWFCaptureRowTrilevel, UTLWFCaptureRowTrilevel, UTLWFCaptureRowDisabled };
    double expectHigh[] = { 5.0, .6, 3.0, 3.0, 0.0 };
    double expectLow[] = { -.5, .4, 1.0, 1.0, 0.0 };
    UTLWFCaptureVoltageType expectLowVoltageType[] = { UTLWFCaptureMinMaxVoltage, UTLWFCaptureRatioVoltage, UTLWFCaptureFixedVoltage, UTLWFCaptureFixedVoltage, UTLWFCaptureNoVoltage };
    UTLWFCaptureVoltageType expectHighVoltageType[] = { UTLWFCaptureMinMaxVoltage, UTLWFCaptureRatioVoltage, UTLWFCaptureFixedVoltage, UTLWFCaptureFixedVoltage, UTLWFCaptureNoVoltage };

    int numRows = wfcap.GetNumRows();
    CHECK_EQUAL (expectNumRows, numRows);
    for (int rowIndex = 0; rowIndex < numRows; rowIndex++)
    {
        UTLWFCaptureRowParams rowParams = wfcap.GetRowParams(rowIndex);
        CHECK_EQUAL (expectPins[rowIndex], rowParams.pins);
        CHECK_EQUAL (expectRowType[rowIndex], rowParams.rowType);
        CHECK_EQUAL (expectHigh[rowIndex], rowParams.high);
        CHECK_EQUAL (expectLow[rowIndex], rowParams.low);
        CHECK_EQUAL (expectLowVoltageType[rowIndex], rowParams.lowVoltageType);
        CHECK_EQUAL (expectHighVoltageType[rowIndex], rowParams.highVoltageType);
    }
}

TEST(WFCapture_labelStartStop)
{   
    UnitTestSetupObjects setupObjects(Setup2);
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return;

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
    CHECK (setup != NULL);
    if (!setup) return;
    DIGITAL.ExecutePattern("Pat_DR2288_1"); // set the active burst

    EVW_WFCapture *capture = (EVW_WFCapture *)TR_FindSymbol("capDebug_labelStartStop");
    CHECK (capture != NULL);
    if (!capture) return;
    EVW_WFDataLog *dlog = new (BASE_SHMINFO) EVW_WFDataLog();
    capture->SetResultDatalog (dlog); // the tool usually does this
    capture->Execute(); // execute the capture. This is necessary to interpret the capture params

    int captureId = capture->GetID();
    UTLWFCaptureSupport wfcap(captureId);
    CHECK (wfcap.Valid());
    if (!wfcap.Valid()) return;

    vector<UTLDigitalSlice> slices = setup->GetDigitalSliceArray();
    int numSlices = slices.size();
    CHECK_EQUAL (2, numSlices);

    UTL::SITE expectSite(UTL::SITE_1);
    UTLWFCaptureTriggerType expectStartTrigger = UTLWFCaptureTriggerLabel;
    UTLWFCaptureTriggerType expectStopTrigger = UTLWFCaptureTriggerLabel;
    int expectStartCycle[] = { 0, 0 };
    int expectStopCycle[] = { 0, 0 }; 
    int expectStartPlid[] = { 3, 3 };
    int expectStopPlid[] = { 4, 4 };
    int expectNumVoltageSteps = 10;
    double expectResolution = 5e-9;

    UTLWFCaptureGlobalParams globalParams = wfcap.GetGlobalParams ();
    CHECK_EQUAL (expectSite, globalParams.site);
    CHECK_EQUAL (expectNumVoltageSteps, globalParams.numberVoltageSteps);
    CHECK_EQUAL (expectResolution, globalParams.resolution);

    for (int sliceIndex = 0; sliceIndex < numSlices; sliceIndex++)
    {
        UTLDigitalSlice slice = slices[sliceIndex];
        UTLWFCaptureSliceParams params = wfcap.GetSliceParams (slice);
        
        CHECK_EQUAL (slice.GetDomainId(), params.slice.GetDomainId());
        CHECK_EQUAL (slice.GetDataRatio(), params.slice.GetDataRatio());
        CHECK_EQUAL (expectStartTrigger, params.startTriggerType);
        CHECK_EQUAL (expectStopTrigger, params.stopTriggerType);
        CHECK_EQUAL (expectStartCycle[sliceIndex], params.startCycle);
        CHECK_EQUAL (expectStopCycle[sliceIndex], params.cycleCount);
        CHECK_EQUAL (expectStartPlid[sliceIndex], params.startPlid);
        CHECK_EQUAL (expectStopPlid[sliceIndex], params.stopPlid);
    }

    for (int sliceIndex = 0; sliceIndex < numSlices; sliceIndex++)
    {
        UTLDigitalSlice slice = slices[sliceIndex];
        double refTime = 1725e-9; // moves the start by 17 cycles in the middle of cycle 30
        double expectRefTime = 1700e-9; // this is the actual start of the cycle, relative to start label
        UTLWFCaptureSliceParams params = wfcap.GetSliceParams (slice, refTime);
        int expectOffset = 17 * slice.GetDataRatio();

        CHECK_EQUAL (expectOffset, params.startCycle);
        CHECK_EQUAL (0, params.cycleCount);
        CHECK_CLOSE (expectRefTime, params.refTime, 1e-9);
    }
}

TEST(PatternDebug)
{
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return;

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK (setup != NULL);
    if (!setup) return;
    EV_CURTP->ResetChangeFlags(EVG_PWT_CHANGE);

    DIGITAL.ExecutePattern("Pat_DR1122_2"); // set the active burst

    EVO_PatternDebug *pdebug = new (BASE_SHMINFO) EVO_PatternDebug();
    EVD_PatDebugDataSet pdds;
    pdds.SetDebugObject (pdebug);
    pdds.InitializeContext();
    EVD_SetupDef setupDef;
    setupDef.SetResolution ("5.0nS");
    setupDef.SetVoltageStep ("10");
    pdds.Config(setupDef);
    int patternDebugId = pdebug->GetID();
    UTLWFCaptureSupport wfcap(patternDebugId);
    CHECK (wfcap.Valid());
    if (!wfcap.Valid()) return;

    vector<UTLDigitalSlice> slices = setup->GetDigitalSliceArray();
    int numSlices = slices.size();
    CHECK_EQUAL (2, numSlices);

    UTL::SITE expectSite(UTL::SITE_1);
    UTLWFCaptureTriggerType expectStartTrigger = UTLWFCaptureTriggerCount;
    UTLWFCaptureTriggerType expectStopTrigger = UTLWFCaptureTriggerCount;
    const int numPdebugTest = 2;
    const int numSlice = 2;
    int expectStartCycle[numPdebugTest][numSlice] = { { 1, 1 }, { 9000, 18000} };
    int expectStopCycle[numPdebugTest][numSlice] = { { 85, 170 }, { 9500, 19000} }; 
    int expectStartPlid[] = { -1, -1 };
    int expectStopPlid[] = { -1, -1 };
    int expectNumVoltageSteps = 10;
    double expectResolution = 5e-9;

    for (int pdebugTest = 0; pdebugTest < numPdebugTest; pdebugTest++)
      {
	pdebug->GetWFData().ClearFlag(EVD_HWDFlagWaiting); // normally pdebug execution clears this
	//
	// configure the start/stop time of the capture
	EV_VSegData segDataStart, segDataStop;
	// lookup the stop time using segment info. Time will be the same for
	// all slices, so it doesn't matter which one we use.
	setup->GetSegmentInfo (slices[1], expectStartCycle[pdebugTest][1], segDataStart);
	setup->GetSegmentInfo (slices[1], expectStopCycle[pdebugTest][1], segDataStop);
	if ((segDataStart.DataStatus & EVP_SegFatalError) == 0 &&
	    (segDataStop.DataStatus & EVP_SegFatalError) == 0)
	  pdds.GetPatternData(segDataStart.StartTic, segDataStop.StartTic); 

	double expectRefTime = EV_CURTP->Stage3()->TicksToTime (segDataStart.StartTic);
	pdds.LoadHWWaveformData (); // copy the setup to the hwwfdata object

	UTLWFCaptureGlobalParams globalParams = wfcap.GetGlobalParams();
	CHECK_EQUAL (expectSite, globalParams.site);
	CHECK_EQUAL (expectNumVoltageSteps, globalParams.numberVoltageSteps);
	CHECK_EQUAL (expectResolution, globalParams.resolution);

	for (int sliceIndex = 0; sliceIndex < numSlices; sliceIndex++)
	  {
	    UTLDigitalSlice slice = slices[sliceIndex];
	    UTLWFCaptureSliceParams params = wfcap.GetSliceParams (slice);
        
	    CHECK_EQUAL (slice.GetDomainId(), params.slice.GetDomainId());
	    CHECK_EQUAL (slice.GetDataRatio(), params.slice.GetDataRatio());
	    CHECK_EQUAL (expectStartTrigger, params.startTriggerType);
	    CHECK_EQUAL (expectStopTrigger, params.stopTriggerType);
	    // pattern debug adds on some extra cycles beyond what the 
	    // tool asks for, so it's hard to predict exactly what will
	    // come back.
	    CHECK (params.startCycle <= expectStartCycle[pdebugTest][sliceIndex]);
	    int expectCycleCount = expectStopCycle[pdebugTest][sliceIndex] - expectStartCycle[pdebugTest][sliceIndex] + 1;
	    CHECK (params.cycleCount >= expectCycleCount);
	    CHECK_EQUAL (expectStartPlid[sliceIndex], params.startPlid);
	    CHECK_EQUAL (expectStopPlid[sliceIndex], params.stopPlid);
	    CHECK (expectRefTime >= params.refTime);
	    if (expectRefTime < params.refTime)
	      cout << "expected=" << expectRefTime << " actual=" << params.refTime << endl;
	  }
      }

    int expectNumRows = 1;
    UTL::PinML expectPins[] = { UTL::PinML("AllPins") };
    UTLWFCaptureRowType expectRowType[] = { UTLWFCaptureRowTrilevel };
    double expectHigh[] = { .5 };
    double expectLow[] = { .5 };
    UTLWFCaptureVoltageType expectLowVoltageType[] = { UTLWFCaptureRatioVoltage };
    UTLWFCaptureVoltageType expectHighVoltageType[] = { UTLWFCaptureRatioVoltage };

    int numRows = wfcap.GetNumRows();
    CHECK_EQUAL (expectNumRows, numRows);
    for (int rowIndex = 0; rowIndex < numRows; rowIndex++)
    {
        UTLWFCaptureRowParams rowParams = wfcap.GetRowParams(rowIndex);
        CHECK_EQUAL (expectPins[rowIndex], rowParams.pins);
        CHECK_EQUAL (expectRowType[rowIndex], rowParams.rowType);
        CHECK_EQUAL (expectHigh[rowIndex], rowParams.high);
        CHECK_EQUAL (expectLow[rowIndex], rowParams.low);
        CHECK_EQUAL (expectLowVoltageType[rowIndex], rowParams.lowVoltageType);
        CHECK_EQUAL (expectHighVoltageType[rowIndex], rowParams.highVoltageType);
    }
}

TEST(TrilevelTest)
{
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return;

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK (setup != NULL);
    if (!setup) return;
    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst

    EVW_WFCapture *capture = (EVW_WFCapture *)TR_FindSymbol("capDebug_P000");
    CHECK (capture != NULL);
    if (!capture) return;
    EVW_WFDataLog *dlog = new (BASE_SHMINFO) EVW_WFDataLog();
    capture->SetResultDatalog (dlog); // the tool usually does this
    capture->Execute(); // execute the capture. This is necessary to interpret the capture params

    int captureId = capture->GetID();
    UTLWFCaptureSupport wfcap(captureId);
    CHECK (wfcap.Valid());
    if (!wfcap.Valid()) return;

    //
    // P000 Waveform
    //       --          --          --          --    
    //    --    --    --    --    --    --    --    -- 
    // --          --          --          --            
    // 00 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15
    int P000Pgid = UTL_GetPgidFromPinM(PinM("P000"));
    int P000_State[] =  { 2, 0, 1, 0, 2, 0, 1, 0, 2, 0, 1, 0, 2, 0, 1, 0 };
    int pf_mask = 0x3;
    double resolution = 2e-9;
    double duration = 32e-9;
    for (int phase = 0; phase < 4; phase++)
    {
        std::vector<std::pair<double, char> > transitionTimeStatePairs;
        for (int event = 0; event < 4; event++)
        {
            int time = event * 4 + phase;
            transitionTimeStatePairs.push_back ( make_pair (time*resolution, P000_State[time]));
        }
        wfcap.TrilevelReportWaveform(phase, P000Pgid, pf_mask, resolution, transitionTimeStatePairs); 
    }
    wfcap.TrilevelFinalizeWaveform(P000Pgid, duration, 8e-9);

    // EVW_WFStreamHdl stream = dlog->GetStream(P000Pgid, EVW_WFCResponse);
    // cout << "stream=" << (int)stream << endl;
    //    dlog->DebugDump_dbg(); // debug dump the dlog object

    // 0 is off, 1 is high, 2 is low
    UTL_StateType evW_WFC_trans_table1[] = {    UTL_DR_OFF,    UTL_DR_H,    UTL_DR_L };
    map<short int, char> stateDisplay;
    stateDisplay[UTL_DR_L] = 'L';
    stateDisplay[UTL_DR_OFF] = 'M';
    stateDisplay[UTL_DR_H] = 'H';

    EVW_WFStreamHdl stream = dlog->GetStream(P000Pgid, EVW_WFCResponse);
    dlog->ProcessStream(stream);
    EVW_WFStreamHdl headerHandle = dlog->GetHeaderHandle (stream);
    CHECK_EQUAL (0, dlog->GetSliceIndex(headerHandle));
    CHECK_EQUAL (0, strlen(dlog->GetDomainName(headerHandle)));
    CHECK_EQUAL (1, dlog->GetSliceDataRatio(headerHandle));

    // Now check the generated waveform
    int size = 0;
    EVW_WFCEventData *events = dlog->GetEvents(size);
    CHECK_EQUAL (16, size);
    for (int index = 0; index < min(size,16); index++)
    {
        CHECK_EQUAL(index * resolution, events[index].GetTime());
        int state = evW_WFC_trans_table1[P000_State[index]];
        CHECK_EQUAL(state, events[index].GetStateType());
    }
}


TEST(ScopeTest)
{
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return;

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK (setup != NULL);
    if (!setup) return;
    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst

    EVW_WFCapture *capture = (EVW_WFCapture *)TR_FindSymbol("capDebug_P000");
    CHECK (capture != NULL);
    if (!capture) return;
    EVW_WFDataLog *dlog = new (BASE_SHMINFO) EVW_WFDataLog();
    capture->SetResultDatalog (dlog); // the tool usually does this
    capture->Execute(); // execute the capture. This is necessary to interpret the capture params

    int captureId = capture->GetID();
    UTLWFCaptureSupport wfcap(captureId);
    CHECK (wfcap.Valid());
    if (!wfcap.Valid()) return;

    //
    // P000 Waveform
    // 5V                --                            -- 
    // 4V             --    --                      --    
    // 3V          --          --                --      
    // 2V       --                --          --          
    // 1V    --                      --    --             
    // 0V --                            --                  
    //    00 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15
    int P000Pgid = UTL_GetPgidFromPinM(PinM("P000"));

    // reporting for 3 passes, 0 & 1, 2 & 3, 4. The 5V state is implied by a high at 4V.
    // Assume the comparators are just a little bit higher than the voltage. So 0V is low at the 0V level.
    double P000_level[] = { 0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 1.0, 2.0, 3.0, 4.0, 5.0 };
    int P000_State[3][16] =  {{ 2, 0, 1, 1, 1, 1, 1, 1, 1, 0, 2, 0, 1, 1, 1, 1 },  // 0-1V state
                              { 2, 2, 2, 0, 1, 1, 1, 0, 2, 2, 2, 2, 2, 0, 1, 1 },  // 2-3V state
                              { 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 }}; // 4V state

    double resolution = 2e-9;
    double duration = 32e-9;
    double low_level[] = { 0.0, 2.0, 4.0 };
    double high_level[] = { 1.0, 3.0, 5.0 };
    int pf_mask[] = { 0x3, 0x3, 0x1 };

    for (int level_pass = 0; level_pass < 3; level_pass++)
    {
        for (int phase = 0; phase < 4; phase++) 
        {
            std::vector<std::pair<double, char> > transitionTimeStatePairs;
            for (int event = 0; event < 4; event++)
            {
                int time = event * 4 + phase;
                transitionTimeStatePairs.push_back ( make_pair (time*resolution, P000_State[level_pass][time]));
            }
            wfcap.ScopeReportWaveform(phase, P000Pgid, pf_mask[level_pass], resolution, low_level[level_pass], high_level[level_pass], transitionTimeStatePairs); 
        }
    }
    wfcap.ScopeFinalizeWaveform(P000Pgid, duration, 8e-9);

     //EVW_WFStreamHdl stream = dlog->GetStream(P000Pgid, EVW_WFCAnalogWaveform);
     //cout << "stream=" << (int)stream << endl;
     //   dlog->DebugDump_dbg(); // debug dump the dlog object

    // Note: the current datalog stream is still left over from the ScopeFinalizeWaveform call.
    EVW_WFStreamHdl stream = dlog->GetStream(P000Pgid, EVW_WFCAnalogWaveform);
    dlog->ProcessStream(stream);
    EVW_WFStreamHdl headerHandle = dlog->GetHeaderHandle (stream);
    CHECK_EQUAL (0, dlog->GetSliceIndex(headerHandle));
    CHECK_EQUAL (0, strlen(dlog->GetDomainName(headerHandle)));
    CHECK_EQUAL (1, dlog->GetSliceDataRatio(headerHandle));

    // Now check the generated waveform
    int size = 0;
    EVW_WFCEventData *events = dlog->GetEvents(size);
    CHECK_EQUAL (19, size);

    for (int index = 0; index < min(size,16); index++)
    {   // the first 3 events at -3, -2 and -1 are special events for the capture
        CHECK_EQUAL(index * resolution, events[index+3].GetTime());
        CHECK_EQUAL(P000_level[index], events[index+3].GetLevel());
    }
}

TEST(WFCapture_NonDeterministicPattern)
{
    //---------------------------------------
    // Setup
    //---------------------------------------

    UnitTestSetupObjects setupObjects("PS_CENDLOOP");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return;

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("PS_CENDLOOP");
    CHECK (setup != NULL);
    if (!setup) return;

    EVW_WFCapture *capture = (EVW_WFCapture *)TR_FindSymbol("capDebug");
    CHECK (capture != NULL);
    if (!capture) return;

    EVW_WFDataLog *dlog = new (BASE_SHMINFO) EVW_WFDataLog();
    capture->SetResultDatalog (dlog); // the tool usually does this

    //---------------------------------------
    // Check the Pattern
    //---------------------------------------
    DIGITAL.ExecutePattern("Pat_CENDLOOP"); // set the active burst
    capture->Execute(); // This will generate an error message

    DIGITAL.ExecutePattern("Pat_CENDLOOP.Start"); // set the active burst
    capture->Execute(); // This will generate an error message

    //---------------------------------------
    // Check the PatternBurst
    //---------------------------------------
    DIGITAL.ExecutePattern("VBurst_CENDLOOP_1"); // set the active burst
    capture->Execute(); // This will generate an error message

    DIGITAL.ExecutePattern("VBurst_CENDLOOP_2"); // set the active burst
    capture->Execute(); // This will generate an error message
}

// *****************************************************************************
bool SetupForTests()
{
    	SharedMemory::lock shmLock;
	EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
	UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("EvenOdd_Generic_Site1_0000_Site2_0032_Site3_0064_Site4_0096", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

	EVO_PatSetup::CheckAndBindPatterns(TRUE);
        SetUnitTestCheckAdvisory(true);

    return true;
}

bool PresetupPattern()
{
    CompilePatterns("WFCaptureSupportSUT.una", "D96", "-subr");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("WFCaptureSupportSUT.una", PresetupPattern, SetupForTests);
