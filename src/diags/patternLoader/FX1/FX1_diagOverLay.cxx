//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: diagOverLay.cxx
// Created: April 1st, 2003
// Description:  This module contains the overlay mechanism.
//
//****************************************************************************************************


#include "diagOverLay.hxx"

/* ***************************************************************************** */
/* Local variables                                                               */
/* ***************************************************************************** */
#define CPMVECTOR_WP    0x20000000
#define CPMVECTOR_MK    0x1fff0000
#define EXECMODE_SVM    0x800
#define EXECMODE_DVM    0xc00
#define OVERLAY_SAVE    0x110
#define OVERLAY_RESTORE 0x120
#define IDLE_MK         0x000000f0

namespace
{
    //This MUST be less than the shortest overlay pattern used or things don't
    //work right.  In the current DCV suite the shortest pattern is the APG
    //pattern with a length of 48.
    int dcv_OVERLAY_BLOCK_SIZE = 8;
};

/* ***************************************************************************** */
/* Defination of class : DiagOverlayDataBlock                                        */
/* ***************************************************************************** */

DiagOverlayDataBlock::
DiagOverlayDataBlock(int start_addr, int Dpm_load_addr, int dvm_mode) :
    LoadAddress (start_addr),
    DpmLoadAddress (Dpm_load_addr),
    dvm_flag(dvm_mode)
{};

/* ***************************************************************************** */

DiagOverlayDataBlock::
~DiagOverlayDataBlock()
{
    LoadAddress = DpmLoadAddress = -1;
}
/* ***************************************************************************** */

static int checkMode( int mask)
{
   int i;
   for (i = 0; i < PINS_PER_TPA; i = i + 16)
   {
      if ((tr_read_int(TPA_0, PEBIBBMD, ~i, 0) & mask) != 0) return 1;
   }
   return 0;
}

void DiagOverlayDataBlock::
UpdateAllCache (boolean lSetAutoIncr)
{
   int32 Err, original_igstart, saved_sqst, PEBIBBMD_cmd;
   int num_cpm_vecs;
   double timeout_time;
   int32 cpm_load_address = LoadAddress;
   int32 dpm_load_address = DpmLoadAddress;

   original_igstart = tr_read_int(TPA_0,  IGSTART, ~0, &Err);
   if (lSetAutoIncr == TRUE) {
      // auto increment on
      tr_write_int (CBALL, ~0, 0xC, 0);
      // save the original igstart register
//       original_igstart = tr_read_int(TPA_0,  IGSTART, ~0, &Err);
   }

   tr_write_int (CPMPTR, ~0, cpm_load_address, 0);     // set all pin mode
   tr_write_int (DPASTR, ~0, dpm_load_address, 0);     // set all pin mode
   // need to save the SQST register since it is incremented when autoincrementing
   saved_sqst = tr_read_int(TPA_0, SQST, ~0, &Err);
   num_cpm_vecs = dcv_OVERLAY_BLOCK_SIZE;	// multiple of 4 vectors
   PEBIBBMD_cmd = ((CPMVECTOR_WP | ((num_cpm_vecs << 16) & CPMVECTOR_MK)) |
                         ((dvm_flag == TRUE) ? EXECMODE_DVM : EXECMODE_SVM) |
                         OVERLAY_SAVE);

   tr_write_int (CBALL, ~0, 3, 0);     // set all pin mode
   tr_write_int (PEBIBBMD, ~0, PEBIBBMD_cmd, 0);  // set transfer mode CPM Overlay Save to DPM memory
   tr_write_int (CBALL, ~0, 2, 0);     // reset all pin mode

   timeout_time = ev_GetTime () + 10;
   // Read of PEBIBBMD does AllPin read (which reads first instance of PEBIBBMD or each active segments)
   while (checkMode(IDLE_MK) != 0) {	// Has Mode been reset to 0
      if (ev_GetTime () > timeout_time) {
         break;	// out of while loop (timeout happened!!)
      }
   }
   // restore SQST register with saved value;
   tr_write_int (SQST, ~0, saved_sqst, 0);
   // Restore back the current segment enable setting
   tr_write_int (IGSTART, ~0, original_igstart, 0);
   if (lSetAutoIncr == TRUE) {
      // auto increment off
      tr_write_int (CBALL, ~0, 0x8, 0);
      // restore the original igstart register
//       tr_write_int (IGSTART, ~0, original_igstart, 0);
   }
}

void DiagOverlayDataBlock::
RestoreAllMemory (boolean lSetAutoIncr)
{
   int32 original_igstart, Err, saved_sqst, PEBIBBMD_cmd;
   int num_cpm_vecs;
   double timeout_time;
   int32 cpm_load_address = LoadAddress;
   int32 dpm_load_address = DpmLoadAddress;

   if (lSetAutoIncr == TRUE) {
      // auto increment on
      tr_write_int (CBALL, ~0, 0xC, 0);
      // save the original igstart register
      original_igstart = tr_read_int(TPA_0, IGSTART, ~0, &Err);
   }


   cpm_load_address = LoadAddress;
   dpm_load_address = DpmLoadAddress;
   tr_write_int (CPMPTR, ~0, cpm_load_address, 0);     // set cpm load address
   tr_write_int (DPASTR, ~0, dpm_load_address, 0);     // set dpm load address

   // need to save the SQST register since it is incremented when autoincrementing
   saved_sqst = tr_read_int(TPA_0, SQST, ~0, &Err);
   num_cpm_vecs = dcv_OVERLAY_BLOCK_SIZE;	// Multiple of 4 vectors

   PEBIBBMD_cmd = ((CPMVECTOR_WP | ((num_cpm_vecs << 16) & CPMVECTOR_MK)) |
                         ((dvm_flag == TRUE) ? EXECMODE_DVM : EXECMODE_SVM) |
                         OVERLAY_RESTORE);
   tr_write_int (CBALL, ~0, 3, 0);     // set all pin mode
   tr_write_int (PEBIBBMD, ~0, PEBIBBMD_cmd, 0);  // set transfer mode CPM Overlay Save to DPM memory
   tr_write_int (CBALL, ~0, 2, 0);     // reset all pin mode

   timeout_time = ev_GetTime () + 10;
   // Read of PEBIBBMD does AllPin read (which reads first instance of PEBIBBMD or each active segments)
   while (checkMode(IDLE_MK) != 0) {	// Has Mode been reset to 0
      if (ev_GetTime () > timeout_time) {
         break;	// out of while loop (timeout happened!!)
      }
   }
   // restore SQST register with saved value;
   tr_write_int (SQST, ~0, saved_sqst, 0);

   if (lSetAutoIncr == TRUE) {
      // auto increment off
      tr_write_int (CBALL, ~0, 0x8, 0);
      // restore the original igstart register
      tr_write_int (IGSTART, ~0, original_igstart, 0);
   }
}

/* ***************************************************************************** */

void DiagOverlayDataBlock::
UpdateLoadAddress (int32 diff, int32 diffdpm, boolean reset)
{
    if (reset) {
        LoadAddress = diff;
        DpmLoadAddress = diffdpm;
    }
    else
    {
       LoadAddress += diff;	// Diff could be either +ve or -ve
       DpmLoadAddress += diffdpm;	// Diff could be either +ve or -ve
    }
}


