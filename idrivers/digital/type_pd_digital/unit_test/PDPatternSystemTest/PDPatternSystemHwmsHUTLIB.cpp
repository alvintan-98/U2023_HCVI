////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      PDPatternSystemHwmsHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing PD pattern operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include <TIPattern.hxx>

// Unison includes
#include <dev/UTLDigitalSupport.h>

#define  UNIT_TEST
#include "PD_PatternLV.h"

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "config/phx_pd3x/PD3xGlobals.h"



class PD_PatternLV;

using namespace std;
using namespace LTXC;
using namespace PD_OPCODE;

#include <unit_test/LtxUtso.h>

utl_HWAttr &GetPDDigitalFilter();

namespace {

    bool systemFail = false;
    int numBoards = 1;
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

//----------------------------------------------------------------------------
bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

const int MaxSitesPerBoard = 4;

class modData_t
{
public:
    const char *label;
    unsigned int numSiteValues;
    unsigned int vecOffset;
    unsigned int numInitCounts;
    unsigned int initCount[MaxSitesPerBoard];    // initial count for the repeat/loop
    unsigned int reqCount[MaxSitesPerBoard];     // new loop/repeat count
    unsigned int opCode[MaxSitesPerBoard];       // new op code (0 == unchanged)
    unsigned int operand[MaxSitesPerBoard];      // new expected operand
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
    //             label,  numSiteValues,  vecOffset,                           initCount,                           reqCount,                                                             opCode,                          operand
    // -----------------   --------------  ------------                      ------------                        -------------                                                        ---------------                    ------------
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,                       { 10,10,10, 10},                   {10,100, 1000, 10000},                           {CondRpt, CondRpt, CondRpt, CondRpt},               {8, 98, 998, 9998  }    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,                {10, 100, 1000, 10000},                        {30, 30, 30, 30},                           {CondRpt, CondRpt, CondRpt, CondRpt},     {30 - 2, 30 - 2, 30 - 2, 30-2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,                      {30, 30, 30, 30},    {1048577, 1048577, 1048577, 1048577},       {CondIndirRpt, CondIndirRpt, CondIndirRpt, CondIndirRpt},                       {1, 1, 1, 1}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,  {1048577, 1048577, 1048577, 1048577},    {1048576, 1048577, 1048578, 1048579},            {CondRpt, CondIndirRpt, CondIndirRpt, CondIndirRpt},               {1048576-2, 1, 2, 3}    },  // RPT --> RPTI  global index 0
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,  {1048576, 1048577, 1048578, 1048579},    {1048578, 1048578, 1048578, 1048578},       {CondIndirRpt, CondIndirRpt, CondIndirRpt, CondIndirRpt},                       {2, 2, 2, 2}    },  // RPT --> RPTI  global index 0
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,  {1048578, 1048578, 1048578, 1048578},              {1048577, 1048577, 40, 50},                 {CondIndirRpt, CondIndirRpt, CondRpt, CondRpt},                     {1, 1, 38, 48}    },  // RPT --> RPTI  global index 1
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,            {1048577, 1048577, 40, 50},                           {1, 5, 7, 9 },                               {Inc, CondRpt, CondRpt, CondRpt},           {0, 5 - 2, 7 - 2, 9 - 2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,                          {1, 5, 7, 9},                          {10, 1, 7, 9 },                               {CondRpt, Inc, CondRpt, CondRpt},             {10-2, 0, 7 - 2, 9 -2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,                         {10, 1, 7, 9},                          {10, 10,1, 9 },                               {CondRpt, CondRpt, Inc, CondRpt},              {10-2, 10-2, 0, 9 -2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,                        {10, 10, 1, 9},                        {10, 10, 10, 1 },                               {CondRpt, CondRpt, CondRpt, Inc},              {10-2, 10-2, 10-2, 0}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            4,   rpt1Offset,  4,                       {10, 10, 10, 1},                        {10, 10, 10,10 },                           {CondRpt, CondRpt, CondRpt, CondRpt},       {10-2, 10-2, 10 - 2, 10 - 2}    },  // RPT --> RPT

    { "ModifyPatHWMS.RepeatI",           1,   rpt2Offset,  1,                             {1100000},                               {1048579},                                                 {CondIndirRpt},                                {3}    },  // RPTI --> RPTI global index 1
    { "ModifyPatHWMS.RepeatI",           1,   rpt2Offset,  1,                             {1048579},                                   {360},                                                      {CondRpt},                          {360 - 2}    },  // RPTI --> RPT 
    { "ModifyPatHWMS.RepeatI",           4,   rpt2Offset,  4,                  {360, 360, 360, 360},    {1100001, 1100002, 1100003, 1100004},       {CondIndirRpt, CondIndirRpt, CondIndirRpt, CondIndirRpt},                       {4, 5, 6, 7}    },  // RPTI --> RPTI global index 2
    { "ModifyPatHWMS.RepeatI",           4,   rpt2Offset,  4,  {1100001, 1100002, 1100003, 1100004},    {1100000, 1100000, 1100000, 1100000},       {CondIndirRpt, CondIndirRpt, CondIndirRpt, CondIndirRpt},                       {0, 0, 0, 0}    }   // RPTI --> RPTI op  0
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
    // -----------------  --------------    ------------               -----------  -------------  ---------------  ------------------------------------
    {   "ModifyPatHWMS.Loop",           1,  loop1Offset,    1,       {10},            {10},               {FrameLoopStart}, { 8 }      }, // Loop st
    {   "ModifyPatHWMS.Loop",           1,  loop1End,       1,       {10},            {10},               {CondLoopEnd}, { 0 } }, // Loop end

    {   "ModifyPatHWMS.Loop",           4,  loop1Offset,    4,       {10, 10, 10, 10},    {40, 50, 60, 70},       {FrameLoopStart, FrameLoopStart, FrameLoopStart, FrameLoopStart}, { 38, 48, 58, 68}      }, // Loop st
    {   "ModifyPatHWMS.Loop",           4,  loop1End,       4,       {10, 10, 10, 10},    {40, 50, 60, 70},       {CondLoopEnd, CondLoopEnd, CondLoopEnd, CondLoopEnd},          { 0, 0, 0, 0} }, // Loop end

    {   "ModifyPatHWMS.Loop",           4,  loop1Offset,    4,       {40, 50, 60, 70},    {1048580, 1048580, 1048580, 1048580},          {FrameLoopStart, FrameLoopStart, FrameLoopStart, FrameLoopStart}, {((     1048580 - 2) &  0xFFFFF), ((     1048580 - 2) &  0xFFFFF), ((     1048580 - 2) &  0xFFFFF), ((     1048580 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.Loop",           4,  loop1End,       4,       {40, 50, 60, 70},    {1048580, 1048580, 1048580, 1048580},          {CondLoopEnd, CondLoopEnd, CondLoopEnd, CondLoopEnd},    {((     1048580 - 2) / (0xFFFFF + 1)), ((     1048580 - 2) / (0xFFFFF + 1)), ((     1048580 - 2) / (0xFFFFF + 1)), ((     1048580 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPatHWMS.Loop",           1,  loop1Offset,    1,       {1048580},       {0x222222},         {FrameLoopStart}, {((0x222222 - 2) &  0xFFFFF)}      },  // Loop st
    {   "ModifyPatHWMS.Loop",           1,  loop1End,       1,       {1048580},       {0x222222},         {CondLoopEnd},    {((0x222222 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPatHWMS.Loop",           1,  loop1Offset,    1,       {0x222222},      {10},               {FrameLoopStart}, {((          10 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.Loop",           1,  loop1End,       1,       {0x222222},      {10},               {CondLoopEnd},    {((          10 - 2) / (0xFFFFF + 1))} }, // Loop end

    {   "ModifyPatHWMS.cloop",          4,  cloop3Offset,   4,       {20, 20, 20, 20},    {20000000, 500, 3000000, 600},               {FrameLoopStart, FrameLoopStart, FrameLoopStart, FrameLoopStart}, {((    20000000 - 2) &  0xFFFFF), 498, ((    3000000 - 2) &  0xFFFFF), 598} }, // Loop st
    {   "ModifyPatHWMS.cloop",          4,  cloop3End,      4,       {20, 20, 20, 20},    {20000000, 500, 3000000, 600},               {CondLoopEnd, CondLoopEnd, CondLoopEnd, CondLoopEnd},          {((    20000000 - 2) / (0xFFFFF + 1)), 0, (( 3000000 - 2) / (0xFFFFF + 1)), 0} },  // Loop end

    {   "ModifyPatHWMS.cloop",          4,  cloop3Offset,   4,       {20000000, 500, 3000000, 600},       {80, 4000000, 2000000, 5000000},               {FrameLoopStart, FrameLoopStart, FrameLoopStart, FrameLoopStart}, {78, (( 4000000 - 2) &  0xFFFFF)     , ((2000000 - 2) &  0xFFFFF), (( 5000000 - 2) &  0xFFFFF) }      }, // Loop st
    {   "ModifyPatHWMS.cloop",          4,  cloop3End,      4,       {20000000, 500, 3000000},            {80, 4000000, 2000000, 5000000},               {CondLoopEnd, CondLoopEnd, CondLoopEnd, CondLoopEnd},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), (( 2000000 - 2) / (0xFFFFF + 1)), (( 5000000 - 2) / (0xFFFFF + 1))} },  // Loop end


    {   "ModifyPatHWMS.cloop",          4,  cloop3Offset,   4,       {80, 4000000, 2000000, 5000000 },              {1,  4000000, 2000000, 5000000},               {Inc, FrameLoopStart, FrameLoopStart, FrameLoopStart},    { 0, (( 4000000 - 2) &  0xFFFFF)     , ((2000000 - 2) &  0xFFFFF), (( 5000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          4,  cloop3End,      4,       {80, 4000000, 2000000, 5000000 },              {1,  4000000, 2000000, 5000000},               {Inc, CondLoopEnd, CondLoopEnd, CondLoopEnd},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), (( 2000000 - 2) / (0xFFFFF + 1)), (( 5000000 - 2) / (0xFFFFF + 1))} },  // Loop end

    {   "ModifyPatHWMS.cloop",          4,  cloop3Offset,   4,       {1, 4000000, 2000000, 5000000},               {80, 1, 2000000, 5000000},               {FrameLoopStart, Inc, FrameLoopStart, FrameLoopStart},          {78,  0  , ((2000000 - 2) &  0xFFFFF), (( 5000000 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          4,  cloop3End,      4,       {1, 4000000, 2000000, 5000000},               {80, 1, 2000000, 5000000},               {CondLoopEnd, Inc, CondLoopEnd, CondLoopEnd},                { 0,  0  , (( 2000000 - 2) / (0xFFFFF + 1)), (( 5000000 - 2) / (0xFFFFF + 1))} },  // Loop end

    {   "ModifyPatHWMS.cloop",          4,  cloop3Offset,   4,       {80, 1, 2000000, 5000000},                    {80, 4000000, 1, 5000000},               {FrameLoopStart, FrameLoopStart, Inc, FrameLoopStart}, {78, (( 4000000 - 2) &  0xFFFFF)        , 0, (( 5000000 - 2) &  0xFFFFF) }      }, // Loop st
    {   "ModifyPatHWMS.cloop",          4,  cloop3End,      4,       {80, 1, 2000000, 5000000},                    {80, 4000000, 1, 5000000},               {CondLoopEnd, CondLoopEnd, Inc, CondLoopEnd},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), 0, (( 5000000 - 2) / (0xFFFFF + 1))} },  // Loop end

    {   "ModifyPatHWMS.cloop",          4,  cloop3Offset,   4,       {80, 4000000, 1, 5000000},                    {80, 4000000, 2000000, 1},               {FrameLoopStart, FrameLoopStart, FrameLoopStart, Inc}, {78, (( 4000000 - 2) &  0xFFFFF)     , ((2000000 - 2) &  0xFFFFF), 0}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          4,  cloop3End,      4,       {80, 4000000, 1, 5000000},                    {80, 4000000, 2000000, 1},               {CondLoopEnd, CondLoopEnd, CondLoopEnd, Inc},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), (( 2000000 - 2) / (0xFFFFF + 1)), 0 } },  // Loop end

    {   "ModifyPatHWMS.cloop",          4,  cloop3Offset,   4,       {80, 4000000, 2000000, 1},            {80, 4000000, 2000000, 5000000},               {FrameLoopStart, FrameLoopStart, FrameLoopStart, FrameLoopStart}, {78, (( 4000000 - 2) &  0xFFFFF)     , ((2000000 - 2) &  0xFFFFF), (( 5000000 - 2) &  0xFFFFF) }      }, // Loop st
    {   "ModifyPatHWMS.cloop",          4,  cloop3End,      4,       {80, 4000000, 2000000, 1},            {80, 4000000, 2000000, 5000000},               {CondLoopEnd, CondLoopEnd, CondLoopEnd, CondLoopEnd},          { 0, (( 4000000 - 2) / (0xFFFFF + 1)), (( 2000000 - 2) / (0xFFFFF + 1)), (( 5000000 - 2) / (0xFFFFF + 1))} },  // Loop end

    {   "ModifyPatHWMS.cloop",          4,  cloop3Offset,   4,       {80, 4000000, 2000000, 5000000},            {20, 20, 20, 20},       {FrameLoopStart, FrameLoopStart, FrameLoopStart, FrameLoopStart}, {((          20 - 2) &  0xFFFFF), ((          20 - 2) &  0xFFFFF), ((          20 - 2) &  0xFFFFF), ((          20 - 2) &  0xFFFFF)}      }, // Loop st
    {   "ModifyPatHWMS.cloop",          4,  cloop3End,      4,       {80, 4000000, 2000000, 5000000},            {0, 0, 0, 0},           {CondLoopEnd, CondLoopEnd, CondLoopEnd, CondLoopEnd },      {((          20 - 2) / (0xFFFFF + 1)), ((          20 - 2) / (0xFFFFF + 1)), ((          20 - 2) / (0xFFFFF + 1)), ((          20 - 2) / (0xFFFFF + 1))} }  // Loop end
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

static bool DBDone = false;

// setenv PD3x_HUT_MULTI_SLOT_TEST 1
bool isMultiSlotTest() {
    static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
    return multiSlotTest;
}


TEST(AdapterBoardSetup)
{

    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";
    numBoards = 0;
    
    // check for PD3x in any slot
    BoolS SlotValid(false);

    // FIX ME, get the number of slots from system information instead of hardcoding slot numbers
    IntS imaMod(SYS.GetIMAModuleNumber());
    int slot((imaMod == 0) ? 1 : 33);
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        BoardInfoStruct Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
        if ((SlotValid) && ((strcmp(Info.PartName, "PHX_PD3x") == 0))) {
            ++numBoards;
         }
    }
    if (numBoards == 0) {
        cout << endl << "!!! WARNING !!!" << endl;
;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
        CHECK(DBDone == true);
        return;
    }

    if (!isMultiSlotTest()) { // single PD3x slot used for the SQA testing
        AdapterObjectName = "PD3x_4Sites_AdapterBoard" ;
        numBoards = 1;
    }
    else {
        switch (numBoards) {
        case 1:
            AdapterObjectName = "PD3x_8Sites_AdapterBoard";
            break;
        case 2:
            AdapterObjectName = "PD3x_8Sites_AdapterBoard";
            break;
        case 3:
            AdapterObjectName = "PD3x_12Sites_AdapterBoard";
            break;
        case 4:
            AdapterObjectName = "PD3x_16Sites_AdapterBoard";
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

void ModifyRptAndLoopCountersHWMS()
{

    IMPORT_UT_CONTEXT();


    modDataPtr = &vldRptModsHWMS[0];

    std::cout << "\n--------------------------------------" << std::endl;
    std::cout <<   "Start of TEST(PDPatternSystemHUTBurst)" << std::endl;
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

        EnableLookbackFails();


        //-----------------------------------------------------------------------------------------------------------------
        // Test ModifyRepeatCounter and ModifyLoopCounter for Passing Thread
        //-----------------------------------------------------------------------------------------------------------------
        unsigned int expectedCycleCount[4*numBoards];
        UnsignedM cycles;

        UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* patlv = PD_PatternLV::GetPatternLV("ModifyPatHWMS", digSlice);
        CHECK(patlv != NULL);
        patLoadAddr =   (patlv->GetParallelPhysicalAddress()/56) * 8;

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
        for (int sitei = 0; sitei <  MaxSitesPerBoard*numBoards; sitei++)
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
                for (sitei = 0; sitei <  MaxSitesPerBoard*numBoards; sitei++) {
                    if (modDataPtr->numInitCounts > 1)
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei % MaxSitesPerBoard]);
                    else
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]);
                }
            }
            else {
                // different values per site
                for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++) {
                    switch (sitei) {
                    case 0: site = SITE_1; break;
                    case 1: site = SITE_2; break;
                    case 2: site = SITE_3; break;
                    case 3: site = SITE_4; break;
                    }

                    for (int boardI = 0; boardI < numBoards; boardI++) {
                        value[UTL::SITE(boardI*MaxSitesPerBoard + site)] = modDataPtr->reqCount[sitei];
                        expectedCycleCount[boardI*MaxSitesPerBoard + sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]);
                    }
                }
            }

            Breakpoint("DIGBurst1BeforeModRptCounterHWMS");

            // convert vecOffset to instrVar pattern location
            unsigned int srcVecOffset  = modDataPtr->vecOffset;
            int tester_pat_offset = -1;
            int tester_pat_offset_end  = -1;
            patlv->GetGenericDestOffset(srcVecOffset, tester_pat_offset, tester_pat_offset_end);
            modDataPtr->vecOffset = tester_pat_offset;


            Cosmos::CpuTickTime startModifyRptMultiValues;
            DIGITAL.ModifyRepeatCounter(modDataPtr->label, value);
            Cosmos::CpuTickTime stopModifyRptMultiValues;
            double ModifyRptMultiValuesTime = stopModifyRptMultiValues.time(startModifyRptMultiValues);
            modifyRptMultiValueTotalTime += ModifyRptMultiValuesTime;

            // restore vecOffset for next site
            modDataPtr->vecOffset = srcVecOffset;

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
                for (sitei = 0; sitei <  MaxSitesPerBoard*numBoards; sitei++) {
                    if (modDataPtr->numInitCounts > 1) {
                        if (modDataPtr->vecOffset == loop1Offset)
                            // modifying $Loop counter value
                            expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei % MaxSitesPerBoard]) * LoopCountPerLoop;
                        else
                            expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei % MaxSitesPerBoard])*CLoopCountPerLoop;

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
                    case 3: site = SITE_4; break;
                    }

                    for (int boardI = 0; boardI < numBoards; boardI++) {
                        value[UTL::SITE(boardI*MaxSitesPerBoard + site)] = modDataPtr->reqCount[sitei];
                        if (modDataPtr->vecOffset == loop1Offset)
                            expectedCycleCount[boardI*MaxSitesPerBoard + sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]) * LoopCountPerLoop;
                        else
                            expectedCycleCount[boardI*MaxSitesPerBoard + sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei])*CLoopCountPerLoop;
                    }
                }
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
            

            Cosmos::CpuTickTime startModifyLoopMultiValues;
            DIGITAL.ModifyLoopCounter(modDataPtr->label, value);
            Cosmos::CpuTickTime stopModifyLoopMultiValues;
            double ModifyLoopMultiValuesTime = stopModifyLoopMultiValues.time(startModifyLoopMultiValues);
            modifyLoopMultiValueTotalTime += ModifyLoopMultiValuesTime;

            // restore vecOffset values for next run
            modDataPtr->vecOffset = srcVecOffset;
            modDataPtr2->vecOffset = srcVecOffset2;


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
        PD_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
    }
}



TEST(PDModifyRptAndLoopCountersHWMS)
{
    OpVar var("EnaPDModifyRptAndLoopCountersHWMS");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(PDModifyRptAndLoopCountersHWMS)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(PDModifyRptAndLoopCountersHWMS)" << endl;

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

    cout << "End of TEST(PDModifyRptAndLoopCountersHWMS)" << endl << endl;
}


// non multisite test
TEST(PDModifyRptAndLoopCounters)
{
    OpVar var("EnaPDModifyRptAndLoopCounters");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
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
            DIGITAL.SetCompareMode ("OutPins", DIGITAL_CMP_MODE_PATTERN);
        }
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
            if (modDataPtr->vecOffset == loop1Offset)
                // modifying $Loop counter value
                expectedCycleCount += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]) * LoopCountPerLoop;
            else
                expectedCycleCount += (modDataPtr->reqCount[0] - modDataPtr->initCount[0])*CLoopCountPerLoop;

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
        PD_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
    }

    cout << "End of TEST(PDModifyRptAndLoopCounters)" << endl << endl;
}



TEST(PDTestModBeforeTestPattern)
{
    OpVar var("EnaPDTestModBeforeTestPattern");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(PDTestModBeforeTestPattern)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(PDTestModBeforeTestPattern)" << endl;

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

        EnableLookbackFails();

        modDataPtr = &vldRptModsHWMS[0];

        //-----------------------------------------------------------------------------------------------------------------
        // Test ModifyRepeatCounter and ModifyLoopCounter for Passing Thread
        //-----------------------------------------------------------------------------------------------------------------
        unsigned int expectedCycleCount[4*numBoards];
        UnsignedM cycles;


        EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol("ModifyPatHWMS", EV_TI_PATTERN);
        CHECK(tipat != NULL);

        UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* patlv = PD_PatternLV::GetPatternLV("ModifyPatHWMS", digSlice);
        CHECK(patlv != NULL);
        patLoadAddr =   (patlv->GetParallelPhysicalAddress()/56) * 8;


        int sitei = 0;
        unsigned int totalCycles = 1100238;
        for (int sitei = 0; sitei <  MaxSitesPerBoard*numBoards; sitei++)
            expectedCycleCount[sitei] = totalCycles;


        sitei = 0;
        UTL::SITE site;
        UnsignedM value = modDataPtr->reqCount[0];
        if (modDataPtr->numSiteValues ==  1) {
            for (sitei = 0; sitei <  MaxSitesPerBoard*numBoards; sitei++) {
                if (modDataPtr->numInitCounts > 1)
                    expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei % MaxSitesPerBoard]);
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
                case 3: site = SITE_4; break;
                }

                for (int boardI = 0; boardI < numBoards; boardI++) {
                    value[UTL::SITE(boardI*MaxSitesPerBoard + site)] = modDataPtr->reqCount[sitei];
                    expectedCycleCount[boardI*MaxSitesPerBoard + sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]);
                }
            }
        }

        Breakpoint("DIGModBeforeTestBeforeModRptCounterHWMS");

        // convert vecOffset to instrVar pattern location
        unsigned int srcVecOffset  = modDataPtr->vecOffset;
        int tester_pat_offset = -1;
        int tester_pat_offset_end  = -1;
        patlv->GetGenericDestOffset(srcVecOffset, tester_pat_offset, tester_pat_offset_end);
        modDataPtr->vecOffset = tester_pat_offset;
        
        DIGITAL.ModifyRepeatCounter(modDataPtr->label, value);

        // restore vecOffset for next site
        modDataPtr->vecOffset = srcVecOffset;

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
            for (sitei = 0; sitei <  MaxSitesPerBoard*numBoards; sitei++) {
                if (modDataPtr->numInitCounts > 1) {
                    if (modDataPtr->vecOffset == loop1Offset)
                        // modifying $Loop counter value
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei % MaxSitesPerBoard]) * LoopCountPerLoop;
                    else
                        expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei %MaxSitesPerBoard])*CLoopCountPerLoop;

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
                case 3: site = SITE_4; break;
                }

                for (int boardI = 0; boardI < numBoards; boardI++) {
                    value[UTL::SITE(boardI*MaxSitesPerBoard + site)] = modDataPtr->reqCount[sitei];
                    if (modDataPtr->vecOffset == loop1Offset)
                        expectedCycleCount[boardI*MaxSitesPerBoard + sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]) * LoopCountPerLoop;
                    else
                        expectedCycleCount[boardI*MaxSitesPerBoard + sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei])*CLoopCountPerLoop;
                }
            }
        }

        // modify vecOffset to be in terms of the instrument var pattern
        srcVecOffset  = modDataPtr->vecOffset;
        patlv->GetGenericDestOffset(srcVecOffset, tester_pat_offset, tester_pat_offset_end);
        modDataPtr->vecOffset = tester_pat_offset;
        
        modData_t *modDataPtr2 = modDataPtr;
        modDataPtr2++;
        unsigned int srcVecOffset2  = modDataPtr2->vecOffset;
        patlv->GetGenericDestOffset(srcVecOffset2, tester_pat_offset, tester_pat_offset_end);
        modDataPtr2->vecOffset = tester_pat_offset;
        
        
        DIGITAL.ModifyLoopCounter(modDataPtr->label, value);

        // restore vecOffset values for next run
        modDataPtr->vecOffset = srcVecOffset;
        modDataPtr2->vecOffset = srcVecOffset2;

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

    cout << "End of TEST(PDTestModBeforeTestPattern)" << endl << endl;
}


TEST(PDModifyRptAndLoopCountersLoadedSites)
{
    OpVar var("EnaPDModifyRptAndLoopCountersLoadedSites");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(PDModifyRptAndLoopCountersLoadedSites)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(PDModifyRptAndLoopCountersLoadedSites)" << endl;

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
        int expectedSequencerCount;
        unsigned int sequencerCount;

        UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* patlv = PD_PatternLV::GetPatternLV("ModifyPat", digSlice);
        CHECK(patlv != NULL);
        patLoadAddr =   (patlv->GetParallelPhysicalAddress()/56) * 8;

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
        EnableLookbackFails();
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
        EnableLookbackFails();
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
        EnableLookbackFails();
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
        EnableLookbackFails();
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

    cout << "End of TEST(PDModifyRptAndLoopCountersLoadedSites)" << endl << endl;
}
