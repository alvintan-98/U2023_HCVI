/******************************************************************
 *  Module:     rt_pg_emu.c
 *  Author:     Lisa Xiang
 *				Creatd on 1/24/2002
 *  	        Copyright 2002, Credence System, Inc.
 *  Purpose:    This file contains the run time functions for OMNI 
 *              EMU Controller.
 ******************************************************************/

#include <stdio.h>
#include "rt_pg_internal.h"
#include "rt_pg.h"
#include "rt_i960.h"

#define MAX_DBM_ADD_MX_IN	40
#define MAX_ECR_ADD_MX_IN	40
#define MAX_DBM0_DGM		3
#define MAX_DBM0_DGN		3
#define MAX_DBM1_DGM		3
#define MAX_DBM1_DGN		3
#define MAX_LVM_M			3
#define MAX_LVM_N			3
#define MAX_LVM_O			3
#define MAX_LVM_P			3

/* -------------------------------------------- 
              Address Control 
   -------------------------------------------- */
STATUS 
rt_pg_set_emu_addr_main_mod(UINT omni, RtEmuMod mod)
{
  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_emu_addr_main_mod"))
	  return ERROR;

  if (!rt_is_valid_value((UINT) mod, RT_EMU_MOD_ECR, "mod", 
	         "rt_pg_set_emu_addr_main_mod"))
	  return ERROR;
	
  K2write(omni, R_PG_EM_MAIN_ADD_MOD, mod);

  return OK;
}
STATUS 
rt_pg_set_emu_addr_alt_mod(UINT omni, RtEmuMod mod)
{
  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_emu_addr_alt_mod"))
	  return ERROR;

  if (!rt_is_valid_value((UINT) mod, RT_EMU_MOD_ECR, "mod", 
	          "rt_pg_set_emu_addr_alt_mod"))
	  return ERROR;
	
  K2write(omni, R_PG_EM_ALT_ADD_MOD, mod);

  return OK;
}
/* -------------------------------------------- 
              Fset/Tset Control 
   -------------------------------------------- */

STATUS 
rt_pg_set_emu_ftset_sel(UINT omni, UINT cfg, BOOL emu1)
{
  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_emu_ftset_sel"))
	  return ERROR;

    if (!rt_is_valid_resource(TRUE, cfg, "cfg", RT_EMU_CFG_ALL, 
	         "rt_pg_set_emu_ftset_sel"))
	  return ERROR;
	
  if (cfg & RT_EMU_CFG0)
	  K2write(omni, R_PG_EM_FF_ES_MX0, emu1? 1 : 0);

  if (cfg & RT_EMU_CFG1)
	  K2write(omni, R_PG_EM_FF_ES_MX1, emu1? 1 : 0);

  if (cfg & RT_EMU_CFG2)
	  K2write(omni, R_PG_EM_FF_ES_MX2, emu1? 1 : 0);

  if (cfg & RT_EMU_CFG3)
	  K2write(omni, R_PG_EM_FF_ES_MX3, emu1? 1 : 0);

  return OK;
}
/* -------------------------------------------- 
              Data Control 
   -------------------------------------------- */

STATUS 
rt_pg_set_emu_data_main_mod(UINT omni, RtEmu emu, RtEmuMod mod)
{
  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_emu_data_main_mod"))
	  return ERROR;

  if (!rt_is_valid_resource(TRUE, emu, "emu", RT_EMU_ALL, 
	         "rt_pg_set_emu_data_main_mod"))
	  return ERROR;

  if (!rt_is_valid_value((UINT) mod, RT_EMU_MOD_ECR, "mod", 
	         "rt_pg_set_emu_data_main_mod"))
      return ERROR;

  if (emu & RT_EMU0)
      K2write(omni, R_PG_EM0_MAIN_DAT_MOD, mod);

  if (emu & RT_EMU1)
      K2write(omni, R_PG_EM1_MAIN_DAT_MOD, mod);

  return OK;
}
STATUS 
rt_pg_set_emu_data_alt_mod(UINT omni, RtEmu emu, RtEmuMod mod)
{
  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_emu_data_alt_mod"))
	  return ERROR;

  if (!rt_is_valid_resource(TRUE, emu, "emu", RT_EMU_ALL, 
	         "rt_pg_set_emu_data_alt_mod"))
	  return ERROR;

  if (!rt_is_valid_value((UINT) mod, RT_EMU_MOD_ECR, "mod", 
	         "rt_pg_set_emu_data_alt_mod"))
      return ERROR;

  if (emu & RT_EMU0)
      K2write(omni, R_PG_EM0_ALT_DAT_MOD, mod);

  if (emu & RT_EMU1)
      K2write(omni, R_PG_EM1_ALT_DAT_MOD, mod);

  return OK;
}
STATUS 
rt_pg_set_emu_data_mux_lvm(UINT omni, UINT cfg, RtEmuDataMuxLvm sel)
{
  if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_emu_data_mux_lvm"))
	  return ERROR;

  if (!rt_is_valid_resource(TRUE, cfg, "cfg", RT_EMU_CFG_ALL, 
	         "rt_pg_set_emu_data_mux_lvm"))
	  return ERROR;
	
  if (!rt_is_valid_value(sel.lvm_m, MAX_LVM_M, "sel.lvm_m", 
	         "rt_pg_set_emu_data_mux_lvm"))
	  return ERROR;

  if (!rt_is_valid_value(sel.lvm_n, MAX_LVM_N, "sel.lvm_n", 
	         "rt_pg_set_emu_data_mux_lvm"))
	  return ERROR;

  if (!rt_is_valid_value(sel.lvm_o, MAX_LVM_O, "sel.lvm_o", 
	         "rt_pg_set_emu_data_mux_lvm"))
	  return ERROR;

  if (!rt_is_valid_value(sel.lvm_p, MAX_LVM_P, "sel.lvm_p", 
	         "rt_pg_set_emu_data_mux_lvm"))
	  return ERROR;

  if (cfg & RT_EMU_CFG0) {
      K2write(omni, R_PG_EM_LVM_M_MX0, sel.lvm_m);
      K2write(omni, R_PG_EM_LVM_N_MX0, sel.lvm_n);
      K2write(omni, R_PG_EM_LVM_O_MX0, sel.lvm_o);
      K2write(omni, R_PG_EM_LVM_P_MX0, sel.lvm_p);
  }

  if (cfg & RT_EMU_CFG1) {
      K2write(omni, R_PG_EM_LVM_M_MX1, sel.lvm_m);
      K2write(omni, R_PG_EM_LVM_N_MX1, sel.lvm_n);
      K2write(omni, R_PG_EM_LVM_O_MX1, sel.lvm_o);
      K2write(omni, R_PG_EM_LVM_P_MX1, sel.lvm_p);
  }

  if (cfg & RT_EMU_CFG2) {
      K2write(omni, R_PG_EM_LVM_M_MX2, sel.lvm_m);
      K2write(omni, R_PG_EM_LVM_N_MX2, sel.lvm_n);
      K2write(omni, R_PG_EM_LVM_O_MX2, sel.lvm_o);
      K2write(omni, R_PG_EM_LVM_P_MX2, sel.lvm_p);
  }

  if (cfg & RT_EMU_CFG3) {
      K2write(omni, R_PG_EM_LVM_M_MX3, sel.lvm_m);
      K2write(omni, R_PG_EM_LVM_N_MX3, sel.lvm_n);
      K2write(omni, R_PG_EM_LVM_O_MX3, sel.lvm_o);
      K2write(omni, R_PG_EM_LVM_P_MX3, sel.lvm_p);
  }

  return OK;
}
STATUS 
rt_pg_set_emu_xae_en(UINT omni, BOOL xae_en)
{
    if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_emu_xae_en"))
		  return ERROR;
		
    K2write(omni, R_PG_K2_XA, xae_en? 1 : 0);

    return OK;
}
