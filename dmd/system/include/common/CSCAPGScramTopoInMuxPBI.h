/* Copyright (c) 1996,2006 Credence Systems -*- C -*-
 * 
 * CSCAPGScramTopoInMuxPBI.h
 *
 * Adapted from pat_scram_topo_inmux.h - header file for the APG
 * pattern compiler and loader.
 *
 */

#ifndef _CSCAPGSCRAMTOPOINMUX_H_
#define _CSCAPGSCRAMTOPOINMUX_H_

#ifdef DMDAPGCOMPILER
#include "rt_pg_apg.h"
#include "rt_tg_apg.h"
#endif

/*******************************************************************************
 *
 *  SCRAM_TOPO_INMUX - configures the scramble and topo input muxes as well
 *                      as the topo switch off muxes.
 * 
 *  IDR_K2_PG_SCRAM_TOPO_INMUX = 1004
 *
 *  The SCRAM_TOPO_INMUX set is, in part, a variable length record which 
 *  mirrors the structure of one of the corresponding run time functions
 *  argument lists.  For TOPO resources, "rt_pg_set_topo_off()" has to
 *  be called with "topoOff" providing the "offA" and "offB" arguments 
 *  of that function.  For SCRAMBLE resources, topoOff will be zero. 
 *  In the case where a topo mux record sets both bits of "topoOff) (0x3),
 *  end-of-record is implied (no bitlist or datalist follows).
 *
 ******************************************************************************/
#define IDR_K2_PG_SCRAM_TOPO_INMUX 1004

typedef struct _pg_scram_topo_inmux_set {
  unsigned int  resource;  /* BIT0=>TOPO_M, BIT1=>TOPO_N, BIT2=>AG1_SCRAMA, */
                           /* BIT3=>AG1_SCRAMB, BIT4=>AG1_SCRAMC,           */
                           /* BIT5=>AG2_SCRAMA, BIT6=>AG2_SCRAMB,           */
                           /* BIT7=>AG2_SCRAMC                              */
  unsigned int  topoOff;   /* BIT0=>OFFA, BIT1=>OFFB                        */
  unsigned int  *bitlist;  /* see rt_pg_set_topo_in_mux(), and ...          */ 
  unsigned int  *datalist; /*     rt_pg_set_scram_in{A,B,C}_mux()           */    
} PG_SCRAM_TOPO_INMUX_SET;

typedef struct _pg_scram_topo_inmux_block {
  unsigned int  omni;      /* OMNI0, OMNI1 or OMNI_ALL                      */
  unsigned int  id;        /* IDR_K2_PG_SCRAM_TOPO_INMUX                    */
  unsigned int  len;       /* max=8                                         */
} PG_SCRAM_TOPO_INMUX_BLOCK;

#endif /* _CSCAPGSCRAMTOPOINMUX_H_ */
