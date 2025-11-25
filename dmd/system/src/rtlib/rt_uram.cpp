/**********************************************************************
 *  Module:     rt_uram.c
 *  Author:     Lan Hu
 *  	        Copyright 2001, Credence Systems Corp.
 *  Purpose:    This file contains the run time library for Kalos2 
 *              uRAM (only uRAM address as of 6/8/01)
 *  Document:   $/Kalos2/Doc/rt_pg.fm and rt_pgTOC.fm
 *
 *  Notes:
 *
 *  Error Handlding:
 *
 *    1. Check UINT values to be within range;
 *    2. Check pointers to be not null;
 *
 **********************************************************************/

#include "system/src/rtlib/rt_pg_internal.h"
#include "rt_pg.h"
#include "rt_i960.h"

STATUS rt_pg_get_uram_addr(UINT omni, UINT *uram_addr)
{
	if (!rt_is_valid_omni(FALSE, omni, "rt_pg_get_uram_addr")) 
		return ERROR;
	if (rt_is_null_pointer(uram_addr, "uram_addr", "rt_pg_get_uram_addr"))
		return ERROR;

	/* only 11 bits of the total 16 bits are used */
	*uram_addr = K2maskRead(omni, R_PG_URAM_ADD, S_URAM - 1);

	return OK;
}
