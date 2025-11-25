/* Copyright (c) 1996,2006 Credence Systems -*- C -*-
 * 
 * CSCAPGScramTopoOutMuxPBI.h
 *
 *   Adapted from "pat_scram_topo_outmux.h" - header file for
 *   the APG pattern compiler and loader.
 */

#ifndef _CSCAPGSCRAMTOPOOUTMUX_H_
#define _CSCAPGSCRAMTOPOOUTMUX_H_

#ifdef DMDAPGCOMPILER
#include "rt_pg_apg.h"
#include "rt_tg_apg.h"
#endif

/*************************************************************************
 *
 *  SCRAMBLE/TOPO OUTPUT MUXES
 *
 *  K2 IDR = 1007
 *
 ************************************************************************/
#define IDR_K2_PG_SCRAM_TOPO_OUTPUT_MUX 1007

typedef struct _pg_scram_topo_output_mux_set {
   unsigned int resource;   /* BIT0=>SCRAM_OUT_M, BIT1=>SCRAM_OUT_N,    */
                            /* BIT2=>TOPO_M, BIT3=>TOPO_N,              */ 
                            /* BIT4=>TOPO_O, BIT5=>TOPO_P               */
   unsigned int  *bitlist;  /* see rt_pg_set_topo_out{M,N,O,P}_mux(),   */ 
   unsigned int  *datalist; /* ... and rt_pg_set_scram_out{M,N}_mux()   */    
} PG_SCRAM_TOPO_OUTPUT_MUX_SET;

typedef struct _pg_scram_topo_output_mux_block {
   unsigned int  id;        /* IDR_K2_PG_SCRAM_TOPO_OUTPUT_MUX          */
   unsigned int  len;       /* max=6                                    */
} PG_SCRAM_TOPO_OUTPUT_MUX_BLOCK;

#endif /* _CSCAPGSCRAMTOPOOUTMUX_H_ */
