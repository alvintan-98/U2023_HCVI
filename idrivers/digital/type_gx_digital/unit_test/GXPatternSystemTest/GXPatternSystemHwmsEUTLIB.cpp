////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXPatternSystemEUTLIB.cpp
//
// Description:
//  Emulator unit test for testing GX pattern operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include <TIPattern.hxx>

// Unison includes
#include <dev/UTLDigitalSupport.h>

#define  UNIT_TEST
#include "GX_PatternLV.h"

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"

class GX_PatternLV;

using namespace std;
using namespace GX_OPCODE;
using namespace LTXC;

#include <unit_test/LtxUtso.h>


void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName))
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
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



const unsigned int rpt1Offset = 8;  
const unsigned int rpt2Offset = 48; 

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
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,  {1048577, 1048577, 1048577},    {1048576, 1048577, 1048578},        {CondRpt, CondIndirRpt, CondIndirRpt},     {1048576-2, 1, 3}    },  // RPT --> RPTI  global index 0
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,  {1048576, 1048577, 1048578},    {1048578, 1048578, 1048578},   {CondIndirRpt, CondIndirRpt, CondIndirRpt},     {3, 3, 3}    },  // RPT --> RPTI  global index 0
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,  {1048578, 1048578, 1048578},         {1048577, 1048577, 40},        {CondIndirRpt, CondIndirRpt, CondRpt},     {1, 1, 38}    },  // RPT --> RPTI  global index 1
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,       {1048577, 1048577, 40},                     {1, 5, 7 },                  {Inc, CondRpt, CondRpt},         {0, 5 - 2, 7 - 2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,                    {1, 5, 7},                    {10, 1, 7 },                  {CondRpt, Inc, CondRpt},         {10-2, 0, 7 - 2}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,                   {10, 1, 7},                    {10, 10,1 },                  {CondRpt, CondRpt, Inc},         {10-2, 10-2, 0}    },  // RPT --> RPT
    { "ModifyPatHWMS.Repeat",            3,   rpt1Offset,  3,                  {10, 10, 1},                  {10, 10, 10 },                  {CondRpt, CondRpt, CondRpt},         {10-2, 10-2, 10 - 2}    },  // RPT --> RPT

    { "ModifyPatHWMS.RepeatI",           1,   rpt2Offset,  1,                    {1100000},                      {1048579},                               {CondIndirRpt},          {6}    },  // RPTI --> RPTI global index 1
    { "ModifyPatHWMS.RepeatI",           1,   rpt2Offset,  1,                    {1048579},                          {360},                                    {CondRpt},    {360 - 2}    },  // RPTI --> RPT
    { "ModifyPatHWMS.RepeatI",           3,   rpt2Offset,  3,              {360, 360, 360},    {1100001, 1100002, 1100003},   {CondIndirRpt, CondIndirRpt, CondIndirRpt},    {4, 7, 8}    },  // RPTI --> RPTI global index 2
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
int  loadAddr = 0;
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

            if ( modDataPtr_ii->vecOffset +loadAddr != vecAddr ) {
                std::cout << std::showbase << std::dec << "expected vecOffset ( " << (modDataPtr_ii->vecOffset + loadAddr) << " ) != vecAddr( " << vecAddr << " )" << endl;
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

 // Must be first test - Test the default status values
 TEST(GXPatternSystemEUT)
{

     // run on tester and simulator
     FloatS DefaultInvalidFloat = 8589934592.0; // default value 2**33 per syntax document
     IntS DefaultInvalidInt =  2147483630;
     FloatS DefaultTimeout = 600.0;
     FloatS tempFloat;
     IntS tempInt;
     static bool bFirstTime = true;

     cout << "--------------------------------" << endl;
     cout << "Start of GX Pattern System EUT         " << endl;
     cout << "--------------------------------" << endl;

     cout << "Testing Get/SetInvalidFloatValue()" << endl;

     if ( bFirstTime ) {
         tempFloat = DIGITAL.GetInvalidFloatValue();
         CHECK( tempFloat == DefaultInvalidFloat );
         if( tempFloat != DefaultInvalidFloat )
             cout << "    GetInvalidFloatValue() default should be: " << DefaultInvalidFloat << "  read back value was: " << tempFloat << endl;
     }

     DIGITAL.SetInvalidFloatValue( -1.234 );
     tempFloat = DIGITAL.GetInvalidFloatValue();
     CHECK( -1.234 ==  tempFloat );
     if ( -1.234 !=  tempFloat )

         cout << "    SetInvalidFloatValue to: -1.234 " <<  "  read back value was: " << tempFloat << endl;

     DIGITAL.SetInvalidFloatValue( 1.234 );
     tempFloat = DIGITAL.GetInvalidFloatValue();
     CHECK( 1.234 ==  tempFloat );
     if ( 1.234 !=  tempFloat )
         cout << "    SetInvalidFloatValue to: 1.234 " <<  "  read back value was: " << tempFloat << endl;

     cout << "Testing Get/SetInvalidIntgerValue()" << endl;

     if ( bFirstTime ) {
         tempInt = DIGITAL.GetInvalidIntegerValue();
         CHECK( tempInt == DefaultInvalidInt );
         if ( tempInt != DefaultInvalidInt )
             cout << "    GetInvalidIntegerValue() default should be: " << DefaultInvalidInt << "  read back value was: " << tempInt << endl;
     }

     DIGITAL.SetInvalidIntegerValue( -1234 );
     tempInt = DIGITAL.GetInvalidIntegerValue();
     CHECK( -1234 ==  tempInt );
     if ( -1234 !=  tempInt )
         cout << "    SetInvalidIntegerValue to: -1234 " <<  "  read back value was: " << tempInt << endl;

     DIGITAL.SetInvalidIntegerValue( 1234 );
     tempInt = DIGITAL.GetInvalidIntegerValue();
     CHECK( 1234 ==  tempInt );
     if ( 1234 !=  tempInt )
         cout << "    SetInvalidIntegerValue to: 1234 " <<  "  read back value was: " << tempInt << endl;

     cout << "Testing Get/SetTimeout()" << endl;

     if ( bFirstTime ) {
         tempFloat = DIGITAL.GetTimeout();
         CHECK( tempFloat == DefaultTimeout);
         if ( tempFloat != DefaultTimeout)
             cout << "    Default Timeout  value should be:  " <<  DefaultTimeout << "  read back value was: " << tempFloat << endl;
     }

     DIGITAL.SetTimeout(1.234);
     tempFloat = DIGITAL.GetTimeout();
     CHECK( tempFloat == 1.234);
     if ( tempFloat != 1.234 )
         cout << "   Set Timeout  value to: 1.234 " <<  "  read back value was: " << tempFloat << endl;

     DIGITAL.SetTimeout(601.0);
     tempFloat = DIGITAL.GetTimeout();
     CHECK( tempFloat == 1.234);
     if ( tempFloat != 1.234 )
         cout << "    SetTimeout to invalid value of 601, should readback previous value of: 1.234 " <<  "  read back value was: " << tempFloat << endl;

     bFirstTime = false;
     cout << endl << "GX Pattern System EUT complete"  << endl << endl;
 }


void TestModifyRptCountAndLoop (bool testActiveSites)
{
    IMPORT_UT_CONTEXT();

     cout << "--------------------------------" << endl;
     cout << "Start of GX ModifyRptCounter, TestActiveSites =  " << testActiveSites << endl;
     cout << "--------------------------------" << endl;

     vldOpcodeError = false;
     vldOperandError = false;
     vldVecOffsetError = false;
     vldFramingError = false;
     packetRcvd = false;

     GX_PatternLV::testPortRegisterVldCallback( &vldCallback );
     vldOpcodeError = false;
     vldOperandError = false;
     vldVecOffsetError = false;
     vldFramingError = false;

     std::cout << "Start of GX ModifyRepeatCounter EUT tests" << std::endl;
     modDataPtr = &vldRptMods[0];

     UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1");
     CHECK(setupObjects.Valid());
     if (setupObjects.Valid() == false) return;

     DIGITAL.SetTimeout(30);
     PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
     DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
     TMResultM resultsM;

     //-----------------------------------------------------------------------------------------------------------------
     // Test ModifyRepeatCounter and ModifyLoopCounter for Passing Thread
     //-----------------------------------------------------------------------------------------------------------------
     unsigned int expectedCycleCount;
     unsigned int cycleCount;

     // get the segment lookup object for this pattern
     EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol("ModifyPat", EV_TI_PATTERN);
     CHECK(tipat_ptr != NULL);
     PatternLV* srcPatlv = tipat_ptr->GetGenericPatternLVI(0);
     CHECK(srcPatlv != NULL);
     EV_SegmentLookup* seglookup = srcPatlv->GetSegmentLookupI();
     CHECK (seglookup != NULL);

     UTLDigitalSlice digSlice(0,1);
     GX_PatternLV* patlv = GX_PatternLV::GetPatternLV("ModifyPat", digSlice);
     CHECK(patlv != NULL);
     loadAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;
	

     cout << "----------------------------------------------" << endl;
     cout << " Running original patterns (expected to pass )" << endl;
     cout << "----------------------------------------------" << endl;

     resultsM = DIGITAL.TestPattern(StringS("DIGBurst1"), false, TM_FAIL);
     CHECK(resultsM == TM_FAIL);


     double modifyRptSingeValueTotalTime = 0.0;
     double modifyLoopSingeValueTotalTime = 0.0;

     int sitei = 0;
     unsigned int totalCycles = 1100238;
     expectedCycleCount = totalCycles;
     for ( int jj = 1; jj < numRepeatTests; ++jj ) {
         packetRcvd = false;

         cout << "----------------------------------------------" << endl;
         cout << "  Modifying RPT Counter from " << std::dec << modDataPtr->initCount[sitei] << " to " << modDataPtr->reqCount[sitei] << endl;
         cout << "----------------------------------------------" << endl;
         UnsignedM value = modDataPtr->reqCount[sitei];
         expectedCycleCount += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]);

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

	 int64 duration = 0;
	 int stop_vec = srcPatlv->GetPatternSize() -1;
	 unsigned32 inhibited_counts = -1;
	 int32 last_vec_offset   = -1;
	 int pattern_id = -1;
	 unsigned32 num_cycles;
	 int32 start_vec = 0;
	 int32 lookup_status =  seglookup->GetLastCountAndOffset(start_vec, stop_vec, num_cycles, inhibited_counts, last_vec_offset, duration, pattern_id);
	 CHECK((lookup_status & ~EVP_SegEndedInStop) == 0);
	 CHECK_EQUAL(expectedCycleCount, num_cycles);
	 

         CHECK(vldVecOffsetError == false);
         CHECK(vldOpcodeError    == false);
         CHECK(vldOperandError   == false);
         CHECK(vldFramingError   == false);
         ++modDataPtr;
     }



     Sites savedSites = ActiveSites;
     Sites currentSites = ActiveSites;
     if (testActiveSites) {
	 // Change the active sites and verify the pattern is still updated correctly.
	 currentSites = currentSites - SITE_12 - SITE_1 - SITE_3;
	 RunTime.SetActiveSites(currentSites);
     }

     cout << "--------------------------------" << endl;
     cout << "Start of GX ModifyLoopCounter, TestActiveSites =  " << testActiveSites << endl;
     cout << "--------------------------------" << endl;

     // now modify the  loop counter
     modDataPtr = &vldLoopMods[0];
     for ( int jj = 0; jj < numLoopTests; ++jj ) {
         packetRcvd = false;
         //-----------------------------------------------------------------------------------------------------------------
         cout << "----------------------------------------------" << endl;
         cout << "  Modifying Loop Counter from " << std::dec << modDataPtr->initCount[sitei] << " to " << modDataPtr->reqCount[sitei] << endl;
         cout << "----------------------------------------------" << endl;

	 if (modDataPtr->vecOffset == loop1Offset) 
	     // modifying $Loop counter value
	     expectedCycleCount += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]) * LoopCountPerLoop;
	 else
	     expectedCycleCount += (modDataPtr->reqCount[0] - modDataPtr->initCount[0])*CLoopCountPerLoop;
	 
         UnsignedM value = modDataPtr->reqCount[sitei];


	 Cosmos::CpuTickTime startModifyLoopSingleValues;
         DIGITAL.ModifyLoopCounter(modDataPtr->label, value);
	 Cosmos::CpuTickTime stopModifyLoopSingleValues;
	 double ModifyLoopSingleValuesTime = stopModifyLoopSingleValues.time(startModifyLoopSingleValues);
	 modifyLoopSingeValueTotalTime += ModifyLoopSingleValuesTime;

	 std::cout.setf(std::ios::fixed, std::ios::floatfield);
	 std::cout.precision(5);
	 std::cout << "ModifyLoopCounter[" <<jj << "] = " << ModifyLoopSingleValuesTime << endl;


         int timeout = clock();
         while ( packetRcvd == false ) {
            if ( (clock() - timeout) > 30 ) {
               cout << "No vld packet" << std::endl;
               break;
            }
         }


	 int64 duration = 0;
	 int stop_vec = srcPatlv->GetPatternSize() -1;
	 unsigned32 inhibited_counts = -1;
	 int32 last_vec_offset   = -1;
	 int pattern_id = -1;
	 unsigned32 num_cycles;
	 int32 start_vec = 0;
	 int32 lookup_status =  seglookup->GetLastCountAndOffset(start_vec, stop_vec, num_cycles, inhibited_counts, last_vec_offset, duration, pattern_id);
	 CHECK((lookup_status & ~EVP_SegEndedInStop) == 0);
	 CHECK_EQUAL(expectedCycleCount, num_cycles);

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

     // restore the active sites.
     if (testActiveSites) 
	 RunTime.SetActiveSites(savedSites);

}

 TEST(GXPatternSystemEUTMC)
{

    // test without modifying the active sites.
    TestModifyRptCountAndLoop(false);

    // test with modifying the active sites.
    TestModifyRptCountAndLoop(true);
 }

void TestModifyRptCountAndLoopHWMS(bool testActiveSites)
{

    IMPORT_UT_CONTEXT();
	
     cout << "--------------------------------" << endl;
     cout << "Start of GX ModifyRptCounterHWMS, TestActiveSites =  " << testActiveSites << endl;
     cout << "--------------------------------" << endl;

     GX_PatternLV::testPortRegisterVldCallback( &vldCallback );
     vldOpcodeError = false;
     vldOperandError = false;
     vldVecOffsetError = false;
     vldFramingError = false;

     std::cout << "Start of GX ModifyRepeatCounterHWMS EUT tests" << std::endl;

     modDataPtr = &vldRptModsHWMS[0];
     UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1HWMS");
     CHECK(setupObjects.Valid());
     if (setupObjects.Valid() == false) return;

     UTLDigitalSlice digSlice(0,1);
     GX_PatternLV* patlv = GX_PatternLV::GetPatternLV("ModifyPatHWMS", digSlice);
     CHECK(patlv != NULL);
     loadAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;



     DIGITAL.SetTimeout(30);
     PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
     DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
     TMResultM resultsM;

     //-----------------------------------------------------------------------------------------------------------------
     // Test ModifyRepeatCounter and ModifyLoopCounter for Passing Thread
     //-----------------------------------------------------------------------------------------------------------------
     unsigned int expectedCycleCount[3];
     unsigned int cycleCount;

     // get the segment lookup object for this pattern
     EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol("ModifyPatHWMS", EV_TI_PATTERN);
     CHECK(tipat_ptr != NULL);
     PatternLV* srcPatlv = tipat_ptr->GetGenericPatternLVI(0);
     CHECK(srcPatlv != NULL);
     EV_SegmentLookup* seglookup = srcPatlv->GetSegmentLookupI();
     CHECK (seglookup != NULL);
	
     Sites savedSites = ActiveSites;
     Sites currentSites = ActiveSites;
     if (testActiveSites) {
	 // Change the active sites and verify the pattern is still updated correctly.
	 currentSites = currentSites - SITE_1;
	 RunTime.SetActiveSites(currentSites);
     }

     cout << "----------------------------------------------" << endl;
     cout << " Running original patterns (expected to pass )" << endl;
     cout << "----------------------------------------------" << endl;

     resultsM = DIGITAL.TestPattern(StringS("DIGBurst1HWMS"), false, TM_FAIL);
     CHECK(resultsM == TM_FAIL);

     int sitei = 0;
     unsigned int totalCycles = 1100238;
     for (int sitei = 0; sitei <  MaxSites; sitei++)
	 expectedCycleCount[sitei] = totalCycles;

     double modifyRptMultiValueTotalTime = 0.0;
     double modifyLoopMultiValueTotalTime = 0.0;


     for ( int jj = 1; jj < numRepeatTestsHWMS; ++jj ) {
         packetRcvd = false;

	 if (testActiveSites && modDataPtr->numSiteValues > 1)
	     // starting with site 2, site 1 is disabled, this is needed for the microInst callback to 
	     // make the check use the correct site index to check values from.
	     modDataSubIndex = 1;  
	 else
	     modDataSubIndex = 0;

         cout << "----------------------------------------------" << endl;
	 
	 for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++) 
	     cout << "  Modifying vec " <<  std::dec << modDataPtr->vecOffset << " RPT Counter HWMS from " << std::dec << modDataPtr->initCount[sitei] << " to " << modDataPtr->reqCount[sitei] << endl;
         cout << "----------------------------------------------" << endl;

	 sitei = 0;
	 UTL::SITE site;
	 UnsignedM value = modDataPtr->reqCount[0];
	 if (modDataPtr->numSiteValues ==  1) {
	     for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		 int site = *si;
		 sitei = site-1;
		 if (modDataPtr->numInitCounts > 1)
		     expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[sitei]);
		 else
		     expectedCycleCount[sitei] += (modDataPtr->reqCount[0] - modDataPtr->initCount[0]);
	     }
	 }
	 else {
	     for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		 int site = *si;
		 sitei = site-1;
		 value[*si] = modDataPtr->reqCount[sitei];
		 expectedCycleCount[sitei] += (modDataPtr->reqCount[sitei] - modDataPtr->initCount[sitei]);
	     }
	 }


	 Cosmos::CpuTickTime startModifyRptMultiValues;
	 DIGITAL.ModifyRepeatCounter(modDataPtr->label, value);
	 Cosmos::CpuTickTime stopModifyRptMultiValues;
	 double ModifyRptMultiValuesTime = stopModifyRptMultiValues.time(startModifyRptMultiValues);
	 modifyRptMultiValueTotalTime += ModifyRptMultiValuesTime;


	 std::cout.setf(std::ios::fixed, std::ios::floatfield);
	 std::cout.precision(5);
	 std::cout << "ModifyRepeatCounter MultiValue[" <<jj << "] = " << ModifyRptMultiValuesTime << endl;
	     
	 
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     sitei = site-1;
	     EV_CURTP->SetDisplayableSite(site);
	     
	     int64 duration = 0;
	     int stop_vec = srcPatlv->GetPatternSize() -1;
	     unsigned32 inhibited_counts = -1;
	     int32 last_vec_offset   = -1;
	     int pattern_id = -1;
	     unsigned32 num_cycles;
	     int32 start_vec = 0;
	     int32 lookup_status =  seglookup->GetLastCountAndOffset(start_vec, stop_vec, num_cycles, inhibited_counts, last_vec_offset, duration, pattern_id);
	     CHECK((lookup_status & ~EVP_SegEndedInStop) == 0);
	     CHECK_EQUAL(expectedCycleCount[sitei],num_cycles);
	 }
	 

         int timeout = clock();
         while ( packetRcvd == false ) {
             if ( (clock() - timeout) > 30 ) {
                 cout << "No vld packet" << std::endl;
                 break;
             }
         }
         CHECK(vldVecOffsetError == false);
         CHECK(vldOpcodeError    == false);
         CHECK(vldOperandError   == false);
         CHECK(vldFramingError   == false);
         ++modDataPtr;
     }



     cout << "--------------------------------" << endl;
     cout << "Start of GX ModifyLoopCounterHWMS, TestActiveSites =  " << testActiveSites << endl;
     cout << "--------------------------------" << endl;

     // now do loop counter
     modDataPtr = &vldLoopModsHWMS[0];
     // now do RPTi counter
     for ( int jj = 0; jj < numLoopTestsHWMS; ++jj ) {
         packetRcvd = false;

	 if (testActiveSites && modDataPtr->numSiteValues > 1)
	     // starting with site 2, site 1 is disabled, this is needed for the microInst callback to 
	     // make the check use the correct site index to check values from.
	     modDataSubIndex = 1;  
	 else
	     modDataSubIndex = 0;


         cout << "----------------------------------------------" << endl;
	 
	 for (sitei = 0; sitei <  modDataPtr->numSiteValues; sitei++) 
	     cout << "  Modifying Loop Counter HWMS at vec" <<  std::dec << modDataPtr->vecOffset << " from " << std::dec << modDataPtr->initCount[sitei] << " to " << modDataPtr->reqCount[sitei] << endl;
         cout << "----------------------------------------------" << endl;

	 sitei = 0;
	 UTL::SITE site;
	 UnsignedM value = modDataPtr->reqCount[0];
	 if (modDataPtr->numSiteValues ==  1) {
	     for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		 int site = *si;
		 sitei = site-1;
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
	     for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		 int site = *si;
		 sitei = site-1;
		 value[*si] = modDataPtr->reqCount[sitei];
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

	     
	 
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     sitei = site-1;
	     EV_CURTP->SetDisplayableSite(site);
	     
	     int64 duration = 0;
	     int stop_vec = srcPatlv->GetPatternSize() -1;
	     unsigned32 inhibited_counts = -1;
	     int32 last_vec_offset   = -1;
	     int pattern_id = -1;
	     unsigned32 num_cycles;
	     int32 start_vec = 0;
	     int32 lookup_status =  seglookup->GetLastCountAndOffset(start_vec, stop_vec, num_cycles, inhibited_counts, last_vec_offset, duration, pattern_id);
	     CHECK((lookup_status & ~EVP_SegEndedInStop) == 0);
	     CHECK_EQUAL(expectedCycleCount[sitei],num_cycles);
	 }
	 

         int timeout = clock();
         while ( packetRcvd == false ) {
             if ( (clock() - timeout) > 30 ) {
                 cout << "No vld packet" << std::endl;
                 break;
             }
         }
         CHECK(vldVecOffsetError == false);
         CHECK(vldVecOffsetError == false);
         CHECK(vldOpcodeError    == false);
         CHECK(vldOperandError   == false);
         CHECK(vldFramingError   == false);
	 modDataSubIndex = 0;
         modDataPtr += 2;
     }


     std::cout.setf(std::ios::fixed, std::ios::floatfield);
     std::cout.precision(5);
     std::cout << endl;
     std::cout << "Total time ModifyRepeatCounter MultiValue= " << modifyRptMultiValueTotalTime << endl;
     std::cout << "Total time ModifyLoopCounter MultiValue= " << modifyLoopMultiValueTotalTime << endl << endl;

     ev_RunTime.Zap();
     GX_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback

     if (testActiveSites) 
	 // restore the active sites.
	 RunTime.SetActiveSites(savedSites);

}

 TEST(GXPatternSystemEUTMC_HWMS)
{
    // test without modifying the active sites.
    TestModifyRptCountAndLoopHWMS(false);

    // test with modifying the active sites.
    TestModifyRptCountAndLoopHWMS(true);
}



TEST(ConstraintsMC)
{
    // run on tester and simulator
    const UnsignedM LowLoopFail = 1;
    const UnsignedM LowRptFail = 1;
    const UnsignedM LowPass = 2;
    const UnsignedM HighPass = 0x7fffffff;
    const UnsignedM HighFail = 0x80000000;
    const UnsignedM ValidCount = 30;
    const UnsignedM OrigCount = 10;

    const StringS ValidLoop  = "ModifyPat.Loop";
    const StringS ValidRepeat = "ModifyPat.Repeat";

    bool testResult = false;

    cout << "----------------------------------------------" << endl;
    cout << " Setting up context                           " << endl;
    cout << "----------------------------------------------" << endl;


    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);

        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

	cout << "----------------------------------------------" << endl;
	cout << " valid Parameter Loop (LowLimit good)      " << endl;
	cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidLoop, 1 );
	
        cout << "----------------------------------------------" << endl;
        cout << " Valid Parameter Repeat (LowLimit good)    " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, 1 );

	UnsignedM siteValues = 10; // set all sites to 10
	siteValues[SITE_1] = 20;        
	siteValues[SITE_2] = 30; 
	siteValues[SITE_3] = 40; 

        cout << "----------------------------------------------" << endl;
        cout << " Valid Repeat, Different values on non HWMS pattern     " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, siteValues);

	cout << "----------------------------------------------" << endl;
	cout << " Valid Parameter Loop (HighLimit good)     " << endl;
	cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidLoop, siteValues);

	
	Breakpoint("AfterBurstPass");

	//-----------------------------------------------------------------------------------------------------------------
	// Restore patterns so they will pass the next time the HUT is run
	//-----------------------------------------------------------------------------------------------------------------
	DIGITAL.ModifyRepeatCounter( ValidRepeat, OrigCount );
	DIGITAL.ModifyLoopCounter( ValidLoop, OrigCount );

    }
    ev_RunTime.Zap();
}






















