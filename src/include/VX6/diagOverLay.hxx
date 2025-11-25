//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: diagOverLay.hxx
// Created: August 9st, 2005
// Description: This module contains the overlay mechanism.
//
//******************************************************************************************************

#ifndef DIAGOVERLAY_HXX
#define DIAGOVERLAY_HXX

#include <stdio.h>
#if !defined(C_VARIETIES_H)
#endif
#if !defined(TR_TYPEDEFS)
#endif
#if !defined(TM_GLOBAL_H)
#include <tm_globals.h>
#include "include/rtts_stubs.h"
#endif


/* Commented out the OVERLAY_BLOCK_SIZE declaration. Instead included pattern_load.h, which defines it. */
/* static const int32 OVERLAY_BLOCK_SIZE  = 8; */
/* define the number of DPM vectors required for a block of overlay data */
/* overlay storage uses 4/3 * (Actual Storage Words) DPM locations */
/* actual storage words is the largest number of storage words used for */
/*   OVERLAY_BLOCK_SIZE vectors for any individual PATI */
/* using multiples of 4 vectors so that no gaps will exist between blocks */


class DiagOverlayDataBlock {
    private:
	int LoadAddress;
	int DpmLoadAddress;
	int dvm_flag;
    public:
      DiagOverlayDataBlock (int start_addr, int Dpm_load_addr, int dvm_mode);
      ~DiagOverlayDataBlock ();

      void UpdateAllCache (boolean lSetAutoIncr = TRUE);		/* Read various memory and store data in local memory */
      void RestoreAllMemory (boolean lSetAutoIncr = TRUE);		/* Write various memory from local stored data */
      void UpdateLoadAddress (int32 diff, int32 diffdpm, boolean reset = FALSE);

      void OverlayDataParams (int idata, int &numpins, int &numreg, int &pati_changed,
		   reg_names &reg_addr, reg_names &reg_data, reg_names *dpm_reg);
};
#endif
