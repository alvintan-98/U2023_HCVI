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

#include <RunTimeData.hxx>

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

const char *Setup1 = "PS_DR1122";
const char *Setup2 = "PS_DR2288";
string systemType;

ostream& operator<< (ostream& out, const UTLDigitalSlice& slice)
{
    out << "UTLDigitalSlice(" << slice.GetDomainId() << "," << slice.GetDataRatio() << ")";
    return out;
}

std::ostream& operator<<(std::ostream& out, const EVW_WFCEventData& eventData)
{
    static map<short, const char *> eventStates;
    if (eventStates.empty())
    {
        eventStates[UTL_CP_L] = "UTL_CP_L";
        eventStates[UTL_CP_H] = "UTL_CP_H";
        eventStates[UTL_CP_F] = "UTL_CP_F";
        eventStates[UTL_CP_FNOT] = "UTL_CP_FNOT";
        eventStates[UTL_DR_L] = "UTL_DR_L";
        eventStates[UTL_DR_H] = "UTL_DR_H";
        eventStates[UTL_DR_OFF] = "UTL_DR_OFF";
        eventStates[UTL_XCARE] = "UTL_XCARE";
        eventStates[UTL_DR_P] = "UTL_DR_P";
    }
    short state = eventData.GetStateType();
    bool period = (state & UTL_PERIOD_MARK);
    state &= 0x3f;
    out << "{ ";
    if (eventStates.count(state) == 0)
        out << state;
    else
        out << eventStates[state] << ((period) ? " | UTL_PERIOD_MARK" : "");
    out << ", " << eventData.GetTime();
    cout << "}, ";
    return (out);
}

double TS01_DR1122Period = 100e-9;
double TS02_DR1122Period = 200e-9;
double TS03_DR1122Period = 400e-9;

// capture starts on cycle 7 and ends on cycle 170. I'm just adding up
// the periods in the pattern here.
double captureStartTime = TS01_DR1122Period + 2*TS02_DR1122Period;
double captureStopTime = captureStartTime + 80*TS01_DR1122Period + 6*TS03_DR1122Period;
//
// This expect data was derived by dumping the results of a waveform capture.
// This is more a regression test than a unit test, since I did not verify these counts.
const int expectNumRows = 32;
int streamEventCountExpect[expectNumRows][2] =
{
    { 87, 52 },           { 87, 52 },            { 87, 52 },            { 87, 52 },
    { 87, 52 },           { 87, 52 },            { 87, 52 },            { 87, 52 },            { 163, 0 },
    { 163, 0 },           { 163, 0 },            { 163, 0 },            { 163, 0 },            { 163, 0 },
    { 163, 0 },           { 163, 0 },            { 443, 52 },           { 443, 52 },
    { 445, 52 },          { 445, 52 },           { 429, 68 },           { 429, 68 },           { 429, 68 },
    { 429, 68 },          { 397, 98 },           { 397, 98 },           { 397, 100 },          { 397, 100 },
    { 413, 84 },          { 413, 84 },           { 413, 84 },           { 413, 84 }
};

int streamTypeExpect[expectNumRows][2] = {
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
    { EVW_WFCDrive, EVW_WFCCompare },        { EVW_WFCDrive, EVW_WFCCompare },
}; 

//
// Get per-cycle vector data for one pin. Handles RPT microinstruction, but that's it.
string GetPatternPinData(string patternName, string domainName, int pinPgid)
{
    string rval;
    PinM pin = UTL_GetPinMFromPgid(pinPgid);
    Pattern p(patternName.c_str());
    PinML patternPins = (domainName == "") ? p.GetPins(0) : p.GetPinsForDomain(0, domainName.c_str());
    int index = patternPins.Find(pin);
    if (index < 0)
    {
        cout << "pin " << pin.GetName() << " not found in pattern " << patternName << " pins=" << patternPins.GetText() << endl;
        return (rval);
    }
    int numVectors = (domainName == "") ? p.GetNumberOfVectors() : p.GetNumberOfVectorsForDomain(domainName.c_str());
    for (int i = 0; i < numVectors; i++)
    {
        PatternVectorInfo patInfo = (domainName == "") ? p.GetVectorInfo(i) : p.GetVectorInfoForDomain(i, domainName.c_str());
        string aliasData = (const char *)patInfo.AliasData;
        string uInstr = (const char *)patInfo.MicroInstr;
        size_t rptLoc = string::npos;
        int iterations = 1;
        if ((rptLoc = uInstr.find("RPT")) != string::npos)
        {
            istringstream uInstrStream(uInstr.substr(rptLoc + 3));
            uInstrStream >> iterations;
        }
        for (int j = 0; j < iterations; j++)
            rval.push_back(aliasData[index]);
    }
    return (rval);
}
//
// Take some vector data in the form of a string and use it to generate an expected list of events for
// waveform capture response log. Assumes NRZ, and that all vectors have same WFT
vector<EVW_WFCEventData> convertPatternDataToEvents(string patternName, string domainName, int pinPgid, double period, double edgeOffset, int cycleStartOffset = 0)
{
    string patternData = GetPatternPinData(patternName, domainName, pinPgid);
    vector<EVW_WFCEventData> rval;
    vector<int> transitions;
    //short prevData = -1;
    int cycleCount = 0;

    short zeroState = UTL_XCARE;
    rval.push_back(EVW_WFCEventData(zeroState, 0));
    //prevData = zeroState;
    // the capture may not start at cycle 0. cycleStartOffset is the start cycle of the
    // capture (referenced to 0).
    for (size_t pos = patternData.find_first_of("01", cycleStartOffset); pos != string::npos; pos = patternData.find_first_of("01", pos + 1))
    {
        short state = (patternData[pos] == '0') ? UTL_DR_L : UTL_DR_H;
        double eventOffset = cycleCount * period + edgeOffset;
        rval.push_back(EVW_WFCEventData(state, eventOffset));

        // add period marker
        rval.push_back(EVW_WFCEventData(state | UTL_PERIOD_MARK, (cycleCount+1) * period));
        cycleCount++;
        //prevData = state;
    }
    return (rval);
}


TEST(WaveformCapture_1111)
{
    if (systemType != "PHX")
        return;
    UnitTestSetupObjects utso ("PS_DR1111");
    CHECK_ABORT_FAIL (utso.Valid());
    DIGITAL.ExecutePattern("Pat_DR1111_1"); // set the active burst


    BaseSymbol *obj = TR_FindSymbol("expectCapture", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;

    CHECK_EQUAL (TRUE, wfc->GetRowEnable(0));
    CHECK_EQUAL (1, wfc->NumRows());

    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("PS_DR1111");
    CHECK_ABORT_FAIL (setup != NULL);
    EV_Clocking *clocking = setup->GetClockingControl();
    //
    // Make sure that the clocking structures have the correct info
    CHECK_EQUAL (1, clocking->GetNumSlices());
    CHECK_EQUAL (0, clocking->FindSliceIndex(0, 1));
    CHECK_EQUAL (0, clocking->FindDomainIndex(0) );
    CHECK_EQUAL (0, clocking->FindDataRatioIndex(0, 1) );
    CHECK_EQUAL (UTLDigitalSlice(0,1), clocking->GetDigitalSlice(0) );
    CHECK_EQUAL (0, clocking->GetDomainId(0) );
    CHECK_EQUAL (1, clocking->GetDataRatio(0) );
    CHECK_EQUAL (0, clocking->GetDomainIndex(0) );
    CHECK_EQUAL (0, clocking->GetDataRatioIndex(0) );
    CHECK_EQUAL (1, clocking->GetDomainRatio(0) );
    CHECK_EQUAL (1, clocking->GetPeriodRatio(0) );
    CHECK_EQUAL (1, clocking->GetFrameSize(0) );
    CHECK_EQUAL (0, clocking->GetReferenceSliceIndex() );
    CHECK_EQUAL (0, clocking->GetReferenceDomainId() );
    CHECK_EQUAL (1, clocking->GetReferenceDataRatio() );
    CHECK_EQUAL (0, clocking->GetReferenceDomainIndex() );
    CHECK_EQUAL (0, clocking->GetSliceIndexForPin (UTL_GetPgidFromPinM(PinM("P000"))) ); // Should work after SPR155203 is merged.
}

//
TEST(WaveformCapture)
{
    if (systemType != "PHX")
        return;
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("expectCapture", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;

    CHECK_EQUAL (TRUE, wfc->GetRowEnable(0));
    CHECK_EQUAL (1, wfc->NumRows());


    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK_ABORT_FAIL (setup != NULL);
    EV_Clocking *clocking = setup->GetClockingControl();
    //
    // Make sure that the clocking structures have the correct info
    CHECK_EQUAL (2, clocking->GetNumSlices());
    CHECK_EQUAL (0, clocking->FindSliceIndex(0, 1));
    CHECK_EQUAL (1, clocking->FindSliceIndex(0, 2));
    CHECK_EQUAL (0, clocking->FindDomainIndex(0) );
    CHECK_EQUAL (0, clocking->FindDataRatioIndex(0, 1) );
    CHECK_EQUAL (1, clocking->FindDataRatioIndex(0, 2) );
    CHECK_EQUAL (UTLDigitalSlice(0,1), clocking->GetDigitalSlice(0) );
    CHECK_EQUAL (UTLDigitalSlice(0,2), clocking->GetDigitalSlice(1) );
    CHECK_EQUAL (0, clocking->GetDomainId(0) );
    CHECK_EQUAL (1, clocking->GetDataRatio(0) );
    CHECK_EQUAL (0, clocking->GetDomainId(1) );
    CHECK_EQUAL (2, clocking->GetDataRatio(1) );
    CHECK_EQUAL (0, clocking->GetDomainIndex(0) );
    CHECK_EQUAL (0, clocking->GetDomainIndex(1) );
    CHECK_EQUAL (0, clocking->GetDataRatioIndex(0) );
    CHECK_EQUAL (1, clocking->GetDataRatioIndex(1) );
    CHECK_EQUAL (1, clocking->GetDomainRatio(0) );
    CHECK_EQUAL (1, clocking->GetDomainRatio(1) );
    CHECK_EQUAL (1, clocking->GetPeriodRatio(0) );
    CHECK_EQUAL (1, clocking->GetPeriodRatio(1) );
    CHECK_EQUAL (1, clocking->GetFrameSize(0) );
    CHECK_EQUAL (2, clocking->GetFrameSize(1) );
    CHECK_EQUAL (1, clocking->GetReferenceSliceIndex() );
    CHECK_EQUAL (0, clocking->GetReferenceDomainId() );
    CHECK_EQUAL (2, clocking->GetReferenceDataRatio() );
    CHECK_EQUAL (0, clocking->GetReferenceDomainIndex() );
    CHECK_EQUAL (0, clocking->GetSliceIndexForPin (UTL_GetPgidFromPinM(PinM("P000"))) ); // Should work after SPR155203 is merged.


    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture

    const char *refDomain =  wfc->GetReferenceDomainName();
    CHECK_EQUAL (0, strlen(wfc->GetReferenceDomainName())); // TBD: Make this more interesting once we have
                                                            // a more substantial MTD config in this unit test
    CHECK_EQUAL (2, wfc->GetReferenceDataRatio());

    int referenceSliceIndex = clocking->GetReferenceSliceIndex();
    UTLDigitalSlice slice = clocking->GetDigitalSlice(referenceSliceIndex);
    CHECK_EQUAL (7, wfc->GetCacheGlobal().GetStartCount(slice));
    CHECK_EQUAL (172, wfc->GetCacheGlobal().GetStopCount(slice));
    CHECK_CLOSE (captureStartTime, wfc->GetCacheGlobal().GetStartTime(), 1e-9);
    CHECK_CLOSE (captureStopTime, wfc->GetCacheGlobal().GetStopTime(), 1e-9);
    CHECK_CLOSE (captureStopTime-captureStartTime, wfc->GetCacheGlobal().GetDuration(), 1e-9);

    int startCount = -1;
    int stopCount = -1;
    double refTime = 0;
    double startTime = 0;
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime, stopCount, refTime);
    CHECK_EQUAL (7, startCount);
    CHECK_EQUAL (172, stopCount);
    CHECK_CLOSE (0.0, refTime, 1e-9);

    refTime = 1225e-9; // this puts us midway though cycle 13
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime, stopCount, refTime);
    CHECK_EQUAL (13, startCount);
    CHECK_EQUAL (166, stopCount);
    CHECK_CLOSE (1200e-9, refTime, 1e-9);

    refTime = 1275e-9; // this puts us midway though cycle 14, which will be rounded back to cycle 13
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime, stopCount, refTime);
    CHECK_EQUAL (13, startCount);
    CHECK_EQUAL (166, stopCount);
    CHECK_CLOSE (1200e-9, refTime, 1e-9);

    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK (locDL != NULL);
    if (!locDL) return;
//        locDL->DebugDump (stdout, 1, "");
    int numRows = locDL->NumRows();

    CHECK_EQUAL (expectNumRows, numRows); // 1 row per pin plus 1 header per slice

    for (int rowIdx = 0; rowIdx < numRows; rowIdx++)
    {
        IntArray streams(BASE_SHMINFO);
        int numStreams = locDL->GetStreams (rowIdx, streams);
        for (int streamIdx = 0; streamIdx < numStreams; streamIdx++)
        {
            EVW_WFStreamHdl hdl = (EVW_WFStreamHdl)streams[streamIdx];
            CHECK_EQUAL ( streamTypeExpect[rowIdx][streamIdx], locDL->GetStreamType(hdl));
            locDL->ProcessStream (hdl); // set this as the "current stream"
            int size = 0;
            EVW_WFCEventData *events = locDL->GetEvents(size);
            CHECK_EQUAL (streamEventCountExpect[rowIdx][streamIdx], size);
        }
    }
    delete temp;
}

//
TEST(WaveformCaptureNoRows)
{
    if (systemType != "PHX")
        return;
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("expectCapture", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;

    wfc->SetDriveEnable (0, FALSE); // disable drive stream, so no streams are enabled

    CHECK_EQUAL (TRUE, wfc->GetRowEnable(0));
    CHECK_EQUAL (1, wfc->NumRows());

    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture

    wfc->SetDriveEnable (0, TRUE); // re-enable drive stream for later tests

    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK (locDL != NULL);
    if (!locDL) return;
//        locDL->DebugDump (stdout, 1, "");
    int numRows = locDL->NumRows();

    CHECK_EQUAL (0, numRows); // 1 row per pin plus 1 header per slice

    IntArray streams(BASE_SHMINFO);
    int numStreams = locDL->GetStreams (0, streams);
    CHECK_EQUAL(0, numStreams);
    delete temp;
}

TEST(CaptureStartOnAddress)
{
    if (systemType != "PHX")
        return;
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst


    BaseSymbol *obj = TR_FindSymbol("expectCaptureStartAddress", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;

    CHECK_EQUAL (TRUE, wfc->GetRowEnable(0));
    CHECK_EQUAL (1, wfc->NumRows());
    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture

    EVO_PatSetup* setup = static_cast<EVO_PatSetup*>(TR_FindSymbol(Setup1, EV_PAT_SETUP));
    CHECK_ABORT_FAIL(setup);
    EV_Clocking *clocking = setup->GetClockingControl();
    int referenceSliceIndex = clocking->GetReferenceSliceIndex();
    UTLDigitalSlice slice = clocking->GetDigitalSlice(referenceSliceIndex);
    CHECK_EQUAL (7, wfc->GetCacheGlobal().GetStartCycle(slice));
    CHECK_EQUAL (178, wfc->GetCacheGlobal().GetStopCycle(slice));
    CHECK_CLOSE (captureStartTime, wfc->GetCacheGlobal().GetStartTime(), 1e-9);
    CHECK_CLOSE (captureStopTime, wfc->GetCacheGlobal().GetStopTime(), 1e-9);
    CHECK_CLOSE (captureStopTime-captureStartTime, wfc->GetCacheGlobal().GetDuration(), 1e-9);
    int startCount = -1;
    int stopCount = -1;
    double refTime = 0;
    double startTime = 0;
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime, stopCount, refTime);
    CHECK_EQUAL (0, startCount);
    CHECK_EQUAL (172, stopCount);
    CHECK_CLOSE (0.0, refTime, 1e-9);

    refTime = 1225e-9; // this puts us midway though cycle 13
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime,  stopCount, refTime);
    CHECK_EQUAL (6, startCount);
    CHECK_EQUAL (166, stopCount);
    CHECK_CLOSE (1200e-9, refTime, 1e-9);

    refTime = 1275e-9; // this puts us midway though cycle 14, which will be rounded back to cycle 13
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime, stopCount, refTime);
    CHECK_EQUAL (6, startCount);
    CHECK_EQUAL (166, stopCount);
    CHECK_CLOSE (1200e-9, refTime, 1e-9);

    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK (locDL != NULL);
    //    if (!locDL) return;
    //    locDL->DebugDump (stdout, 1, "");
    int numRows = locDL->NumRows();

    CHECK_EQUAL (expectNumRows, numRows); // 1 row per pin plus 1 header per slice

    for (int rowIdx = 0; rowIdx < numRows; rowIdx++)
    {
        IntArray streams(BASE_SHMINFO);
        int numStreams = locDL->GetStreams (rowIdx, streams);
        for (int streamIdx = 0; streamIdx < numStreams; streamIdx++)
        {
            EVW_WFStreamHdl hdl = (EVW_WFStreamHdl)streams[streamIdx];
            CHECK_EQUAL ( streamTypeExpect[rowIdx][streamIdx], locDL->GetStreamType(hdl));
            locDL->ProcessStream (hdl); // set this as the "current stream"
            int size = 0;
            EVW_WFCEventData *events = locDL->GetEvents(size);
            CHECK_EQUAL (streamEventCountExpect[rowIdx][streamIdx], size);
        }
    }
    delete temp;
}

TEST(CaptureStopOnAddress)
{
    if (systemType != "PHX")
        return;
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst


    BaseSymbol *obj = TR_FindSymbol("expectCaptureStopAddress", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;

    CHECK_EQUAL (TRUE, wfc->GetRowEnable(0));
    CHECK_EQUAL (1, wfc->NumRows());
    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture

    EVO_PatSetup* setup = static_cast<EVO_PatSetup*>(TR_FindSymbol(Setup1, EV_PAT_SETUP));
    CHECK_ABORT_FAIL(setup);
    EV_Clocking *clocking = setup->GetClockingControl();
    int referenceSliceIndex = clocking->GetReferenceSliceIndex();
    UTLDigitalSlice slice = clocking->GetDigitalSlice(referenceSliceIndex);
    CHECK_EQUAL (7, wfc->GetCacheGlobal().GetStartCycle(slice));
    CHECK_EQUAL (178, wfc->GetCacheGlobal().GetStopCycle(slice));
    CHECK_CLOSE (captureStartTime, wfc->GetCacheGlobal().GetStartTime(), 1e-9);
    CHECK_CLOSE (captureStopTime, wfc->GetCacheGlobal().GetStopTime(), 1e-9);
    CHECK_CLOSE (captureStopTime-captureStartTime, wfc->GetCacheGlobal().GetDuration(), 1e-9);
    int startCount = -1;
    int stopCount = -1;
    double refTime = 0;
    double startTime = 0;
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime, stopCount, refTime);
    CHECK_EQUAL (0, startCount);
    CHECK_EQUAL (0, stopCount);
    CHECK_CLOSE (0.0, refTime, 1e-9);

    refTime = 1225e-9; // this puts us midway though cycle 13
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime, stopCount, refTime);
    CHECK_EQUAL (6, startCount);
    CHECK_EQUAL (0, stopCount);
    CHECK_CLOSE (1200e-9, refTime, 1e-9);

    refTime = 1275e-9; // this puts us midway though cycle 14, which will be rounded back to cycle 13
    wfc->GetCacheGlobal().GetStartStopFromReference (slice, startCount, startTime, stopCount, refTime);
    CHECK_EQUAL (6, startCount);
    CHECK_EQUAL (0, stopCount);
    CHECK_CLOSE (1200e-9, refTime, 1e-9);

    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK (locDL != NULL);
    //    if (!locDL) return;
    //    locDL->DebugDump (stdout, 1, "");
    int numRows = locDL->NumRows();

    CHECK_EQUAL (expectNumRows, numRows); // 1 row per pin plus 1 header per slice

    for (int rowIdx = 0; rowIdx < numRows; rowIdx++)
    {
        IntArray streams(BASE_SHMINFO);
        int numStreams = locDL->GetStreams (rowIdx, streams);
        for (int streamIdx = 0; streamIdx < numStreams; streamIdx++)
        {
            EVW_WFStreamHdl hdl = (EVW_WFStreamHdl)streams[streamIdx];
            CHECK_EQUAL ( streamTypeExpect[rowIdx][streamIdx], locDL->GetStreamType(hdl));
            locDL->ProcessStream (hdl); // set this as the "current stream"
            int size = 0;
            EVW_WFCEventData *events = locDL->GetEvents(size);
            CHECK_EQUAL (streamEventCountExpect[rowIdx][streamIdx], size);
        }
    }
    delete temp;
}

TEST(CaptureNegativeTests)
{
    if (systemType != "PHX")
        return;
    UnitTestSetupObjects setupObjects(Setup1);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst


    BaseSymbol *obj = TR_FindSymbol("expectCapture_failStartExpr", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture
    delete temp; temp = NULL; wfc = NULL; obj = NULL;

    obj = TR_FindSymbol("expectCapture_failStopExpr", EV_WFCAPTURE);
    wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture
    delete temp; temp = NULL; wfc = NULL; obj = NULL;

    DIGITAL.ExecutePattern("Pat_DR1122_1.Start2"); // set the active burst
    obj = TR_FindSymbol("expectCapture_StartLabelNotInBurst", EV_WFCAPTURE);
    wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture
    delete temp; temp = NULL; wfc = NULL; obj = NULL;

    obj = TR_FindSymbol("expectCapture_StopLabelNotInBurst", EV_WFCAPTURE);
    wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture
    delete temp; temp = NULL; wfc = NULL; obj = NULL;

    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst
    obj = TR_FindSymbol("expectCapture_StartCountAfterEnd", EV_WFCAPTURE);
    wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture
    delete temp; temp = NULL; wfc = NULL; obj = NULL;

    obj = TR_FindSymbol("expectCapture_StopCountAfterEnd", EV_WFCAPTURE);
    wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture
    delete temp; temp = NULL; wfc = NULL; obj = NULL;

    obj = TR_FindSymbol("expectCapture_TooManyVsteps", EV_WFCAPTURE);
    wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture
    delete temp; temp = NULL; wfc = NULL; obj = NULL;

    obj = TR_FindSymbol("expectCapture_TooFewVsteps", EV_WFCAPTURE);
    wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture
    delete temp; temp = NULL; wfc = NULL; obj = NULL;
}


//
// This is a test for the case where the state of a driver is never programmed
// For example: A pattern setup has an input pin. The on/off state is set to pattern
// in the pin modes and the formats have no on/off events. So the on/off state of the
// driver is indeterminate. In that case, the on/off state needs to be read from
// the hardware to determine the waveform to simulate.
TEST (NoOnOffState)
{
    if (systemType != "PHX")
        return;
    PinM inputPin("P008");
    int inputPgid = UTL_GetPinRecFromPinM(inputPin, SITE_1).GetPgid();

    const char *SetupInputPin = "PS_InputPin";
    UnitTestSetupObjects setupObjects(SetupInputPin);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    DIGITAL.ExecutePattern("Pat_DR1111_3"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("inputPinCapture", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK_ABORT_FAIL (wfc != NULL);
    // result datalog is normally created by the tool
    EVW_WFDataLog* wfd = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (wfd);

    /////////////////////////////////////////////////////////////////////
    // Execute waveform capture with the drive state set to OFF
    // Since the pattern never turns on the driver, the driver should
    // be off the whole time.
    // 
    // Set drive state to pattern, drive on/off is unknown
    DIGITAL.SetDriveMode(inputPin, DIGITAL_DRV_MODE_PATTERN);
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK_ABORT_FAIL (locDL);
    EVW_WFStreamHdl responseHandle = wfd->GetStream(inputPgid, EVW_WFCDrive);
    CHECK_ABORT_FAIL(responseHandle != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle);
    int size = 0;
    EVW_WFCEventData *events = locDL->GetEvents(size);
    //
    // Generate expect data
    double period = 100e-9;
    double edgeOffset = 20e-9;
    vector<EVW_WFCEventData> expectEvents = convertPatternDataToEvents("Pat_DR1111_3", "", inputPgid, period, edgeOffset);
    //
    // All drive high / drv low events should be off
    for (int eventIdx = 0; eventIdx < size; eventIdx++)
    {
        UTL_StateType expectStateType = (UTL_StateType)(expectEvents[eventIdx].GetStateType() & 0x3f);
        if (expectStateType == UTL_DR_L || expectStateType == UTL_DR_H)
            expectStateType = UTL_XCARE;

        CHECK_EQUAL (expectStateType, events[eventIdx].GetStateType() & 0x3f);
        CHECK_CLOSE (expectEvents[eventIdx].GetTime(), events[eventIdx].GetTime(), 1e-9);
    }

    // Set drive state to on, h/l is initially unknown
    DIGITAL.SetDriveMode(inputPin, DIGITAL_DRV_MODE_ON);
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    locDL = wfc->GetLocDL();
    CHECK_ABORT_FAIL (locDL);
    responseHandle = wfd->GetStream(inputPgid, EVW_WFCDrive);
    CHECK_ABORT_FAIL(responseHandle != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle);
    size = 0;
    events = locDL->GetEvents(size);
    //
    // All drive high / drv low events should be off
    for (int eventIdx = 0; eventIdx < size; eventIdx++)
    {
        UTL_StateType expectStateType = (UTL_StateType)(expectEvents[eventIdx].GetStateType() & 0x3f);
        if (expectStateType == UTL_XCARE)
            expectStateType = UTL_DR_P;

        CHECK_EQUAL(expectStateType, events[eventIdx].GetStateType() & 0x3f); 
        CHECK_CLOSE (expectEvents[eventIdx].GetTime(), events[eventIdx].GetTime(), 1e-9);
    }

    // Set drive state to off
    DIGITAL.SetDriveMode(inputPin, DIGITAL_DRV_MODE_OFF);
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    locDL = wfc->GetLocDL();
    CHECK_ABORT_FAIL (locDL);
    responseHandle = wfd->GetStream(inputPgid, EVW_WFCDrive);
    CHECK_ABORT_FAIL(responseHandle != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle);
    size = 0;
    events = locDL->GetEvents(size);
    //
    // All drive high / drv low events should be off
    for (int eventIdx = 0; eventIdx < size; eventIdx++)
    {
        UTL_StateType expectStateType = (UTL_StateType)(expectEvents[eventIdx].GetStateType() & 0x3f);
        if (expectStateType == UTL_DR_L || expectStateType == UTL_DR_H || expectStateType == UTL_XCARE)
            expectStateType = UTL_DR_OFF;
  
        CHECK_EQUAL (expectStateType, events[eventIdx].GetStateType() & 0x3f);
        CHECK_CLOSE (expectEvents[eventIdx].GetTime(), events[eventIdx].GetTime(), 1e-9);
    }
    delete locDL;
}

struct WFCExpectEvent
{
    short state;
    double time;
};


//
// Test the usage of the drive previous alias in a pattern.
TEST (DrivePrevious)
{
    if (systemType != "PHX")
        return;
//
// expected drive capture waveform data from pattern Pat_DR1111_P on pin P016
// This data was dumped from the results of a waveform capture and inspected for correctness.
vector<WFCExpectEvent> drivePreviousExpectEvents = {
        { UTL_XCARE, 0 }, { UTL_DR_P, 1e-08 }, { UTL_DR_P | UTL_PERIOD_MARK, 1e-07 }, { UTL_DR_OFF, 1.1e-07 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2e-07 }, { UTL_DR_P, 2.1e-07 }, { UTL_DR_P | UTL_PERIOD_MARK, 3e-07 }, { UTL_DR_P, 3.1e-07 }, { UTL_DR_L, 3.2e-07 }, { UTL_DR_L | UTL_PERIOD_MARK, 4e-07 }, { UTL_DR_OFF, 4.1e-07 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 5e-07 }, { UTL_DR_L, 5.1e-07 }, { UTL_DR_L | UTL_PERIOD_MARK, 6e-07 }, { UTL_DR_L, 6.1e-07 }, { UTL_DR_H, 6.2e-07 }, { UTL_DR_H | UTL_PERIOD_MARK, 7e-07 }, { UTL_DR_OFF, 7.1e-07 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 8e-07 }, { UTL_DR_H, 8.1e-07 }, { UTL_DR_H | UTL_PERIOD_MARK, 9e-07 }, { UTL_DR_H, 9.1e-07 }, { UTL_DR_H | UTL_PERIOD_MARK, 1e-06 }, { UTL_DR_H, 1.01e-06 }, { UTL_DR_H | UTL_PERIOD_MARK, 1.1e-06 }, { UTL_DR_OFF, 1.11e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 1.2e-06 }, { UTL_DR_OFF, 1.21e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 1.3e-06 }, { UTL_DR_OFF, 1.31e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 1.4e-06 }, { UTL_DR_OFF, 1.41e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 1.5e-06 }, { UTL_DR_OFF, 1.51e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 1.6e-06 }, { UTL_DR_OFF, 1.61e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 1.7e-06 }, { UTL_DR_OFF, 1.71e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 1.8e-06 }, { UTL_DR_OFF, 1.81e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 1.9e-06 }, { UTL_DR_OFF, 1.91e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2e-06 }, { UTL_DR_OFF, 2.01e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2.1e-06 }, { UTL_DR_OFF, 2.11e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2.2e-06 }, { UTL_DR_OFF, 2.21e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2.3e-06 }, { UTL_DR_OFF, 2.31e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2.4e-06 }, { UTL_DR_OFF, 2.41e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2.5e-06 }, { UTL_DR_OFF, 2.51e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2.6e-06 }, { UTL_DR_OFF, 2.61e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2.7e-06 }, { UTL_DR_OFF, 2.71e-06 }, { UTL_DR_OFF | UTL_PERIOD_MARK, 2.8e-06 }
};

    PinM bidPin("P016");
    int bidPgid = UTL_GetPinRecFromPinM(bidPin, SITE_1).GetPgid();

    UnitTestSetupObjects setupObjects("PS_DR1111");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    DIGITAL.ExecutePattern("Pat_DR1111_P"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("drivePreviousCapture", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK_ABORT_FAIL (wfc != NULL);
    // result datalog is normally created by the tool
    EVW_WFDataLog* wfd = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (wfd);
    // 
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK_ABORT_FAIL (locDL);
    EVW_WFStreamHdl responseHandle = wfd->GetStream(bidPgid, EVW_WFCDrive);
    CHECK_ABORT_FAIL(responseHandle != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle);
    int size = 0;
    EVW_WFCEventData *events = locDL->GetEvents(size);
    int expectSize = drivePreviousExpectEvents.size();
    CHECK_EQUAL (expectSize, size);
    for (int eventIdx = 0; eventIdx < min(expectSize, size); eventIdx++)
    {
        CHECK_EQUAL (drivePreviousExpectEvents[eventIdx].state, events[eventIdx].GetStateType());
        CHECK_CLOSE (drivePreviousExpectEvents[eventIdx].time, events[eventIdx].GetTime(), 1e-9);
    }
    delete locDL;
}

// This test written for SPR163002. Compare midband was rendering as drive previous due to
// the same alias data value being used for compare midband and dash alias.
TEST(WaveformCapture_1111_CompareMidband)
{
    if (systemType != "Xseries")
        return;

    // expected capture waveform data 
    // This data was dumped from the results of a waveform capture and inspected for correctness.
    vector<WFCExpectEvent> compareExpectEvents = { { UTL_CP_H, 6e-08}, { UTL_CP_F, 1.6e-07}, { UTL_CP_H, 2.6e-07}, { UTL_CP_FNOT, 3.6e-07}, { UTL_CP_H, 4.6e-07}, { UTL_CP_H, 5.6e-07}, { UTL_CP_H, 7.2e-07}, { UTL_CP_H, 9.2e-07}, { UTL_CP_H, 1.12e-06}, { UTL_CP_H, 1.32e-06}, { UTL_CP_H, 1.52e-06}, { UTL_CP_H, 1.72e-06}, { UTL_CP_H, 1.92e-06}, { UTL_CP_L, 2.12e-06}
    };
    PinM testPin("P016");
    int testPgid = UTL_GetPinRecFromPinM(testPin, SITE_1).GetPgid();

    UnitTestSetupObjects utso("PS_DR1111_MSD");
    DIGITAL.ExecutePattern("Pat_DR1111_Dash"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("expectCaptureStart1", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK_ABORT_FAIL (wfc != NULL);
    // result datalog is normally created by the tool
    EVW_WFDataLog* wfd = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (wfd);
    // 
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK_ABORT_FAIL (locDL);
    EVW_WFStreamHdl compareHandle = wfd->GetStream(testPgid, EVW_WFCCompare);
    CHECK_ABORT_FAIL(compareHandle != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(compareHandle);
    int size = 0;
    EVW_WFCEventData *events = locDL->GetEvents(size);
    int expectSize = compareExpectEvents.size();
    CHECK_EQUAL (expectSize, size);
    for (int eventIdx = 0; eventIdx < min(expectSize, size); eventIdx++)
    {
        CHECK_EQUAL (compareExpectEvents[eventIdx].state, events[eventIdx].GetStateType());
        CHECK_CLOSE (compareExpectEvents[eventIdx].time, events[eventIdx].GetTime(), 1e-9);
    }
    delete locDL;

}
TEST(WaveformCaptureIgnoreFails)
{
    if (systemType != "PHX")
        return;
//
    PinM testPin("P007");
    int testPgid = UTL_GetPinRecFromPinM(testPin, SITE_1).GetPgid();

    UnitTestSetupObjects setupObjects(Setup1);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    DIGITAL.ExecutePattern("Pat_DR1122_1_IgnoreFails"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("expectCaptureIgnoreFails", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK_ABORT_FAIL (wfc != NULL);

    // result datalog is normally created by the tool
    EVW_WFDataLog* wfd = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (wfd);
    // 
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK_ABORT_FAIL (locDL);
    EVW_WFStreamHdl responseHandle = wfd->GetStream(testPgid, EVW_WFCCompare);
    CHECK_ABORT_FAIL(responseHandle != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle);

    vector<WFCExpectEvent> ignoreFailExpectEvents = {{ UTL_CP_L, 4e-07}, { UTL_CP_H, 7e-07}, { UTL_CP_H, 1.1e-06}, { UTL_CP_L, 2.65e-06}, { UTL_CP_L, 2.75e-06}, { UTL_CP_H, 3.35e-06}, { UTL_CP_L, 3.45e-06}, { UTL_CP_H, 3.65e-06}, { UTL_CP_H, 3.75e-06}, { UTL_CP_H, 3.85e-06}, { UTL_CP_H, 3.95e-06}, { UTL_CP_H, 4.05e-06}, { UTL_CP_H, 4.15e-06}, { UTL_CP_H, 4.25e-06}, { UTL_CP_L, 4.35e-06}, { UTL_CP_H, 4.55e-06}, { UTL_CP_H, 4.65e-06}, { UTL_CP_H, 4.75e-06}, { UTL_CP_H, 4.85e-06}, { UTL_CP_H, 4.95e-06}, { UTL_CP_H, 5.05e-06}, { UTL_CP_H, 5.15e-06}, { UTL_CP_L, 5.25e-06}, { UTL_CP_H, 5.35e-06}, { UTL_CP_H, 5.45e-06}, { UTL_CP_H, 5.55e-06}, { UTL_CP_H, 5.65e-06}, { UTL_CP_H, 5.75e-06}, { UTL_CP_H, 5.85e-06}, { UTL_CP_H, 5.95e-06}, };

    // Check the output stream for the inhibited fail flag to be on cycles 18-21, which will be index 17-20
    int size = 0, expectSize = 0;
    EVW_WFCEventData *events = NULL;
    events = locDL->GetEvents(size);
    expectSize = ignoreFailExpectEvents.size();
    CHECK_EQUAL (expectSize, size);
    for (int eventIdx = 0; eventIdx < min(expectSize, size); eventIdx++)
    {
        CHECK_EQUAL (ignoreFailExpectEvents[eventIdx].state, events[eventIdx].GetStateType());
        CHECK_CLOSE (ignoreFailExpectEvents[eventIdx].time, events[eventIdx].GetTime(), 1e-9);
    }

    // Now execute a burst which has the ignore count set to 25
    DIGITAL.ExecutePattern("VBurst1122_1_IgnoreCount"); // set the active burst
    // 
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    wfd->ProcessStream(responseHandle);
    events = locDL->GetEvents(size);

    vector<WFCExpectEvent> ignoreCountExpectEvents = {{ UTL_CP_L, 2.65e-06}, { UTL_CP_L, 2.75e-06}, { UTL_CP_L, 2.85e-06}, { UTL_CP_L, 2.95e-06}, { UTL_CP_L, 3.05e-06}, { UTL_CP_L, 3.15e-06}, { UTL_CP_H, 3.35e-06}, { UTL_CP_L, 3.45e-06}, { UTL_CP_H, 3.65e-06}, { UTL_CP_H, 3.75e-06}, { UTL_CP_H, 3.85e-06}, { UTL_CP_H, 3.95e-06}, { UTL_CP_H, 4.05e-06}, { UTL_CP_H, 4.15e-06}, { UTL_CP_H, 4.25e-06}, { UTL_CP_L, 4.35e-06}, { UTL_CP_H, 4.55e-06}, { UTL_CP_H, 4.65e-06}, { UTL_CP_H, 4.75e-06}, { UTL_CP_H, 4.85e-06}, { UTL_CP_H, 4.95e-06}, { UTL_CP_H, 5.05e-06}, { UTL_CP_H, 5.15e-06}, { UTL_CP_L, 5.25e-06}, { UTL_CP_H, 5.35e-06}, { UTL_CP_H, 5.45e-06}, { UTL_CP_H, 5.55e-06}, { UTL_CP_H, 5.65e-06}, { UTL_CP_H, 5.75e-06}, { UTL_CP_H, 5.85e-06}, { UTL_CP_H, 5.95e-06}, };

    expectSize = ignoreCountExpectEvents.size();
    CHECK_EQUAL (expectSize, size);
    for (int eventIdx = 0; eventIdx < min(expectSize, size); eventIdx++)
    {
        CHECK_EQUAL (ignoreCountExpectEvents[eventIdx].state, events[eventIdx].GetStateType());
        CHECK_CLOSE (ignoreCountExpectEvents[eventIdx].time, events[eventIdx].GetTime(), 1e-9);
    }
    // Now execute a burst which has the stop count set to 25
    DIGITAL.ExecutePattern("VBurst1122_1_StopCount"); // set the active burst
    // 
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    wfd->ProcessStream(responseHandle);
    events = locDL->GetEvents(size);

    vector<WFCExpectEvent> stopCountExpectEvents = {{ UTL_CP_L, 4e-07}, { UTL_CP_H, 7e-07}, { UTL_CP_H, 1.1e-06}, };

    expectSize = stopCountExpectEvents.size();
    CHECK_EQUAL (expectSize, size);
    for (int eventIdx = 0; eventIdx < min(expectSize, size); eventIdx++)
    {
        CHECK_EQUAL (stopCountExpectEvents[eventIdx].state, events[eventIdx].GetStateType());
        CHECK_CLOSE (stopCountExpectEvents[eventIdx].time, events[eventIdx].GetTime(), 1e-9);
    }
    delete locDL;
}



// This test was written for an issue fixed in SPR161014. The pattern contains a dash alias
// that occurs on a period switch. Before the fix, that caused a fatal error from waveform
// capture. I have recreated the failing condition here just to ensure that capture executes
// successfully.
TEST(WaveformCapture_1111_DashAlias)
{
    if (systemType != "Xseries")
        return;

    UnitTestSetupObjects utso("PS_DR1111_MSD");
    DIGITAL.ExecutePattern("Pat_DR1111_Dash"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("expectCaptureStart1", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;

    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);
    obj->Execute(); // execute the capture

}


TEST (NegativeTests)
{
    if (systemType != "PHX")
        return;
    ev_RunTime.Zap();
    UnitTestSetupObjects utso(Setup1);
    CHECK_ABORT_FAIL (utso.Valid());
    DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("failScopeParams", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK (wfc != NULL);
    if (!wfc) return;
    //
    // result datalog is normally created by the tool
    EVW_WFDataLog* temp = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (temp);

    obj->Execute(); // this will fail parameter checks
}

TEST (WaveformCaptureMPXOR_MuxDiff)
{
    if (systemType != "PHX")
        return;

// expected drive capture waveform data from burst Burst_STDXOR_A on pin P032
// This data was dumped from the results of a waveform capture and inspected for correctness.
    vector<WFCExpectEvent> even_driveExpectEvents = {
        { UTL_DR_P, 0 }, { UTL_DR_P, 0 }, 
	{ UTL_DR_H, 0 }, { UTL_DR_H, 0 }, { UTL_DR_L, 9.375e-10 }, { UTL_DR_L, 9.375e-10 },  { UTL_DR_L | UTL_PERIOD_MARK, 1.875e-09 },   { UTL_DR_L | UTL_PERIOD_MARK, 1.875e-09 }, 
	{ UTL_DR_L, 1.875e-09 }, { UTL_DR_L, 1.875e-09 },  { UTL_DR_L, 2.8125e-09 },  { UTL_DR_L, 2.8125e-09 },  { UTL_DR_L | UTL_PERIOD_MARK, 3.75e-09 },  { UTL_DR_L | UTL_PERIOD_MARK, 3.75e-09 },  
	{ UTL_DR_L, 3.75e-09 },  { UTL_DR_L, 3.75e-09 },  { UTL_DR_L, 4.6875e-09 },   { UTL_DR_L, 4.6875e-09 }, { UTL_DR_L | UTL_PERIOD_MARK, 5.625e-09 },  { UTL_DR_L | UTL_PERIOD_MARK, 5.625e-09 }, 
	{ UTL_DR_L, 5.625e-09 }, { UTL_DR_L, 5.625e-09 }, { UTL_DR_H, 6.5625e-09 },  { UTL_DR_H, 6.5625e-09 }, { UTL_DR_H | UTL_PERIOD_MARK, 7.5e-09 },  { UTL_DR_H | UTL_PERIOD_MARK, 7.5e-09 }, 
	{ UTL_DR_L, 7.5e-09 }, { UTL_DR_L, 7.5e-09 }, { UTL_DR_L, 8.4375e-09 },  { UTL_DR_L, 8.4375e-09 }, { UTL_DR_L | UTL_PERIOD_MARK, 9.375e-09 }, { UTL_DR_L | UTL_PERIOD_MARK, 9.375e-09 },
	{ UTL_DR_L, 9.375e-09 }, { UTL_DR_L, 9.375e-09 }, { UTL_DR_L, 1.03125e-08 },  { UTL_DR_L, 1.03125e-08 }, { UTL_DR_L | UTL_PERIOD_MARK, 1.125e-08 }, { UTL_DR_L | UTL_PERIOD_MARK, 1.125e-08 },
	{ UTL_DR_L, 1.125e-08 }, { UTL_DR_L, 1.125e-08 }, { UTL_DR_L, 1.21875e-08 },  { UTL_DR_L, 1.21875e-08 }, { UTL_DR_L | UTL_PERIOD_MARK, 1.3125e-08 }, { UTL_DR_L | UTL_PERIOD_MARK, 1.3125e-08 },
	{ UTL_DR_H, 1.3125e-08 }, { UTL_DR_H, 1.3125e-08 }, { UTL_DR_H, 1.40625e-08 },  { UTL_DR_H, 1.40625e-08 }, { UTL_DR_H | UTL_PERIOD_MARK, 1.5e-08 },  { UTL_DR_H | UTL_PERIOD_MARK, 1.5e-08 } 
    };

    PinM evenPin("P032"); //Even mux differential pin
    int evenPgid = UTL_GetPinRecFromPinM(evenPin, SITE_1).GetPgid();

    UnitTestSetupObjects setupObjects("STDPSetup_XORMapA", "ACMask2");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect("AllXORPins", DIGITAL_DCL_TO_DUT);
    
    DIGITAL.ExecutePattern("Burst_STDXOR_A"); // set the active burst

    BaseSymbol *obj = TR_FindSymbol("expectCapture_STDXORA", EV_WFCAPTURE);
    EVW_WFCapture* wfc = (EVW_WFCapture*)obj;
    CHECK_ABORT_FAIL (wfc != NULL);
    // result datalog is normally created by the tool
    EVW_WFDataLog* wfd = new (BASE_SHMINFO) EVW_WFDataLog();
    wfc->SetResultDatalog (wfd);
    // 
    // execute the capture
    obj->Execute(); 
    //
    // Get the results
    EVW_WFDataLog *locDL = wfc->GetLocDL();
    CHECK_ABORT_FAIL (locDL);
    EVW_WFStreamHdl even_responseHandle = wfd->GetStream(evenPgid, EVW_WFCDrive);
    CHECK_ABORT_FAIL(even_responseHandle != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(even_responseHandle);
    int size = 0;
    EVW_WFCEventData *evenEvents = locDL->GetEvents(size);
    int expectSize = even_driveExpectEvents.size();
    CHECK_EQUAL (expectSize, size);
    for (int eventIdx = 0; eventIdx < min(expectSize, size); eventIdx++)
    {
        CHECK_EQUAL (even_driveExpectEvents[eventIdx].state, evenEvents[eventIdx].GetStateType());
        CHECK_CLOSE (even_driveExpectEvents[eventIdx].time, evenEvents[eventIdx].GetTime(), 1e-12);
    }

// expected drive capture waveform data from burst Burst_STDXOR_A on pin P033
// This data was dumped from the results of a waveform capture and inspected for correctness.
    vector<WFCExpectEvent> odd_driveExpectEvents = {
        { UTL_DR_P, 0 }, { UTL_DR_P, 0 }, 
	{ UTL_DR_L, 0 }, { UTL_DR_L, 0 }, { UTL_DR_H, 9.375e-10 }, { UTL_DR_H, 9.375e-10 },  { UTL_DR_H | UTL_PERIOD_MARK, 1.875e-09 },   { UTL_DR_H | UTL_PERIOD_MARK, 1.875e-09 }, 
	{ UTL_DR_H, 1.875e-09 }, { UTL_DR_H, 1.875e-09 },  { UTL_DR_H, 2.8125e-09 },  { UTL_DR_H, 2.8125e-09 },  { UTL_DR_H | UTL_PERIOD_MARK, 3.75e-09 },  { UTL_DR_H | UTL_PERIOD_MARK, 3.75e-09 },  
	{ UTL_DR_H, 3.75e-09 },  { UTL_DR_H, 3.75e-09 },  { UTL_DR_H, 4.6875e-09 },   { UTL_DR_H, 4.6875e-09 }, { UTL_DR_H | UTL_PERIOD_MARK, 5.625e-09 },  { UTL_DR_H | UTL_PERIOD_MARK, 5.625e-09 }, 
	{ UTL_DR_H, 5.625e-09 }, { UTL_DR_H, 5.625e-09 }, { UTL_DR_L, 6.5625e-09 },  { UTL_DR_L, 6.5625e-09 }, { UTL_DR_L | UTL_PERIOD_MARK, 7.5e-09 },  { UTL_DR_L | UTL_PERIOD_MARK, 7.5e-09 }, 
	{ UTL_DR_H, 7.5e-09 }, { UTL_DR_H, 7.5e-09 }, { UTL_DR_H, 8.4375e-09 },  { UTL_DR_H, 8.4375e-09 }, { UTL_DR_H | UTL_PERIOD_MARK, 9.375e-09 }, { UTL_DR_H | UTL_PERIOD_MARK, 9.375e-09 },
	{ UTL_DR_H, 9.375e-09 }, { UTL_DR_H, 9.375e-09 }, { UTL_DR_H, 1.03125e-08 },  { UTL_DR_H, 1.03125e-08 }, { UTL_DR_H | UTL_PERIOD_MARK, 1.125e-08 }, { UTL_DR_H | UTL_PERIOD_MARK, 1.125e-08 },
	{ UTL_DR_H, 1.125e-08 }, { UTL_DR_H, 1.125e-08 }, { UTL_DR_H, 1.21875e-08 },  { UTL_DR_H, 1.21875e-08 }, { UTL_DR_H | UTL_PERIOD_MARK, 1.3125e-08 }, { UTL_DR_H | UTL_PERIOD_MARK, 1.3125e-08 },
	{ UTL_DR_L, 1.3125e-08 }, { UTL_DR_L, 1.3125e-08 }, { UTL_DR_L, 1.40625e-08 },  { UTL_DR_L, 1.40625e-08 }, { UTL_DR_L | UTL_PERIOD_MARK, 1.5e-08 },  { UTL_DR_L | UTL_PERIOD_MARK, 1.5e-08 }, 
    };
    
    PinM oddPin("P033"); //Odd mux differential pin
    int oddPgid = UTL_GetPinRecFromPinM(oddPin, SITE_1).GetPgid();
    EVW_WFStreamHdl odd_responseHandle = wfd->GetStream(oddPgid, EVW_WFCDrive);
    CHECK_ABORT_FAIL(odd_responseHandle != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(odd_responseHandle);
    size = 0;
    EVW_WFCEventData *oddEvents = locDL->GetEvents(size);
    expectSize = odd_driveExpectEvents.size();
    CHECK_EQUAL (expectSize, size);
    for (int eventIdx = 0; eventIdx < min(expectSize, size); eventIdx++)
    {
        CHECK_EQUAL (odd_driveExpectEvents[eventIdx].state, oddEvents[eventIdx].GetStateType());
        CHECK_CLOSE (odd_driveExpectEvents[eventIdx].time, oddEvents[eventIdx].GetTime(), 1e-12);
    }

    delete locDL;
    DIGITAL.Disconnect("AllXORPins", DIGITAL_DCL_TO_DUT);
}

// *****************************************************************************
bool SetupForTests()
{
    systemType = UnitTestGetSystemTypeName();
    if (systemType == "PHX")
        SetActiveAdapterboard("EvenOdd_Generic_Site1_0000_Site2_0032_Site3_0064_Site4_0096"); 
    else
        SetActiveAdapterboard("EvenOdd_XS_Site1_0000_Site2_0032_Site3_0064_Site4_0096"); 

    UTL_GateModelDriverCalls(false);
    EVO_PatSetup::CheckAndBindPatterns(TRUE);
	EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);     // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT);   // sets vale of CSCDPIN96Type::m_stopCounter and CSCDPIN96Type::m_storageMode correctly
    SetUnitTestCheckAdvisory(true);
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("WaveformCaptureSUT.una", "D96", "-subr");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("WaveformCaptureSUT.una", PresetupPattern, SetupForTests);
