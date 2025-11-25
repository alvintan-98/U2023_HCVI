/* File Name: rt_pg_ir.c 
 * Author: Jose Phan
 * Date: 1/21/2001
 * 
 */

#include "rt_pg_internal.h"
#include "rt_pg.h"
#include "rt_i960.h"
#include <assert.h>


STATUS rt_pg_set_ir_global_mask(UINT omni, UINT gmask) 
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_ir_global_mask"))
		return ERROR;
	if (!rt_is_valid_value(gmask, M_PG_IR_MSKG, "gmask", "rt_pg_set_ir_global_mask"))
		return ERROR;	

	K2write(omni, R_PG_IR_MSKG, gmask);

	return OK;
}

