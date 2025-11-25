/* File Name: rt_pg_hist.c 
 * Author: Jose Phan
 * Date: 5/22/2001
 * 
 *  
 */

#include "system/src/rtlib/rt_pg_internal.h"
#include "rt_system.h"
#include "rt_pg.h"
#include "rt_i960.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

UINT g_hist_stop_cyc_cnt; /*global variable for showbitz to access the stop cycle counter*/

STATUS rt_hist_set_arm_en(UINT omni, UINT arm, UINT arm_en)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_arm_en"))
		return ERROR;
	if (!rt_is_valid_value(arm, RT_HIST_ARM_ALL, "arm", "rt_hist_set_arm_en"))
		return ERROR;	
	if (!rt_is_valid_value(arm_en, RT_HIST_ARM_ALL, "arm_en", "rt_hist_set_arm_en"))
		return ERROR;	
	if (arm==0) {
		printf("rt_hist_set_arm_en: arm = 0 invalid\n");
		return ERROR;
	}

	if (arm & RT_HIST_ARM_LC0) 
		K2write(omni, R_PG_ARM_LC0_EN, (arm_en & RT_HIST_ARM_LC0) ? 1 : 0);

	if (arm & RT_HIST_ARM_LC1) 
		K2write(omni, R_PG_ARM_LC1_EN, (arm_en & RT_HIST_ARM_LC1) ? 1 : 0);

	if (arm & RT_HIST_ARM_LC2) 
		K2write(omni, R_PG_ARM_LC2_EN, (arm_en & RT_HIST_ARM_LC2) ? 1 : 0);

	if (arm & RT_HIST_ARM_LC3) 
		K2write(omni, R_PG_ARM_LC3_EN, (arm_en & RT_HIST_ARM_LC3) ? 1 : 0);

	if (arm & RT_HIST_ARM_URAM_ADDR) 
		K2write(omni, R_PG_ARM_URAM_EN, (arm_en & RT_HIST_ARM_URAM_ADDR) ? 1 : 0);

	if (arm & RT_HIST_ARM_RPT)
		K2write(omni, R_PG_ARM_RPT_EN, (arm_en & RT_HIST_ARM_RPT) ? 1 : 0);

	if (arm & RT_HIST_ARM_CCTR)
		K2write(omni, R_PG_ARM_CYC_EN, (arm_en & RT_HIST_ARM_CCTR) ? 1 : 0);

	if (arm & RT_HIST_ARM_REF) 
		K2write(omni, R_PG_ARM_REF_EN, (arm_en & RT_HIST_ARM_REF) ? 1 : 0);

	if (arm & RT_HIST_ARM_STACK) 
		K2write(omni, R_PG_ARM_STK_EN, (arm_en & RT_HIST_ARM_STACK) ? 1 : 0);

	if (arm & RT_HIST_ARM_LVM_ADDR) 
		K2write(omni, R_PG_ARM_LVM_ADD_EN, (arm_en & RT_HIST_ARM_LVM_ADDR) ? 1 : 0);

	if (arm & RT_HIST_ARM_MATCH) 
		K2write(omni, R_PG_ARM_MAT_EN, (arm_en & RT_HIST_ARM_MATCH) ? 1 : 0);

	if (arm & RT_HIST_ARM_LVM_CCTR) 
		K2write(omni, R_PG_ARM_LVM_CYC_EN, (arm_en & RT_HIST_ARM_LVM_CCTR) ? 1 : 0);

	if (arm & RT_HIST_ARM_ADDR_M) 
		K2write(omni, R_PG_ARM_ADD_M_EN, (arm_en & RT_HIST_ARM_ADDR_M) ? 1 : 0);

	if (arm & RT_HIST_ARM_ADDR_N) 
		K2write(omni, R_PG_ARM_ADD_N_EN, (arm_en & RT_HIST_ARM_ADDR_N) ? 1 : 0);

	if (arm & RT_HIST_ARM_DATA_M) 
		K2write(omni, R_PG_ARM_DAT_M_EN, (arm_en & RT_HIST_ARM_DATA_M) ? 1 : 0);

	if (arm & RT_HIST_ARM_DATA_N) 
		K2write(omni, R_PG_ARM_DAT_N_EN, (arm_en & RT_HIST_ARM_DATA_N) ? 1 : 0);

	return OK;
}


STATUS rt_hist_set_arm_val(UINT omni, UINT arm, UINT64 *arm_val)
{
	UINT i=0;

	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_arm_val"))
		return ERROR;
	if (!rt_is_valid_value(arm, RT_HIST_ARM_ALL, "arm", "rt_hist_set_arm_val"))
		return ERROR;	
	if (rt_is_null_pointer((UINT *) arm_val, "arm_val", "rt_hist_set_arm_val")) 
		return ERROR;
	if (arm==0) {
		printf("rt_hist_set_arm_val: arm = 0 invalid\n");
		return ERROR;
	}

	if (arm & RT_HIST_ARM_LC0) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_LC0_CMP, "RT_HIST_ARM_LC0", "rt_hist_set_arm_val"))
			return ERROR;	
		K2write(omni, R_PG_ARM_LC0_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LC1) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_LC1_CMP, "RT_HIST_ARM_LC1", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_LC1_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LC2) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_LC2_CMP, "RT_HIST_ARM_LC2", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_LC2_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LC3) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_LC3_CMP, "RT_HIST_ARM_LC3", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_LC3_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_URAM_ADDR) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_URAM_CMP, "RT_HIST_ARM_URAM_ADDR", "rt_hist_set_arm_val"))
			return ERROR;	
		K2write(omni, R_PG_ARM_URAM_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_RPT) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_RPT_CMP, "RT_HIST_ARM_RPT", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_RPT_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_CCTR) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_CYC_CMP, "RT_HIST_ARM_CCTR", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_CYC_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_REF) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_REF_CMP, "RT_HIST_ARM_REF", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_REF_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_STACK) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_STK_CMP, "RT_HIST_ARM_STACK", "rt_hist_set_arm_val"))
			return ERROR;	
		K2write(omni, R_PG_ARM_STK_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LVM_ADDR) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_LVM_ADD_CMP, "RT_HIST_ARM_LVM_ADDR", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_LVM_ADD_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_MATCH) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_MAT_CMP, "RT_HIST_ARM_MATCH", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_MAT_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LVM_CCTR) {
		if (!rt_is_valid_value64(arm_val[i], M_PG_ARM_LVM_CYC_CMP, "RT_HIST_ARM_LVM_CCTR", "rt_hist_set_arm_val"))
			return ERROR;
		K2write(omni, R_PG_ARM_LVM_CYC_CMP, (UINT) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_ADDR_M) {
		if (!rt_is_valid_value64(arm_val[i], UCONST64 (0xffffffffff), "RT_HIST_ARM_ADDR_M", "rt_hist_set_arm_val"))
			return ERROR;	
		K2write(omni, R_PG_ARM_ADD_M_CMP0, (UINT) arm_val[i]);
		K2write(omni, R_PG_ARM_ADD_M_CMP1, (UINT) (arm_val[i]>>32));
		++i;
	}

	if (arm & RT_HIST_ARM_ADDR_N) {
		// cko
		//if (!rt_is_valid_value64(arm_val[i], UCONST64 (0xffffffffff), "RT_HIST_ARM_ADDR_N", "rt_hist_set_arm_val"))
		//	return ERROR;	
		K2write(omni, R_PG_ARM_ADD_N_CMP0, (UINT) arm_val[i]);
		K2write(omni, R_PG_ARM_ADD_N_CMP1, (UINT) (arm_val[i]>>32));
		++i;
	}

	if (arm & RT_HIST_ARM_DATA_M) {
		if (!rt_is_valid_value64(arm_val[i], UCONST64 (0xfffffffff), "RT_HIST_ARM_DATA_M", "rt_hist_set_arm_val"))
			return ERROR;		
		K2write(omni, R_PG_ARM_DAT_M_CMP0, (UINT) arm_val[i]);
		K2write(omni, R_PG_ARM_DAT_M_CMP1, (UINT) (arm_val[i]>>32));
		++i;
	}

	if (arm & RT_HIST_ARM_DATA_N) {
		if (!rt_is_valid_value64(arm_val[i], UCONST64 (0xfffffffff), "RT_HIST_ARM_DATA_N", "rt_hist_set_arm_val"))
			return ERROR;	
		K2write(omni, R_PG_ARM_DAT_N_CMP0, (UINT) arm_val[i]);
		K2write(omni, R_PG_ARM_DAT_N_CMP1, (UINT) (arm_val[i]>>32));
	}

	return OK;
}


STATUS rt_hist_set_trig_en(UINT omni, UINT trig, UINT trig_en)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_trig_en"))
		return ERROR;
	if (!rt_is_valid_value(trig, RT_HIST_TRIG_ALL, "trig", "rt_hist_set_trig_en"))
		return ERROR;	
	if (!rt_is_valid_value(trig_en, RT_HIST_TRIG_ALL, "trig_en", "rt_hist_set_trig_en"))
		return ERROR;	
	if (trig==0) {
		printf("rt_hist_set_trig_en: trig = 0 invalid\n"); 
		return ERROR;
	}

	if (trig & RT_HIST_TRIG_LC0) 
		K2write(omni, R_PG_TRIG_LC0_EN, (trig_en & RT_HIST_TRIG_LC0) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LC1) 
		K2write(omni, R_PG_TRIG_LC1_EN, (trig_en & RT_HIST_TRIG_LC1) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LC2) 
		K2write(omni, R_PG_TRIG_LC2_EN, (trig_en & RT_HIST_TRIG_LC2) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LC3) 
		K2write(omni, R_PG_TRIG_LC3_EN, (trig_en & RT_HIST_TRIG_LC3) ? 1 : 0);

	if (trig & RT_HIST_TRIG_URAM_ADDR) 
		K2write(omni, R_PG_TRIG_URAM_EN, (trig_en & RT_HIST_TRIG_URAM_ADDR) ? 1 : 0);

	if (trig & RT_HIST_TRIG_RPT)
		K2write(omni, R_PG_TRIG_RPT_EN, (trig_en & RT_HIST_TRIG_RPT) ? 1 : 0);

	if (trig & RT_HIST_TRIG_CCTR)
		K2write(omni, R_PG_TRIG_CYC_EN, (trig_en & RT_HIST_TRIG_CCTR) ? 1 : 0);

	if (trig & RT_HIST_TRIG_REF) 
		K2write(omni, R_PG_TRIG_REF_EN, (trig_en & RT_HIST_TRIG_REF) ? 1 : 0);

	if (trig & RT_HIST_TRIG_STACK) 
		K2write(omni, R_PG_TRIG_STK_EN, (trig_en & RT_HIST_TRIG_STACK) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LVM_ADDR) 
		K2write(omni, R_PG_TRIG_LVM_ADD_EN, (trig_en & RT_HIST_TRIG_LVM_ADDR) ? 1 : 0);

	if (trig & RT_HIST_TRIG_MATCH) 
		K2write(omni, R_PG_TRIG_MAT_EN, (trig_en & RT_HIST_TRIG_MATCH) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LVM_CCTR) 
		K2write(omni, R_PG_TRIG_LVM_CYC_EN, (trig_en & RT_HIST_TRIG_LVM_CCTR) ? 1 : 0);

	if (trig & RT_HIST_TRIG_ADDR_M) 
		K2write(omni, R_PG_TRIG_ADD_M_EN, (trig_en & RT_HIST_TRIG_ADDR_M) ? 1 : 0);

	if (trig & RT_HIST_TRIG_ADDR_N) 
		K2write(omni, R_PG_TRIG_ADD_N_EN, (trig_en & RT_HIST_TRIG_ADDR_N) ? 1 : 0);

	if (trig & RT_HIST_TRIG_DATA_M) 
		K2write(omni, R_PG_TRIG_DAT_M_EN, (trig_en & RT_HIST_TRIG_DATA_M) ? 1 : 0);

	if (trig & RT_HIST_TRIG_DATA_N) 
		K2write(omni, R_PG_TRIG_DAT_N_EN, (trig_en & RT_HIST_TRIG_DATA_N) ? 1 : 0);

	if (trig & RT_HIST_TRIG_SF) 
		K2write(omni, R_PG_TRIG_SF_EN, (trig_en & RT_HIST_TRIG_SF) ? 1 : 0);

	return OK;
}


STATUS rt_hist_set_trig_val(UINT omni, UINT trig, UINT64 *trig_val)
{
	UINT i=0;

	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_trig_val"))
		return ERROR;
	if (!rt_is_valid_value(trig, RT_HIST_TRIG_ALL, "trig", "rt_hist_set_trig_val"))
		return ERROR;	
	if (rt_is_null_pointer((UINT *) trig_val, "trig_val", "rt_hist_set_trig_val")) 
		return ERROR;
	if (trig==0) {
		printf("rt_hist_set_trig_val: trig = 0 invalid\n");
		return ERROR;
	}

	if (trig & RT_HIST_TRIG_LC0) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_LC0_CMP, "RT_HIST_TRIG_LC0", "rt_hist_set_trig_val"))
			return ERROR;	
		K2write(omni, R_PG_TRIG_LC0_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LC1) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_LC1_CMP, "RT_HIST_TRIG_LC1", "rt_hist_set_trig_val"))
			return ERROR;
		K2write(omni, R_PG_TRIG_LC1_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LC2) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_LC2_CMP, "RT_HIST_TRIG_LC2", "rt_hist_set_trig_val"))
			return ERROR;
		K2write(omni, R_PG_TRIG_LC2_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LC3) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_LC3_CMP, "RT_HIST_TRIG_LC3", "rt_hist_set_trig_val"))
			return ERROR;
		K2write(omni, R_PG_TRIG_LC3_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_URAM_ADDR) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_URAM_CMP, "RT_HIST_TRIG_URAM_ADDR", "rt_hist_set_trig_val"))
			return ERROR;	
		K2write(omni, R_PG_TRIG_URAM_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_RPT) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_RPT_CMP, "RT_HIST_TRIG_RPT", "rt_hist_set_trig_val"))
			return ERROR;
		K2write(omni, R_PG_TRIG_RPT_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_CCTR) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_CYC_CMP, "RT_HIST_TRIG_CCTR", "rt_hist_set_trig_val"))
			return ERROR;
		K2write(omni, R_PG_TRIG_CYC_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_REF) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_REF_CMP, "RT_HIST_TRIG_REF", "rt_hist_set_trig_val"))
			return ERROR;
		K2write(omni, R_PG_TRIG_REF_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_STACK) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_STK_CMP, "RT_HIST_TRIG_STACK", "rt_hist_set_trig_val"))
			return ERROR;	
		K2write(omni, R_PG_TRIG_STK_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LVM_ADDR) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_LVM_ADD_CMP, "RT_HIST_TRIG_LVM_ADDR", "rt_hist_set_trig_val"))
			return ERROR;
		K2write(omni, R_PG_TRIG_LVM_ADD_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_MATCH) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_MAT_CMP, "RT_HIST_TRIG_MATCH", "rt_hist_set_trig_val"))
			return ERROR;	
		K2write(omni, R_PG_TRIG_MAT_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LVM_CCTR) {
		if (!rt_is_valid_value64(trig_val[i], M_PG_TRIG_LVM_CYC_CMP, "RT_HIST_TRIG_LVM_CCTR", "rt_hist_set_trig_val"))
			return ERROR;
		K2write(omni, R_PG_TRIG_LVM_CYC_CMP, (UINT) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_ADDR_M) {
		if (!rt_is_valid_value64(trig_val[i], UCONST64 (0xffffffffff), "RT_HIST_TRIG_ADDR_M", "rt_hist_set_trig_val"))
			return ERROR;	
		K2write(omni, R_PG_TRIG_ADD_M_CMP0, (UINT) trig_val[i]);
		K2write(omni, R_PG_TRIG_ADD_M_CMP1, (UINT) (trig_val[i]>>32));
		++i;
	}

	if (trig & RT_HIST_TRIG_ADDR_N) {
		if (!rt_is_valid_value64(trig_val[i], UCONST64 (0xffffffffff), "RT_HIST_TRIG_ADDR_N", "rt_hist_set_trig_val"))
			return ERROR;	
		K2write(omni, R_PG_TRIG_ADD_N_CMP0, (UINT) trig_val[i]);
		K2write(omni, R_PG_TRIG_ADD_N_CMP1, (UINT) (trig_val[i]>>32));
		++i;
	}

	if (trig & RT_HIST_TRIG_DATA_M) {
		if (!rt_is_valid_value64(trig_val[i], UCONST64 (0xfffffffff), "RT_HIST_TRIG_DATA_M", "rt_hist_set_trig_val"))
			return ERROR;	
		K2write(omni, R_PG_TRIG_DAT_M_CMP0, (UINT) trig_val[i]);
		K2write(omni, R_PG_TRIG_DAT_M_CMP1, (UINT) (trig_val[i]>>32));
		++i;
	}

	if (trig & RT_HIST_TRIG_DATA_N) {
		if (!rt_is_valid_value64(trig_val[i], UCONST64 (0xfffffffff), "RT_HIST_TRIG_DATA_N", "rt_hist_set_trig_val"))
			return ERROR;	
		K2write(omni, R_PG_TRIG_DAT_N_CMP0, (UINT) trig_val[i]);
		K2write(omni, R_PG_TRIG_DAT_N_CMP1, (UINT) (trig_val[i]>>32));
	}

	return OK;
}


STATUS rt_hist_set_ctrl(UINT omni, RtHistCtrl ctrl)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_ctrl"))
		return ERROR;
	if (!rt_is_valid_value(ctrl.stop_cyc_cnt, M_PG_HST_STOP_CNTR, "ctrl.stop_cyc_cnt", "rt_hist_set_ctrl"))
		return ERROR;	

	g_hist_stop_cyc_cnt=ctrl.stop_cyc_cnt; /*assign to global variable for showbitz*/

	K2write(omni, R_PG_HST_STOP_CNTR, ctrl.stop_cyc_cnt);
	K2write(omni, R_PG_ARM_MOD, ctrl.arm_first_cyc ? 1 : 0);
	K2write(omni, R_PG_TRIG_MOD, ctrl.trig_first_cyc ? 1 : 0);
	K2write(omni, R_PG_HST_MOD_STV, ctrl.stv_on ? 1 : 0);
	K2write(omni, R_PG_HST_MOD_SOF, ctrl.sof_on ? 1 : 0);
	
	/*all tg channels are set the same for each edge*/
	rt_vp_set_vp(RT_VP_ALL_CH);
	K2write(OMNI, R_TG_A_HST_MOD, ctrl.tga_exp ? 1 : 0);
	K2write(OMNI, R_TG_B_HST_MOD, ctrl.tgb_exp ? 1 : 0);
	K2write(OMNI, R_TG_C_HST_MOD, ctrl.tgc_exp ? 1 : 0);
	K2write(OMNI, R_TG_D_HST_MOD, ctrl.tgd_exp ? 1 : 0);
	rt_pg_set_null_vp();

	K2write(omni, R_PG_REF_HI16, ctrl.ref_sel_16bit ? 1 : 0);

	return OK;
}


STATUS rt_hist_set_arm_first_cyc(UINT omni, BOOL first_cyc)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_arm_first_cyc"))
		return ERROR;

	K2write(omni, R_PG_ARM_MOD, first_cyc ? 1 : 0);

	return OK;
}


STATUS rt_hist_set_trig_first_cyc(UINT omni, BOOL first_cyc)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_trig_first_cyc"))
		return ERROR;

	K2write(omni, R_PG_TRIG_MOD, first_cyc ? 1 : 0);

	return OK;
}


STATUS rt_hist_set_cyc_ctr(UINT omni, UINT cyc_cnt)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_cyc_ctr"))
		return ERROR;
	if (!rt_is_valid_value(cyc_cnt, M_PG_HST_STOP_CNTR, "cyc_cnt", "rt_hist_set_cyc_ctr"))
		return ERROR;	

	g_hist_stop_cyc_cnt=cyc_cnt; /*assign to global variable for showbitz*/

	K2write(omni, R_PG_HST_STOP_CNTR, cyc_cnt);

	return OK;
}


STATUS rt_hist_clear(UINT omni)
{
	UINT data[S_PG_HST_RAM_ALL];
	UINT i;

	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_clear"))
		return ERROR;

	for (i=0; i<S_PG_HST_RAM_ALL; ++i)
		data[i]=0; /*prepare an x-element array of all 0's*/

	K2burstwrite(omni, R_PG_HST_RAM_ALL, 0, S_PG_HST_RAM_ALL, data);
	
	/*set vp to all channels*/
	rt_vp_set_vp(RT_VP_ALL_CH); 
	K2burstwrite(omni, R_TG_HST_RAM, 0, S_TG_HST_RAM, data);
	rt_pg_set_null_vp();

	return OK;
} 


STATUS rt_hist_set_addr(UINT omni, UINT addr)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_hist_set_addr"))
		return ERROR;
	if (!rt_is_valid_value(addr, M_PG_HST_ADD, "addr", "rt_hist_set_addr"))
		return ERROR;	

	K2write(omni, R_PG_HST_ADD, addr);
	K2write(omni, R_TG_HST_ADD, addr);

	return OK;
} 


STATUS rt_hist_get_pg(UINT omni, UINT histPg, UINT startaddr, UINT endaddr, UINT *datalist)
{
	UINT size=endaddr - startaddr + 1; /*number of locations per history ram resource*/
	UINT cur_loc=0;

	if (!rt_is_valid_omni(FALSE, omni, "rt_hist_get_pg"))
		return ERROR;
	if (!rt_is_valid_resource(TRUE, histPg, "histPg", RT_HIST_PG_ALL, "rt_hist_get_pg"))
		return ERROR;	
	if (!rt_is_valid_ram_offsets(startaddr, endaddr, S_PG_HST_LC0, " rt_hist_get_pg"))
		return ERROR;
	if (rt_is_null_pointer(datalist, "datalist", "rt_hist_get_pg")) 
		return ERROR;

	if (histPg & RT_HIST_CCTR) {
		K2burstread(omni, R_PG_HST_CYC_CNTR, startaddr, size, datalist);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_LC0) {
		K2burstread(omni, R_PG_HST_LC0, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_LC1) {
		K2burstread(omni, R_PG_HST_LC1, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_LC2) {
		K2burstread(omni, R_PG_HST_LC2, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_LC3) {
		K2burstread(omni, R_PG_HST_LC3, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_RPT) {
		K2burstread(omni, R_PG_HST_RPT, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_REF) {
		K2burstread(omni, R_PG_HST_REF, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_LVM_ADDR) {
		K2burstread(omni, R_PG_HST_LVM_ADD, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_LVM_CCTR) {
		K2burstread(omni, R_PG_HST_LVM_CYC, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_MATCH_URAM) {
		K2burstread(omni, R_PG_HST_MAT_URAM, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_DATA0) {
		K2burstread(omni, R_PG_HST_DAT0, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_DATA1) {
		K2burstread(omni, R_PG_HST_DAT1, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_DATA2) {
		K2burstread(omni, R_PG_HST_DAT2, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}

	if (histPg & RT_HIST_DATA3) {
		K2burstread(omni, R_PG_HST_DAT3, startaddr, size, datalist + cur_loc);
		cur_loc += size; 
	}
	
	if (histPg & RT_HIST_DATA4) {
		K2burstread(omni, R_PG_HST_DAT4, startaddr, size, datalist + cur_loc);
	}

	return OK;
}


