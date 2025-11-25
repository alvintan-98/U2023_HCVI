/* Copyright (c) 1996,2006 Credence Systems -*- C -*-
 * 
 * CSCAPGDataGenInMuxPBI.h -- header file for pattern compiler/loader
 *
 */

#ifndef _CSCAPGDATAGENINMUXPBI_H_
#define _CSCAPGDATAGENINMUXPBI_H_

#ifdef DMDAPGCOMPILER
#include "rt_pg_apg.h"
#include "rt_tg_apg.h"

enum {
  IN_J     = 1,
  IN_K     = 2,
  INCOIN_X = 4,
  INCOIN_Y = 8,
  FLEXGATE = 16,
};
#else
#endif

/*******************************************************************************
 *  
 *  DGINMUX - input muxes, of which there are four, one for each DG.
 * 
 *  K2 IDR = 1002
 * 
 *  Each DGIMUX block is always followed by one to five sets.  In the case
 *   of a flexgate set (mux=16), bitlist and datalist are absent.
 *
 *  No variables are found in a DG_INMUX_SET.
 *
 ******************************************************************************/
#define IDR_K2_PG_DGINMUX 1002

typedef struct _pg_dginmux_set {
  unsigned int  mux;       /* 1->inJ, 2->inK, 4->incoinX, 8->incoinY      */
                           /* 16->flexgate: bit0_7:"mixA", bit8_15:"mixB" */
  unsigned int  flexGate;  /* zero (unused) unless this a flexgate set    */
  unsigned int  *bitlist;  /* see rt_pg_set_dg_incoin{X,Y}_mux(),         */ 
  unsigned int  *datalist; /* and rt_pg_set_dg_in{J,K}_mux()              */    
} PG_DGINMUX_SET; 

typedef struct _pg_dginmux_block {
  unsigned int  omni;      /* OMNI0, OMNI1 or OMNI_ALL               */
  unsigned int  id;        /* IDR_K2_PG_DGINMUX                      */
  unsigned int  dg;        /* RT_DG_M (1), RT_DG_N (2), RT_DG_ALL (3)*/
  unsigned int  len;       /* 1..4                                   */
} PG_DGINMUX_BLOCK;

#endif  // _CSCAPGDATAGENINMUXPBI_H_
