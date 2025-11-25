/**********************************************************************
 *  Module:     rt_pg_topo.c
 *  Author:     Lan Hu
 *  	        Copyright 2001, Credence Systems Corp.
 *  Purpose:    This file contains the run time library for Kalos2 
 *              PG Topo
 *  Document:   $/Kalos2/Doc/rt_pg.fm and rt_pgTOC.fm
 *
 *  Notes:      Two OMNIs per board, two DGs per OMNI, one TOPO per DG
 *
 *  Error Handlding:
 *
 *    1. Check UINT values to be within range;
 *    2. Check pointers to be not null;
 *    3. For a BOOL variable, we don't check errors. We depend on the 
 *       user to pass a valid value. Val == 0, we take it as FALSE, 
 *       Val != 0, we take it as TRUE.
 *
 **********************************************************************/

#include "rt_mc.h"
#include "rt_i960.h"


#define MAX_TP_SEL	41
#define M_PG_TP_RAM	M_PG_TP_RAM0_M /* 0_M == 1_M == 0_N == 1_N */
#define S_PG_TP_RAM	S_PG_TP_RAM0_M /* same as above */

