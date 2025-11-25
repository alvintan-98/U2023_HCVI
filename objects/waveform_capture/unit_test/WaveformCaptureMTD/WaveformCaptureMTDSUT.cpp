////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatSetupSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////


#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include "utl_PinML.h"
#include "EVO_Msd.hxx"
#include "TIPattern.hxx"
#include "VirtNamePool.hxx"
#include "string.h"
#include "byteswap.h"
#include "WFCapture.hxx"
#include "boost/foreach.hpp"
#include <algorithm>
#include <stdexcept>

TEST(MTDConfig)
{
    {
        UnitTestSetupObjects utso("MP_PatSetup");

        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("MP_PatSetup");
        CHECK (setup != NULL);
        if (!setup) return;

        // read the setup out of the clocking control to verify config from pattern

        //MTDPattern MTD_MP {
        //DomainGroup MP_Grp {
        //    PeriodRatio = 1;
        //    Domain D_266M {
        //        DomainRatio = 2;
        //    }
        //    Domain D_533M {
        //        DomainRatio = 1;
        //    }
        //}
        //}

        EV_Clocking* clocking = setup->GetClockingControl();
        CHECK_EQUAL (2, clocking->GetNumSlices());

        UTLDigitalSlice slice0 = clocking->GetDigitalSlice(0);
        UTLDigitalSlice slice1 = clocking->GetDigitalSlice(1);
        int domainId0= slice0.GetDomainId();
        int domainId1 = slice1.GetDomainId();

        CHECK_EQUAL (2, clocking->GetDomainRatio(0));
        CHECK_EQUAL (8, clocking->GetDataRatio(0));
        CHECK_EQUAL (1, clocking->GetDomainRatio(1));
        CHECK_EQUAL (8, clocking->GetDataRatio(1));
        CHECK_EQUAL (0, clocking->GetReferenceSliceIndex());
        CHECK_EQUAL (domainId0, clocking->GetReferenceDomainId());
        CHECK_EQUAL (8, clocking->GetReferenceDataRatio());
        CHECK_EQUAL (0, clocking->GetSliceIndexForPin(UTL_GetPgidFromPinM(PinM("D1_MA00"))));
        CHECK_EQUAL (1, clocking->GetSliceIndexForPin(UTL_GetPgidFromPinM(PinM("D2_MA00"))));
        CHECK_EQUAL (8, clocking->GetFrameSize(0));
        CHECK_EQUAL (16, clocking->GetFrameSize(1));
    }


    //MTDPattern MTD_D96MP {
    //    DomainGroup D96MP_Grp {
    //        PeriodRatio = 1;
    //        Domain D_66M {
    //            DomainRatio = 8;
    //        }
    //        Domain D_533M {
    //            DomainRatio = 1;
    //        }
    //    }
    //}
    {
        UnitTestSetupObjects utso("D96MP_PatSetup");

        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("D96MP_PatSetup");
        CHECK (setup != NULL);
        if (!setup) return;

        EV_Clocking* clocking = setup->GetClockingControl();
        CHECK_EQUAL (2, clocking->GetNumSlices());

        UTLDigitalSlice slice0 = clocking->GetDigitalSlice(0);
        UTLDigitalSlice slice1 = clocking->GetDigitalSlice(1);
        int domainId0= slice0.GetDomainId();
        int domainId1 = slice1.GetDomainId();

        CHECK_EQUAL (8, clocking->GetDomainRatio(0));
        CHECK_EQUAL (1, clocking->GetDataRatio(0));
        CHECK_EQUAL (1, clocking->GetDomainRatio(1));
        CHECK_EQUAL (8, clocking->GetDataRatio(1));
        CHECK_EQUAL (0, clocking->GetReferenceSliceIndex());
        CHECK_EQUAL (domainId0, clocking->GetReferenceDomainId());
        CHECK_EQUAL (1, clocking->GetReferenceDataRatio());
        CHECK_EQUAL (0, clocking->GetSliceIndexForPin(UTL_GetPgidFromPinM(PinM("D0_DA00"))));
        CHECK_EQUAL (1, clocking->GetSliceIndexForPin(UTL_GetPgidFromPinM(PinM("D1_MA00"))));
        CHECK_EQUAL (1, clocking->GetFrameSize(0));
        CHECK_EQUAL (64, clocking->GetFrameSize(1));
    }

}

TEST(ConvertToSlice)
{
    UnitTestSetupObjects utso("MP_PatSetup");

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("MP_PatSetup");
    CHECK (setup != NULL);
    if (!setup) return;
    EV_Clocking* clocking = setup->GetClockingControl();

    UTLDigitalSlice slice0 = clocking->GetDigitalSlice(0);
    UTLDigitalSlice slice1 = clocking->GetDigitalSlice(1);
    DIGITAL.ExecutePattern("MTD_MP"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("MPExpectCapture", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);

    CHECK(wfc->Execute()); // execute the capture to process parameters

    CHECK_EQUAL(1, wfc->GetCacheGlobal().ConvertToSlice (slice0, 1, false));
    CHECK_EQUAL(8, wfc->GetCacheGlobal().ConvertToSlice (slice0, 1, true));
    CHECK_EQUAL(1, wfc->GetCacheGlobal().ConvertToSlice (slice1, 1, false));
    CHECK_EQUAL(16, wfc->GetCacheGlobal().ConvertToSlice (slice1, 1, true));

    CHECK_EQUAL(1, wfc->GetCacheGlobal().ConvertToSlice (slice0, 4, false));
    CHECK_EQUAL(8, wfc->GetCacheGlobal().ConvertToSlice (slice0, 4, true));
    CHECK_EQUAL(1, wfc->GetCacheGlobal().ConvertToSlice (slice1, 4, false));
    CHECK_EQUAL(16, wfc->GetCacheGlobal().ConvertToSlice (slice1, 4, true));

    CHECK_EQUAL(1, wfc->GetCacheGlobal().ConvertToSlice (slice0, 8, false));
    CHECK_EQUAL(8, wfc->GetCacheGlobal().ConvertToSlice (slice0, 8, true));
    CHECK_EQUAL(1, wfc->GetCacheGlobal().ConvertToSlice (slice1, 8, false));
    CHECK_EQUAL(16, wfc->GetCacheGlobal().ConvertToSlice (slice1, 8, true));

    CHECK_EQUAL(9, wfc->GetCacheGlobal().ConvertToSlice (slice0, 9, false));
    CHECK_EQUAL(16, wfc->GetCacheGlobal().ConvertToSlice (slice0, 9, true));
    CHECK_EQUAL(17, wfc->GetCacheGlobal().ConvertToSlice (slice1, 9, false));
    CHECK_EQUAL(32, wfc->GetCacheGlobal().ConvertToSlice (slice1, 9, true));

    delete temp;
}

TEST(CaptureParams)
{
    UnitTestSetupObjects utso("MP_PatSetup");

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("MP_PatSetup");
    CHECK (setup != NULL);
    if (!setup) return;
    EV_Clocking* clocking = setup->GetClockingControl();

    UTLDigitalSlice slice0 = clocking->GetDigitalSlice(0);
    UTLDigitalSlice slice1 = clocking->GetDigitalSlice(1);

    int slice0FrameSize = clocking->GetFrameSize(0);
    int slice1FrameSize = clocking->GetFrameSize(1);
    CHECK_EQUAL(slice0FrameSize, 8);
    CHECK_EQUAL(slice1FrameSize, 16);
    //
    DIGITAL.ExecutePattern("MTD_MP"); // set the active burst

//__WaveformCapture MPExpectCapture {
//  __Start "1";
//  __Stop "10";
//  __Resolution "2nS";
//  __Steps "15";
//  __Pins "D1_PatternPins+D2_PatternPins" {
//	__Enable __True;
//	__Merge EVW_Merge_All;
//	__DriveEnable __True;
//  }
//}

    BaseSymbol *obj = TR_FindSymbol("MPExpectCapture", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;

    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);

    CHECK(wfc->Execute()); // execute the capture to process parameters

    EVw_WFCaptureGlobalCache &globalCache = wfc->GetCacheGlobal();
    int start = 0, stop = 0;
    EV_Plid startLabel, stopLabel;
    double refTime = 0;
    double startTime = 0;
    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice0, start, startTime, stop, refTime));
    CHECK_EQUAL (1, start);
    CHECK_EQUAL (16, stop);   // stop advanced to end of frame
    CHECK_EQUAL (0, refTime);

    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice1, start, startTime, stop, refTime));
    CHECK_EQUAL (1, start);
    CHECK_EQUAL (32, stop);   // stop multiplied by 2 for domain ratio difference and advanced to end of frame
    CHECK_EQUAL (0, refTime);

    wfc->SetStart("0");  // should be corrected to 1 automatically
    CHECK(wfc->Execute()); // execute the capture to process parameters

    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice0, start, startTime, stop, refTime));
    CHECK_EQUAL (1, start);
    CHECK_EQUAL (16, stop);   // stop advanced to end of frame
    CHECK_EQUAL (0, refTime);

    wfc->SetStart("5");  // has no effect, the start gets moved to the beginning of the frame anyway
    CHECK(wfc->Execute()); // execute the capture to process parameters

    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice0, start, startTime, stop, refTime));
    CHECK_EQUAL (1, start);
    CHECK_EQUAL (16, stop);   // stop advanced to end of frame
    CHECK_EQUAL (0, refTime);

    // move to the next frame, now the capture is defined as 19-28, which gets modified to
    // 17-32 for slice 0 and 33-64 for slice 1
    wfc->SetStart("19");  // This will show up at the start of the 2nd frame
    wfc->SetStop("26");   // This should be 2 frames long
    CHECK(wfc->Execute()); // execute the capture to process parameters

    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice0, start, startTime, stop, refTime));
    CHECK_EQUAL (17, start);
    CHECK_EQUAL (32, stop);   // stop advanced to end of frame
    CHECK_EQUAL (0, refTime);

    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice1, start, startTime, stop, refTime));
    CHECK_EQUAL (33, start);
    CHECK_EQUAL (64, stop);   // stop multiplied by 2 for domain ratio difference and advanced to end of frame
    CHECK_EQUAL (0, refTime);

    wfc->SetStart("MTD_MP.Label1");  // This will show up at the start of the 1st frame
    wfc->SetStop("MTD_MP.Label1");   // This should be at the end of the 1st frame
    CHECK(wfc->Execute()); // execute the capture to process parameters

    start = wfc->GetCacheGlobal().GetStartCycle(slice0);
    stop = wfc->GetCacheGlobal().GetStopCycle(slice0);
    startLabel = wfc->GetCacheGlobal().GetStartPlid();
    stopLabel = wfc->GetCacheGlobal().GetStopPlid();
    CHECK (startLabel.Valid());
    CHECK (stopLabel.Valid());
    CHECK (strcmp(startLabel.LabelName(), "Label1") == 0);
    CHECK (strcmp(stopLabel.LabelName(), "Label1") == 0);
    CHECK_EQUAL (17, start); // start of vector with label
    CHECK_EQUAL (24, stop);  // end of vector with label

    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice1, start, startTime, stop, refTime));
    start = wfc->GetCacheGlobal().GetStartCycle(slice1);
    stop = wfc->GetCacheGlobal().GetStopCycle(slice1);
    CHECK_EQUAL (33, start);
    CHECK_EQUAL (48, stop);   /// end of vectors with label
    CHECK_EQUAL (0, refTime);

    wfc->SetStart("MTD_MP.Label2");  // This will show up at the start of the 1st frame
    wfc->SetStop("MTD_MP.Label3");   // This should be at the end of the last frame
    CHECK(wfc->Execute()); // execute the capture to process parameters

    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice0, start, startTime, stop, refTime));
    start = wfc->GetCacheGlobal().GetStartCycle(slice0);
    stop = wfc->GetCacheGlobal().GetStopCycle(slice0);
    startLabel = wfc->GetCacheGlobal().GetStartPlid();
    stopLabel = wfc->GetCacheGlobal().GetStopPlid();
    CHECK (startLabel.Valid());
    CHECK (stopLabel.Valid());
    CHECK (strcmp(startLabel.LabelName(), "Label2") == 0);
    CHECK (strcmp(stopLabel.LabelName(), "Label3") == 0);
    CHECK_EQUAL (129, start);
    CHECK_EQUAL (792, stop);   // stop advanced to end of frame
    CHECK_EQUAL (0, refTime);

    CHECK(wfc->GetCacheGlobal().GetStartStopFromReference(slice1, start, startTime, stop, refTime));
    start = wfc->GetCacheGlobal().GetStartCycle(slice1);
    stop = wfc->GetCacheGlobal().GetStopCycle(slice1);
    CHECK_EQUAL (257, start);
    CHECK_EQUAL (1584, stop);   /// stop advanced to end of frame
    CHECK_EQUAL (0, refTime);
    
    // Resolution - various
    wfc->SetResolution("2nS");
    CHECK(wfc->Execute()); // execute the capture to process parameters
    CHECK_EQUAL(2.0e-9, wfc->GetCacheGlobal().GetResolution());

    wfc->SetResolution("1pS");
    CHECK(wfc->Execute()); // execute the capture to process parameters
    CHECK_EQUAL(1e-12, wfc->GetCacheGlobal().GetResolution());

    wfc->SetResolution("2uS");
    CHECK(wfc->Execute()); // execute the capture to process parameters
    CHECK_EQUAL(2.0e-6, wfc->GetCacheGlobal().GetResolution());

    //Voltage steps (negative testing)
    wfc->SetVoltageSteps("0");
    CHECK(wfc->Execute() == FALSE); // execute the capture to process parameters
    CHECK_EQUAL(0, wfc->GetCacheGlobal().GetVoltageSteps());

    wfc->SetVoltageSteps("21");
    CHECK(wfc->Execute()); // execute the capture to process parameters
    CHECK_EQUAL(21, wfc->GetCacheGlobal().GetVoltageSteps());

    wfc->SetVoltageSteps("65"); // should fail
    CHECK(wfc->Execute() == FALSE); // execute the capture to process parameters
    CHECK_EQUAL(65, wfc->GetCacheGlobal().GetVoltageSteps());
    wfc->SetVoltageSteps("21"); // change it back

    delete temp;
}

// SPR167900 unit test
// This is a MTD setup in which the first domain has data ratio 1 as its max
// and the second domain has data ratio 8 as its max. This will cause the start
// count that the user entered to be multiplied by 8 for the second domain.
// There was some math in the capture fails driver that was not handling this
// case correctly. This is the unit test for it.
TEST(MPCaptureFailsTest)
{
    UnitTestSetupObjects utso("D96MP_PatSetup_B");

    DIGITAL.ExecutePattern("MTD_D96MP_3");

    BaseSymbol *obj = TR_FindSymbol("MPCaptureFailsTestCapture", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;

    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);

    CHECK(wfc->Execute()); // execute the capture to process parameters
}

// *****************************************************************************
bool SetupForTests()
{
    	SharedMemory::lock shmLock;
	EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
	UTL_GateModelDriverCalls(false);
      	Loadboard* lb = (Loadboard *)TR_FindSymbol("D96MP_TriSites_PerInstrument_Adapterboard", EV_LOADBOARD);
      	if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

	EVO_PatSetup::CheckAndBindPatterns(TRUE);

        UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);     // creates wfcompiler TranslationTables
        UTL_ProcessEvent(UTL_START_TEST_EVENT);   // sets vale of CSCDPIN96Type::m_stopCounter and CSCDPIN96Type::m_storageMode correctly

        SetUnitTestCheckAdvisory(true);

    return true;
}

bool PresetupPattern()
{
    CompilePatterns("WaveformCaptureMTDSUT.una");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("WaveformCaptureMTDSUT.una", PresetupPattern, SetupForTests);
