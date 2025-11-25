/* Copyright (c) 1996,2006 Credence Systems -*- C -*-
 * 
 * CSCAPGTopoRam.h
 *
 * Adapted from pat_topo_ram.h - header file for the
 * APG pattern compiler and loader.
 *
 */

#ifndef _CSCAGPTOPORAM_H_
#define _CSCAGPTOPORAM_H_

#ifdef DMDAPGCOMPILER
#include "rt_pg_apg.h"
#include "rt_tg_apg.h"
#endif

/*******************************************************************************
 *
 *  TOPO RAM - programs the topo RAMs.
 * 
 *  K2 IDR = 1005
 *
 ******************************************************************************/
#define IDR_K2_PG_TOPO_RAM 1005

typedef struct _pg_topo_ram_set {
   unsigned int  topo;          /* RT_TOPO_M, RT_TOPO_N or RT_TOPO_ALL */
   unsigned int  startaddr;
   unsigned int  endaddr;
   unsigned int  *b35_18; 
   unsigned int  *b17_0; 
} PG_TOPO_RAM_SET;

typedef struct _pg_topo_ram_block {
   unsigned int  omni;          /* OMNI0, OMNI1 or OMNI_ALL */
   unsigned int  id;            /* IDR_K2_PG_TOPO_RAM       */
   unsigned int  len;           /* max=8                    */
} PG_TOPO_RAM_BLOCK;

#endif /* _CSCAGPTOPORAM_H_ */
