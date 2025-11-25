/**********************************************************************
 *  Module:     rt_pg_scram.c
 *  Author:     Lan Hu
 *  	        Copyright 2001, Credence Systems Corp.
 *  Purpose:    This file contains the run time library for Kalos2 
 *              PG Scrambler
 *  Document:   $/Kalos2/Doc/rt_pg.fm and rt_pgTOC.fm
 *
 *  Notes:      Two OMNIs per board, two Scramblers per OMNI.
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
#include <stdio.h>


#define MAX_SCR_SEL		41
#define M_PG_SCR_RAM	M_PG_SCR_RAM_MA /*_MA==_MB==_MC==_NA==_NB==_NC*/
#define S_PG_SCR_RAM	S_PG_SCR_RAM_MA /* same as above */

