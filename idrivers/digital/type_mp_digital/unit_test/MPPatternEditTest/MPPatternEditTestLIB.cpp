////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      MPPatternEditTest.cpp
//
// Description:
//      Hardware unit test for testing MPT Pattern modifications
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"

//#include <CSCRM_ResMap.h>
#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "TIPattern.hxx"
#define TEST_BURST                                                      1
#define TEST_FAIL_LOG                                                   1
#define TEST_FLAGS                                                      1
#define TEST_DATALOG                                                    1
#define TEST_CONDLOOP                                                   1
#define TEST_KEEPALIVE                                                  1
#define TEST_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST                     1
#define TEST_WALKING_FAIL                                               1
#define TEST_NONCONTIGUOUSBURST_KEEPALIVE_NO_SHORT_SEGMENTS             1
#define TEST_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS           1

#define DUMP_DATALOG_STRUCTS            1

// *****************************************************************************

static unsigned int hut_debug_code = 1;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; PHXTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in PHXTestBurst
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in PHXTestFailLog
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in PHXTestFlags
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in PHXTestDataLog

namespace {
    const int32 Pat0CycleCount = 64;
    const int32 Pat1CycleCount = 12288;

    const int32 stopOnFailOverrun = 16;
}
// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
}

//----------------------------------------------------------------------------
bool IsLoopback() {
    static bool loopback = !::getenv("MW_DEBUG_2DUT");
    return loopback;
}

//----------------------------------------------------------------------------
bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------
bool IsSim() {
    return !IsOnTester();
}

//----------------------------------------------------------------------------
bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

//----------------------------------------------------------------------------
void DisplayEvents(const char *msg)
{
    if(IsDebug()) {
        std::cout << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // PHX only
    }
}

//----------------------------------------------------------------------------
void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
   bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

void Breakpoint(const char* BPName, unsigned int hut_debug)
{
   if (hut_debug_code & hut_debug)
      EV_BreakPoint(BPName);
   else
      Breakpoint(BPName);
}


// Get the cycle and first failing pin from the CycleData
static void GetCaptureFailPin (DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode, int failIndex, int &cycle, int &pin)
{
    cycle = -1;
    pin = -1;
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    SiteIter siteItr = ActiveSites.Begin();             // we are only looking at one site

    unsigned cycleCnt = CycleData.CycleCount[*siteItr];
    unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

    cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][failIndex] : failIndex + 1;

    int sigCnt = 0;
    for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
        unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? failIndex : pinIdx;
        unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pinIdx : failIndex;
        unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
        unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
        if (CycleData.Data[*siteItr][word] & bit) {
            pin = pinIdx;
        }
    }
}

//----------------------------------------------------------------------------
static void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %d, Pins:", cycle);
            int sigCnt = 0;
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                if (CycleData.Data[*siteItr][word] & bit) {
                    StringS signalName = Pins[pin].GetName();
                    printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                }
            }
            printf("\n");
        }
    }
}


int32 getTotalCycleCount(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());

    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCB;
    int32 val = reg.read(regAddr) * 8;

    return val;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------
TEST(PHXTestBurstInit)
{
    // This must be the second test

    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");

    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << endl;
    } // if (HUT_DEBUG_STRING != NULL)
}

//
// The vectorData can contain spaces. This function skips over spaces to
// find the correct data.
int GetAliasCharIndex (string vectorData, int pinIndex, int cycle, int dataRatio)
{
    int dataIndex = pinIndex * dataRatio + (cycle-1) % dataRatio;
    for (int idx = 0, nonSpaceIndex = 0; idx < vectorData.size(); idx++)
    {
        if (dataIndex == nonSpaceIndex)
            return idx;
        nonSpaceIndex += (vectorData[idx] == ' ') ? 0 : 1;
    }
    return -1;
}

//
// Test our ability to modify vector data on MP patterns.
// Most of this was cribbed from MPBurstTest.
// In this test I will loop over pins and cycles, and inverting the
// vector data. Then I will run the pattern and use the CaptureFails
// driver to verify that the pin/cycle that I modified is failing.
TEST(PatternVectorDataEdit)
{
    int domainId = 0;
    int dataRatio = 8; // MP is only data ratio 8

    map<char,char> flipAliasMap;
    flipAliasMap['0'] = '1';
    flipAliasMap['1'] = '0';
    flipAliasMap['L'] = 'H';
    flipAliasMap['H'] = 'L';


    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects t("TestGroup_Digital__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");

    PinML pins("AllPins");
    PinML logPins("AllPortData");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr) return;
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    CHECK(patternLV);
    if (!patternLV) return;
    EV_HeaderId headerId = patternLV->GetDefaultHeaderId(); 
    EVO_SignalHeader *header = headerId.GetHeader ();
    CHECK(header);
    if (!header) return;
    //
    // Get the pin list from the signal header. We need a list of pins in that order
    PinML patternPins = UTL_GetPinMLFromPgid(header->GetSignalPins());
    CHECK(patternPins.Valid());
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int cycles = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, cycles);
    //
    // Loop over pins, it would take too long to check every one, just do every
    // 7th one.
    for (int failPin = 0; failPin < patternPins.GetNumPins(); failPin += 7)
    {
        // Loop over cycles, it would take too long to modify every one, so
        // just try every 7th one. failCycle is referenced to 1.
        // We are starting on the 2nd cycle because this pattern has some of the
        // compares masked in the first cycle.
        for (int failCycle = 2; failCycle < cycles; failCycle += 7)
        {
            string originalAliasData;
            // Get the vector data for this cycle
            int vectorOffset = (failCycle-1)/dataRatio;
            CHECK(patternLV->GetVectorAliases(vectorOffset, originalAliasData));
            string newAliasData = originalAliasData;
            // Flip vector data
            int aliasOffset = GetAliasCharIndex (originalAliasData, failPin, failCycle, dataRatio);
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

            //
            // Use capture fails to verify that the pin/cycle that we modified is now
            // failing. Before the pattern executes, this will do a PWT Resolve and reload the pattern.
            DigitalPackedFailsStruct cycleData;
            cycleData = DIGITAL.CaptureFailCycles(patternPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, cycles);
            if (!IsSim())
            {
                //
                // There should be 1 failure
                CHECK_EQUAL(1, cycleData.CycleCount); 
                if (cycleData.CycleCount == 0)
                    continue;

                int cycle = -1, pin = -1;
                GetCaptureFailPin (cycleData, patternPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
                CHECK_EQUAL(failCycle, cycle);
                if (aliasChar == 'H' || aliasChar == 'L')
                {
                    CHECK_EQUAL (failPin, pin);
                    if (failPin != pin)
                    {
                        // We got a fail, so call this function to give a little more info
                        cout << "Expected failure on cycle=" << failCycle << " Pin=" << patternPins[failPin].GetText() << endl;
                        DumpCaptureByPinNames(cycleData, patternPins, DIGITAL_PACK_BY_PINS);
                    }
                }
            }
            //
            // restore original vector data and check for pass
            CHECK(patternLV->SetVectorAliases(vectorOffset, originalAliasData));
            CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        }
    }
}

//
// This test adds some RPT micro instructions to the vector and verifies that the cycle count
// changes appropriately
TEST(PatternMicroInstructionEdit)
{
    int domainId = 0;
    int dataRatio = 8; // MP is only data ratio 8

    UnitTestSetupObjects t("DigSetup");
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr) return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
    //
    // Modify each of the vectors to Repeat 10
    int numVectors = originalCycleCount / dataRatio;
    for (int rptVector = 0; rptVector < numVectors; rptVector+=3)
    {
        CHECK_EQUAL (true, patternLV->SetMicroInstruction(rptVector, "RPT 10")); // repeat 10x, adding 9xdataRatio cycles
        int updatedCycleCount = originalCycleCount + (9 * dataRatio);
        CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        int cycles = IsSim() ? updatedCycleCount : getTotalCycleCount(patternPins);
        CHECK_EQUAL (updatedCycleCount, cycles);
        CHECK_EQUAL (true, patternLV->SetMicroInstruction(rptVector, ""));
        CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        cycles = IsSim() ? originalCycleCount : getTotalCycleCount(patternPins);
        CHECK_EQUAL (originalCycleCount, cycles);
    }
}

// PAR MPT - This functionality is currently broken at the generic level. Commenting out the test
// until Gary fixes it.
//
// TEST (PatternInsertDeleteVector)
// {
//     int domainId = 0;
//     int dataRatio = 8; // MP is only data ratio 8

//     UnitTestSetupObjects t("DigSetup");
//     string patternName("Pat0");
//     EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
//     CHECK(tipat_ptr);
//     if (!tipat_ptr) return;
//     PinML patternPins = tipat_ptr->GetPatternPins();
//     PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
//     //
//     // Check for initial pass
//     CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
//     int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
//     CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
    
//     //
//     // Insert a new (failing) vector
//     int vectorOffset = 3, failPin = 10, failCycle = 25;
//     string vectorData;
//     CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
//     int aliasOffset = GetAliasCharIndex (vectorData, failPin, failCycle, dataRatio); // find the right character to modify
//     CHECK_EQUAL ('L', vectorData[aliasOffset]);                                      // should be an L
//     vectorData[aliasOffset] = 'H';                                                   // modify it to make a failure
//     CHECK_EQUAL(0, patternLV->InsertVector (vectorOffset));                          // insert a new vector 
//     CHECK(patternLV->SetVectorAliases(vectorOffset, vectorData));                    // set the failing alias info
//     CHECK_EQUAL(0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "WFT0")); // set the waveform table
//     //
//     // Run the capture fails driver to verify the expected failure
//     DigitalPackedFailsStruct cycleData;
//     cycleData = DIGITAL.CaptureFailCycles(patternPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, originalCycleCount);
//     // verify the extra cycles from the inserted vector
//     int updatedCycleCount = IsSim() ? (Pat0CycleCount+8) : getTotalCycleCount(patternPins);
//     CHECK_EQUAL (Pat0CycleCount+8, updatedCycleCount);
//     if (!IsSim())
//     {
//         //
//         // There should be 1 failure
//         CHECK_EQUAL(1, cycleData.CycleCount);

//         int cycle = -1, pin = -1;
//         GetCaptureFailPin(cycleData, patternPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
//         CHECK_EQUAL(failCycle, cycle);
// //        if (aliasChar == 'H' || aliasChar == 'L')
//         {
//             CHECK_EQUAL(failPin, pin);
//             if (failPin != pin)
//             {
//                 // We got a fail, so call this function to give a little more info
//                 cout << "Expected failure on cycle=" << failCycle << " Pin=" << patternPins[failPin].GetText() << endl;
//                 DumpCaptureByPinNames(cycleData, patternPins, DIGITAL_PACK_BY_PINS);
//             }
//         }
//     }
//     //
//     // Delete the inserted vector
//     CHECK_EQUAL (0, patternLV->DeleteVector(vectorOffset));
//     //
//     // Verify passing execution
//     //
//     // Check for initial pass
//     CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
//     originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
//     CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
// }

//
// This test has dubious value on MPT. You can't really have more than one waveform table, so 
// the value of switching them is limited. My original plan for this test was to switch every
// WFTRef in the pattern to one that fails and verify the failure. However, the default vector
// is still using the original WFTRef and that causes the waveform compiler to fail. I cannot
// modify the default vector currently because the API to do that is not working. I can resume
// this effort when Gary fixes it.
//
//TEST (WFTRefChange)
//{
//    int domainId = 0;
//    int dataRatio = 8; // MP is only data ratio 8
//
//    UnitTestSetupObjects t("DigSetup");
//    string patternName("Pat0");
//    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
//    CHECK(tipat_ptr);
//    if (!tipat_ptr) return;
//    PinML patternPins = tipat_ptr->GetPatternPins();
//    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
//    //
//    // Check for initial pass
//    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
//    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
//    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
//    //
//    // Modify WFTRef (to one that fails)
//    // need the change the default vector as well to completely get rid of the original WFTRef
//    const char *defVec = patternLV->GetDefaultVectorString();
//    CHECK_EQUAL (0, patternLV->SetDefaultVector (defVec, "WFT1", "__DFSEG____Pat0_PinList__sh"));
//    for (int vectorOffset = 0; vectorOffset < 8; vectorOffset++)
//    {
//        string vectorData;
//        CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
//        CHECK_EQUAL(0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "WFT1"));
//    }
//
//    CHECK_EQUAL (TM_FAIL, DIGITAL.TestPattern(patternName.c_str(), true, TM_FAIL));
//
//    // Change the WFTRef back and verify pass
//    CHECK_EQUAL (0, patternLV->SetDefaultVector (defVec, "WFT1", "__DFSEG____Pat0_PinList__sh"));
//    for (int vectorOffset = 0; vectorOffset < 8; vectorOffset++)
//    {
//        string vectorData;
//        CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
//        CHECK_EQUAL (0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "WFT0"));
//    }
//    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
//
//    originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
//    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
//}


// Some more complex uinstruction changes
TEST (AddLoop)
{
    int domainId = 0;
    int dataRatio = 8; // MP is only data ratio 8

    UnitTestSetupObjects t("DigSetup");
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr) return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);

    //
    // Add a label
    CHECK_EQUAL(0, patternLV->AddLabel(4, "LabelA"));
    // Add a jump
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(2, "JMP LabelA"));
    
    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    originalCycleCount = IsSim() ? Pat0CycleCount-8 : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount-8, originalCycleCount);
    //
    // This should be the same as the last one, since we are skipping vector 3
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(3, "RPT 10"));
    //
    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    originalCycleCount = IsSim() ? Pat0CycleCount-8 : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount-8, originalCycleCount);
    //
    // Remove the jump
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(2, ""));
    //
    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    originalCycleCount = IsSim() ? Pat0CycleCount+72 : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount+72, originalCycleCount);
    //
    // Remove the RPT
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(3, ""));
    //
    // Remove the label
    CHECK_EQUAL(0, patternLV->RemoveLabel("LabelA"));
    //
    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
}



// make an edit on a pattern with more than one block. This is to test a bug in the
// pattern loader that was causing a CRC error during load after the edit SPR158654.
TEST(PatternVectorDataEdit2Blocks)
{
    if (IsSim()) return;

    int domainId = 0;
    int dataRatio = 8; // MP is only data ratio 8

    map<char,char> flipAliasMap;
    flipAliasMap['0'] = '1';
    flipAliasMap['1'] = '0';
    flipAliasMap['L'] = 'H';
    flipAliasMap['H'] = 'L';


    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects t("TestGroup_Digital__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");

    PinML pins("AllPins");
    PinML logPins("AllPortData");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    string patternName("Pat1_2Blocks");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr) return;
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    CHECK(patternLV);
    if (!patternLV) return;
    EV_HeaderId headerId = patternLV->GetDefaultHeaderId(); 
    EVO_SignalHeader *header = headerId.GetHeader ();
    CHECK(header);
    if (!header) return;
    //
    // Get the pin list from the signal header. We need a list of pins in that order
    PinML patternPins = UTL_GetPinMLFromPgid(header->GetSignalPins());
    CHECK(patternPins.Valid());
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int cycles = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat1CycleCount, cycles);

    string originalAliasData;
    // Get the vector data for this cycle
    int failPin = 0;
    int failCycle =2;
    int vectorOffset = (failCycle-1)/dataRatio;
    CHECK(patternLV->GetVectorAliases(vectorOffset, originalAliasData));
    string newAliasData = originalAliasData;
    // Flip vector data
    int aliasOffset = GetAliasCharIndex (originalAliasData, failPin, failCycle, dataRatio);
    char aliasChar = originalAliasData[aliasOffset];

    //
    // Change 0->1 1->0 L->H H->L, This should cause a failure on this cycle/pin
    char newAliasChar = flipAliasMap[aliasChar];
    newAliasData[aliasOffset] = newAliasChar;
    //
    // Set the changed alias data into the pattern
    CHECK(patternLV->SetVectorAliases(vectorOffset, newAliasData));
    
    //
    // Use capture fails to verify that the pin/cycle that we modified is now
    // failing. Before the pattern executes, this will do a PWT Resolve and reload the pattern.
    DigitalPackedFailsStruct cycleData;
    cycleData = DIGITAL.CaptureFailCycles(patternPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, cycles);
    if (!IsSim())
	{
	    //
	    // There should be 1 failure
	    CHECK_EQUAL(1, cycleData.CycleCount); 
	    if (cycleData.CycleCount > 0) {
	    
	    int cycle = -1, pin = -1;
	    GetCaptureFailPin (cycleData, patternPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
	    CHECK_EQUAL(failCycle, cycle);
	    if (aliasChar == 'H' || aliasChar == 'L')
                {
                    CHECK_EQUAL (failPin, pin);
                    if (failPin != pin)
			{
			    // We got a fail, so call this function to give a little more info
			    cout << "Expected failure on cycle=" << failCycle << " Pin=" << patternPins[failPin].GetText() << endl;
			    DumpCaptureByPinNames(cycleData, patternPins, DIGITAL_PACK_BY_PINS);
			}
                }
	    }
	}
    //
    // restore original vector data and check for pass
    CHECK(patternLV->SetVectorAliases(vectorOffset, originalAliasData));
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
}







