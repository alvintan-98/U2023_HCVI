//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: diagHwSS.cxx
// Created: July 14th,2005
// Description:  This module contains the hardware stored state mechanism.
//
//****************************************************************************************************


#include "diagHwSS.hxx"

/* ***************************************************************************** */
/* Definition of local variables                                                */
/* ***************************************************************************** */

int32 tg_mem[] = {
   FATSPTR,
   FATG1,
   FATG2,
   FATG3,
   FATG4,
   FATG12EV,
   FATG34EV
};

const int NUM_SS_TIMESET_REGISTER = 7;

int32 dpm_SS_mem[] = {
   _SQSA4,
   _SQSO4,
   _SQCN4
};

int NUM_DPM_SS_REGISTER = { sizeof(dpm_SS_mem) / sizeof(dpm_SS_mem[0]) };

struct TS_Group_t TS_Group[] = {{0,  0}, {1,  0}, {2,  0}, {3,  0}, {4,  0}, {5,  0}, {6,  0}, {7,  0}, {8,  0}, {9,  0}, {10, 0}, {11, 0}, {12, 0}, {13, 0}, {14, 0}, {15, 0},
                                {16, 0}, {17, 0}, {18, 0}, {19, 0}, {20, 0}, {21, 0}, {22, 0}, {23, 0}, {24, 0}, {25, 0}, {26, 0}, {27, 0}, {28, 0}, {29, 0}, {30, 0}, {31, 0},
                                {32, 0}, {33, 0}, {34, 0}, {35, 0}, {36, 0}, {37, 0}, {38, 0}, {39, 0}, {40, 0}, {41, 0}, {42, 0}, {43, 0}, {44, 0}, {45, 0}, {46, 0}, {47, 0},
                                {48, 0}, {49, 0}, {50, 0}, {51, 0}, {52, 0}, {53, 0}, {54, 0}, {55, 0}, {56, 0}, {57, 0}, {58, 0}, {59, 0}, {60, 0}, {61, 0}, {62, 0}, {63, 0},
                                {0,  1}, {1,  1}, {2,  1}, {3,  1}, {4,  1}, {5,  1}, {6,  1}, {7,  1}, {8,  1}, {9,  1}, {10, 1}, {11, 1}, {12, 1}, {13, 1}, {14, 1}, {15, 1},
                                {16, 1}, {17, 1}, {18, 1}, {19, 1}, {20, 1}, {21, 1}, {22, 1}, {23, 1}, {24, 1}, {25, 1}, {26, 1}, {27, 1}, {28, 1}, {29, 1}, {30, 1}, {31, 1},                     
                                {32, 1}, {33, 1}, {34, 1}, {35, 1}, {36, 1}, {37, 1}, {38, 1}, {39, 1}, {40, 1}, {41, 1}, {42, 1}, {43, 1}, {44, 1}, {45, 1}, {46, 1}, {47, 1},
                                {48, 1}, {49, 1}, {50, 1}, {51, 1}, {52, 1}, {53, 1}, {54, 1}, {55, 1}, {56, 1}, {57, 1}, {58, 1}, {59, 1}, {60, 1}, {61, 1}, {62, 1}, {63, 1},
                                {0,  2}, {1,  2}, {2,  2}, {3,  2}, {4,  2}, {5,  2}, {6,  2}, {7,  2}, {8,  2}, {9,  2}, {10, 2}, {11, 2}, {12, 2}, {13, 2}, {14, 2}, {15, 2},
                                {16, 2}, {17, 2}, {18, 2}, {19, 2}, {20, 2}, {21, 2}, {22, 2}, {23, 2}, {24, 2}, {25, 2}, {26, 2}, {27, 2}, {28, 2}, {29, 2}, {30, 2}, {31, 2},                     
                                {32, 2}, {33, 2}, {34, 2}, {35, 2}, {36, 2}, {37, 2}, {38, 2}, {39, 2}, {40, 2}, {41, 2}, {42, 2}, {43, 2}, {44, 2}, {45, 2}, {46, 2}, {47, 2},
                                {48, 2}, {49, 2}, {50, 2}, {51, 2}, {52, 2}, {53, 2}, {54, 2}, {55, 2}, {56, 2}, {57, 2}, {58, 2}, {59, 2}, {60, 2}, {61, 2}, {62, 2}, {63, 2},
                                {0,  3}, {1,  3}, {2,  3}, {3,  3}, {4,  3}, {5,  3}, {6,  3}, {7,  3}, {8,  3}, {9,  3}, {10, 3}, {11, 3}, {12, 3}, {13, 3}, {14, 3}, {15, 3},
                                {16, 3}, {17, 3}, {18, 3}, {19, 3}, {20, 3}, {21, 3}, {22, 3}, {23, 3}, {24, 3}, {25, 3}, {26, 3}, {27, 3}, {28, 3}, {29, 3}, {30, 3}, {31, 3},                     
                                {32, 3}, {33, 3}, {34, 3}, {35, 3}, {36, 3}, {37, 3}, {38, 3}, {39, 3}, {40, 3}, {41, 3}, {42, 3}, {43, 3}, {44, 3}, {45, 3}, {46, 3}, {47, 3},
                                {48, 3}, {49, 3}, {50, 3}, {51, 3}, {52, 3}, {53, 3}, {54, 3}, {55, 3}, {56, 3}, {57, 3}, {58, 3}, {59, 3}, {60, 3}, {61, 3}, {62, 3}, {63, 3}
};

const int TOTAL_CHAN_GROUPS = 4;                             /* maximum number of timeset pin groups */
const int MAX_TS_GRP = TOTAL_TIMING_SETS*TOTAL_CHAN_GROUPS;  /* maximum size of TS_Group array */
const int DPM_VECS_PER_REG = 4;
const int DPM_VECS_PER_TIMSET = NUM_SS_TIMESET_REGISTER * DPM_VECS_PER_REG;



/* ***************************************************************************** */
/* Defination of class : HwSSDataBlock                                        */
/* ***************************************************************************** */

HwSSDataBlock::
HwSSDataBlock(int Dpm_load_addr) :
    DpmLoadAddress (Dpm_load_addr)
{};

/* ***************************************************************************** */

HwSSDataBlock::
~HwSSDataBlock()
{
    DpmLoadAddress = -1;
}           
/* ***************************************************************************** */


void HwSSDataBlock::
UpdateAllCache ()
{
   int32 Err;
   int ii;
   int32 num_entries = MAX_TS_GRP;                                               // this is the number of time set/chan groups

   tr_write_int (CBALL, ~0, 0xF, 0);                                          // set "EXEC" and "all-pin" modes
   
   for ( ii = 0; ii < num_entries; ii++ )
   {
      int grp = TS_Group[ii].Grp;                                                  // 0 = 0,4,8,12,..1020; 1 = 1,5,9,13,..1021; .. 3 = 3,7,11,..1023

      // copy the markers for one channel group (256 channels * 6 TG's) into DPM
      tr_write_int(DPASTR, ~0, DpmLoadAddress + DPM_VECS_PER_TIMSET * (ii/NUM_DPM_SS_REGISTER), 0);
	    
      int32 reg = dpm_SS_mem[ii % NUM_DPM_SS_REGISTER];
      int tg_reg_index = 0;

      tr_write_int(PEBIBBMD, ~0, 0x8, 0);                                    // reset "stored state execute" mode
      tr_write_int(FATSPTR, ~0, 0X40 | TS_Group[ii].TS, 0);                    // preset to the proper timeset
      tr_write_int(PEBIBBMD, ~0, 0xC, 0);                                    // set "stored state execute" mode
      
      for (tg_reg_index = 0; tg_reg_index < NUM_SS_TIMESET_REGISTER; tg_reg_index++)
      {
         tr_read_int(TPA_0,(reg_names)tg_mem[tg_reg_index], ~grp, &Err);
         tr_write_int((reg_names)reg, ~0, grp, 0);                          // Stored State hardware inserts the write-protect bits
      }
  }

   tr_write_int(PEBIBBMD, ~0, 0x8, 0);                                      // reset "stored state execute" mode
   tr_write_int(CBALL, ~0, 0xA, 0);                                         // auto increment off
}

/* ***************************************************************************** */

void HwSSDataBlock::
RestoreAllMemory ()
{
   int32 Err;
   int32 num_entries = MAX_TS_GRP;                                             // this is the number of time set/chan groups */
  
   tr_write_int(CBALL, ~0, 0xF, 0);                                         // set "EXEC" and "all-pin" modes
   
   for (int ii = 0; ii < num_entries; ii++)
   {
      int grp = TS_Group[ii].Grp;                                                // 0 = 0,4,8,12,..1020; 1 = 1,5,9,13,..1021; .. 3 = 3,7,11,..1023
      int32 reg = dpm_SS_mem[ii % NUM_DPM_SS_REGISTER];
      int tg_reg_index = 0;

      tr_write_int(PEBIBBMD, ~0, 0x8, 0);                                   // reset "stored state execute" mode
      tr_write_int(DPASTR, ~0, DpmLoadAddress + DPM_VECS_PER_TIMSET * (ii/NUM_DPM_SS_REGISTER), 0);
      tr_write_int(PEBIBBMD, ~0, 0xC, 0);                                   // set "stored state execute" mode
      
      for (tg_reg_index = 0; tg_reg_index < NUM_SS_TIMESET_REGISTER; tg_reg_index++)
      {
         tr_read_int(TPA_0,(reg_names)reg, ~grp, &Err);                        // Note: Stored State hardware inserts the write-protect bits
         tr_write_int((reg_names)tg_mem[tg_reg_index], ~grp, 0, 0);
      }

   }

   tr_write_int (PEBIBBMD, ~0, 0x8, 0);                                    // reset transfer mode
   tr_write_int (CBALL, ~0, 0xA, 0);                                       // reset all pin mode
}

/* ***************************************************************************** */
