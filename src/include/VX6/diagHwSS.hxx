//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: diagHwSS.hxx
// Created: Aujust 9th,2005
// Description: This module contains the stored state mechanism.
//
//******************************************************************************************************

#ifndef DIAGHWSS_HXX
#define DIAGHWSS_HXX

#include <stdio.h>
#if !defined(C_VARIETIES_H)
#endif
#if !defined(TR_TYPEDEFS)
#endif
#if !defined(TM_GLOBAL_H)
#include <tm_globals.h>
#include "include/rtts_stubs.h"
#endif


struct TS_Group_t {
    int TS;    /* time set number (0 - 63) */
    int Grp;   /* channel group number: 8 groups of 256 channels each (VX6 stored state hardware design) */
               /*   group 0 => channels 0, 4,  8, 12, ...1020                                            */
               /*   group 1 => channels 1, 5,  9, 13, ...1021                                            */
	       /*   group 2 => channels 2, 6, 10, 14, ...1022                                            */
               /*   group 3 => channels 3, 7, 11, 15, ...1023                                            */
      };

extern TS_Group_t TS_Group[];
extern int32 dpm_SS_mem[];

class HwSSDataBlock {
   private:
      int DpmLoadAddress;
   public:
      HwSSDataBlock (int Dpm_load_addr);       
      ~HwSSDataBlock ();

      void UpdateAllCache ();		                     /* Read tg memory and store data in dpm memory */
      void RestoreAllMemory ();		                     /* Write tg memory from stored data in dpm*/

};


#endif
