/**********************************************************************
 *  Module:     rt_pg_dg.c
 *  Author:     Lan Hu
 *              Created on 4/30/2001
 *  	        Copyright 2001, Credence Systems Corp.
 *  Purpose:    This file contains the run time library for Kalos2 
 *              PG Data Generators
 *  Document:   $/Kalos2/Doc/rt_pg.fm
 *
 *  Notes:		Two OMNIs per board, two DGs per OMNI
 *
 *  Error Handlding:
 *
 *    1. Check UINT values to be within range;
 *    2. Check pointers to be not null;
 *         
 **********************************************************************/

#include "rt_mc.h"
#include "rt_i960.h"
#include <stdio.h>

/* Macros for data check */
#define MAX_CG_SEL			41
#define MAX_ALU_FUNC		28 /* include the spare value 23 */
#define MSK_DGRAM_NO_CTRL	M_PG_DG_RAM0_M
#define MAX_MIX             0xff

/* Private Function Prototypes */
