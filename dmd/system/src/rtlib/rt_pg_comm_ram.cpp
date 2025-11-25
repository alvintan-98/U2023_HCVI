/******************************************************************
 *  Module:     rt_pg_comm_ram.c
 *  Author:     Lisa Xiang
 *				Creatd on 5/23/2001
 *  	        Copyright 2001, Credence System, Inc.
 *  Purpose:    This file contains the run time library for 
 *				communication RAM.
 ******************************************************************/

#include "rt_pg_internal.h"
#include "rt_pg.h"
#include "rt_i960.h"


STATUS 
rt_pg_clear_comm_ram(UINT omni) 
{
  UINT i;
  UINT pData[S_PG_COM_RAM0];

  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_clear_comm_ram"))
	  return ERROR;

  for (i=0; i<S_PG_COM_RAM0; i++) {
    pData[i] = 0;
  }

  K2burstwrite(omni, R_PG_COM_RAM0, 0, S_PG_COM_RAM0, pData);
  K2burstwrite(omni, R_PG_COM_RAM1, 0, S_PG_COM_RAM0, pData);

  return OK;
}

