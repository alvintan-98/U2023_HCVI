////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      GXPatternSystemHwmsHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing GX pattern operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include <TIPattern.hxx>

// Unison includes
#include <dev/UTLDigitalSupport.h>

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

const int MaxSites = 3;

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

    { "ModifyPat.RepeatI",           1,   rpt2Offset,   1,    {1100000},       {1100001},    {CondIndirRpt},            {4}     },  // RPTI --> RPTI global index 1
    { "ModifyPat.RepeatI",           1,   rpt2Offset,   1,    {1100001},           {360},         {CondRpt},      {360 - 2}     },  // RPTI --> RPT
    { "ModifyPat.RepeatI",           1,   rpt2Offset,   1,        {360},       {1100004},    {CondIndirRpt},            {5}     },  // RPTI --> RPTI global index 2
    { "ModifyPat.RepeatI",           1,   rpt2Offset,   1,    {1100004},       {1100000},    {CondIndirRpt},            {0}     }   // RPTI --> RPTI op  0
};

const unsigned int numRepeatTests = sizeof(vldRptMods) / sizeof(modData_t) + 1;

struct modData_t vldRptModsHWMS[] = {
    //             label,  numSiteValues,  vecOffset,                           initCount,                        reqCount,                                       opCode,             operand
    // -----------------   --------------  ------------                      ------------                    -------------                                ---------------        ------------
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,                  { 10,10,10},                 {10,100, 1000},                  {CondRpt, CondRpt, CondRpt},     {8, 98, 998  } },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,              {10, 100, 1000},                   {30, 30, 30},                  {CondRpt, CondRpt, CondRpt},     {30 - 2, 30 - 2, 30 - 2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,                 {30, 30, 30},    {1048577, 1048577, 1048577},   {CondIndirRpt, CondIndirRpt, CondIndirRpt},     {1, 1, 1}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,  {1048577, 1048577, 1048577},    {1048576, 1048577, 1048578},        {CondRpt, CondIndirRpt, CondIndirRpt},     {1048576-2, 1, 2}    },  // RPT --> RPTI  global index 0
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,  {1048576, 1048577, 1048578},    {1048578, 1048578, 1048578},   {CondIndirRpt, CondIndirRpt, CondIndirRpt},     {2, 2, 2}    },  // RPT --> RPTI  global index 0
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,  {1048578, 1048578, 1048578},         {1048577, 1048577, 40},        {CondIndirRpt, CondIndirRpt, CondRpt},     {1, 1, 38}    },  // RPT --> RPTI  global index 1
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,       {1048577, 1048577, 40},                     {1, 5, 7 },                  {Inc, CondRpt, CondRpt},         {0, 5 - 2, 7 - 2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,                    {1, 5, 7},                    {10, 1, 7 },                  {CondRpt, Inc, CondRpt},         {10-2, 0, 7 - 2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,                   {10, 1, 7},                    {10, 10,1 },                  {CondRpt, CondRpt, Inc},         {10-2, 10-2, 0}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,                  {10, 10, 1},                  {10, 10, 10 },                  {CondRpt, CondRpt, CondRpt},         {10-2, 10-2, 10 - 2}    },  // RPT --> RPT

    { "ModifyPatHWMS.RepeatI",           1,   rpt2Offset,  1,                    {1100000},                      {1048579},                               {CondIndirRpt},          {3}    },  // RPTI --> RPTI global index 1
    { "ModifyPatHWMS.RepeatI",           1,   rpt2Offset,  1,                    {1048579},                          {360},                                    {CondRpt},    {360 - 2}    },  // RPTI --> RPT
    { "ModifyPatHWMS.RepeatI",           3,   rpt2Offset,  3,              {360, 360, 360},    {1100001, 1100002, 1100003},   {CondIndirRpt, CondIndirRpt, CondIndirRpt},    {4, 5, 6}    },  // RPTI --> RPTI global index 2
    { "ModifyPatHWMS.RepeatI",           3,   rpt2Offset,  3,  {1100001, 1100002, 1100003},    {1100000, 1100000, 1100000},   {CondIndirRpt, CondIndirRpt, CondIndirRpt},    {0, 0, 0}    }   // RPTI --> RPTI op  0
};
const unsigned int numRepeatTestsHWMS = sizeof(vldRptModsHWMS) / sizeof(modData_t) + 1;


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

    {   "ModifyPat.Loop",           1,  loop1Offset,      1,     {0x222222},            {10},         {FrameLoopStart}, {((          10 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.Loop",           1,  loop1End,         1,     {0x222222},            {10},         {CondLoopEnd},    {((          10 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.cloop",          1,  cloop3Offset,     1,     {20},      {20000000},               {FrameLoopStart},  {((    20000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.cloop",          1,  cloop3End,        1,     {20},      {20000000},               {CondLoopEnd},    {((    20000000 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPat.cloop",          1,  cloop3Offset,     1,     {20000000},            {20},         {FrameLoopStart}, {((          20 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPat.cloop",          1,  cloop3End,        1,     {20000000},            {20},         {CondLoopEnd},    {((          20 - 2) / (0xFFFFF + 1))} }  // Loop end
};

const unsigned int numLoopTests = sizeof(vldLoopMods) / (sizeof(modData_t) * 2);

struct modData_t vldLoopModsHWMS[] = {
    //             label, numSiteValues,    vecOffset,                 initCount,      reqCount,          opCode,                              operand
    // -----------------  --------------    ------------               ------------  -------------  ---------------  ------------------------------------
    {   "ModifyPatHWMS.Loop",           1,  loop1Offset,    1,       {10},            {10},               {FrameLoopStart}, { 8 }      }, // Loop st
    {   "ModifyPatHWMS.Loop",           1,  loop1End,       1,       {10},            {10},               {CondLoopEnd}, { 0 } }, // Loop end

    {   "ModifyPatHWMS.Loop",           3,  loop1Offset,    3,       {10, 10, 10},    {40, 50, 60},       {FrameLoopStart, FrameLoopStart, FrameLoopStart}, { 38, 48, 58}      }, // Loop st
    {   "ModifyPatHWMS.Loop",           3,  loop1End,       3,       {10, 10, 10},    {40, 50, 60},       {CondLoopEnd, CondLoopEnd, CondLoopEnd},          { 0, 0, 0} }, // Loop end

    {   "ModifyPatHWMS.Loop",           3,  loop1Offset,    3,       {40, 50, 60},    {1048580, 1048580, 1048580},          {FrameLoopStart, FrameLoopStart, FrameLoopStart}, {((     1048580 - 2) &  0xFFFFF), ((     1048580 - 2) &  0xFFFFF), ((     1048580 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.Loop",           3,  loop1End,       3,       {40, 50, 60},    {1048580, 1048580, 1048580},          {CondLoopEnd, CondLoopEnd, CondLoopEnd},    {((     1048580 - 2) / (0xFFFFF + 1)), ((     1048580 - 2) / (0xFFFFF + 1)), ((     1048580 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPatHWMS.Loop",           1,  loop1Offset,    1,       {1048580},       {0x222222},         {FrameLoopStart}, {((0x222222 - 2) &  0xFFFFF)}      },  // Loop st
    {   "ModifyPatHWMS.Loop",           1,  loop1End,       1,       {1048580},       {0x222222},         {CondLoopEnd},    {((0x222222 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPatHWMS.Loop",           1,  loop1Offset,    1,       {0x222222},      {10},               {FrameLoopStart}, {((          10 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.Loop",           1,  loop1End,       1,       {0x222222},      {10},               {CondLoopEnd},    {((          10 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPatHWMS.cloop",          3,  cloop3Offset,   3,       {20, 20, 20},    {20000000, 500, 3000000},               {FrameLoopStart, FrameLoopStart, FrameLoopStart}, {((    20000000 - 2) &  0xFFFFF), 498, ((    3000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          3,  cloop3End,      3,       {20, 20, 20},    {20000000, 500, 3000000},               {CondLoopEnd, CondLoopEnd, CondLoopEnd},          {((    20000000 - 2) / (0xFFFFF + 1)), 0, (( 3000000 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPatHWMS.cloop",          3,  cloop3Offset,   3,       {20000000, 500, 3000000},            {80, 4000000, 2000000},               {FrameLoopStart, FrameLoopStart, FrameLoopStart}, {78, (( 4000000 - 2) &  0xFFFFF)     , ((2000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          3,  cloop3End,      3,       {20000000, 500, 3000000},            {80, 4000000, 2000000},               {CondLoopEnd, CondLoopEnd, CondLoopEnd},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), (( 2000000 - 2) / (0xFFFFF + 1))} },  // Loop end


    {   "ModifyPatHWMS.cloop",          3,  cloop3Offset,   3,       {80, 4000000, 2000000},              {1,  4000000, 2000000},               {Inc, FrameLoopStart, FrameLoopStart},    { 0, (( 4000000 - 2) &  0xFFFFF)     , ((2000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          3,  cloop3End,      3,       {80, 4000000, 2000000},              {1,  4000000, 2000000},               {Inc, CondLoopEnd, CondLoopEnd},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), (( 2000000 - 2) / (0xFFFFF + 1))} },  // Loop end

    {   "ModifyPatHWMS.cloop",          3,  cloop3Offset,   3,       {1, 4000000, 2000000},               {80, 1, 2000000},               {FrameLoopStart, Inc, FrameLoopStart},          {78,  0  , ((2000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          3,  cloop3End,      3,       {1, 4000000, 2000000},               {80, 1, 2000000},               {CondLoopEnd, Inc, CondLoopEnd},                { 0,  0  , (( 2000000 - 2) / (0xFFFFF + 1))} },  // Loop end

    {   "ModifyPatHWMS.cloop",          3,  cloop3Offset,   3,       {80, 1, 2000000},                    {80, 4000000, 1},               {FrameLoopStart, FrameLoopStart, Inc}, {78, (( 4000000 - 2) &  0xFFFFF)        , 0}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          3,  cloop3End,      3,       {80, 1, 2000000},                    {80, 4000000, 1},               {CondLoopEnd, CondLoopEnd, Inc},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), 0} },  // Loop end

    {   "ModifyPatHWMS.cloop",          3,  cloop3Offset,   3,       {80, 4000000, 1},                    {80, 4000000, 2000000},               {FrameLoopStart, FrameLoopStart, FrameLoopStart}, {78, (( 4000000 - 2) &  0xFFFFF)     , ((2000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          3,  cloop3End,      3,       {80, 4000000, 1},                    {80, 4000000, 2000000},               {CondLoopEnd, CondLoopEnd, CondLoopEnd},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), (( 2000000 - 2) / (0xFFFFF + 1))} },  // Loop end


    {   "ModifyPatHWMS.cloop",          3,  cloop3Offset,   3,       {80, 4000000, 2000000},            {20, 20, 20},       {FrameLoopStart, FrameLoopStart, FrameLoopStart}, {((          20 - 2) &  0xFFFFF), ((          20 - 2) &  0xFFFFF), ((          20 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          3,  cloop3End,      3,       {80, 4000000, 2000000},            {0, 0, 0},          {CondLoopEnd, CondLoopEnd, CondLoopEnd },      {((          20 - 2) / (0xFFFFF + 1)), ((          20 - 2) / (0xFFFFF + 1)), ((          20 - 2) / (0xFFFFF + 1))} }  // Loop end
 };


const unsigned int numLoopTestsHWMS = sizeof(vldLoopModsHWMS) / (sizeof(modData_t) * 2);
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


void ModifyRptAndLoopCountersHWMS()
{

    IMPORT_UT_CONTEXT();


    modDataPtr = &vldRptModsHWMS[0];

    std::cout << "\n--------------------------------------" << std::endl;
    std::cout <<   "Start of TEST(GXPatternSystemHUTBurst)" << std::endl;
    std::cout <<   "--------------------------------------" << std::endl;


    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1HWMS");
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



        //-----------------------------------------------------------------------------------------------------------------
        // Test ModifyRepeatCounter and ModifyLoopCounter for Passing Thread
        //-----------------------------------------------------------------------------------------------------------------
        unsigned int expectedCycleCount[3];
        UnsignedM cycles;

        UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* patlv = GX_PatternLV::GetPatternLV("ModifyPatHWMS", digSlice);
        CHECK(patlv != NULL);
        patLoadAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;

        cout << "----------------------------------------------" << endl;
        cout << " Running original patterns (expected to pass )" << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("DIGBurst1HWMS"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        Breakpoint("DIGBurst1HWMSInitial");

        int sitei = 0;
        unsigned int totalCycles = 1100238;
        for (int sitei = 0; sitei <  MaxSites; sitei++)
            expectedCycleCount[sitei] = totalCycles;


        double modifyRptMultiValueTotalTime = 0.0;
        double modifyLoopMultiValueTotalTime = 0.0;

        for ( int jj = 1; jj < numRepeatTestsHWMS; ++jj ) {
            packetRcvd = false;

            cout << "----------------------------------------------" << endl;

            for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++)
                cout << "  Modifying vec " <<  std::dec << modDataPtr->vecOffset << " RPT Counter HWMS from " << std::dec << modDataPtr->initCount[sitei] << " to " << modDataPtr->reqCount[sitei] << endl;
            cout << "----------------------------------------------" << endl;

            sitei = 0;
            UTL::SITE site;
            UnsignedM value = modDataPtr->reqCount[0];
            if (modDataPtr->numSiteValues ==  1) {
                for (sitei = 0; sitei <  MaxSites; sitei++) {
                    if (modDataPtr->numInitCounts > 1)
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei]);
                    else
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]);
                }
            }
            else {
                for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++) {
                    switch (sitei) {
                    case 0: site = SITE_1; break;
                    case 1: site = SITE_2; break;
                    case 2: site = SITE_3; break;
                    }

                    value[site] = modDataPtr->reqCount[sitei];
                    expectedCycleCount[sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]);
                }
            }

            Breakpoint("DIGBurst1BeforeModRptCounterHWMS");

            Cosmos::CpuTickTime startModifyRptMultiValues;
            DIGITAL.ModifyRepeatCounter(modDataPtr->label, value);
            Cosmos::CpuTickTime stopModifyRptMultiValues;
            double ModifyRptMultiValuesTime = stopModifyRptMultiValues.time(startModifyRptMultiValues);
            modifyRptMultiValueTotalTime += ModifyRptMultiValuesTime;

            std::cout.setf(std::ios::fixed, std::ios::floatfield);
            std::cout.precision(5);
            std::cout << "ModifyRepeatCounter MultiValue[" <<jj << "] = " << ModifyRptMultiValuesTime << endl;


            Breakpoint("DIGBurst1AfterModRptCounterHWMS");

            // execute the pattern after the rpt has been modified
            resultsM = DIGITAL.TestPattern(StringS("DIGBurst1HWMS"), false, TM_FAIL);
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
            int sitei = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount[sitei]);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int site = *siteItr;
                sitei = site-1;
                CHECK_EQUAL(expectedCycleCount[sitei], cycles[*siteItr]);
            }

            ++modDataPtr;
        }

        // execute the pattern after the loop has been modified
        resultsM = DIGITAL.TestPattern(StringS("DIGBurst1HWMS"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        Breakpoint("DIGBurst1BeforeModLoopCounterHWMS");

        // now do loop counter
        modDataPtr = &vldLoopModsHWMS[0];
        // now do RPTi counter
        for ( int jj = 0; jj < numLoopTestsHWMS; ++jj ) {
            packetRcvd = false;

            cout << "----------------------------------------------" << endl;

            for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++)
                cout << "  Modifying Loop Counter HWMS at vec" <<  std::dec << modDataPtr->vecOffset << " from " << std::dec << modDataPtr->initCount[sitei] << " to " << modDataPtr->reqCount[sitei] << endl;
            cout << "----------------------------------------------" << endl;

            sitei = 0;
            UTL::SITE site;
            UnsignedM value = modDataPtr->reqCount[0];
            if (modDataPtr->numSiteValues ==  1) {
                for (sitei = 0; sitei <  MaxSites; sitei++) {
                    if (modDataPtr->numInitCounts > 1) {
                        if (modDataPtr->vecOffset == loop1Offset)
                            // modifying $Loop counter value
                            expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei]) * LoopCountPerLoop;
                        else
                            expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei])*CLoopCountPerLoop;

                    }
                    else {
                        if (modDataPtr->vecOffset == loop1Offset)
                            // modifying $Loop counter value
                            expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]) * LoopCountPerLoop;
                        else
                            expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[0])*CLoopCountPerLoop;
                    }
                }
            }
            else {
                for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++) {
                    switch (sitei) {
                    case 0: site = SITE_1; break;
                    case 1: site = SITE_2; break;
                    case 2: site = SITE_3; break;
                    }
                    value[site] = modDataPtr->reqCount[sitei];
                    if (modDataPtr->vecOffset == loop1Offset)
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]) * LoopCountPerLoop;
                 else
                     expectedCycleCount[sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei])*CLoopCountPerLoop;
                }
            }

            Cosmos::CpuTickTime startModifyLoopMultiValues;
            DIGITAL.ModifyLoopCounter(modDataPtr->label, value);
            Cosmos::CpuTickTime stopModifyLoopMultiValues;
            double ModifyLoopMultiValuesTime = stopModifyLoopMultiValues.time(startModifyLoopMultiValues);
            modifyLoopMultiValueTotalTime += ModifyLoopMultiValuesTime;

            std::cout.setf(std::ios::fixed, std::ios::floatfield);
            std::cout.precision(5);
            std::cout << "ModifyLoopCounter MultiValue[" <<jj << "] = " << ModifyLoopMultiValuesTime << endl;



            // execute the pattern after the loop has been modified
            resultsM = DIGITAL.TestPattern(StringS("DIGBurst1HWMS"), false, TM_FAIL);
            if (IsOnTester()) {
                CHECK(resultsM == TM_PASS);
                if ( resultsM != TM_PASS ) {
                    for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }
            }


            Breakpoint("DIGBurst1AfterModLoopCounterHWMS");

            // check Read of per-site CYCLE_COUNTER
            int sitei = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount[sitei]);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int site = *siteItr;
                sitei = site-1;
                CHECK_EQUAL(expectedCycleCount[sitei], cycles[*siteItr]);
            }

            modDataPtr += 2;
        }


        std::cout.setf(std::ios::fixed, std::ios::floatfield);
        std::cout.precision(5);
        std::cout << endl;
        std::cout << "Total time ModifyRepeatCounter MultiValue= " << modifyRptMultiValueTotalTime << endl;
        std::cout << "Total time ModifyLoopCounter MultiValue= " << modifyLoopMultiValueTotalTime << endl << endl;

        ev_RunTime.Zap();
        GX_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
    }
}



TEST(GXModifyRptAndLoopCountersHWMS)
{
    OpVar var("EnaGXModifyRptAndLoopCountersHWMS");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXModifyRptAndLoopCountersHWMS)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXModifyRptAndLoopCountersHWMS)" << endl;

    if (ActiveSites.IsSiteEnabled(SITE_2)) {
        cout << "----------------------------------------------------------------------" << endl;
        cout << "    Test ModifyRptAndLoopCountersHWMS Sites 2 not selected. " << endl;
        cout << "----------------------------------------------------------------------" << endl;
        EV_CURTP->RemoveSelectedSite(2);
        ModifyRptAndLoopCountersHWMS();

        // Restore the site
        EV_CURTP->AddSelectedSite(2);
    }

    cout << "----------------------------------------------------------------------" << endl;
    cout << "    Test ModifyRptAndLoopCountersHWMS All Sites . " << endl;
    cout << "----------------------------------------------------------------------" << endl;

    ModifyRptAndLoopCountersHWMS();

    cout << "End of TEST(GXModifyRptAndLoopCountersHWMS)" << endl << endl;
}


// non multisite test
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
            DIGITAL.SetCompareMode ("OutPins", DIGITAL_CMP_MODE_PATTERN);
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

            std::cout.setf(std::ios::fixed, std::ios::floatfield);
            std::cout.precision(5);
            std::cout << "ModifyLoopCounter[" <<jj << "] = " << ModifyLoopSingleValuesTime << endl;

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



TEST(GXTestModBeforeTestPattern)
{
    OpVar var("EnaGXTestModBeforeTestPattern");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXTestModBeforeTestPattern)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXTestModBeforeTestPattern)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1HWMS");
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


        modDataPtr = &vldRptModsHWMS[0];

        //-----------------------------------------------------------------------------------------------------------------
        // Test ModifyRepeatCounter and ModifyLoopCounter for Passing Thread
        //-----------------------------------------------------------------------------------------------------------------
        unsigned int expectedCycleCount[3];
        UnsignedM cycles;


        EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol("ModifyPatHWMS", EV_TI_PATTERN);
        CHECK(tipat != NULL);

        UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* patlv = GX_PatternLV::GetPatternLV("ModifyPatHWMS", digSlice);
        CHECK(patlv != NULL);
        patLoadAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;


        int sitei = 0;
        unsigned int totalCycles = 1100238;
        for (int sitei = 0; sitei <  MaxSites; sitei++)
            expectedCycleCount[sitei] = totalCycles;


        sitei = 0;
        UTL::SITE site;
        UnsignedM value = modDataPtr->reqCount[0];
        if (modDataPtr->numSiteValues ==  1) {
            for (sitei = 0; sitei <  MaxSites; sitei++) {
                if (modDataPtr->numInitCounts > 1)
                    expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei]);
                else
                    expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]);
            }
        }
        else {
            for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++) {
                switch (sitei) {
                case 0: site = SITE_1; break;
                case 1: site = SITE_2; break;
                case 2: site = SITE_3; break;
                }

                value[site] = modDataPtr->reqCount[sitei];
                expectedCycleCount[sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]);
            }
        }

        Breakpoint("DIGModBeforeTestBeforeModRptCounterHWMS");

        DIGITAL.ModifyRepeatCounter(modDataPtr->label, value);

        Breakpoint("DIGModBeforeTestAftereModRptCounterHWMS");

        // execute the pattern after the rpt has been modified
        resultsM = DIGITAL.TestPattern(StringS("DIGBurst1HWMS"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        Breakpoint("ModBeforeTestAfterBurst");

        // check Read of per-site CYCLE_COUNTER
        sitei = 0;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount[sitei]);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int site = *siteItr;
            sitei = site-1;
            CHECK_EQUAL(expectedCycleCount[sitei], cycles[*siteItr]);
        }


        // now do loop counter
        modDataPtr = &vldLoopModsHWMS[2];

        sitei = 0;
        value = modDataPtr->reqCount[0];
        if (modDataPtr->numSiteValues ==  1) {
            for (sitei = 0; sitei <  MaxSites; sitei++) {
                if (modDataPtr->numInitCounts > 1) {
                    if (modDataPtr->vecOffset == loop1Offset)
                        // modifying $Loop counter value
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei]) * LoopCountPerLoop;
                    else
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei])*CLoopCountPerLoop;

                }
                else {
                    if (modDataPtr->vecOffset == loop1Offset)
                        // modifying $Loop counter value
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]) * LoopCountPerLoop;
                    else
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[0])*CLoopCountPerLoop;
                }
            }
        }
        else {
            for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++) {
                switch (sitei) {
                case 0: site = SITE_1; break;
                case 1: site = SITE_2; break;
                case 2: site = SITE_3; break;
                }
                value[site] = modDataPtr->reqCount[sitei];
                if (modDataPtr->vecOffset == loop1Offset)
                    expectedCycleCount[sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]) * LoopCountPerLoop;
                else
                    expectedCycleCount[sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei])*CLoopCountPerLoop;
            }
        }

        DIGITAL.ModifyLoopCounter(modDataPtr->label, value);


        // execute the pattern after the loop has been modified
        resultsM = DIGITAL.TestPattern(StringS("DIGBurst1HWMS"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }


        Breakpoint("DIGBurst1AfterModLoopCounterHWMS");

        // check Read of per-site CYCLE_COUNTER
        sitei = 0;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount[sitei]);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int site = *siteItr;
            sitei = site-1;
            CHECK_EQUAL(expectedCycleCount[sitei], cycles[*siteItr]);
        }

        // put the pattern back to the original pattern.
        const char *upfPath = tipat->GetOrigEpfPathName();
        CHECK(upfPath != NULL);
        const char *unoPath = tipat->GetEvoPathName();
        CHECK(unoPath != NULL);
        const char *fileName = tipat->GetFileName();
        CHECK(fileName != NULL);
        EV_Cpgid cpgid = tipat->GetCpgid();
        const char *pgname = cpgid.GetName();

        bool istatus = tipat->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
        CHECK(istatus == 0);

        resultsM = DIGITAL.TestPattern(StringS("DIGBurst1HWMS"), false, TM_FAIL);
        if (IsOnTester()) {
            CHECK(resultsM == TM_PASS);
            if ( resultsM != TM_PASS ) {
                for ( SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr ) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        ev_RunTime.Zap();
    }

    cout << "End of TEST(GXTestModBeforeTestPattern)" << endl << endl;
}


TEST(GXModifyRptAndLoopCountersLoadedSites)
{
    OpVar var("EnaGXModifyRptAndLoopCountersLoadedSites");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXModifyRptAndLoopCountersLoadedSites)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXModifyRptAndLoopCountersLoadedSites)" << endl;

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

        Breakpoint("DIGBurst1InitialActSite");

        Sites SaveSites = ActiveSites;
        Sites SiteList1, SiteList2;
        int counter = 0;
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            ++counter;
            std::ostringstream ostr;
            ostr << "value_ps" << (*siteIter);
            if (counter & 0x1) {
                SiteList2 += *siteIter;
            }
            else {
                SiteList1 += *siteIter;
            }
        }
        bool isMultipleSitesEnabled = ((SiteList1.GetNumSites() >= 1) && (SiteList2.GetNumSites() >= 1)) ? true : false;


        // remove all sites but site 1
        if (isMultipleSitesEnabled) {
            std::cout << "Removing Site2, and Site3 from enabled sites" << std::endl;
            RunTime.SetActiveSites(SiteList1);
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

        Breakpoint("DIGBurst1AfterModRepeatActSite");

        // modify the loop count before the test pattern
        int sitei = 0;
        unsigned int totalCycles = 1100238;
        unsigned int expectedCycleCount = totalCycles;
        UnsignedM cycles;

        double modifyRptSingeValueTotalTime = 0.0;
        double modifyLoopSingeValueTotalTime = 0.0;

        // change rpt from 10 to 30 on loaded sites (site1 only)

        DIGITAL.ModifyRepeatCounter("ModifyPat.Repeat", 30);
        expectedCycleCount += 20;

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

        // check Read of per-site CYCLE_COUNTER for current active sites
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(expectedCycleCount, cycles[*siteItr]);
        }

        // enable site 3 and execute the pattern, verify count on site 3 is the
        // same as the other sites.
        std::cout << "Re-enabling Site3 only" << std::endl;
        RunTime.SetActiveSites(SaveSites);

        Breakpoint("DIGBurst1AfterModRepeatActSite");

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

        Breakpoint("DIGBurst1AfterModRepeatActSite");

        // check Read of per-site CYCLE_COUNTER for current active sites
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(expectedCycleCount, cycles[*siteItr]);
        }
        CHECK_EQUAL(expectedCycleCount, cycles[SITE_3]);


        // put the counter back for next execution
        DIGITAL.ModifyRepeatCounter("ModifyPat.Repeat", 10);
        expectedCycleCount -= 20;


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


        Breakpoint("DIGBurst1BeforeModLoopCounterActSite");

        // disable site 2, and modify the loop counter on the other sites
        if (isMultipleSitesEnabled) {
            std::cout << "Removing Site2, and Site3 from enabled sites" << std::endl;
            RunTime.SetActiveSites(SiteList2);
        }

        // change the loop count from 10 to 20
        DIGITAL.ModifyLoopCounter("ModifyPat.Loop", 20);
        expectedCycleCount += 90;


        Breakpoint("DIGBurst1AfterModLoopCounterActSite");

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

        Breakpoint("AfterBurstActSite");

        // check Read of per-site CYCLE_COUNTER
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(expectedCycleCount, cycles[*siteItr]);
        }
        CHECK_EQUAL(expectedCycleCount, cycles[SITE_3]);


        // enable site3 only and execute the pattern, verify count on site 3 is correct
        std::cout << "Re-enabling Site3 only" << std::endl;
        RunTime.SetActiveSites(SaveSites);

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

        Breakpoint("AfterBurstActSite");

        // check Read of per-site CYCLE_COUNTER
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(expectedCycleCount, cycles[*siteItr]);
        }


        // put the counter back for next execution
        DIGITAL.ModifyLoopCounter("ModifyPat.Loop", 10);
        expectedCycleCount -= 90;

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

        Breakpoint("AfterBurstActSite");

        // check Read of per-site CYCLE_COUNTER
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(expectedCycleCount, cycles[*siteItr]);
        }


        ev_RunTime.Zap();
    }

    cout << "End of TEST(GXModifyRptAndLoopCountersLoadedSites)" << endl << endl;
}
