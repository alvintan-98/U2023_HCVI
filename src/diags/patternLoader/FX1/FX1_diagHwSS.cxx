//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: diagHwSS.cxx
// Created: August 9th,2005
// Description:  This module contains the hardware stored state mechanism.
//
//****************************************************************************************************


#include "diagHwSS.hxx"


/* ***************************************************************************** */
/* Local variables                                                               */
/* ***************************************************************************** */
#define IDLE_MK            0x000000f0
#define STORESTATE_SAVE    0x130
#define STORESTATE_RESTORE 0x140

static int checkMode( int mask)
{
   int i;
   for (i = 0; i < PINS_PER_TPA; i = i + 16)
   {
      if ((tr_read_int(TPA_0, PEBIBBMD, ~i, 0) & mask) != 0) return 1;
   }
   return 0;
}

/* ***************************************************************************** */
/* Defination of class : HwSSDataBlock                                           */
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
   // int32 Err;

   // Enable store start pins
   tr_write_int(SSCHTSA1, ~0, 0xffffffff, 0);
   tr_write_int(SSCHTSA2, ~0, 0xffffffff, 0);
   tr_write_int(SSCHTSA3, ~0, 0xffffffff, 0);
   tr_write_int(SSCHTSA4, ~0, 0xffffffff, 0);
   tr_write_int(SSCTTSA1, ~0, 0xffffffff, 0);
   tr_write_int(SSCTTSA2, ~0, 0xffffffff, 0);
   tr_write_int(SSCTTSA3, ~0, 0xffffffff, 0);
   tr_write_int(SSCTTSA4, ~0, 0xffffffff, 0);
   tr_write_int(DPASTR, ~0, DpmLoadAddress, 0);

   tr_write_int (CBALL, ~0, 3, 0);                                          // All pins write
   tr_write_int (PEBIBBMD, ~0, STORESTATE_SAVE, 0);                            // reset "stored state execute" mode
   tr_write_int (CBALL, ~0, 2, 0);     // reset all pin mode

   double timeout_time = ev_GetTime () + 10;
   // Read of PEBIBBMD does AllPin read (which reads first instance of PEBIBBMD or each active segments)
   while (checkMode(IDLE_MK) != 0) {	// Has Mode been reset to 0
//    while ((tr_read_int(TPA_0, PEBIBBMD, ~0, &Err) & IDLE_MK) != 0) {	      // Has Mode been reset to 0
      if (ev_GetTime () > timeout_time) {
         break;	                                                              // out of while loop (timeout happened!!)
      }
   }
//    tr_write_int (CBALL, ~0, 2, 0);     // reset all pin mode
   
}


/* ***************************************************************************** */

void HwSSDataBlock::
RestoreAllMemory ()
{
   // int32 Err;

   // Enable store start pins
   tr_write_int(SSCHTSA1, ~0, 0xffffffff, 0);
   tr_write_int(SSCHTSA2, ~0, 0xffffffff, 0);
   tr_write_int(SSCHTSA3, ~0, 0xffffffff, 0);
   tr_write_int(SSCHTSA4, ~0, 0xffffffff, 0);
   tr_write_int(SSCTTSA1, ~0, 0xffffffff, 0);
   tr_write_int(SSCTTSA2, ~0, 0xffffffff, 0);
   tr_write_int(SSCTTSA3, ~0, 0xffffffff, 0);
   tr_write_int(SSCTTSA4, ~0, 0xffffffff, 0);
   tr_write_int(DPASTR, ~0, DpmLoadAddress, 0);

   tr_write_int (CBALL, ~0, 3, 0);                                          // All pins write
   tr_write_int (PEBIBBMD, ~0, STORESTATE_RESTORE, 0);                         // reset "stored state execute" mode
   tr_write_int (CBALL, ~0, 2, 0);     // reset all pin mode

   double timeout_time = ev_GetTime () + 10;
   // Read of PEBIBBMD does AllPin read (which reads first instance of PEBIBBMD or each active segments)
   while (checkMode(IDLE_MK) != 0) {	// Has Mode been reset to 0
//    while ((tr_read_int(TPA_0, PEBIBBMD, ~0, &Err) & IDLE_MK) != 0) {          // Has Mode been reset to 0
      if (ev_GetTime () > timeout_time) {
         break;	                                                              // out of while loop (timeout happened!!)
      }
   }
//    tr_write_int (CBALL, ~0, 2, 0);     // reset all pin mode
}

/* ***************************************************************************** */
