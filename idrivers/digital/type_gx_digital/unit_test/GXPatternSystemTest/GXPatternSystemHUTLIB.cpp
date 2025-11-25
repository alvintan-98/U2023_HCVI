////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXPatternSystemHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing GX pattern operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>

// Unison includes
#include <dev/UTLDigitalSupport.h>
#include <TIPattern.hxx>

#define  UNIT_TEST
#include "GX_PatternLV.h"

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"



class GX_PatternLV;

using namespace std;
using namespace LTXC;
using namespace GX_OPCODE;

#include <unit_test/LtxUtso.h>

namespace {
    bool systemFail = false;

    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2)
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;

        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }
        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID)
            FI2 = 25 mA;
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        DLOG.DebugText(forceCurrentInfo.str().c_str());

        // Set all pins to VTT mode (0V)
        DIGITAL.SetInstrumentMode(FromPins + ToPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (FromPins + ToPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 16);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 50e-3);

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(2.5*FI1); // 2.5*1 mA = 2.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, -11001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(2.5*FI2); // 2.5*25 mA=62.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, -12001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, -13001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        // Disconnect the DIGITAL
        DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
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


TMResultM CheckCaptureData (StringS &cap_ref, UnsignedM &expected_word_count, UnsignedM1D &expected_data, StringS dlog_message)
{
    TMResultM capture_result = TM_PASS;

    BoolM expected_time_out (false);
    BoolM actual_time_out = DIGITAL.WaitForCapture(cap_ref);
    StringS DlogComment = "Testing timeout for: ";
    DlogComment += dlog_message;
    IntS MinorId (100);
    TMResultM local_result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
    DLOG.AccumulateResults (capture_result, local_result);

    UnsignedM actual_word_count;
    DIGITAL.ReadCaptureWordCount(cap_ref, actual_word_count, expected_word_count);
    DlogComment = "Testing word count for: ";
    DlogComment += dlog_message;
    MinorId = 101;
    local_result = DLOG.Value (actual_word_count, expected_word_count, expected_word_count, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
    DLOG.AccumulateResults (capture_result, local_result);

    Sites saved_sites = ActiveSites;
    Sites active_sites = ActiveSites;
    for (SiteIter s1 = saved_sites.Begin(); !s1.End(); ++s1)
        if (actual_time_out[*s1] == true)
            active_sites = active_sites - *s1;

    if (active_sites != NO_SITES) {
        RunTime.SetActiveSites(active_sites);
        unsigned int num_words = expected_word_count[*(ActiveSites.Begin())];
        UnsignedM1D actual_data(num_words);
        DIGITAL.ReadCapture(cap_ref, actual_data, expected_data);
        DlogComment = "Testing capture data for: ";
        DlogComment += dlog_message;
        MinorId = 102;
        for (int kk=0; kk<expected_data.GetSize(); ++kk) {
            local_result = DLOG.Value (actual_data[kk], expected_data[kk], expected_data[kk], UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
            DLOG.AccumulateResults (capture_result, local_result);
        }
        if (saved_sites.GetNumSites() > 0 )
            RunTime.SetActiveSites(saved_sites);
    }
    return capture_result;
}


//------------------------------------------------------------------------------
//  Tests
//------------------------------------------------------------------------------

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    OpVar var("EnaSystemCheck");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false)) {
        cout << endl << "Skipping TEST(GXSystemCheckTest)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXSystemCheckTest)" << endl;

    FloatM LoLimit(1), HiLimit(6);
    FloatS FI1(1 mA), FI2(25 mA);
    TMResultM CheckEven = CheckConnectionResistance ("AllEvenPins", "AllOddPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckEven == TM_PASS);
    TMResultM CheckOdd = CheckConnectionResistance ("AllOddPins", "AllEvenPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckOdd == TM_PASS);
    if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed

    cout << "End of TEST(GXSystemCheckTest)" << endl;
}

// *****************************************************************************

// Must be first test - Test the default status values
TEST(GXPatternSystemHUTMisc)
{
    OpVar var("EnaGXPatternSystemHUTMisc");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXPatternSystemHUTMisc)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXPatternSystemHUTMisc)" << endl;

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
    cout << "End of TEST(GXPatternSystemHUTMisc)" << endl << endl;
}

TEST(GXModifyRptAndLoopCounters)
{
    OpVar var("EnaGXModifyRptAndLoopCounters");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXModifyRptAndLoopCounters)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXModifyRptAndLoopCounters)" << endl;

    GX_PatternLV::testPortRegisterVldCallback( &vldCallback );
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

        int expectedSequencerCount;
        unsigned int sequencerCount;

        UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* patlv = GX_PatternLV::GetPatternLV("ModifyPat", digSlice);
        CHECK(patlv != NULL);
        patLoadAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;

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

            Cosmos::CpuTickTime startModifyRptSingleValues;
            DIGITAL.ModifyRepeatCounter(modDataPtr->label, value);
            Cosmos::CpuTickTime stopModifyRptSingleValues;
            double ModifyRptSingleValuesTime = stopModifyRptSingleValues.time(startModifyRptSingleValues);
            modifyRptSingeValueTotalTime += ModifyRptSingleValuesTime;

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
            if (modDataPtr->vecOffset == loop1Offset)
                // modifying $Loop counter value
                expectedCycleCount += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]) * LoopCountPerLoop;
            else
                expectedCycleCount += (modDataPtr->reqCount[0] - modDataPtr->initCount[0])*CLoopCountPerLoop;


            Cosmos::CpuTickTime startModifyLoopSingleValues;
            DIGITAL.ModifyLoopCounter(modDataPtr->label, value);
            Cosmos::CpuTickTime stopModifyLoopSingleValues;
            double ModifyLoopSingleValuesTime = stopModifyLoopSingleValues.time(startModifyLoopSingleValues);
            modifyLoopSingeValueTotalTime += ModifyLoopSingleValuesTime;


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
        GX_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
    }
    cout << "End of TEST(GXModifyRptAndLoopCounters)" << endl << endl;
}

TEST(ModifyRptOnDSPSendVector)
{
    OpVar var("EnaModifyRptOnDSPSendVector");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(ModifyRptOnDSPSendVector)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(ModifyRptOnDSPSendVector)" << endl;

    // This test will validate that ModifyRepeatCounter works on a DSP Send
    // vector. The test will run a pattern containing DSP Send. The DSP
    // Send data will be tested against functional strobes in the pattern.

    UnitTestSetupObjects setup_objects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "SetupVLSI");
    CHECK(setup_objects.Valid());
    PatternSetup patSetup("SetupVLSI");
    CHECK(patSetup.Valid());

    DIGITAL.SetTimeout(1);
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    int num_words = 24;
    UnsignedM1D dsp_send_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        int data_value = 1;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii) {
            dsp_send_data[site_no][ii] = data_value;
            if ((ii < 1) || (ii >= 4))            // this will repeat the code of '2' four times; this matches the original pattern
                data_value++;
        }
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_send_pins("SendPins");
    StringS1D Sendname(1);
    StringS send_ref ("SendRef1");

    DIGITAL.ClearAllSends();
    DIGITAL.DefineParallelSend(dsp_send_pins, send_ref, num_words);

    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    StringS ActiveBurst = "BurstModifyRptOnDSPSendVector";

    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    StringS DlogComment = ActiveBurst + " RPT 4";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);


    // modify the repeat count from 4 to 1
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_send_repeat", 1);

    // Prepare the dsp-send-data for a modified pattern
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        int data_value = 1;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii) {
            dsp_send_data[site_no][ii] = data_value;
            data_value++;
        }
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst + " RPT 10";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);



    // Modify the pattern RPT value from 1 (compiled) to 10
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_send_repeat", 10);

    // Prepare the dsp-send-data for a modified pattern
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        int data_value = 1;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii) {
            dsp_send_data[site_no][ii] = data_value;
            if ((ii < 1) || (ii >= 10))            // this will repeat the code of '2' ten times; this matches the modified repeat value
                data_value++;
        }
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst + " RPT 10";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 10 (modified) back to 4. This is done so that the next execution of this unit-test has the restored value
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_send_repeat", 4);

    DIGITAL.ClearAllSends();

    cout << "End of TEST(ModifyRptOnDSPSendVector)" << endl << endl;
}


TEST(ModifyLoopOnDSPSendVector)
{
    OpVar var("EnaModifyLoopOnDSPSendVector");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(ModifyLoopOnDSPSendVector)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(ModifyLoopOnDSPSendVector)" << endl;

    // This test will validate that ModifyRepeatCounter works on a DSP Send
    // vector. The test will run a pattern containing DSP Send. The DSP
    // Send data will be tested against functional strobes in the pattern.

    UnitTestSetupObjects setup_objects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "SetupVLSI");
    CHECK(setup_objects.Valid());

    DIGITAL.SetTimeout(1);
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);

    int num_words = 150;
    UnsignedM1D dsp_send_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        int data_value = 1;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii) {
            dsp_send_data[site_no][ii] = data_value;
            data_value++;
            if (data_value == 16)
                data_value = 1;
        }
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_send_pins("SendPins");
    StringS send_ref ("SendRef1");

    DIGITAL.DefineParallelSend(dsp_send_pins, send_ref, num_words);
    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    StringS ActiveBurst = "BurstModifyLoopOnDSPSendVector";

    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    StringS DlogComment = ActiveBurst + " LOOP 4";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);


    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern Loop value from 4 (compiled) to 10
    DIGITAL.ModifyLoopCounter("ModifyRptLoopDSPPat.dsp_send_loop", 10);

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst + " LOOP 10";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern LOOP value from 10 (modified) back to 4. This is done so that the next execution of this unit-test has the restored value
    DIGITAL.ModifyLoopCounter("ModifyRptLoopDSPPat.dsp_send_loop", 4);

    DIGITAL.ClearAllSends();

    cout << "End of TEST(ModifyLoopOnDSPSendVector)" << endl << endl;
}


TEST(ModifyRptOnDSPCaptureVector)
{
    OpVar var("EnaModifyRptOnDSPCaptureVector");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(ModifyRptOnDSPCaptureVector)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(ModifyRptOnDSPCaptureVector)" << endl;

    // This test will validate that ModifyRepeatCounter works on a DSP Capture
    // vector. The test will run a pattern containing DSP Capture. The DSP
    // Capture data will be tested against expected data.

    UnitTestSetupObjects setup_objects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "SetupVLSI");
    CHECK(setup_objects.Valid());

    DIGITAL.SetTimeout(1);
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);

    int num_words = 18;
    UnsignedM expected_word_count = num_words;
    UnsignedM1D expected_capture_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        int data_value = 1;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii) {
            expected_capture_data[site_no][ii] = data_value;
            if ((ii < 1) || (ii >= 4))            // this will repeat the code of '2' four times; this matches the original pattern
                data_value++;
        }
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", expected_capture_data: " << expected_capture_data[site_no][ii] << std::endl;
    }
#endif

    UTL::PinML dsp_capture_pins("CapturePins");
    StringS cap_ref ("CapRef1");
    DIGITAL.DefineParallelCapture(dsp_capture_pins, cap_ref, num_words);
    DIGITAL.StartCapture (cap_ref);

    StringS ActiveBurst = "BurstModifyRptOnDSPCaptureVector";
    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), false);
    CHECK(burst_result == TM_PASS);

    // Check DSP capture results
    TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_capture_data, "RPT 4");
    CHECK(capture_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 4 (compiled) to 10
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_capture_repeat", 10);

    // Prepare the dsp-capture-data for a modified pattern
    num_words = 24;
    expected_word_count = num_words;
    expected_capture_data.Resize(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        int data_value = 1;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii) {
            expected_capture_data[site_no][ii] = data_value;
            if ((ii < 1) || (ii >= 10))            // this will repeat the code of '2' ten times; this matches the modified repeat value
                data_value++;
        }
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << expected_capture_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.DefineParallelCapture(dsp_capture_pins, cap_ref, num_words);
    DIGITAL.StartCapture (cap_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), false);
    CHECK(burst_result == TM_PASS);

    // Check DSP capture results
    capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_capture_data, "RPT 10");
    CHECK(capture_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 10 (modified) back to 4. This is done so that the next execution of this unit-test has the restored value
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_capture_repeat", 4);

    DIGITAL.ClearAllCaptures();

    cout << "End of TEST(ModifyRptOnDSPCaptureVector)" << endl << endl;
}


TEST(ModifyLoopOnDSPCaptureVector)
{
    OpVar var("EnaModifyLoopOnDSPCaptureVector");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(ModifyLoopOnDSPCaptureVector)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(ModifyLoopOnDSPCaptureVector)" << endl;

    // This test will validate that ModifyLoopCounter works on a DSP Capture
    // vector. The test will run a pattern containing DSP Capture. The DSP
    // Capture data will be tested against expected data.

    UnitTestSetupObjects setup_objects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "SetupVLSI");
    CHECK(setup_objects.Valid());

    DIGITAL.SetTimeout(1);
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);

    int num_words = 60;
    UnsignedM expected_word_count = num_words;
    UnsignedM1D expected_capture_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        int data_value = 1;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii) {
            expected_capture_data[site_no][ii] = data_value;
            data_value++;
            if (data_value == 16)
                data_value = 1;
        }
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", expected_capture_data: " << expected_capture_data[site_no][ii] << std::endl;
    }
#endif

    UTL::PinML dsp_capture_pins("CapturePins");
    StringS cap_ref ("CapRef1");
    DIGITAL.DefineParallelCapture(dsp_capture_pins, cap_ref, num_words);
    DIGITAL.StartCapture (cap_ref);

    StringS ActiveBurst = "BurstModifyLoopOnDSPCaptureVector";
    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), false);
    CHECK(burst_result == TM_PASS);

    // Check DSP capture results
    TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_capture_data, "LOOP 4");
    CHECK(capture_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 4 (compiled) to 10
    DIGITAL.ModifyLoopCounter("ModifyRptLoopDSPPat.dsp_capture_loop", 10);

    // Prepare the dsp-capture-data for a modified pattern
    num_words = 150;
    expected_word_count = num_words;
    expected_capture_data.Resize(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        int data_value = 1;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii) {
            expected_capture_data[site_no][ii] = data_value;
            data_value++;
            if (data_value == 16)
                data_value = 1;
        }
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii)
            std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << expected_capture_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.DefineParallelCapture(dsp_capture_pins, cap_ref, num_words);
    DIGITAL.StartCapture (cap_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), false);
    CHECK(burst_result == TM_PASS);

    // Check DSP capture results
    capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_capture_data, "LOOP 10");
    CHECK(capture_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 10 (modified) back to 4. This is done so that the next execution of this unit-test has the restored value
    DIGITAL.ModifyLoopCounter("ModifyRptLoopDSPPat.dsp_capture_loop", 4);

    DIGITAL.ClearAllCaptures();

    cout << "End of TEST(ModifyLoopOnDSPCaptureVector)" << endl << endl;
}

TEST (VerifyHWLoadFix)
{
    cout << endl << "Start of TEST(VerifyHWLoadFix)" << endl;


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

        int expectedSequencerCount;
        unsigned int sequencerCount;

        UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* patlv = GX_PatternLV::GetPatternLV("NoMicroInstrPat", digSlice);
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
        bool verifyStatus = patlv->VerifyPattern(digSlice);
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

        verifyStatus = patlv->VerifyPattern(digSlice);
        CHECK(verifyStatus == true);


    }
    cout << "End of TEST(GXModifyRptAndLoopCounters)" << endl << endl;
}

