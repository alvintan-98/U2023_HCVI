/* Copyright (c) 1996-2006 Credence Systems -*- C -*-
 * 
 * CSCAPGMiscCountersPBI.h -- header file for DMD pattern compiler/loader
 *
 */

#ifndef _CSCAPGMISCCOUNTERSPBI_H_
#define _CSCAPGMISCCOUNTERSPBI_H_

#ifdef DMDAPGCOMPILER
#include "rt_pg_apg.h"
#include "rt_tg_apg.h"
#else
#include "CSCAPGCmnConstants.h"
#endif

/*************************************************************************
 *
 *  MISCELLANEOUS COUNTERS - miscellaneous counter resource intialization
 *
 *  K2 IDR = 1006
 *
 *  If any MISC_COUNTERS_SET contains variables, the high bit of 
 *  MISC_COUNTERS_BLOCK.len is set. MISC_COUNTERS_SET.variableMask assignment:
 *  (BIT0=>rpt_cnt, BIT1=>lc0_cnt, BIT2=>lc1_cnt, BIT3=>lc2_cnt,
 *  BIT4=>lc3_cnt, ...)
 *  Some, such as the boolean types, will never point to variables.
 *
 ************************************************************************/

#define IDR_K2_PG_MISC_COUNTERS 1006

typedef struct _pg_misc_counters_set {

#ifdef DMDAPGCOMPILER
  char  name[SYMBOL_LEN];             /* pattern name      */
#else
  char  name[CSCAPGCmnConstants::SymbolLen];
#endif

  unsigned int  variableMask;
  unsigned int  rpt_cnt;              /* variableMask.BIT0 */
  unsigned int  lc0_cnt;              /* variableMask.BIT1 */
  unsigned int  lc1_cnt;              /* variableMask.BIT2 */
  unsigned int  lc2_cnt;              /* variableMask.BIT3 */
  unsigned int  lc3_cnt;              /* variableMask.BIT4 */
           int  cyc_boc;              /* PBI BOOL          */
  unsigned int  cyc_cmp;              /* variableMask.BIT5 */
           int  cyc_stop;             /* PBI BOOL          */
  unsigned int  cyc_cnt;              /* variableMask.BIT6 */
           int  ref_boc;              /* PBI BOOL          */
  unsigned int  ref_addr;             /* variableMask.BIT7 */
  unsigned int  ref_cnt;              /* variableMask.BIT8 */
  unsigned int  switchMux;            /* variableMask.BIT9 */
} PG_MISC_COUNTERS_SET;

typedef struct _pg_misc_counters_block {
  unsigned int  omni;              /* OMNI0, OMNI1 or OMNI_ALL         */
  unsigned int  id;                /* IDR_K2_PG_MISC_COUNTERS          */
  unsigned int  len;               /* max=1; bit 31 high for variables */
} PG_MISC_COUNTERS_BLOCK;

#endif
