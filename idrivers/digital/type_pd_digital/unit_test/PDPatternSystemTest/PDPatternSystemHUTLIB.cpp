////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      PDPatternSystemHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing PD pattern operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>

// Unison includes
#include <dev/UTLDigitalSupport.h>
#include <TIPattern.hxx>

#define  UNIT_TEST
#include "PD_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "EV_FlexFile.h"


class PD_PatternLV;

using namespace std;
using namespace LTXC;
using namespace PD_OPCODE;

#include <unit_test/LtxUtso.h>

utl_HWAttr &GetPDDigitalFilter();

namespace {

    int NoMicroPat_vectors = 11585;

    static bool DBDone(false);

    // setenv PD3x_HUT_MULTI_SLOT_TEST 1
    bool isMultiSlotTest() {
        static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
        return multiSlotTest;
    }
}

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName))
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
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

int getCycleCount(const PinML& pins){
    IMPORT_UT_CONTEXT();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_PD3x::SEG1::PD3::FCC_TSTCB;
    return reg.read(regAddr);
}

void validateCycleCount(const PinML& pins, int expectedCount)
{
    IMPORT_UT_CONTEXT();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_PD3x::SEG1::PD3::FCC_TSTCB;
    int32 val = reg.read(regAddr);
    CHECK_EQUAL(IsSim() ? 0 : expectedCount, val);
}

// The vectorData can contain spaces. This function skips over spaces to
// find the correct data.
int GetAliasCharIndex (string vectorData, int pinIndex, int cycle, int dataRatio)
{
    int dataIndex = pinIndex * dataRatio + (cycle-1) % dataRatio;
    for (int idx = 0, nonSpaceIndex = 0; idx < vectorData.size(); idx++) {
        if ( (dataIndex == nonSpaceIndex) && (vectorData[idx] != ' ') )
            return idx;
        nonSpaceIndex += (vectorData[idx] == ' ') ? 0 : 1;
    }
    return -1;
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


void EnableLookbackFails()
{
    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    PinML AllPins("AllPins");                               
    
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    int numPins = iPins.GetNumPins();
    for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
        for (int pindex = 0; pindex < numPins; pindex++) {
            const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
            int tchannel = pinRec.GetBoardChannel();
            const LTXC::Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            reg.setResource(rsrc);
            
            reg.write(LTXC::PHX_PD3x::SEG1::PD3::PSR_MODE_STB, 0x2);  // normal mode
            
            if ((tchannel % 2) == 0) {
                // make even channels drive - disable the loopback mode, mask stobe
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x47);  // even channel drive - disable lookback mode, mask strobe
            }
            else {
                // odd channels compare - enable loopback
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x64);  // odd channel compare - enable lookback mode
            }
        }
    }
}

const int MaxSites = 12;

class modData_t
{
public:
    const char *label;
    unsigned int numSiteValues;
    unsigned int vecOffset;
    unsigned int numInitCounts;
    unsigned int initCount[MaxSites];    // initial count for the repeat/loop
    unsigned int reqCount[MaxSites];     // new loop/repeat count
    unsigned int opCode[MaxSites];       // new op code (0 == unchanged)
    unsigned int operand[MaxSites];      // new expected operand
};



const unsigned int rpt1Offset = 8;  // Repeat
const unsigned int rpt2Offset = 48; // Repeat2

// in this table the initCount is the initial count for the repeat/loop
//                   reqCount is the new loop/repeat count
//                   opCode is the new op code (0 == unchanged)
//                   opernad is the new expected operand
// the initial values are used to compute the change in cycle count
struct modData_t vldRptMods[] = {
    //             label,  numSiteValues,  vecOffset,    initCount,      reqCount,          opCode,      operand
    // -----------------   --------------  ------------  ------------  -------------  ---------------  ------------
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,        { 10},            {10},         {CondRpt},       {10 - 2}     },  // RPT --> RPT
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,         {10},            {1},          {Inc},                {0}     },  // RPT --> RPT 1 (inc)
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,          {1},            {10},         {CondRpt},       {10 - 2}     },  // RPT 1 --> RPT
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,         {10},            {30},         {CondRpt},       {30 - 2}     },  // RPT --> RPT
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,         {30},       {1048577},    {CondIndirRpt},            {1}     },  // RPT --> RPT
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,    {1048577},       {2000000},    {CondIndirRpt},            {2}     },  // RPT --> RPTI  global index 0
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,    {2000000},       {1048576},         {CondRpt},    {1048576-2}     },  // RPT --> RPTI  global index 0
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,    {1048576},       {1048578},    {CondIndirRpt},            {3}     },  // RPT --> RPTI  global index 1
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,    {1048578},            {10},         {CondRpt},            {8},    },  // RPT --> RPT
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,         {10},       {1048578},    {CondIndirRpt},            {3}     },  // RPT --> RPTI
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,    {1048578},             {1},             {Inc},            {0}     },  // RPTI --> RPT 1 (inc)
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,          {1},       {1048578},    {CondIndirRpt},            {3}     },  // RPT 1 --> RPTI
    { "ModifyPat.Repeat",            1,   rpt1Offset,   1,    {1048578},            {10},         {CondRpt},            {8},    },  // RPT --> RPT

    { "ModifyPat.RepeatI",           1,   rpt2Offset,   1,    {1100000},       {1100001},    {CondIndirRpt},            {4}     },  // RPTI --> RPTI global index 1
    { "ModifyPat.RepeatI",           1,   rpt2Offset,   1,    {1100001},           {360},         {CondRpt},      {360 - 2}     },  // RPTI --> RPT
    { "ModifyPat.RepeatI",           1,   rpt2Offset,   1,        {360},       {1100004},    {CondIndirRpt},            {5}     },  // RPTI --> RPTI global index 2
    { "ModifyPat.RepeatI",           1,   rpt2Offset,   1,    {1100004},       {1100000},    {CondIndirRpt},            {0}     }   // RPTI --> RPTI op  0
};

const unsigned int numRepeatTests = sizeof(vldRptMods) / sizeof(modData_t) + 1;



const unsigned int loop1Offset = 24;
const unsigned int loop1End = 31;
const unsigned int cloop3Offset = 64;
const unsigned int cloop3End = 65;

struct modData_t vldLoopMods[] = {
    //             label, numSiteValues,    vecOffset,    initCount,      reqCount,          opCode,                              operand
    // -----------------  --------------    ------------  ------------  -------------  ---------------  ------------------------------------
    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {10},            {10},               {FrameLoopStart}, {((          10 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {10},            {10},               {CondLoopEnd},    {((          10 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {10},            {1},                {Inc}, {0}      },  // Loop st -> nop
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {10},            {1},                {Inc},    {0}      },  // Loop end -> nop

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {1},             {10},               {FrameLoopStart}, {((          10 - 2) &  0xFFFFF)}      }, // nop -> Loop st
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {1},             {10},               {CondLoopEnd},    {((          10 - 2) / (0xFFFFF + 1))} }, // nop -> Loop end

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {10},            {40},               {FrameLoopStart}, {((          40 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {10},            {40},               {CondLoopEnd},    {((          40 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {40},       {1048580},               {FrameLoopStart}, {((     1048580 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {40},       {1048580},               {CondLoopEnd},    {((     1048580 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {1048580},  {0x222222},              {FrameLoopStart}, {((0x222222 - 2) &  0xFFFFF)}      },  // Loop st
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {1048580},  {0x222222},              {CondLoopEnd},    {((0x222222 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {0x222222},            {1},          {Inc}, {0}  },     // Loop st -> nop
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {0x222222},            {1},          {Inc}, {0}  },     // Loop st -> nop

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {1},            {0x222222},          {FrameLoopStart}, {((0x222222 - 2) &  0xFFFFF)}      },  // Loop st
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {1},            {0x222222},          {CondLoopEnd},    {((0x222222 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {0x222222},            {10},         {FrameLoopStart}, {((          10 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {0x222222},            {10},         {CondLoopEnd},    {((          10 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.cloop",          1,  cloop3Offset,     1,     {20},      {20000000},               {FrameLoopStart},  {((    20000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.cloop",          1,  cloop3End,        1,     {20},      {20000000},               {CondLoopEnd},    {((    20000000 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.cloop",          1,  cloop3Offset,     1,     {20000000},      {1},                      {Inc}, {0}  },     // Loop st -> nop
    {   "ModifyPat.cloop",          1,  cloop3End,        1,     {20000000},      {1},                      {Inc}, {0}  },     // Loop st -> nop

    {   "ModifyPat.cloop",          1,  cloop3Offset,     1,     {1},      {20000000},                {FrameLoopStart},  {((    20000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.cloop",          1,  cloop3End,        1,     {1},      {20000000},                {CondLoopEnd},    {((    20000000 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.cloop",          1,  cloop3Offset,     1,     {20000000},            {20},         {FrameLoopStart}, {((          20 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.cloop",          1,  cloop3End,        1,     {20000000},            {20},         {CondLoopEnd},    {((          20 - 2) / (0xFFFFF + 1))} }  // Loop end
 };

const unsigned int numLoopTests = sizeof(vldLoopMods) / (sizeof(modData_t) * 2);

const unsigned int LoopCountPerLoop = 9;
const unsigned int CLoopCountPerLoop = 3;


modData_t *modDataPtr;
bool vldOpcodeError = false;
bool vldOperandError = false;
bool vldVecOffsetError = false;
bool vldFramingError = false;
bool packetRcvd = false;
unsigned int  patLoadAddr = 0;
int  modDataSubIndex = 0;


void vldCallback( unsigned int * vldStream, unsigned int len )
{
    // only interested in MODI packets at this time
    vldVecOffsetError = false;
    vldOpcodeError = false;
    vldOperandError = false;
    vldFramingError = false;
    int sitei = 0 + modDataSubIndex;
    modData_t *modDataPtr_ii = NULL;

    if ( ( *vldStream & 0xf0000000 ) == 0x90000000 ) {
        // get # of modifications
        int numMods = (*vldStream & 0x000003fff) + 1;
        for ( int ii = 0; ii < numMods; ++ii ) {
            unsigned int vecAddr = *(++vldStream);
            unsigned int mask = *(++vldStream);   // Write Enable LSB
            mask = *(++vldStream);                // Write Enable MSB
            unsigned int change = *(++vldStream); // OPC LSB
            change = *(++vldStream);              // OPC MSB
            unsigned int opcode = ((change & 0x1f00000) & mask) >> 20;
            unsigned int operand = (change & 0x0fffff) & mask;
            modDataPtr_ii = modDataPtr + ii;

            if ( modDataPtr_ii->vecOffset + patLoadAddr != vecAddr ) {
                std::cout << std::showbase << std::dec << "expected vecOffset ( " << (modDataPtr_ii->vecOffset + patLoadAddr) << " ) != vecAddr( " << vecAddr << " )" << endl;
                vldVecOffsetError = true;
            }
            if ( modDataPtr_ii->opCode[sitei] != opcode ) {
                std::cout << std::showbase << std::hex << "expected opCode ( " << modDataPtr_ii->opCode[sitei] << " ) != opcode ( " << opcode << " )" << endl;
                vldOpcodeError = true;
            }
            if ( modDataPtr_ii->operand[sitei] != operand ) {
                std::cout << std::showbase << std::hex << "expected operand ( " << modDataPtr_ii->operand[sitei] << " ) !=  operand ( " << operand << " )" << endl;
                vldOperandError = true;
            }
        }
        if ( (*(++vldStream) & 0xf0000000) != 0xe0000000 ) { // verify the end marker
            std::cout << "end marker error ( " << std::showbase << std::hex << *vldStream << " )" << endl;
            vldFramingError = true;
        }
        if ( modDataPtr_ii->numSiteValues > 1)
            modDataSubIndex++;
    }
    packetRcvd = true;
}

TEST(AdapterBoardSetup)
{
    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";
    int numOfPd3xBoards(0);
    BoardInfoStruct slotInfo;
    BoolS isSoltValid(false);
    IntS imaMod(SYS.GetIMAModuleNumber());
    int slot((imaMod == 0) ? 1 : 33);
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
        if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
            ++numOfPd3xBoards;
    }
    if (numOfPd3xBoards == 0) {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "No PD3x board in the tester" << endl;
        DBDone = false;
        CHECK(DBDone == true);
        cout << "End of TEST(AdapterBoardSetup)" << endl;
        return;
    }

    if (!isMultiSlotTest()) { // single PD3x slot used for the SQA testing
        AdapterObjectName = "PD3x_16Sites_AdapterBoard";
    } else { // multiple PD3x slots used for integration testing
        switch (numOfPd3xBoards) {
        case 1:
            AdapterObjectName = "PD3x_16Sites_AdapterBoard";
            break;
        case 2:
            AdapterObjectName = "PD3x_32Sites_AdapterBoard";
            break;
        case 3:
            AdapterObjectName = "PD3x_48Sites_AdapterBoard";
            break;
        case 4:
        default:
            AdapterObjectName = "PD3x_64Sites_AdapterBoard";
            break;
        }
    }
    
    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
       BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
       if (symb != NULL) {
           EV_CURTP -> SetActiveLoadboard(symb);
           std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
           DBDone = true;
       }
    }
    else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }

    CHECK(DBDone == true);
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}

//------------------------------------------------------------------------------
//  Tests
//------------------------------------------------------------------------------

// Must be first test - Test the default status values
TEST(PDPatternSystemHUTMisc)
{
    OpVar var("EnaPDPatternSystemHUTMisc");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || !DBDone) {
        cout << endl << "Skipping TEST(PDPatternSystemHUTMisc)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(PDPatternSystemHUTMisc)" << endl;

    // run on tester and simulator
    FloatS DefaultInvalidFloat = 8589934592.0; // default value 2**33 per syntax document
    IntS DefaultInvalidInt =  2147483630;
    FloatS DefaultTimeout = 600.0;
    FloatS tempFloat;
    IntS tempInt;
    static bool bFirstTime = true;

    cout << "    Testing Get/SetInvalidFloatValue()" << endl;

    if ( bFirstTime ) {
        tempFloat = DIGITAL.GetInvalidFloatValue();
        CHECK( tempFloat == DefaultInvalidFloat );
        if( tempFloat != DefaultInvalidFloat )
            cout << "    GetInvalidFloatValue() default should be: " << DefaultInvalidFloat << "  read back value was: " << tempFloat << endl;
    }

    bFirstTime = false;
    cout << "End of TEST(PDPatternSystemHUTMisc)" << endl << endl;
}

TEST(PDModifyRptAndLoopCounters)
{
    OpVar var("EnaPDModifyRptAndLoopCounters");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || !DBDone) {
        cout << endl << "Skipping TEST(PDModifyRptAndLoopCounters)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(PDModifyRptAndLoopCounters)" << endl;

    PD_PatternLV::testPortRegisterVldCallback( &vldCallback );
    modDataPtr = &vldRptMods[0];

    vldOpcodeError = false;
    vldOperandError = false;
    vldVecOffsetError = false;
    vldFramingError = false;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        
        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        DIGITAL.SetTimeout(30.0);  // set timeout
        DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                DIGITAL.SetCompareMode (ee_tpins, DIGITAL_CMP_MODE_PATTERN);
            }
        }
        else {
            DIGITAL.SetCompareMode ("OutPins1+OutPins2+BidPins", DIGITAL_CMP_MODE_PATTERN);
        }
        EnableLookbackFails();

        EnableLookbackFails();
        int expectedSequencerCount;
        unsigned int sequencerCount;

        UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* patlv = PD_PatternLV::GetPatternLV("ModifyPat", digSlice);
        CHECK(patlv != NULL);
        patLoadAddr =   (patlv->GetParallelPhysicalAddress()/56) * 8;

        cout << "----------------------------------------------" << endl;
        cout << " Running original patterns (expected to pass )" << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("DIGBurst1"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        Breakpoint("DIGBurst1Initial");

        int sitei = 0;
        unsigned int totalCycles = 1100238;
        unsigned int expectedCycleCount = totalCycles;
        UnsignedM cycles;

        double modifyRptSingeValueTotalTime = 0.0;
        double modifyLoopSingeValueTotalTime = 0.0;

        for ( int jj = 1; jj < numRepeatTests; ++jj ) {
            packetRcvd = false;

            cout << "----------------------------------------------" << endl;
            cout << "  Modifying RPT Counter from " << std::dec << modDataPtr->initCount[sitei] << " to " << modDataPtr->reqCount[sitei] << endl;
            cout << "----------------------------------------------" << endl;
            UnsignedM value = modDataPtr->reqCount[sitei];
            expectedCycleCount += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]);

            Breakpoint("DIGBurst1BeforeModRepeat");
            // convert vecOffset to instrVar pattern location
            unsigned int srcVecOffset  = modDataPtr->vecOffset;
            int tester_pat_offset = -1;
            int tester_pat_offset_end  = -1;
            patlv->GetGenericDestOffset(srcVecOffset, tester_pat_offset, tester_pat_offset_end);
            modDataPtr->vecOffset = tester_pat_offset;

            Cosmos::CpuTickTime startModifyRptSingleValues;
            DIGITAL.ModifyRepeatCounter(modDataPtr->label, value);
            Cosmos::CpuTickTime stopModifyRptSingleValues;
            double ModifyRptSingleValuesTime = stopModifyRptSingleValues.time(startModifyRptSingleValues);
            modifyRptSingeValueTotalTime += ModifyRptSingleValuesTime;

            // restore vecOffset for next site
            modDataPtr->vecOffset = srcVecOffset;

            std::cout.setf(std::ios::fixed, std::ios::floatfield);
            std::cout.precision(5);
            std::cout << "ModifyRepeatCounter[" <<jj << "] = " << ModifyRptSingleValuesTime << endl;

            int timeout = clock();
            while ( packetRcvd == false ) {
                if ( (clock() - timeout) > 30 ) {
                    cout << "No vld packet" << std::endl;
                    break;
                }
            }


            Breakpoint("DIGBurst1AfterModRepeat");

            // execute the pattern after the rpt has been modified
            resultsM = DIGITAL.TestPattern(StringS("DIGBurst1"), false, TM_FAIL);
            if (IsOnTester()) {
                CHECK(resultsM == TM_PASS);
                if ( resultsM != TM_PASS ) {
                    for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }
            }



            // check Read of per-site CYCLE_COUNTER
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(expectedCycleCount, cycles[*siteItr]);
            }


            CHECK(vldVecOffsetError == false);
            CHECK(vldVecOffsetError == false);
            CHECK(vldOpcodeError    == false);
            CHECK(vldOperandError   == false);
            CHECK(vldFramingError   == false);
            ++modDataPtr;
        }


        cout << "----------------------------------------------" << endl;
        cout << " Running original patterns (expected to pass )" << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("DIGBurst1"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }


        Breakpoint("DIGBurst1BeforeModLoopCounter");



        // now modify the loop counter values
        modDataPtr = &vldLoopMods[0];
        for ( int jj = 0; jj < numLoopTests; ++jj ) {
            packetRcvd = false;
            //-----------------------------------------------------------------------------------------------------------------
            cout << "----------------------------------------------" << endl;
            cout << "  Modifying Loop Counter from " << std::dec << modDataPtr->initCount[sitei] << " to " << modDataPtr->reqCount[sitei] << endl;
            cout << "----------------------------------------------" << endl;

            UnsignedM value = modDataPtr->reqCount[sitei];

            if (modDataPtr->vecOffset == loop1Offset) {
                // modifying $Loop counter value
                expectedCycleCount += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]) * LoopCountPerLoop;
            }
            else {
                expectedCycleCount += (modDataPtr->reqCount[0] - modDataPtr->initCount[0])*CLoopCountPerLoop;
            }


            // modify vecOffset to be in terms of the instrument var pattern
            unsigned int srcVecOffset  = modDataPtr->vecOffset;
            int tester_pat_offset = -1;
            int tester_pat_offset_end  = -1;
            patlv->GetGenericDestOffset(srcVecOffset, tester_pat_offset, tester_pat_offset_end);
            modDataPtr->vecOffset = tester_pat_offset;
            
            modData_t *modDataPtr2 = modDataPtr;
            modDataPtr2++;
            unsigned int srcVecOffset2  = modDataPtr2->vecOffset;
            patlv->GetGenericDestOffset(srcVecOffset2, tester_pat_offset, tester_pat_offset_end);
            modDataPtr2->vecOffset = tester_pat_offset;

            Cosmos::CpuTickTime startModifyLoopSingleValues;
            DIGITAL.ModifyLoopCounter(modDataPtr->label, value);
            Cosmos::CpuTickTime stopModifyLoopSingleValues;
            double ModifyLoopSingleValuesTime = stopModifyLoopSingleValues.time(startModifyLoopSingleValues);
            modifyLoopSingeValueTotalTime += ModifyLoopSingleValuesTime;

            // restore vecOffset values for next run
            modDataPtr->vecOffset = srcVecOffset;
            modDataPtr2->vecOffset = srcVecOffset2;

            Breakpoint("DIGBurst1AfterModLoopCounter");

            int timeout = clock();
            while ( packetRcvd == false ) {
                if ( (clock() - timeout) > 30 ) {
                    cout << "No vld packet" << std::endl;
                    break;
                }
            }

            // execute the pattern after modifying the loop counters
            resultsM = DIGITAL.TestPattern(StringS("DIGBurst1"), false, TM_FAIL);
            if (IsOnTester()) {
                CHECK(resultsM == TM_PASS);
                if ( resultsM != TM_PASS ) {
                    for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }
            }

            Breakpoint("AfterBurst");

            // check Read of per-site CYCLE_COUNTER
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(expectedCycleCount, cycles[*siteItr]);
            }


            CHECK(vldVecOffsetError == false);
            CHECK(vldVecOffsetError == false);
            CHECK(vldOpcodeError    == false);
            CHECK(vldOperandError   == false);
            CHECK(vldFramingError   == false);
            modDataPtr += 2;
        }


        std::cout.setf(std::ios::fixed, std::ios::floatfield);
        std::cout.precision(5);
        std::cout << endl;
        std::cout << "Total time ModifyRepeatCounter = " << modifyRptSingeValueTotalTime << endl;
        std::cout << "Total time ModifyLoopCounter = " << modifyLoopSingeValueTotalTime << endl <<endl;

        ev_RunTime.Zap();
        PD_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
    }
    cout << "End of TEST(PDModifyRptAndLoopCounters)" << endl << endl;
}

bool VerifyPattern(EVO_TIPattern* tipat, PD_PatternLV* patlv, UTLDigitalSlice digSlice)
{
    tipat->EnableFlexFileSharing();
    bool verifyStatus = patlv->VerifyPattern(digSlice);
    
    EVf_FlexFile* flexfile = tipat->GetSharedFlexFile();
    tipat->DisableFlexFileSharing();
    if (flexfile != NULL) {
        flexfile->CloseFile();
        delete flexfile;
    }
    return verifyStatus;
}

TEST(PDPatternVectorDataEdit)
{
    OpVar var("EnaPDPatternVectorDataEdit");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || !DBDone) {
        cout << endl << "Skipping TEST(PDPatternVectorDataEdit)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(PDPatternVectorDataEdit)" << endl;

    int domainId = 0;
    int dataRatio = 1; //only data ratio 1 for now

    map<char,char> flipAliasMap;
    flipAliasMap['0'] = '1';
    flipAliasMap['1'] = '0';
    flipAliasMap['L'] = 'H';
    flipAliasMap['H'] = 'L';
    
    map<char,char> AliasMap;
    AliasMap['0'] = 'L';
    AliasMap['1'] = 'H';
    AliasMap['L'] = '0';
    AliasMap['H'] = '1';

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1");
    
    EnableLookbackFails();
    
    PinML pins("DIG1Pins");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    string patternName("NoMicroInstrPat");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if ( !tipat_ptr )
        return;
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    CHECK(patternLV);
    if ( !patternLV )
        return;
    EV_HeaderId headerId = patternLV->GetDefaultHeaderId();
    EVO_SignalHeader *header = headerId.GetHeader ();
    CHECK(header);
    if ( !header )
        return;
    //
    // Get the pin list from the signal header. We need a list of pins in that order
    PinML patternPins = UTL_GetPinMLFromPgid(header->GetSignalPins());
    CHECK(patternPins.Valid());
    // patternPins defined as
//    __PinGroup InPins {
//        __Group = __Expression { __String = "D01+D02+D03+D04+D05+D06+D07+D08"; }
//    }
//    __PinGroup OutPins {
//        __Group = __Expression { __String = "C01+C02+C03+C04+C05+C06+C07+C08"; }
//    }
//    __PinGroup DIG1Pins {
//        __Group = __Expression { __String = "InPins+OutPins"; }
//    }
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    validateCycleCount(patternPins, NoMicroPat_vectors);
    int cycles = IsSim() ? NoMicroPat_vectors : getCycleCount(patternPins);

    if ( RunTime.BreakpointActive("AfterTestPattern") )
        RunTime.Breakpoint("AfterTestPattern", StringS("After TestPattern(ModifyPat)\n"));

    PinML logPins("D01+D02+D03+D04+D05+D06+D07+D08+C01+C02+C03+C04+C05+C06+C07+C08");
    //
    // Loop over pins, it would take too long to check every one, just do every
    // 7th one.
    for ( int logPinIndex = 0; logPinIndex < logPins.GetNumPins(); logPinIndex += 4 ) {

        // Loop over cycles, it would take too long to modify every one, so
        // just try every 7th one. failCycle is referenced to 1.
        // We are starting on the 2nd cycle because this pattern has some of the
        // compares masked in the first cycle.
        for ( int failCycle = 2; failCycle < cycles; failCycle += 5000 ) {
            string originalAliasData;
            // Get the vector data for this cycle
            int vectorOffset = (failCycle-1)/dataRatio;
            CHECK(patternLV->GetVectorAliases(vectorOffset, originalAliasData));
            string newAliasData = originalAliasData;
            // Flip vector data
            int aliasOffset = GetAliasCharIndex (originalAliasData, logPinIndex, failCycle, dataRatio);
            char aliasChar = originalAliasData[aliasOffset];
            //
            // only do the test for aliases in the map (0, 1, L, H)
            if (flipAliasMap.count(aliasChar) == 0) //is char is X or unkown
                if (aliasChar == 'X' && aliasOffset > 8){
                    aliasChar = AliasMap[originalAliasData[aliasOffset-9]];
                }
                else continue;
            //If compare is X then fliping the drive pin does not cause fail
            if (aliasOffset < 8){
                if (flipAliasMap.count(originalAliasData[aliasOffset+9]) == 0) //is char is X or unkown
                    continue;
            }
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
            cycleData = DIGITAL.CaptureFailCycles(logPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, cycles);
            if ( !IsSim() ) {
                //
                // There should be 1 failure
                CHECK_EQUAL(1, cycleData.CycleCount);
                if ( cycleData.CycleCount == 0 ) {
                    continue;
                }

                int cycle = -1, pin = -1;
                GetCaptureFailPin (cycleData, logPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
                CHECK_EQUAL(failCycle, cycle);
                if ( (aliasChar == 'H') || (aliasChar == 'L') ) {
                    CHECK_EQUAL (logPinIndex, pin);
                    if (logPinIndex != pin) {
                        // We got a fail, so call this function to give a little more info
                        cout << "Expected failure on cycle=" << failCycle << " Pin=" << logPins[logPinIndex].GetText() << endl;
                        DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                    }
                }
            }
            //
            // restore original vector data and check for pass
            CHECK(patternLV->SetVectorAliases(vectorOffset, originalAliasData));
            CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
            validateCycleCount(patternPins, NoMicroPat_vectors);
        }
    }

    cout << "End of TEST(PDPatternVectorDataEdit)" << endl << endl;
}

TEST (VerifyHWLoadFix)
{
    OpVar var("EnaVerifyHWLoadFix");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || !DBDone) {
        cout << endl << "Skipping TEST(VerifyHWLoadFix)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(VerifyHWLoadFix...ternManager::ModifyRepeatCounter, FP=7ffcf16832a0)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        
        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        DIGITAL.SetTimeout(30.0);  // set timeout
        DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                DIGITAL.SetCompareMode (ee_tpins, DIGITAL_CMP_MODE_PATTERN);
            }
        }
        else {
            DIGITAL.SetCompareMode ("OutPins1+OutPins2+BidPins", DIGITAL_CMP_MODE_PATTERN);
        }
        EnableLookbackFails();

        EnableLookbackFails();
        int expectedSequencerCount;
        unsigned int sequencerCount;

        UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* patlv = PD_PatternLV::GetPatternLV("NoMicroInstrPat", digSlice);
        CHECK(patlv != NULL);

        EVO_TIPattern *tipat = (EVO_TIPattern*) TR_FindSymbol ( "NoMicroInstrPat", EV_TI_PATTERN);
        CHECK(tipat != NULL);

        PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
        CHECK(generic_patlv != NULL);

        cout << "----------------------------------------------" << endl;
        cout << " Running original patterns (expected to pass )" << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("NoMicroInstrBurst"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        Breakpoint("DIGBurst1Initial");
        bool skip_verify_in_sim = true;
        bool verifyStatus = (IsSim() && skip_verify_in_sim) ? true : VerifyPattern(tipat, patlv, digSlice);
        CHECK(verifyStatus == true);

        int istatus = generic_patlv->DeleteVector(8191, 1);
        CHECK(istatus == 0);

        resultsM = DIGITAL.TestPattern(StringS("NoMicroInstrBurst"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }


        verifyStatus = (IsSim() && skip_verify_in_sim) ? true : VerifyPattern(tipat, patlv, digSlice);
        CHECK(verifyStatus == true);
        
        // put the original pattern back (revert the pattern object to the original upf file contents).
        const char* upfPath = tipat->GetOrigEpfPathName();
        CHECK(upfPath != NULL);
        const char* unoPath = tipat->GetEvoPathName();
        CHECK(unoPath != NULL);
        const char* fileName = tipat->GetFileName();
        CHECK(fileName != NULL);
        EV_Cpgid cpgid = tipat->GetCpgid();
        const char* pgname = cpgid.GetName();

        istatus = tipat->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
        CHECK(istatus == 0);

        // Run the pattern once before deleteing the vectors.
        resultsM = DIGITAL.TestPattern(StringS("NoMicroInstrBurst"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

    }
    cout << "End of TEST(PDModifyRptAndLoopCounters)" << endl << endl;
}

TEST (WFTRefChange)
{
    OpVar var("EnaWFTRefChange");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || !DBDone) {
        cout << endl << "Skipping TEST(WFTRefChange)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(WFTRefChange)" << endl;

    int domainId = 0;
    int dataRatio = 1;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        EnableLookbackFails();
        
        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        DIGITAL.SetTimeout(30.0);  // set timeout
        //DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);

        string patternName("NoMicroInstrPat");

        UTLDigitalSlice digSlice(0,1);

        EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
        CHECK(tipat_ptr);
        if ( !tipat_ptr )
            return;
        PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
        CHECK(patternLV);
        if ( !patternLV )
            return;

        PinML patternPins = tipat_ptr->GetPatternPins();
        //
        // Check for initial pass
        CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        Breakpoint("AfterWFTTest1");
        validateCycleCount(patternPins,NoMicroPat_vectors);
        //
        // Modify WFTRef (to one that fails)
        // need the change the default vector as well to completely get rid of the original WFTRef
        const char *defVec = patternLV->GetDefaultVectorString();
        CHECK_EQUAL (0, patternLV->SetDefaultVector (defVec, "T2", "__DFSEG____NoMicroInstrPat_PinList__sh"));
        for (int vectorOffset = 0; vectorOffset < 8; vectorOffset++)
        {
            string vectorData;
            CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
            CHECK_EQUAL(0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "T2"));
        }

        CHECK_EQUAL (TM_FAIL, DIGITAL.TestPattern(patternName.c_str(), true, TM_FAIL));
        Breakpoint("AfterWFTTest2");

        // Change the WFTRef back and verify pass
        CHECK_EQUAL (0, patternLV->SetDefaultVector (defVec, "T0", "__DFSEG____NoMicroInstrPat_PinList__sh"));
        for (int vectorOffset = 0; vectorOffset < 8; vectorOffset++)
        {
            string vectorData;
            CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
            CHECK_EQUAL (0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "T0", true));
        }
        CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        Breakpoint("AfterWFTTest3");

        validateCycleCount(patternPins,NoMicroPat_vectors);
    }
    cout << "End of TEST(WFTRefChange)" << endl << endl;
}

// ---------------------------------------------------------------------------
