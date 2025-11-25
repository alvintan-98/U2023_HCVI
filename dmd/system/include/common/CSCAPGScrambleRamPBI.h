/* Copyright (c) 1996,2001 Credence Memory Systems -*- C -*-
 * 
 * CSCAPGScrambleRamPBI.h
 *
 *   header file for pattern loader/compiler, duplicates.
 *   duplicates $DMD/include/apgcompiler/core/pat_scramble_ram.h,
 *   but can be used in $DMD/include/common.
 */

#ifndef _CSCAPGSCRAMBLERAMPBI_H_
#define _CSCAPGSCRAMBLERAMPBI_H_

#ifdef DMDAPGCOMPILER
#include "rt_pg_apg.h"
#include "rt_tg_apg.h"
#endif

/*******************************************************************************
 *
 *  SCRAMBLE RAM - programs the scramble RAMs.
 * 
 *  K2 IDR = 1014
 *
 ******************************************************************************/
#define IDR_K2_PG_SCRAMBLE_RAM 1014

typedef struct _pg_scramble_ram_set {
   unsigned int scrambleRAM;          /* BIT0=>A, BIT1=>B, BIT2=>C              */
   unsigned int scr;                  /* RT_SCR_M, RT_SCR_N, or RT_SCR_ALL      */
   unsigned int startaddr;
   unsigned int endaddr;
   unsigned int *datalist; 
} PG_SCRAMBLE_RAM_SET;

typedef struct _pg_scramble_ram_block {
   unsigned int  omni;          /* OMNI0, OMNI1 or OMNI_ALL                      */
   unsigned int  id;            /* IDR_K2_PG_SCRAMBLE_RAM                        */
   unsigned int  len;           /* max=8                                         */
} PG_SCRAMBLE_RAM_BLOCK;

#endif /* _CSCAPGSCRAMBLERAMPBI_H_ */
