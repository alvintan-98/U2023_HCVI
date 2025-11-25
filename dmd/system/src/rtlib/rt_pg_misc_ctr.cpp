/**********************************************************************
 *  Module:     rt_pg_misc_ctr.c
 *  Author:     Lan Hu
 *  	        Copyright 2001, Credence Systems Corp.
 *  Purpose:    This file contains the run time library for Kalos2 
 *              PG Misc. Counters
 *  Document:   $/Kalos2/Doc/rt_pg.fm and rt_pgTOC.fm
 *  Notes:      Repeat Counter, Loop Counter, Cycle Counter Control, 
 *              Cycle Counter, Refresh Control
 *  1. ref_hi16 need to consider
 *  2. other new pg registers need to consider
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

#include "rt_pg_internal.h"
#include "rt_pg.h"
#include "rt_i960.h"

/**********************************
 * All Misc. Counters
 * ------------------
 * Repeat Counter, Loop Counter, Cycle Counter Control, Cycle Counter,
 * Refresh Control
 **********************************/
/**********************************
 *    Loop Counters
 **********************************/

STATUS rt_pg_set_loop_ctr(UINT omni, UINT lc, UINT loop_cnt) 
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_loop_ctr"))
		return ERROR;
	if (!rt_is_valid_resource(TRUE, lc, "lc", RT_LC_ALL, 
		"rt_pg_set_loop_ctr"))
		return ERROR;

	if (lc & RT_LC0) K2write(omni, R_PG_LC0, loop_cnt);
	if (lc & RT_LC1) K2write(omni, R_PG_LC1, loop_cnt);
	if (lc & RT_LC2) K2write(omni, R_PG_LC2, loop_cnt);
	if (lc & RT_LC3) K2write(omni, R_PG_LC3, loop_cnt);

	return OK;
}
/**********************************
 *    Cycle Counter
 **********************************/

STATUS rt_pg_set_cyc_ctr_clk(UINT omni, BOOL cyc_boc)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_cyc_ctr_clk"))
		return ERROR;

	K2write(omni, R_PG_CYC_MOD, (cyc_boc ? 1 : 0));

	return OK;
}
STATUS rt_pg_set_cyc_ctr_stop(UINT omni, BOOL stop_en)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_cyc_ctr_stop"))
		return ERROR;

	K2write(omni, R_PG_CYC_CMP_STOP_EN, (stop_en ? 1 : 0));

	return OK;
}
