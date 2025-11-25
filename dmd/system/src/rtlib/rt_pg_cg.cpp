/******************************************************************
 *  Module:     rt_pg_cg.c
 *  Author:     Lisa Xiang
 *				Creatd on 5/16/2001
 *  	        Copyright 2001, Credence System, Inc.
 *  Purpose:    This file contains the run time library for PG 
 *              counter groups
 ******************************************************************/

#include "rt_pg_internal.h"
#include "rt_pg.h"
#include "rt_i960.h"
#include <stdio.h>

#define RT_cg_SET_VALID	(cg>=RT_CGA && cg<=RT_CG_ALL)
#define RT_cg_GET_VALID	(cg==RT_CGA || cg==RT_CGB || cg==RT_CGC || cg==RT_CGD || cg==RT_CGE || cg==RT_CGF)

/*
 * rt_is_valid_cg
 * ----------------
 * Checks if cg has a valid value. If not, rt error message
 * is printed and function returns FALSE.
 * isSetFunc - TRUE if called by a set function
 *             FALSE if called by a get function
 * funcName  - name of the rt function
 */
static BOOL rt_is_valid_cg(BOOL isSetFunc, UINT cg, 
				const char *funcName); 

static BOOL rt_is_valid_seg_value(UINT reg_value, UINT max_value, 
				const char *reg_valueName, const char *funcName);

STATUS 
rt_pg_set_cg_ctr(UINT omni, UINT cg, UINT z, UINT y, UINT x) 
{
  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_cg_ctr"))
	  return ERROR;
  if (!rt_is_valid_cg(TRUE, cg, "rt_pg_set_cg_ctr"))
	  return ERROR;	
  if (!rt_is_valid_seg_value(z, M_PG_CG_AZ, "z", "rt_pg_set_cg_ctr"))
	  return ERROR;	
  if (!rt_is_valid_seg_value(y, M_PG_CG_AY, "y", "rt_pg_set_cg_ctr"))
	  return ERROR;	
  if (!rt_is_valid_seg_value(x, M_PG_CG_AX, "x", "rt_pg_set_cg_ctr"))
	  return ERROR;	

  if (cg & RT_CGA) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_AX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_AY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_AZ, z);
  }

  if (cg & RT_CGB) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_BX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_BY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_BZ, z);
  }

  if (cg & RT_CGC) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_CX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_CY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_CZ, z);
  }

  if (cg & RT_CGD) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_DX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_DY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_DZ, z);
  }

  if (cg & RT_CGE) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_EX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_EY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_EZ, z);
  }

  if (cg & RT_CGF) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_FX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_FY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_FZ, z);
  }

  return OK;
}


STATUS 
rt_pg_get_cg_ctr(UINT omni, UINT cg, UINT *z, UINT *y, UINT *x)
{
  if (!rt_is_valid_omni(FALSE, omni, "rt_pg_get_cg_ctr"))
	  return ERROR;
  if (!rt_is_valid_cg(FALSE, cg, "rt_pg_get_cg_ctr"))
	  return ERROR;
  if (rt_is_null_pointer(z, "z", "rt_pg_get_cg_ctr"))
	  return ERROR;
  if (rt_is_null_pointer(y, "y", "rt_pg_get_cg_ctr"))
	  return ERROR;
  if (rt_is_null_pointer(x, "x", "rt_pg_get_cg_ctr"))
	  return ERROR;

  if (cg == RT_CGA ) {
    *x = K2read(omni, R_PG_CG_AX);
    *y = K2read(omni, R_PG_CG_AY);
    *z = K2read(omni, R_PG_CG_AZ);
  }
  else if (cg == RT_CGB) {
    *x = K2read(omni, R_PG_CG_BX);
    *y = K2read(omni, R_PG_CG_BY);
    *z = K2read(omni, R_PG_CG_BZ);
  }
  else if (cg == RT_CGC) {
    *x = K2read(omni, R_PG_CG_CX);
    *y = K2read(omni, R_PG_CG_CY);
    *z = K2read(omni, R_PG_CG_CZ);
  }
  else if (cg == RT_CGD) {
    *x = K2read(omni, R_PG_CG_DX);
    *y = K2read(omni, R_PG_CG_DY);
    *z = K2read(omni, R_PG_CG_DZ);
  }
  else if (cg == RT_CGE) {
    *x = K2read(omni, R_PG_CG_EX);
    *y = K2read(omni, R_PG_CG_EY);
    *z = K2read(omni, R_PG_CG_EZ);
  }
  else {
    *x = K2read(omni, R_PG_CG_FX);
    *y = K2read(omni, R_PG_CG_FY);
    *z = K2read(omni, R_PG_CG_FZ);
  }

  return OK ;
}


STATUS
rt_pg_set_cg_ena(UINT omni, UINT cg, UINT z, UINT y, UINT x) 
{
  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_cg_ena"))
	  return ERROR;
  if (!rt_is_valid_cg(TRUE, cg, "rt_pg_set_cg_ena"))
	  return ERROR;
  if (!rt_is_valid_seg_value(z, M_PG_CG_EN_AZ, "z", "rt_pg_set_cg_ena"))
	  return ERROR;	
  if (!rt_is_valid_seg_value(y, M_PG_CG_EN_AY, "y", "rt_pg_set_cg_ena"))
	  return ERROR;	
  if (!rt_is_valid_seg_value(x, M_PG_CG_EN_AX, "x", "rt_pg_set_cg_ena"))
      return ERROR;

  if (cg & RT_CGA) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_EN_AX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_EN_AY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_EN_AZ, z);
  }

  if (cg & RT_CGB) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_EN_BX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_EN_BY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_EN_BZ, z);
  }

  if (cg & RT_CGC) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_EN_CX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_EN_CY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_EN_CZ, z);
  }

  if (cg & RT_CGD) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_EN_DX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_EN_DY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_EN_DZ, z);
  }

  if (cg & RT_CGE) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_EN_EX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_EN_EY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_EN_EZ, z);
  }

  if (cg & RT_CGF) {
    if (x != CG_NULL) K2write(omni, R_PG_CG_EN_FX, x);
    if (y != CG_NULL) K2write(omni, R_PG_CG_EN_FY, y);
    if (z != CG_NULL) K2write(omni, R_PG_CG_EN_FZ, z);
  }

  return OK;
}


static BOOL rt_is_valid_cg(BOOL isSetFunc, UINT cg, 
				const char *funcName)
{
	if (!(isSetFunc ? RT_cg_SET_VALID : RT_cg_GET_VALID)) {
		printf("RT_ERROR > %s: cg invalid\n", funcName);
		return (FALSE);
	}

	return (TRUE);
}


static BOOL rt_is_valid_seg_value(UINT reg_value, UINT max_value, 
				const char *reg_valueName, const char *funcName)
{
	if ((reg_value > max_value) && (reg_value != CG_NULL)) {
		printf("RT_ERROR > %s: %s = %u is an invalid value\n", 
			funcName, reg_valueName, reg_value); 
		return (FALSE);
	}
	return (TRUE);
}
