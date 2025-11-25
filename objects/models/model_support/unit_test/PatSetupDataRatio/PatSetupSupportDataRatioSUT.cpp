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
#include "PWTResolver.h"
#include "utl_PinML.h"
#include "PatternDebug.hxx"
#include "boost/foreach.hpp"
#include <algorithm>
#include <stdexcept>

const char *Setup1 = "PS_DR1122";
const char *Setup2 = "PS_DR2288";

ostream& operator<< (ostream& out, const UTLDigitalSlice& slice)
{
    out << "UTLDigitalSlice(" << slice.GetDomainId() << "," << slice.GetDataRatio() << ")";
    return out;
}

ostream& operator<< (ostream& out, const EV_VSegVectorMap& constVectorMap)
{
    EV_VSegVectorMap& vectorMap = const_cast<EV_VSegVectorMap&>(constVectorMap);
    PatternLV **pmap_patdata = vectorMap.GetPatDataArray();
    int *pmap_vecoff = vectorMap.GetVectorOffsetArray();
    int64 *pmap_period = (int64 *)vectorMap.GetPeriodDataArray();
    int *cycCount = vectorMap.GetCycleCountArray();
    int64 *cycTime = vectorMap.GetCycleTimeArray();
    int *pmap_rptnum = vectorMap.GetRepeatNumArray();
    int *dataRatioCount = vectorMap.GetDataRatioCountArray();

    out << vectorMap.m_digSlice << endl;
    out << "NumCycles=" << vectorMap.NumCycles << endl;
    for (int i = 0; i < vectorMap.NumCycles; i++)
    {
        out << "[" << i << "] ";
        out << "PatData: 0x" << hex << pmap_patdata[i] << dec;
        out << " Vec: " << pmap_vecoff[i];
        out << " Per: " << pmap_period[i];
        out << " Cyc: " << cycCount[i];
        out << " Dr:" << dataRatioCount[i];
        out << " time: " << cycTime[i];
        out << " Rpt: " << pmap_rptnum[i];
        out << endl;
    }
    out << "LastVector: " << vectorMap.LastDefinedVectorId << " LastCycle:" << vectorMap.LastDefinedCycleCount << endl;
    return out;
}

ostream& operator<< (ostream&out, const EVD_VectorData& constVectorData)
{
    EVD_VectorData& vectorData = const_cast<EVD_VectorData&>(constVectorData);
    //EV_VSegVectorMap  VectorMap;      // Basic cycle data retrieved from segment lookup
    //VByte2dArray      PinCycleMap;    // map of vector types for pin/cycles
    //int               NumBriefPatlv;  // number of pattern in the execution thread.
    //VIntArray         BriefPatlv;     // short list of source patternlv
    //boolean           DatalogMode;    // True from datalog(msd), False from seglookup(vlsi)
    //VIntArray         FullPinList;    // complete list of pins for segment
    //UTLDigitalSlice   m_digSlice;
    //EV_SegErrorData   ErrData;        // additional error info for meaningful error messages
    //VInt2dArray&      GCellIds;       // Per pin, per cycle list of gcells for the pattern execution
    //VIntArray         HWIndexToCycle; // translate Relative Cycle Index to HW Cycle used when collecting HW data.

    int num_full_pins = vectorData.GetNumFullPins();
    int* full_pins = vectorData.GetFullPinList();
    int numCycles = vectorData.GetNumCycles();

    for (int pin = 0; pin < num_full_pins; pin++)
    {
        out << "Pgid=" << full_pins[pin] << " cycleData={";
        for (int cycle = 0; cycle < numCycles; cycle++)
        {
            int* gcell_data = vectorData.GetGCellIds()[pin].GetArray ();
            int gcellIdx = gcell_data[cycle];
            EVP_GCellID gcell(gcellIdx);
            out << gcell.GetAlias(full_pins[pin]) << ", ";
        }
        out << "}" << endl;
    }
    return out;
}


// open up the pattern file and read the vector data.
// only works for a linear pattern, and you will n
void readPatternVectors (string patternName, vector<string> &vectorData)
{
    ifstream patternFile (patternName.c_str());
    vectorData.clear();
    while (patternFile.good())
    {
        char buffer[1024];
        patternFile.getline (buffer, 1024);
        string line = buffer;
        if (line.find ("Default Vector") != string::npos)
            continue; // skip default vector
        size_t firstAst = line.find_first_of('*'), lastAst = line.find_last_of('*'); 
        if (firstAst == string::npos || lastAst == string::npos || firstAst >= lastAst)
            continue;
        line = line.substr (firstAst+1, lastAst-firstAst-1);
        // cryptic stl magic I got from stack overflow to remove all spaces from the string.
        line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());
        vectorData.push_back(line);
    }
}

char getAliasForPat_DR1122 (int vectorIdx, int pinIdx, int dataRatioCount, vector<string> &vectorData)
{
    // each string contains alias data for P000-P015 (1 alias per), P016-P031 (2 alias per)
    if (vectorIdx >= vectorData.size() || pinIdx >= 32)
        throw runtime_error (__PRETTY_FUNCTION__);

    int aliasIdx = (pinIdx < 16) ? pinIdx : (16 + ((pinIdx - 16) * 2) + dataRatioCount); 
    return (vectorData[vectorIdx][aliasIdx]);
}

//
// Custom == operator with the fields we care about for the purpose
// of this SUT
bool 
operator== (const EV_VSegData& a, const EV_VSegData& b)
{
    return (
       a.m_digSlice == b.m_digSlice &&
       a.Offset == b.Offset &&
       a.Count == b.Count &&
       a.dataRatioIndex == b.dataRatioIndex &&
       a.RptNum == b.RptNum &&
       a.TotalRpt == b.TotalRpt &&
       a.StartTic == b.StartTic &&
       a.PeriodTic == b.PeriodTic &&
       a.DataStatus == b.DataStatus &&
       a.ScanRegister == b.ScanRegister
    );
}


double TS01_DR1122Period = 100e-9;
double TS02_DR1122Period = 200e-9;
double TS03_DR1122Period = 400e-9;
double TS01_DR2288Period = 100e-9;
double TS02_DR2288Period = 200e-9;
//
// "Simulation" of the pattern. These are all the cycles and period times present in the pattern.
void GetVectorEndTimesForPat_DR1122(vector<double>& VectorEndTimes, set<int> &PatternEndVectors)
{
    double cumulativeTime = ((VectorEndTimes.empty()) ? 0.0 : *(VectorEndTimes.rbegin()));
    int cumulativeVectors = ((PatternEndVectors.empty()) ? 0 : *(PatternEndVectors.rbegin()));
    cumulativeTime += TS01_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS03_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS03_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS03_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    for (int i = 0; i < 75; i++)
    {
        cumulativeTime += TS01_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    }
    cumulativeTime += TS03_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS03_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS03_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    for (int i = 0; i < 5; i++)
    {
        cumulativeTime += TS01_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    }
    cumulativeTime += TS02_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR1122Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    PatternEndVectors.insert(cumulativeVectors);
}
//
// "Simulation" of the pattern. These are all the cycles and period times present in the pattern.
void GetVectorEndTimesForPat_DR2288_1(vector<double>& VectorEndTimes, set<int> &PatternEndVectors)
{
    double cumulativeTime = ((VectorEndTimes.empty()) ? 0.0 : *(VectorEndTimes.rbegin()));
    int cumulativeVectors = ((PatternEndVectors.empty()) ? 0 : *(PatternEndVectors.rbegin()));
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    for (int i = 0; i < 90; i++)
    {
        cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    }
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    PatternEndVectors.insert(cumulativeVectors);
}
void GetVectorEndTimesForPat_DR2288_2(vector<double>& VectorEndTimes, set<int> &PatternEndVectors)
{
    double cumulativeTime = ((VectorEndTimes.empty()) ? 0.0 : *(VectorEndTimes.rbegin()));
    int cumulativeVectors = ((PatternEndVectors.empty()) ? 0 : *(PatternEndVectors.rbegin()));
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    for (int i = 0; i < 90; i++)
    {
        cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    }
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS01_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    cumulativeTime += TS02_DR2288Period; VectorEndTimes.push_back(cumulativeTime); cumulativeVectors++;
    PatternEndVectors.insert(cumulativeVectors);
}

//
// Given a cycle index in user terms (multiplied by dataRatio) and an array of vector end times in vector terms
// (not multiplied by data ratio), get the time of the user cycle start in ticks.
int64 GetVectorStartTime(int startCycle, int dataRatio, const vector<double>& vectorEndTimes)
{
    int vectorIndex = (startCycle - 1) / dataRatio; // get the offset into the vectorEndTimes array
    int dataRatioCount = (startCycle - 1) % dataRatio; // this is the number of user cycles
                                                       // we are into the vector execution
    double vectorStartTime = (vectorIndex == 0) ? 0 : vectorEndTimes[vectorIndex - 1];
    double vectorEndTime = vectorEndTimes[vectorIndex];
    double vectorPeriod = vectorEndTime - vectorStartTime;
    double userPeriod = vectorPeriod / dataRatio;
    double startTime = vectorStartTime + (dataRatioCount * userPeriod);
    return (EV_CURTP->Stage3()->TimeToTicks(startTime) + 10); // the +10 is for floating point errors
}

//
// This function uses an array of end times for the burst to calculate the expected values for a call to GetSegmentVectorMap
// startCycle and endCycle are burst cycles in user cycles (i.e. multiplied by data ratio) the vector end times array is in
// terms of wft cycles (i.e. not multiplied by data ratio).
bool  CheckVectorMap (int startCycle, int endCycle, int dataRatio, const vector<double>& vectorEndTimes, set<int> &PatternEndVectors, EV_VSegVectorMap vectorMap)
{
    int startOfLastPattern = 0;
    bool rval = true;
    int targetNumCycle = endCycle - startCycle + 1;   // expected number of cycles
    if (vectorMap.NumCycles != targetNumCycle)
    {
        cout << "NumCycle Exp=" << targetNumCycle << " Act=" << vectorMap.NumCycles << endl;
        rval = false;
    }
    PatternLV **pmap_patdata = vectorMap.GetPatDataArray();
    int *pmap_vecoff = vectorMap.GetVectorOffsetArray();
    int64 *pmap_period = (int64 *)vectorMap.GetPeriodDataArray();
    int *cycCount = vectorMap.GetCycleCountArray();
    int64 *cycTime = vectorMap.GetCycleTimeArray();
    int *pmap_rptnum = vectorMap.GetRepeatNumArray();
    int *dataRatioCountArray = vectorMap.GetDataRatioCountArray();

    for (int cycle = 0; cycle < vectorMap.NumCycles; cycle++)
    {
        bool eq = true;
        int userCycle = cycle + startCycle;
        int vectorIndex = (userCycle-1) / dataRatio;   // vector index is the wft cycle index into the vectorEndTimes array
        if (PatternEndVectors.count(vectorIndex) == 1) // check if this index is the first vector of a new pattern
            startOfLastPattern = vectorIndex;
        int vectorOffset = (userCycle-1) / dataRatio - startOfLastPattern;
        // start time for the cycle is the end time for the previous cycle, or 0 if this is the first cycle
        int64 startTime = (vectorIndex == 0) ? 0 : EV_CURTP->Stage3()->TimeToTicks(vectorEndTimes[vectorIndex-1]);
        // period is the end time for this cycle minus the start time
        int64 period = EV_CURTP->Stage3()->TimeToTicks(vectorEndTimes[vectorIndex]) - startTime;
        period /= dataRatio;                    // convert to the pin cycle period by dividing by data ratio
        int dataRatioCount = (userCycle-1) % dataRatio; // data ratio count is the number of pin cycles we are into the wft cycle
        startTime += dataRatioCount * period;   // start time for the pin cycle

        eq &= (pmap_vecoff[cycle] == vectorOffset);
        eq &= (pmap_period[cycle] == period);
        eq &= (cycCount[cycle] == userCycle);
        eq &= (dataRatioCountArray[cycle] == dataRatioCount);
        eq &= (cycTime[cycle] == startTime);
        eq &= (pmap_rptnum[cycle] == 1);

        if (!eq)
        {
            cout << "Exp: ";
            cout << "[" << setw(4) << cycle << "] ";
            cout << " Vec: " << setw(4) << vectorOffset;
            cout << " Per: " << setw(6) << period;
            cout << " Cyc: " << userCycle;
            cout << " Dr:" << dataRatioCount;
            cout << " time: " << startTime;
            cout << " Rpt: 1";
            cout << endl;
            cout << "Act: ";
            cout << setw(7) << "";
            cout << " Vec: " << setw(4) << pmap_vecoff[cycle];
            cout << " Per: " << setw(6) << pmap_period[cycle];
            cout << " Cyc: " << cycCount[cycle];
            cout << " Dr:" << dataRatioCountArray[cycle];
            cout << " time: " << cycTime[cycle];
            cout << " Rpt: " << pmap_rptnum[cycle];
            cout << endl;
        }
        rval &= eq;
    }
    return rval;
}

// TEST PatternSetup ******************************************************
TEST(DataRatio1122)
{
    UnitTestSetupObjects ut(Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    if (setup != NULL)
    {
        UTLDigitalSlice slice1(0, 1);
        UTLDigitalSlice slice2(0, 2);
        PinML allPins = PinML("AllPins");
        EV_Pgid allPgid = UTL_GetPgidFromPinML(allPins);
        PinML expectDr1Pins = PinML("AllIns+AllOuts");
        EV_Pgid dr1Pgid = setup->GetPinsForSlice(slice1, allPgid);
        PinML dr1Pins = UTL_GetPinMLFromPgid(dr1Pgid);
        CHECK_EQUAL(expectDr1Pins, dr1Pins);

        PinML expectDr2Pins = PinML("AllBids");
        EV_Pgid dr2Pgid = setup->GetPinsForSlice(slice2, allPgid);
        PinML dr2Pins = UTL_GetPinMLFromPgid(dr2Pgid);
        CHECK_EQUAL(expectDr2Pins, dr2Pins);

        int patternId = -1;
        DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst
        vector<double> VectorEndTimes;
        set<int> PatternEndVectors;
        GetVectorEndTimesForPat_DR1122(VectorEndTimes, PatternEndVectors);
        int pattern1Length = VectorEndTimes.size();
        {
            //
            // Test GetLastCycleInfo which reports on the execution time of the whole pattern. For dataRatio 2 the count
            // will be doubled and the length of the last vector period will be halved.
            EV_VSegData slice1Data, slice2Data;
            EV_VSegData slice1Expect(slice1), slice2Expect(slice2);
            int expectedCount = VectorEndTimes.size();
            double expectedTime = VectorEndTimes[expectedCount - 1]; // last entry of the array holds the pattern length
            int64 startTic = EV_CURTP->Stage3()->TimeToTicks(expectedTime);
            double lastCyclePeriod = VectorEndTimes[expectedCount - 1] - VectorEndTimes[expectedCount - 2]; // last cycle has 200nS period

            slice1Expect.Set(expectedCount * slice1.GetDataRatio(), 0, 0, 0, 0, startTic, 0);
            slice1Expect.SetDataStatus(EVP_BeyondEndOfData);
            setup->GetLastCycleInfo(slice1, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            setup->GetSegmentInfo(slice1, 1000, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);


            slice2Expect.Set(expectedCount * slice2.GetDataRatio(), 0, 0, 0, 0, startTic, 0);
            slice2Expect.SetDataStatus(EVP_BeyondEndOfData);
            setup->GetLastCycleInfo(slice2, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);

            setup->GetSegmentInfo(slice2, 1000, slice2Data);
            CHECK_EQUAL(slice1Expect, slice1Data);
        }
        {
            // Test GetSegmentLookup for a vector in the middle of the pattern with a time offset in the middle of cycle.
            // The vector in question is Cycle 7 (1 referenced) for a dataRatio 1 slice. The time will fall into the second
            // part of a dataRatio 2 slice. So the cycle is 7 for dataRatio1 and 15 for dataRatio2. The time offset for
            // dataRatio 1 falls at the start of Cycle 7, at 170nS but for dataRatio 2 it falls in the middle of that cycle
            // at 175 nS.
            // Note that vector offsets are 0 referenced, so these both report being in vector 6.
            EV_VSegData slice1Data, slice2Data;
            EV_VSegData slice1Expect(slice1), slice2Expect(slice2);
            int targetCycle = 7; // WFT cycle (i.e. data ratio 1) 1-referenced
            int vectorIndex = targetCycle - 1; // WFT Cycle (i.e. data ratio 1) 0-referenced
            double vectorStartTime = VectorEndTimes[vectorIndex-1];
            double vectorPeriod = VectorEndTimes[vectorIndex] - VectorEndTimes[vectorIndex-1];
            double expectedTime = vectorStartTime + vectorPeriod / 2; // this should be halfway through cycle 100

            double expectedSlice1Time = VectorEndTimes[vectorIndex-1]; // start of cycle count 7
            int slice1Count = vectorIndex * slice1.GetDataRatio() + 1; // count is 1 referenced
            int64 startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice1Time);
            int64 periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice1.GetDataRatio();
            int vectorOffset = slice1Count - 1;   // vector offset from start of the pattern
            slice1Expect.Set(slice1Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice1Expect.dataRatioIndex = (slice1Count-1) % slice1.GetDataRatio();
            setup->GetSegmentInfo(slice1, expectedTime, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            int slice2Count = vectorIndex * slice2.GetDataRatio() + 1; // count is 1 referenced
            slice2Count += (slice2.GetDataRatio() / 2); // lets add on a fractional WFT cycle to make it interesting
            double expectedSlice2Time = vectorStartTime + vectorPeriod / 2;
            startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice2Time);
            periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice2.GetDataRatio();
            vectorOffset = slice2Count-1;
            slice2Expect.Set(slice2Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice2Expect.dataRatioIndex = (slice2Count-1) % slice2.GetDataRatio();
            setup->GetSegmentInfo(slice2, expectedTime, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);

            // Test GetSegmentInfo with a cycle count. I'm going to choose cycle counts to match the
            // reference time we used before, so the return values should be the same
            setup->GetSegmentInfo(slice1, slice1Count, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            setup->GetSegmentInfo(slice2, slice2Count, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);
            
            // Test GetSegmentInfo with a pattern label
            EV_Plid startLabel = Expr("Pat_DR1122_1.Label1").GetPlid();
            setup->GetSegmentInfo(slice1, startLabel, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            // slice 2 data for a label lookup is a little different. The label falls on the frame
            // boundary, not in the middle of the frame. So we need to adjust our expect data accordingly.
            slice2Count = vectorIndex * slice2.GetDataRatio() + 1; // count is 1 referenced
            expectedSlice2Time = vectorStartTime; // set the time to land at the start of the wft vector
            startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice2Time);
            periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice2.GetDataRatio();
            vectorOffset = slice2Count-1; // vector offset is the same as the count (but 0 referenced)
            slice2Expect.Set(slice2Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice2Expect.dataRatioIndex = (slice2Count-1) % slice2.GetDataRatio(); // data ratio index is 0
            setup->GetSegmentInfo(slice2, startLabel, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);
        }
        {
            // Test GetSegmentPeriodInfo
            int64 slice1MinPer = 0, slice1MaxPer = 0;
            int64 slice1MinPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS01_DR1122Period) / slice1.GetDataRatio();
            int64 slice1MaxPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS03_DR1122Period) / slice1.GetDataRatio();
            CHECK_EQUAL(setup->GetSegmentPeriodInfo(slice1, slice1MinPer, slice1MaxPer), 0);
            CHECK_EQUAL(slice1MinPerExpect, slice1MinPer);
            CHECK_EQUAL(slice1MaxPerExpect, slice1MaxPer);

            int64 slice2MinPer = 0, slice2MaxPer = 0;
            int64 slice2MinPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS01_DR1122Period) / slice2.GetDataRatio();
            int64 slice2MaxPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS03_DR1122Period) / slice2.GetDataRatio();
            CHECK_EQUAL(setup->GetSegmentPeriodInfo(slice2, slice2MinPer, slice2MaxPer), 0);
            CHECK_EQUAL(slice2MinPerExpect, slice2MinPer);
            CHECK_EQUAL(slice2MaxPerExpect, slice2MaxPer);
        }

        {
            int targetStartCycle = 1, targetEndCycle = 7;
            // Test GetSegmentVectorMap
            double expectedStartTics = 0; // start at the beginning
            double expectedEndTime = VectorEndTimes[targetEndCycle-1] - TS01_DR1122Period / 2; // this should be halfway through cycle 7
            int64 expectedEndTics = EV_CURTP->Stage3()->TimeToTicks(expectedEndTime) + 10; // the 10 is to get over float conversion errors
            EV_VSegVectorMap vectorMapS1, vectorMapS2;
            setup->GetSegmentVectorMap(slice1, expectedStartTics, expectedEndTics, vectorMapS1);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle * slice1.GetDataRatio(), slice1.GetDataRatio(), VectorEndTimes, PatternEndVectors, vectorMapS1));

            setup->GetSegmentVectorMap(slice2, expectedStartTics, expectedEndTics, vectorMapS2);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle * slice2.GetDataRatio(), slice2.GetDataRatio(), VectorEndTimes, PatternEndVectors, vectorMapS2));
        }

        // Now repeat the above tests with a burst instead of a single pattern
        // bursts and patterns are different classes in the burst gen
        DIGITAL.ExecutePattern("VBurst12345"); // set the active burst
                                               //
                                               // The burst consists of 5 patterns with the same vectors/periods
        VectorEndTimes.clear();
        PatternEndVectors.clear();
        GetVectorEndTimesForPat_DR1122(VectorEndTimes, PatternEndVectors);
        GetVectorEndTimesForPat_DR1122(VectorEndTimes, PatternEndVectors);
        GetVectorEndTimesForPat_DR1122(VectorEndTimes, PatternEndVectors);
        GetVectorEndTimesForPat_DR1122(VectorEndTimes, PatternEndVectors);
        GetVectorEndTimesForPat_DR1122(VectorEndTimes, PatternEndVectors);
        {
            //
            // Test GetLastCycleInfo which reports on the execution time of the whole burst. For dataRatio 2 the count
            // will be doubled and the length of the last vector period will be halved.
            EV_VSegData slice1Data, slice2Data;
            EV_VSegData slice1Expect(slice1), slice2Expect(slice2);
            int expectedCount = VectorEndTimes.size();
            double expectedTime = VectorEndTimes[expectedCount - 1]; // last entry of the array holds the pattern length
            int64 startTic = EV_CURTP->Stage3()->TimeToTicks(expectedTime);
            setup->GetLastCycleInfo(slice1, slice1Data);
            slice1Expect.Set(expectedCount * slice1.GetDataRatio(), 0, 0, 0, 0, startTic, 0);
            slice1Expect.SetDataStatus(EVP_BeyondEndOfData);
            CHECK_EQUAL(slice1Expect, slice1Data);

            slice2Expect.Set(expectedCount * slice2.GetDataRatio(), 0, 0, 0, 0, startTic, 0);
            setup->GetLastCycleInfo(slice2, slice2Data);
            slice2Expect.SetDataStatus(EVP_BeyondEndOfData);
            CHECK_EQUAL(slice2Expect, slice2Data);
        }
        {
            // Test GetSegmentLookup for a vector in the middle of the 2nd pattern with a time offset in the middle of cycle.
            // The vector in question is Cycle 100 (1 referenced) for a dataRatio 1 slice. The time will fall into the second
            // part of a dataRatio 2 slice. So the cycle is 100 for dataRatio1 and 200 for dataRatio2. The time offset for
            // dataRatio 1 falls at the start of Cycle 100, but for dataRatio 2 it falls in the middle of that cycle
            //
            // Note that vector offsets are 0 referenced, so these both report being in vector 6.
            int targetCycle = 110; // WFT cycle (i.e. data ratio 1) 1-referenced
            int vectorIndex = targetCycle - 1; // WFT Cycle (i.e. data ratio 1) 0-referenced
            EV_VSegData slice1Data, slice2Data;
            EV_VSegData slice1Expect(slice1), slice2Expect(slice2);
            double vectorStartTime = VectorEndTimes[vectorIndex-1];
            double vectorPeriod = VectorEndTimes[vectorIndex] - VectorEndTimes[vectorIndex-1];
            double expectedTime = vectorStartTime + vectorPeriod / 2; // this should be halfway through cycle 100

            double expectedSlice1Time = VectorEndTimes[vectorIndex-1]; // start of cycle is end of previous cycle
            int slice1Count = vectorIndex * slice1.GetDataRatio() + 1; // count is 1 referenced
            int64 startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice1Time);
            int64 periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice1.GetDataRatio();
            int vectorOffset = slice1Count - 1 - (pattern1Length * slice1.GetDataRatio());   // vector offset from start of the pattern
            slice1Expect.Set(slice1Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice1Expect.dataRatioIndex = (slice1Count-1) % slice1.GetDataRatio();
            setup->GetSegmentInfo(slice1, expectedTime, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            int slice2Count = vectorIndex * slice2.GetDataRatio() + 1; // count is 1 referenced
            slice2Count += (slice2.GetDataRatio() / 2); // lets add on a fractional WFT cycle to make it interesting
            double expectedSlice2Time = vectorStartTime + vectorPeriod / 2;
            startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice2Time);
            periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice2.GetDataRatio();
            vectorOffset = slice2Count - 1 - (pattern1Length *  slice2.GetDataRatio());
            slice2Expect.Set(slice2Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice2Expect.dataRatioIndex = (slice2Count-1) % slice2.GetDataRatio();
            setup->GetSegmentInfo(slice2, expectedTime, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);

            // Test GetSegmentInfo with a cycle count. I'm going to choose cycle counts to match the
            // reference time we used before, so the return values should be the same
            setup->GetSegmentInfo(slice1, slice1Count, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            setup->GetSegmentInfo(slice2, slice2Count, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);

            // Test GetSegmentInfo with a pattern label, I placed label 1 to land on cycle 110 so that
            // we could use the same expect data
            EV_Plid startLabel = Expr("Pat_DR1122_2.Label1").GetPlid();
            setup->GetSegmentInfo(slice1, startLabel, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            // slice 2 data for a label lookup is a little different. The label falls on the frame
            // boundary, not in the middle of the frame. So we need to adjust our expect data accordingly.
            slice2Count = vectorIndex * slice2.GetDataRatio() + 1; // count is 1 referenced
            expectedSlice2Time = vectorStartTime; // set the time to land at the start of the wft vector
            startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice2Time);
            periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice2.GetDataRatio();
            vectorOffset = slice2Count- 1 - (pattern1Length *  slice2.GetDataRatio());
            slice2Expect.Set(slice2Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice2Expect.dataRatioIndex = (slice2Count-1) % slice2.GetDataRatio(); // data ratio index is 0

            setup->GetSegmentInfo(slice2, startLabel, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);
        }
        {
            // Test GetSegmentPeriodInfo
            int64 slice1MinPer = 0, slice1MaxPer = 0;
            int64 slice1MinPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS01_DR1122Period) / slice1.GetDataRatio();
            int64 slice1MaxPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS03_DR1122Period) / slice1.GetDataRatio();
            CHECK_EQUAL(setup->GetSegmentPeriodInfo(slice1, slice1MinPer, slice1MaxPer), 0);
            CHECK_EQUAL(slice1MinPerExpect, slice1MinPer);
            CHECK_EQUAL(slice1MaxPerExpect, slice1MaxPer);

            int64 slice2MinPer = 0, slice2MaxPer = 0;
            int64 slice2MinPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS01_DR1122Period) / slice2.GetDataRatio();
            int64 slice2MaxPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS03_DR1122Period) / slice2.GetDataRatio();
            CHECK_EQUAL(setup->GetSegmentPeriodInfo(slice2, slice2MinPer, slice2MaxPer), 0);
            CHECK_EQUAL(slice2MinPerExpect, slice2MinPer);
            CHECK_EQUAL(slice2MaxPerExpect, slice2MaxPer);
        }
        {
            int targetStartCycle = 1, targetEndCycle = 7;
            // Test GetSegmentVectorMap
            double expectedStartTics = 0; // start at the beginning
            double expectedEndTime = VectorEndTimes[targetEndCycle-1] - TS01_DR1122Period / 2; // this should be halfway through cycle 7
            int64 expectedEndTics = EV_CURTP->Stage3()->TimeToTicks(expectedEndTime) + 10; // the 10 is to get over float conversion errors
            EV_VSegVectorMap vectorMapS1, vectorMapS2;
            setup->GetSegmentVectorMap(slice1, expectedStartTics, expectedEndTics, vectorMapS1);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle * slice1.GetDataRatio(), slice1.GetDataRatio(), VectorEndTimes, PatternEndVectors, vectorMapS1));

            setup->GetSegmentVectorMap(slice2, expectedStartTics, expectedEndTics, vectorMapS2);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle * slice2.GetDataRatio(), slice2.GetDataRatio(), VectorEndTimes, PatternEndVectors, vectorMapS2));
        }


        {
            // now try a more involved test where the start and end are in different patterns and they both land in
            // a non-zero data ratio count.
            int dataRatio = slice2.GetDataRatio();
            int targetStartCycle = 8, targetEndCycle = 184;
            int64 startTics = GetVectorStartTime (targetStartCycle, dataRatio, VectorEndTimes);
            int64 endTics = GetVectorStartTime (targetEndCycle, dataRatio, VectorEndTimes);
            EV_VSegVectorMap vectorMapS2;

            setup->GetSegmentVectorMap(slice2, startTics, endTics, vectorMapS2);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle, dataRatio, VectorEndTimes, PatternEndVectors, vectorMapS2));
        }
        {
            // start at the beginning, end at the end
            int dataRatio = slice2.GetDataRatio();
            int targetStartCycle = 1, targetEndCycle = VectorEndTimes.size() * slice2.GetDataRatio();
            int64 startTics = GetVectorStartTime (targetStartCycle, dataRatio, VectorEndTimes);
            int64 endTics = GetVectorStartTime (targetEndCycle, dataRatio, VectorEndTimes);
            EV_VSegVectorMap vectorMapS2;

            setup->GetSegmentVectorMap(slice2, startTics, endTics, vectorMapS2);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle, dataRatio, VectorEndTimes, PatternEndVectors, vectorMapS2));
        }        
    }
}

TEST(DataRatio2288)
{
    UnitTestSetupObjects ut(Setup2);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
    if (setup != NULL)
    {
        vector<UTLDigitalSlice> sliceArray = setup->GetDigitalSliceArray();
        CHECK_EQUAL (2, sliceArray.size());
        UTLDigitalSlice slice1 = sliceArray[0];
        UTLDigitalSlice slice2 = sliceArray[1];
        CHECK_EQUAL (UTLDigitalSlice(0,2), slice1);
        CHECK_EQUAL (UTLDigitalSlice(0,8), slice2);
        PinML allPins = PinML("AllPins");
        EV_Pgid allPgid = UTL_GetPgidFromPinML(allPins);
        PinML expectDr2Pins = PinML("AllIns+AllOuts");
        EV_Pgid dr2Pgid = setup->GetPinsForSlice(slice1, allPgid);
        PinML dr2Pins = UTL_GetPinMLFromPgid(dr2Pgid);
        CHECK_EQUAL(expectDr2Pins, dr2Pins);

        PinML expectDr8Pins = PinML("AllBids");
        EV_Pgid dr8Pgid = setup->GetPinsForSlice(slice2, allPgid);
        PinML dr8Pins = UTL_GetPinMLFromPgid(dr8Pgid);
        CHECK_EQUAL(expectDr8Pins, dr8Pins);

        int patternId = -1;
        DIGITAL.ExecutePattern("Pat_DR2288_1"); // set the active burst
        vector<double> VectorEndTimes;
        set<int> PatternEndVectors;
        GetVectorEndTimesForPat_DR2288_1(VectorEndTimes, PatternEndVectors);
        int pattern1Length = VectorEndTimes.size();
        {
            //
            // Test GetLastCycleInfo which reports on the execution time of the whole pattern. For dataRatio 2 the count
            // will be doubled and the length of the last vector period will be halved.
            EV_VSegData slice1Data, slice2Data;
            EV_VSegData slice1Expect(slice1), slice2Expect(slice2);
            int expectedCount = VectorEndTimes.size();
            double expectedTime = VectorEndTimes[expectedCount - 1]; // last entry of the array holds the pattern length
            int64 startTic = EV_CURTP->Stage3()->TimeToTicks(expectedTime);
            double lastCyclePeriod = VectorEndTimes[expectedCount - 1] - VectorEndTimes[expectedCount - 2]; // last cycle has 200nS period

            slice1Expect.Set(expectedCount * slice1.GetDataRatio(), 0, 0, 0, 0, startTic, 0);
            slice1Expect.SetDataStatus(EVP_BeyondEndOfData);
            setup->GetLastCycleInfo(slice1, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            slice2Expect.Set(expectedCount * slice2.GetDataRatio(), 0, 0, 0, 0, startTic, 0);
            slice2Expect.SetDataStatus(EVP_BeyondEndOfData);
            setup->GetLastCycleInfo(slice2, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);
        }
        {
            // Test GetSegmentLookup for a vector in the middle of the pattern with a time offset in the middle of cycle.
            // The vector in question is Cycle 7 (1 referenced) for a dataRatio 1 slice. The time will fall into the second
            // part of a dataRatio 2 slice. So the cycle is 7 for dataRatio1 and 15 for dataRatio2. The time offset for
            // dataRatio 1 falls at the start of Cycle 7, at 170nS but for dataRatio 2 it falls in the middle of that cycle
            // at 175 nS.
            // Note that vector offsets are 0 referenced, so these both report being in vector 6.
            EV_VSegData slice1Data, slice2Data;
            EV_VSegData slice1Expect(slice1), slice2Expect(slice2);
            int targetCycle = 7; // WFT cycle (i.e. data ratio 1) 1-referenced
            int vectorIndex = targetCycle - 1; // WFT Cycle (i.e. data ratio 1) 0-referenced
            double vectorStartTime = VectorEndTimes[vectorIndex-1];
            double vectorPeriod = VectorEndTimes[vectorIndex] - VectorEndTimes[vectorIndex-1];
            double expectedSlice1Time = VectorEndTimes[vectorIndex-1]; // start of cycle count 7
            int slice1Count = vectorIndex * slice1.GetDataRatio() + 1; // count is 1 referenced
            int64 startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice1Time);
            int64 periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice1.GetDataRatio();
            int vectorOffset = slice1Count - 1;   // vector offset from start of the pattern
            slice1Expect.Set(slice1Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice1Expect.dataRatioIndex = (slice1Count-1) % slice1.GetDataRatio();
            setup->GetSegmentInfo(slice1, expectedSlice1Time, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            int slice2Count = vectorIndex * slice2.GetDataRatio() + 1; // count is 1 referenced
            slice2Count += (slice2.GetDataRatio() / 2); // lets add on a fractional WFT cycle to make it interesting
            double expectedSlice2Time = vectorStartTime + vectorPeriod / 2;
            startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice2Time);
            periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice2.GetDataRatio();
            vectorOffset = slice2Count-1; // vector offset is 0 referenced
            slice2Expect.Set(slice2Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice2Expect.dataRatioIndex = (slice2Count-1) % slice2.GetDataRatio();
            setup->GetSegmentInfo(slice2, expectedSlice2Time, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);

            // Test GetSegmentInfo with a cycle count. I'm going to choose cycle counts to match the
            // reference time we used before, so the return values should be the same
            setup->GetSegmentInfo(slice1, slice1Count, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            setup->GetSegmentInfo(slice2, slice2Count, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);
        }
        {
            // Test GetSegmentPeriodInfo
            int64 slice1MinPer = 0, slice1MaxPer = 0;
            int64 slice1MinPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS01_DR2288Period) / slice1.GetDataRatio();
            int64 slice1MaxPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS02_DR2288Period) / slice1.GetDataRatio();
            CHECK_EQUAL(setup->GetSegmentPeriodInfo(slice1, slice1MinPer, slice1MaxPer), 0);
            CHECK_EQUAL(slice1MinPerExpect, slice1MinPer);
            CHECK_EQUAL(slice1MaxPerExpect, slice1MaxPer);

            int64 slice2MinPer = 0, slice2MaxPer = 0;
            int64 slice2MinPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS01_DR2288Period) / slice2.GetDataRatio();
            int64 slice2MaxPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS02_DR2288Period) / slice2.GetDataRatio();
            CHECK_EQUAL(setup->GetSegmentPeriodInfo(slice2, slice2MinPer, slice2MaxPer), 0);
            CHECK_EQUAL(slice2MinPerExpect, slice2MinPer);
            CHECK_EQUAL(slice2MaxPerExpect, slice2MaxPer);
        }

        {
            int targetStartCycle = 1, targetEndCycle = 7; // these are WFT cycles - i.e. data ratio 1
            // Test GetSegmentVectorMap
            double expectedStartTics = 0; // start at the beginning
            double expectedEndTime = VectorEndTimes[targetEndCycle-1]; // this should be the end of targetEndCycle
            int64 expectedEndTics = EV_CURTP->Stage3()->TimeToTicks(expectedEndTime) - 10; // the 10 is to get over float conversion errors
            EV_VSegVectorMap vectorMapS1, vectorMapS2;
            setup->GetSegmentVectorMap(slice1, expectedStartTics, expectedEndTics, vectorMapS1);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle * slice1.GetDataRatio(), slice1.GetDataRatio(), VectorEndTimes, PatternEndVectors, vectorMapS1));

            setup->GetSegmentVectorMap(slice2, expectedStartTics, expectedEndTics, vectorMapS2);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle * slice2.GetDataRatio(), slice2.GetDataRatio(), VectorEndTimes, PatternEndVectors, vectorMapS2));
        }


        // Now repeat the above tests with a burst instead of a single pattern
        // bursts and patterns are different classes in the burst gen
        DIGITAL.ExecutePattern("VBurst12"); // set the active burst
                                               //
                                               // The burst consists of 2 patterns with the same vectors/periods
        VectorEndTimes.clear();
        PatternEndVectors.clear();
        GetVectorEndTimesForPat_DR2288_1(VectorEndTimes, PatternEndVectors);
        GetVectorEndTimesForPat_DR2288_2(VectorEndTimes, PatternEndVectors);
        {
            //
            // Test GetLastCycleInfo which reports on the execution time of the whole burst. For dataRatio 2 the count
            // will be doubled and the length of the last vector period will be halved.
            EV_VSegData slice1Data, slice2Data;
            EV_VSegData slice1Expect(slice1), slice2Expect(slice2);
            int expectedCount = VectorEndTimes.size();
            double expectedTime = VectorEndTimes[expectedCount - 1]; // last entry of the array holds the pattern length
            int64 startTic = EV_CURTP->Stage3()->TimeToTicks(expectedTime);
            setup->GetLastCycleInfo(slice1, slice1Data);
            slice1Expect.Set(expectedCount * slice1.GetDataRatio(), 0, 0, 0, 0, startTic, 0);
            slice1Expect.SetDataStatus(EVP_BeyondEndOfData);
            CHECK_EQUAL(slice1Expect, slice1Data);

            slice2Expect.Set(expectedCount * slice2.GetDataRatio(), 0, 0, 0, 0, startTic, 0);
            setup->GetLastCycleInfo(slice2, slice2Data);
            slice2Expect.SetDataStatus(EVP_BeyondEndOfData);
            CHECK_EQUAL(slice2Expect, slice2Data);
        }
        {
            // Test GetSegmentLookup for a vector in the middle of the 2nd pattern with a time offset in the middle of cycle.
            // The vector in question is Cycle 100 (1 referenced) for a dataRatio 1 slice. The time will fall into the second
            // part of a dataRatio 2 slice. So the cycle is 100 for dataRatio1 and 200 for dataRatio2. The time offset for
            // dataRatio 1 falls at the start of Cycle 100, but for dataRatio 2 it falls in the middle of that cycle
            //
            int targetCycle = 110; // WFT cycle (i.e. data ratio 1) 1-referenced
            int vectorIndex = targetCycle - 1; // WFT Cycle (i.e. data ratio 1) 0-referenced
            EV_VSegData slice1Data, slice2Data;
            EV_VSegData slice1Expect(slice1), slice2Expect(slice2);
            double vectorStartTime = VectorEndTimes[vectorIndex-1];
            double vectorPeriod = VectorEndTimes[vectorIndex] - VectorEndTimes[vectorIndex-1];

            double expectedSlice1Time = VectorEndTimes[vectorIndex-1]; // start of cycle count 100
            int slice1Count = vectorIndex * slice1.GetDataRatio() + 1; // count is 1 referenced
            int64 startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice1Time);
            int64 periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice1.GetDataRatio();
            int vectorOffset = slice1Count - 1 - (pattern1Length * slice1.GetDataRatio());   // vector offset from start of the pattern
            slice1Expect.Set(slice1Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice1Expect.dataRatioIndex = (slice1Count-1) % slice1.GetDataRatio();
            setup->GetSegmentInfo(slice1, expectedSlice1Time, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            int slice2Count = vectorIndex * slice2.GetDataRatio() + 1; // count is 1 referenced
            slice2Count += (slice2.GetDataRatio() / 2); // lets add on a fractional WFT cycle to make it interesting
            double expectedSlice2Time = vectorStartTime + vectorPeriod / 2;
            startTic = EV_CURTP->Stage3()->TimeToTicks(expectedSlice2Time);
            periodTic = EV_CURTP->Stage3()->TimeToTicks(vectorPeriod) / slice2.GetDataRatio();
            vectorOffset = slice2Count - 1 - (pattern1Length *  slice2.GetDataRatio());
            slice2Expect.Set(slice2Count, patternId, vectorOffset, 1, 1, startTic, periodTic);
            slice2Expect.dataRatioIndex = (slice2Count-1) % slice2.GetDataRatio();
            setup->GetSegmentInfo(slice2, expectedSlice2Time, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);

            // Test GetSegmentInfo with a cycle count. I'm going to choose cycle counts to match the
            // reference time we used before, so the return values should be the same
            setup->GetSegmentInfo(slice1, slice1Count, slice1Data);
            CHECK_EQUAL(slice1Expect, slice1Data);

            setup->GetSegmentInfo(slice2, slice2Count, slice2Data);
            CHECK_EQUAL(slice2Expect, slice2Data);
        }
        {
            // Test GetSegmentPeriodInfo
            int64 slice1MinPer = 0, slice1MaxPer = 0;
            int64 slice1MinPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS01_DR2288Period) / slice1.GetDataRatio();
            int64 slice1MaxPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS02_DR2288Period) / slice1.GetDataRatio();
            CHECK_EQUAL(setup->GetSegmentPeriodInfo(slice1, slice1MinPer, slice1MaxPer), 0);
            CHECK_EQUAL(slice1MinPerExpect, slice1MinPer);
            CHECK_EQUAL(slice1MaxPerExpect, slice1MaxPer);

            int64 slice2MinPer = 0, slice2MaxPer = 0;
            int64 slice2MinPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS01_DR2288Period) / slice2.GetDataRatio();
            int64 slice2MaxPerExpect = EV_CURTP->Stage3()->TimeToTicks(TS02_DR2288Period) / slice2.GetDataRatio();
            CHECK_EQUAL(setup->GetSegmentPeriodInfo(slice2, slice2MinPer, slice2MaxPer), 0);
            CHECK_EQUAL(slice2MinPerExpect, slice2MinPer);
            CHECK_EQUAL(slice2MaxPerExpect, slice2MaxPer);
        }

        {
            // now try a more involved test where the start and end are in different patterns and they both land in
            // a non-zero data ratio count.
            int dataRatio = slice1.GetDataRatio();
            int targetStartCycle = 1, targetEndCycle = 7;
            int64 startTics = GetVectorStartTime (targetStartCycle, dataRatio, VectorEndTimes);
            int64 endTics = GetVectorStartTime (targetEndCycle, dataRatio, VectorEndTimes);
            EV_VSegVectorMap vectorMapS2;

            setup->GetSegmentVectorMap(slice1, startTics, endTics, vectorMapS2);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle, dataRatio, VectorEndTimes, PatternEndVectors, vectorMapS2));
        }
        {
            // now try a more involved test where the start and end are in different patterns and they both land in
            // a non-zero data ratio count.
            int dataRatio = slice2.GetDataRatio();
            int targetStartCycle = 2, targetEndCycle = 18;
            int64 startTics = GetVectorStartTime (targetStartCycle, dataRatio, VectorEndTimes);
            int64 endTics = GetVectorStartTime (targetEndCycle, dataRatio, VectorEndTimes);
            EV_VSegVectorMap vectorMapS2;

            setup->GetSegmentVectorMap(slice2, startTics, endTics, vectorMapS2);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle, dataRatio, VectorEndTimes, PatternEndVectors, vectorMapS2));
        }
        {
            // now try a more involved test where the start and end are in different patterns and they both land in
            // a non-zero data ratio count.
            int dataRatio = slice2.GetDataRatio();
            int targetStartCycle = 8, targetEndCycle = 184;
            int64 startTics = GetVectorStartTime (targetStartCycle, dataRatio, VectorEndTimes);
            int64 endTics = GetVectorStartTime (targetEndCycle, dataRatio, VectorEndTimes);
            EV_VSegVectorMap vectorMapS2;

            setup->GetSegmentVectorMap(slice2, startTics, endTics, vectorMapS2);
            CHECK (CheckVectorMap (targetStartCycle, targetEndCycle, dataRatio, VectorEndTimes, PatternEndVectors, vectorMapS2));
        }
    }
}

// TEST GettingVectorData ******************************************************
TEST(VectorData)
{
    UnitTestSetupObjects ut(Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    if (setup != NULL)
    {
        //
        // read the alias info from the file
        vector<string> patternData;
        readPatternVectors("Pat_DR1122_1.uno", patternData);
        //
        // set up slice array and pin list
        UTLDigitalSlice slice1(0, 1);
        UTLDigitalSlice slice2(0, 2);
        vector<UTLDigitalSlice> slices;
        slices.push_back (slice1);
        slices.push_back (slice2);
        PinML allPins = PinML("AllPins");
        EV_Pgid allPgid = UTL_GetPgidFromPinML(allPins);

        DIGITAL.ExecutePattern("Pat_DR1122_1"); // set the active burst
        vector<double> VectorEndTimes;
        set<int> PatternEndVectors;
        GetVectorEndTimesForPat_DR1122(VectorEndTimes, PatternEndVectors);
        //
        // Find the start and end times for the pattern data to fetch, it will be
        // the same for all slices
        int dataRatio = 1;
        int targetStartCycle = 8, targetEndCycle = 18;
        int64 startTics = GetVectorStartTime (targetStartCycle, dataRatio, VectorEndTimes);
        int64 endTics = GetVectorStartTime (targetEndCycle, dataRatio, VectorEndTimes);
        //
        // loop over slices
        for(UTLDigitalSlice const & slice : slices)
        {
            dataRatio = slice.GetDataRatio();
            EV_Pgid pgid = setup->GetPinsForSlice(slice, allPgid);
            VInt2dArray GCellIds(EVP_ID_Invalid);
            EVD_VectorData* vectorData = new EVD_VectorData(slice, GCellIds, setup); // inits members
            vectorData->GeneratePinList(pgid); // Copies pgid into list of pins
            vectorData->GetPatternData(startTics, endTics);   // load the vector map
            //
            // load the per-pin gcell info
            int num_full_pins = vectorData->GetNumFullPins();
            int* full_pins = vectorData->GetFullPinList();
            for (int pinIdx = 0; pinIdx < num_full_pins; pinIdx++)
                vectorData->LoadPinData(full_pins[pinIdx]); 
            //
            // vectorData is full of simulated pattern data now, check to see
            // that they are correct and match what is in the pattern.
//            cout << *vectorData << endl;
            int numCycles = vectorData->GetNumCycles();
            int startCycle = (targetStartCycle-1) * dataRatio + 1; // convert start to this data ratio
            for (int cycleIdx = 0; cycleIdx < numCycles; cycleIdx++)
            {
                int cycle = startCycle + cycleIdx;
                for (int pinIdx = 0; pinIdx < num_full_pins; pinIdx++)
                {
                    int pin = full_pins[pinIdx]; // I am counting on P000-P031 to have pgids 0-31.
                                                 // that's not necessarily true, though.
                    // get the alias from the vector data
                    int* gcell_data = vectorData->GetGCellIds()[pinIdx].GetArray ();
                    int gcellIdx = gcell_data[cycleIdx];
                    EVP_GCellID gcell(gcellIdx);
                    char alias = gcell.GetAlias(pin);

                    // get the expected alias from the parsed pattern info
                    int vectorOffset = (cycle - 1) / dataRatio;
                    int dataRatioCount = (cycle - 1) % dataRatio;
                    char expectAlias = getAliasForPat_DR1122 (vectorOffset, pin, dataRatioCount, patternData);
                    // some extra info for debugging any fails
                    if (expectAlias != alias)
                        cout << "pin=" << pin << " cycle=" << cycle << " vectorOffset=" << vectorOffset 
                             << " dataRatioCount=" << dataRatioCount << " expectedAlias=" << expectAlias 
                             << " actualAlias=" << alias << endl; 
                    CHECK_EQUAL (expectAlias, alias);
                }
            }
            delete vectorData;
        }
    }
}

//
// Ensure that segment lookup properly returns the correct values for pattern that use
// TC_ON and TC_OFF
TEST(TestCountInhibit)
{
    UnitTestSetupObjects so("PS_TCInhibitTest");
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("PS_TCInhibitTest");

    //
    // set up slice array and pin list
    vector<UTLDigitalSlice> sliceArray = setup->GetDigitalSliceArray();
    CHECK_EQUAL (2, sliceArray.size());
    UTLDigitalSlice slice1 = sliceArray[0];
    UTLDigitalSlice slice2 = sliceArray[1];
    EV_VSegData startData, stopData;
    EV_VSegVectorMap vectorMapS1, vectorMapS2;

    // 
    // Single pattern test
    DIGITAL.ExecutePattern("Pat_TCInhibitTest");    // set the active burst
    setup->GetSegmentInfo(slice1, 1, startData);    // find start time for the burst
    setup->GetSegmentInfo(slice1, 1000, stopData);  // find stop time for the burst
    setup->GetSegmentVectorMap(slice1, startData.GetStartTic(), stopData.GetEndTic(), vectorMapS1);

    int *vectorMapCycCount = vectorMapS1.GetCycleCountArray();
    int *vectorMapInhibitCount = vectorMapS1.GetInhibitedCountArray();
    // TC_OFF in vector 11 takes effect in cycle 23 (offset 22)
    // TC_ON in vector 16 takes effect in cycle 33 (offset 32)
    int cycCount = 0;
    int inhibitCount = 0;
    for (int index = 0; index < vectorMapS1.NumCycles; index++)
    {
        cycCount++;
        if (index >= 22 && index < 32)
            inhibitCount++;
        CHECK_EQUAL (cycCount, vectorMapCycCount[index]);
        CHECK_EQUAL (inhibitCount, vectorMapInhibitCount[index]);
    }
    
    //
    //
    // Pattern burst test, this burst executes the same pattern twice
    DIGITAL.ExecutePattern("VBurstInhibitTest"); // set the active burst
    setup->GetSegmentInfo(slice1, 1, startData);    // find start time for the burst
    setup->GetSegmentInfo(slice1, 1000, stopData);  // find stop time for the burst
    setup->GetSegmentVectorMap(slice1, startData.GetStartTic(), stopData.GetEndTic(), vectorMapS1);

    vectorMapCycCount = vectorMapS1.GetCycleCountArray();
    vectorMapInhibitCount = vectorMapS1.GetInhibitedCountArray();

    // TC_OFF in vector 11 takes effect in cycle 23 (offset 22)
    // TC_ON in vector 16 takes effect in cycle 33 (offset 32)
    // the same thing happens 100 cycles later in the second pattern
    cycCount = 0;
    inhibitCount = 0;
    for (int index = 0; index < vectorMapS1.NumCycles; index++)
    {
        if ((index >= 22 && index < 32) || (index >= 222 && index < 232))
            inhibitCount++;
        cycCount++;
        CHECK_EQUAL (cycCount, vectorMapCycCount[index]);
        CHECK_EQUAL (inhibitCount, vectorMapInhibitCount[index]);
    }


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

        PWTResolver::Instance()->Submit(Setup1);
        PWTResolver::Instance()->Submit(Setup2);
        PWTResolver::Instance()->Execute();

        SetUnitTestCheckAdvisory(true);

    return true;
}

bool PresetupPattern()
{
    CompilePatterns("PatSetupSupportDataRatioSUT.una", "D96", "-subr");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatSetupSupportDataRatioSUT.una", PresetupPattern, SetupForTests);
