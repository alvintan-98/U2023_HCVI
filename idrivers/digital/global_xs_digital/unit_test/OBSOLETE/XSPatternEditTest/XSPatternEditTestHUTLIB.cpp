//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      XSPatternEditTestHUTLIB.cpp
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include <unit_test/LtxUtso.h>
#include "rtts_stubs.h"
#include "TIPattern.hxx"

// xseries includes
#include "XS_PatternLV.h"
#include "XS_PatternWorkSpace.h"
#include "XS_TimesetLookup.h"

#define TEST_BURST                        1


// *****************************************************************************

static unsigned int hut_debug_code = 1;

namespace
{
const int32 Pat0CycleCount = 160;
}
// ---------------------------------------------------------------------------

static unsigned int htoi(const char *s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

//----------------------------------------------------------------------------
bool IsDebug()
{
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return (debug);
}

//----------------------------------------------------------------------------
bool IsLoopback()
{
    static bool loopback = !::getenv("MW_DEBUG_2DUT");
    return (loopback);
}

//----------------------------------------------------------------------------
bool IsOnTester()
{
    static bool onTester = evc_RunTime::ConnectedToTester();
    return (onTester);
}

//----------------------------------------------------------------------------
bool IsSim()
{
    return (!IsOnTester());
}

//----------------------------------------------------------------------------
bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return (eut);
}

//----------------------------------------------------------------------------
bool IsHUT()
{
    static bool hut(UTL::SYS.GetProgramFileName().Length() != 0);
    return (hut);
}

//----------------------------------------------------------------------------
void DisplayEvents(const char *msg)
{
    if (IsDebug())
    {
        std::cout << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // XS only
    }
}

//----------------------------------------------------------------------------
void Breakpoint(const char *BPName)
{
    if (RunTime.BreakpointActive(BPName))
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

bool IsBreakpointSet(const char *BPName, unsigned int hut_debug)
{
    bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName)))
        brk = TRUE;
    return (brk);
}

void Breakpoint(const char *BPName, unsigned int hut_debug)
{
    if (hut_debug_code & hut_debug)
        EV_BreakPoint(BPName);
    else
        Breakpoint(BPName);
}

int32 getTotalCycleCount(const PinML& pins)
{
    int32 reg_err_flag;
    int32 cycleCount = tr_read_int(0, TSTCA, ~0, &reg_err_flag);
    return (cycleCount);
}

// ***************************************************************************** *************************


//----------------------------------------------------------------------------
TEST(XSPatternEditTestInit)
{
    // This must be the first test

    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL)
    {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING
           << " - hut_debug_code = " << hut_debug_code << " (0x"
           << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
}

//
// The vectorData can contain spaces. This function skips over spaces to
// find the correct data.
int GetAliasCharIndex(string vectorData, int pinIndex, int cycle, int dataRatio)
{
    int dataIndex = pinIndex * dataRatio + (cycle - 1) % dataRatio;
    for (int idx = 0, nonSpaceIndex = 0; idx < vectorData.size(); idx++)
    {
        if ((dataIndex == nonSpaceIndex) && (vectorData[idx] != ' '))
            return (idx);
        nonSpaceIndex += (vectorData[idx] == ' ') ? 0 : 1;
    }
    return (-1);
}


// Get the cycle and first failing pin from the CycleData
static void GetCaptureFailPin(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode, int failIndex, int& cycle, int& pin)
{
    cycle = -1;
    pin = -1;
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][failIndex] : failIndex + 1;

        int sigCnt = 0;
        for (int pinIdx = 0; pinIdx < nPins; pinIdx++)
        {
            unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? failIndex : pinIdx;
            unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pinIdx : failIndex;
            unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
            unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
            if (CycleData.Data[*siteItr][word] & bit)
            {
                pin = pinIdx;
                return;
            }
        }
    }
}

//----------------------------------------------------------------------------
static void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int)*siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++)
        {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %d, Pins:", cycle);
            int sigCnt = 0;
            for (int pin = 0; pin < nPins; pin++)
            {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                if (CycleData.Data[*siteItr][word] & bit)
                {
                    StringS signalName = Pins[pin].GetName();
                    printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *)signalName);
                }
            }
            printf("\n");
        }
    }
}

//----------------------------------------------------------------------------
static void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int)*siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++)
        {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %-4d: ", cycle);
            for (int pin = 0; pin < nPins; pin++)
            {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                printf("%d", (CycleData.Data[*siteItr][word] & bit) ? 1 : 0);
            }
            printf("\n");
        }
    }
}


//
// Iterate over pins and vectors, inverting the pattern data.
// Run the pattern and check for a failure on the modified cycle/pin.
// TBD, add patterns for CPM only, DPM only and split CPM/DPM
TEST(XSPatternVectorDataEdit)
{
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    std::string testName("XSPatternVectorDataEdit");
    std::cout << "Executing " << testName << " ......" << std::endl;

    int domainId = 0;
    int dataRatio = 1; //only data ratio 1 for now

    map<char, char> flipAliasMap;
    flipAliasMap['0'] = '1';
    flipAliasMap['1'] = '0';
    flipAliasMap['L'] = 'H';
    flipAliasMap['H'] = 'L';

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects ut("DIGTest", "diag_levels", "DIGSetup");

    PinML pins("AllPins");
    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    PatternLV *patternLV = tipat_ptr ? tipat_ptr->GetGenericPatternLV(domainId) : NULL;
    CHECK_ABORT_FAIL(patternLV);
    EV_HeaderId headerId = patternLV->GetDefaultHeaderId();
    EVO_SignalHeader *header = headerId.GetHeader();
    CHECK_ABORT_FAIL(header);
    //
    // Get the pin list from the signal header. We need a list of pins in that order
    PinML patternPins = UTL_GetPinMLFromPgid(header->GetSignalPins());
    CHECK_ABORT_FAIL(patternPins.Valid());
    utl_IPinML patternIPins = UTL_GetInternalPinML(patternPins);
    patternIPins.DisableInvalidPins(); // filter null pins
    //
    // Check for initial pass
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int cycles = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount, cycles);
    RunTime.Breakpoint("AfterTestPattern", StringS("After TestPattern(Pat0)\n"));
    //
    // Loop over pins, it would take too long to check every one, just do every
    // 7th one.
    int numPins = patternPins.GetNumPins();
    for (int pinIndex = 0; pinIndex < numPins; pinIndex += 7)
    {
        // skip null pins
        if (patternIPins.GetFilteredPinRec(SITE_1, pinIndex).Valid() == false)
            continue;
        
        // Loop over cycles, it would take too long to modify every one, so
        // just try every 6th one.
        for (int cycleIdx = 0; cycleIdx < cycles; cycleIdx += 6)
        {   
            // mix it up a bit so it's not the same cycles on each pin
            int failCycle = ((cycleIdx + pinIndex) % cycles) + 1; // +1 because cycle counts are 1 based

            string originalAliasData;
            // Get the vector data for this cycle
            int vectorOffset = (failCycle - 1) / dataRatio;
            CHECK(patternLV->GetVectorAliases(vectorOffset, originalAliasData));
            string newAliasData = originalAliasData;
            // Flip vector data
            int aliasOffset = GetAliasCharIndex(originalAliasData, pinIndex, failCycle, dataRatio);
            char aliasChar = originalAliasData[aliasOffset];
            //
            // only do the test for aliases in the map (0, 1, L, H)
            if (flipAliasMap.count(aliasChar) == 0)
                continue;
            //
            // Change 0->1 1->0 L->H H->L, This should cause a failure on this cycle/pin
            char newAliasChar = flipAliasMap[aliasChar];
            newAliasData[aliasOffset] = newAliasChar;
            //
            // Set the changed alias data into the pattern
            CHECK(patternLV->SetVectorAliases(vectorOffset, newAliasData));

            string newAliasDataActual;
            patternLV->GetVectorAliases (vectorOffset, newAliasDataActual);
            CHECK(newAliasData == newAliasDataActual);

            if (RunTime.BreakpointActive("AfterEditPattern"))
                RunTime.Breakpoint("AfterEditPattern", StringS("After EditPattern(Pat0)\n"));
            //
            // Use capture fails to verify that the pin/cycle that we modified is now
            // failing. Before the pattern executes, this will do a PWT Resolve and reload the pattern
            DigitalPackedFailsStruct cycleData;
            cycleData = DIGITAL.CaptureFailCycles(patternPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, cycles);
            if (!IsSim())
            {
                EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol("Pat0", EV_TI_PATTERN);
                CHECK_ABORT_FAIL(tipat_ptr != NULL);

                if (RunTime.BreakpointActive("AfterEditPattern"))
                    RunTime.Breakpoint("AfterEditPattern", StringS("After EditPattern(Pat0)\n"));

                // There should be 1 failure
                CHECK_EQUAL(1, cycleData.CycleCount);
                if (cycleData.CycleCount == 0)
                    continue;

                // if the modified alias was 0 or 1, the failure will show up on the compare pin,
                // so just check that the right cycle failed. If the modified alias was L or H
                // check both the failing cycle and the pin.
                int cycle = -1, pin = -1;
                GetCaptureFailPin(cycleData, patternPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
                CHECK_EQUAL(failCycle, cycle);
                if ((aliasChar == 'H') || (aliasChar == 'L'))
                {
                    CHECK_EQUAL(pinIndex, pin);
                    if (pinIndex != pin)
                    {
                        // We got a fail, so call this function to give a little more info
                        cout << "Expected failure on cycle=" << failCycle << " Pin=" << patternPins[pinIndex].GetText() << endl;
                        DumpCaptureByPinNames(cycleData, patternPins, DIGITAL_PACK_BY_PINS);
                    }
                }
            }
            //
            // restore original vector data and check for pass
            CHECK(patternLV->SetVectorAliases(vectorOffset, originalAliasData));
            CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
            cycles = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
            CHECK_EQUAL(Pat0CycleCount, cycles);
        }
    }
}


//
// This test adds some RPT micro instructions to the vector and verifies that the cycle count
// changes appropriately.
// TBD, add patterns for CPM only, DPM only and split CPM/DPM
TEST(XSPatternMicroInstructionEdit)
{
    std::string testName("XSPatternMicroInstructionEdit");
    std::cout << "Executing " << testName << " ......" << std::endl;

    int domainId = 0;
    int dataRatio = 1;

    UnitTestSetupObjects ut("DIGTest__0", "MaskTiming", "diag_levels", "DIGSetup");
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr)
        return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount, originalCycleCount);
    //
    // Modify each of the vectors to Repeat 10
    int numVectors = originalCycleCount / dataRatio;
    for (int rptVector = 0; rptVector < numVectors; rptVector += 3)
    {
        CHECK_EQUAL(true, patternLV->SetMicroInstruction(rptVector, "RPT 10")); // repeat 10x, adding 9xdataRatio cycles
        int updatedCycleCount = originalCycleCount + (9 * dataRatio);
        CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        int cycles = IsSim() ? updatedCycleCount : getTotalCycleCount(patternPins);
        CHECK_EQUAL(updatedCycleCount, cycles);
        // Modify the pattern back to no RPT on this cycle
        CHECK_EQUAL(true, patternLV->SetMicroInstruction(rptVector, ""));
        CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        cycles = IsSim() ? originalCycleCount : getTotalCycleCount(patternPins);
        CHECK_EQUAL(originalCycleCount, cycles);
    }
}


TEST(XSPatternInsertDeleteVector)
{
    return;
    std::string testName("XSPatternInsertDeleteVector");
    std::cout << "Executing " << testName << " ......" << std::endl;

    int domainId = 0;
    int dataRatio = 1;

    UnitTestSetupObjects ut("DIGTest__0", "MaskTiming", "diag_levels", "DIGSetup");
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr)
        return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount, originalCycleCount);

    //
    // Insert a new (failing) vector
    int vectorOffset = 3, failPin = 13 /* P003, a compare */;
    int failCycle = vectorOffset * dataRatio + 1;
    int skipPinOffset = 4;
    string vectorData;
    CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
    int aliasOffset = GetAliasCharIndex(vectorData, failPin, failCycle, dataRatio); // find the right character to modify
    char aliasChar = vectorData[aliasOffset];
    CHECK_EQUAL('L', vectorData[aliasOffset]);                                      // should be an L
    vectorData[aliasOffset] = 'H';                                                   // modify it to make a failure
    CHECK_EQUAL(0, patternLV->InsertVector(vectorOffset));                          // insert a new vector
    CHECK(patternLV->SetVectorAliases(vectorOffset, vectorData));                    // set the failing alias info
    CHECK_EQUAL(0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "T0")); // set the waveform table

    CHECK_EQUAL(TM_FAIL, DIGITAL.TestPattern(patternName.c_str(), true, TM_FAIL));
    Breakpoint("AfterInsert");

    //
    // Run the capture fails driver to verify the expected failure
    DigitalPackedFailsStruct cycleData;
    cycleData = DIGITAL.CaptureFailCycles(patternPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, originalCycleCount + 1);
    // verify the extra cycles from the inserted vector
    int updatedCycleCount = IsSim() ? (Pat0CycleCount + dataRatio) : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount + dataRatio, updatedCycleCount);
    if (!IsSim())
    {
        //
        // There should be 1 failure
        CHECK_EQUAL(1, cycleData.CycleCount);

        int cycle = -1, pin = -1;
        GetCaptureFailPin(cycleData, patternPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
        CHECK_EQUAL(failCycle, cycle);
        if (aliasChar == 'H' || aliasChar == 'L')
        {
            CHECK_EQUAL(failPin - skipPinOffset, pin);
            if ((failPin - skipPinOffset) != pin)
            {
                // We got a fail, so call this function to give a little more info
                cout << "Expected failure on cycle=" << failCycle << " Pin=" << patternPins[failPin - skipPinOffset].GetText() << endl;
                DumpCaptureByPinNames(cycleData, patternPins, DIGITAL_PACK_BY_PINS);
            }
        }
    }
    //
    // Delete the inserted vector
    CHECK_EQUAL(0, patternLV->DeleteVector(vectorOffset));
    //
    // Verify passing execution
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterDelete");

    originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount, originalCycleCount);
}


//
// TBD - 
// Change to pure CPM
// Change to pure DPM
// Change different vectors within a CPM/DPM split.
// Change a vector that generates an entry in both CPM and DPM
TEST(WFTRefChange)
{
    return;
    int domainId = 0;
    int dataRatio = 1;

    UnitTestSetupObjects ut("DIGTest__0", "MaskTiming", "diag_levels", "DIGSetup");
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr)
        return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterWFTTest1");
    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount, originalCycleCount);
    //
    // Modify WFTRef (to one that fails)
    string vectorData;
    int vectorOffset = 0;
    CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
    CHECK_EQUAL(0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "T1"));

    CHECK_EQUAL(TM_FAIL, DIGITAL.TestPattern(patternName.c_str(), true, TM_FAIL));
    Breakpoint("AfterWFTTest2");

    // Change the WFTRef back and verify pass
    CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
    CHECK_EQUAL(0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "T0", true));

    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterWFTTest3");

    originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount, originalCycleCount);
}



// Some more complex uinstruction changes
TEST(XSAddLoop)
{
    std::string testName("XSAddLoop");
    std::cout << "Executing " << testName << " ......" << std::endl;

    int domainId = 0;
    int dataRatio = 1;

    UnitTestSetupObjects ut("DIGTest__0", "MaskTiming", "diag_levels", "DIGSetup");
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr)
        return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterTest1");


    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount, originalCycleCount);
    //
    // Add a label
    CHECK_EQUAL(0, patternLV->AddLabel(4, "LabelA"));
    // Add a jump
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(2, "JMP LabelA"));

    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterTest2");


    originalCycleCount = IsSim() ? (Pat0CycleCount - dataRatio) : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount - dataRatio, originalCycleCount);
    //
    // This should be the same as the last one, since we are skipping vector 3
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(10, "RPT 10"));

    // TODO: need further investigation
    // Remove the jump: works when running from optool, but not work when running from command line.
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(2, ""));

    //
    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterTest3");


    originalCycleCount = IsSim() ? (Pat0CycleCount + 9 * dataRatio) : getTotalCycleCount(patternPins);
    // fail if running from command line which is one cycle less than expected.
    // works fine if running from optool
    CHECK_EQUAL(Pat0CycleCount + 9 * dataRatio, originalCycleCount);

    //
    // Remove the RPT
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(10, ""));
    //
    // Remove the label
    CHECK_EQUAL(0, patternLV->RemoveLabel("LabelA"));
    //
    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterTest4");

    originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL(Pat0CycleCount, originalCycleCount);
}

// Additional testing TBD

// Pattern that is split between CPM/DPM
//   Edit to DataRatio > 1 pattern data

// PatternEdit test test plan.
//
// This is a test for incremental edits to the pattern on XSeries. There are two types of incremental
// edits on X-Series, those the require a full translation and those that require a partial translation.
// If a full translation is required, there's no need to check every possible type of translation, because
// that should be the same as a translation done during pattern compile. We merely need to make sure that
// the overall translate and load goes off correctly.
//
// The two types of changes that will trigger an incremental translation are vector data and wftid.
//
// Vector data changes are tested by inverting the vector data for single pin on a single vector.
// CaptureFailCycles is invoked and then the results are checked to make sure that the correct pin and cycle
// have failed. The actual pin is checked only if the modified vector data was a compare cycle, because if
// we inverted the drive data, then the failure will show up on a different pin. This test will be repeated on
// a variety of cycles and pins.
// Types of vector data edits to check:
// Edit on a pure CPM pattern
// Edit on a pure DPM pattern
// Edit on a CPM/DPM pattern
// Edit on a data ratio 2 pattern
// Edit on a CPM/DPM pattern on a vector that has entries in both CPM and DPM
//
// Waveform table changes are verified by switching from a waveform table that passes to one that fails.
// Again, CaptureFailCycles is invoked and the results are checked to ensure that failures occurred in the
// expected cycles.
// Types of WFTID edits to check are the same as the vector data edits.
//
// There are several tests in the HUT that came from the MP and GX versions of the test. Those should be adequate
// to test the full-translation mechanism.
