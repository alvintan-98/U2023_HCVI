/**********************************************************************
 * Module:   chk_pg_rdbk.c
 *
 * Purpose:  This file contains the readback functions for resources on
 *           OMNI and MC that the diags can call.
 *
 * Notes:
 *           1. For registers that have more than 32 bits, LSBs are
 *              datalog'ed first, then MSBs.
 *           2. Can we have dlg_btest64() to take UINT64 act/exp???
 *
 **********************************************************************/

#include <stdarg.h>
#include <stdio.h>
#include "cd_pg.h"


/**********************************************************************
 *             Interrupt Request
 **********************************************************************/

/*
 * chk_pg_rdbk_ir_reg
 * ------------------
 */

void chk_pg_rdbk_ir_reg(UINT omni, UINT exp)
{
	UINT data;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Interrupt Request Register");
	pRT->w_rt_pg_get_ir_reg(omni, &data);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_IR_REG, data, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_ir_out
 * ------------------
 */

void chk_pg_rdbk_ir_out(UINT omni, UINT exp)
{
	UINT data;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Interrupt Request Output");
	pRT->w_rt_pg_get_ir_out(omni, &data);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_IR_REG, data, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_bif_local_ir
 * ------------------------
 */
#if 0   // gls  03-31-2004  There is no BIF in Diamond.
void chk_pg_rdbk_bif_local_ir(UINT bif, UINT exp)
{
	chk_pg_mask_rdbk_bif_local_ir(bif, exp, M_BIF_LC_INTR_REG);
}

void chk_pg_mask_rdbk_bif_local_ir(UINT bif, UINT exp, UINT mask)
{
	UINT data;

    /* lisa  03-04-2004 
	if (g_tester_mapped==FALSE && CfgGetSysInfo(CFG_KSIMBIF)==FALSE) {
		return;
	}
    */
	dlg_hdr(HDR2|CD_SLICE(bif - BIF0), "BIF Local Interrupt Register Mask Read - mask = 0x%x", mask);
	data = pRT->w_K2read(bif, R_BIF_LC_INTR_REG);
	dlg_SetSliceOffset(bif - BIF0);
	dlg_btest(A_BIF_LC_INTR_REG, data&mask, exp&mask);
	TPEIncTestCount(INC_LEL1);
}
#endif

#if 0   // lisa  03-02-2004  There is no ANC in Diamond.
/**********************************************************************
 *             ANC
 **********************************************************************/

/*
 * chk_pg_rdbk_acml_addr
 * ---------------------
 */

void chk_pg_rdbk_acml_addr(UINT omni, UINT exp)
{
	UINT data;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "ANC Accumulator RAM Addr Counter");
	pRT->w_rt_pg_get_anc_stack_addr(omni, &data);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_ANC_ACML_RAM_ADDR, data, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_acml_ovfl
 * ---------------------
 */

void chk_pg_rdbk_acml_ovfl(UINT omni, BOOL exp)
{
	BOOL data;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "ANC Accumulator RAM Overflow");
	pRT->w_rt_pg_get_anc_stack_overflow(omni, &data);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_ANC_ACML_OVFL, (UINT) data, (UINT) exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_acml_ram
 * --------------------
 */

void chk_pg_rdbk_acml_ram(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list)
{
	UINT nElem = endaddr - startaddr + 1;
	UINT *data;
	UINT i, failCnt = 0;

	data = (UINT *)calloc(nElem, sizeof(UINT));

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "ANC Accumulator RAM location 0x%x - 0x%x", startaddr, endaddr);
	pRT->w_K2burstread(omni, R_PG_ANC_ACML_RAM, startaddr, nElem, data);
	dlg_SetSliceOffset(omni - OMNI0);
	for (i = 0; i < nElem; i++) {
		if (data[i] != exp_list[i])
			failCnt++;
		if (failCnt > FAIL_CNT_MAX)
			return;
		dlg_btest(A_PG_ANC_ACML_RAM + startaddr + i, data[i], exp_list[i]);
		TPEIncTestCount(INC_LEL1);
	}

	free(data);
}
#endif

/**********************************************************************
 *             Stop
 **********************************************************************/

/*
 * chk_pg_rdbk_stop_cond
 * ---------------------
 */

void chk_pg_rdbk_stop_cond(UINT omni, UINT exp)
{
	UINT stop_cond;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Stop Condition Register");
	stop_cond = pRT->w_K2read(omni, R_PG_STOP_COND);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_STOP_COND, stop_cond, exp);
	TPEIncTestCount(INC_LEL1);
}

/**********************************************************************
 *             Misc. Counters
 **********************************************************************/

/*
 * chk_pg_rdbk_pc
 * --------------
 */

void chk_pg_rdbk_pc(UINT omni, UINT exp)
{
	UINT pc;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Uram Address");
	pRT->w_rt_pg_get_uram_addr(omni, &pc);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_URAM_ADD, pc, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_cyc_ctr
 * -------------------
 */

void chk_pg_rdbk_cyc_ctr(UINT omni, UINT exp)
{
	UINT cyc_cnt;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Cycle Counter");
	pRT->w_rt_pg_get_cyc_ctr(omni, &cyc_cnt);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_CYC_CNTR, cyc_cnt, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_cyc_cmp
 * -------------------
 */

void chk_pg_rdbk_cyc_cmp(UINT omni, UINT exp)
{
	UINT cyc_cmp;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Cycle Compare Register");
	pRT->w_rt_pg_get_cyc_ctr_cmp(omni, &cyc_cmp);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_CYC_CMP, cyc_cmp, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_rpt_ctr
 * -------------------
 */

void chk_pg_rdbk_rpt_ctr(UINT omni, UINT exp)
{
	UINT rpt_cnt;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Repeat Counter");
	pRT->w_rt_pg_get_rpt_ctr(omni, &rpt_cnt);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_RPT, rpt_cnt, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_lc
 * --------------
 */

void chk_pg_rdbk_lc(UINT omni, UINT lc, UINT exp)
{
	UINT loop_cnt;

	dlg_SetSliceOffset(omni - OMNI0);
	if (lc & RT_LC0) {
		pRT->w_rt_pg_get_loop_ctr(omni, RT_LC0, &loop_cnt);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Loop Counter 0");
		dlg_btest(A_PG_LC0, loop_cnt, exp);
		TPEIncTestCount (INC_LEL1);
	}
	if (lc & RT_LC1) {
		pRT->w_rt_pg_get_loop_ctr(omni, RT_LC1, &loop_cnt);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Loop Counter 1");
		dlg_btest(A_PG_LC1, loop_cnt, exp);
		TPEIncTestCount (INC_LEL1);
	}
	if (lc & RT_LC2) {
		pRT->w_rt_pg_get_loop_ctr(omni, RT_LC2, &loop_cnt);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Loop Counter 2");
		dlg_btest(A_PG_LC2, loop_cnt, exp);
		TPEIncTestCount (INC_LEL1);
	}
	if (lc & RT_LC3) {
		pRT->w_rt_pg_get_loop_ctr(omni, RT_LC3, &loop_cnt);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Loop Counter 3");
		dlg_btest(A_PG_LC3, loop_cnt, exp);
		TPEIncTestCount (INC_LEL1);
	}
}

/*
 * chk_pg_rdbk_ref_pre
 * -------------------
 */

void chk_pg_rdbk_ref_pre(UINT omni, UINT exp)
{
	UINT ref_cnt;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Refresh Preset Register");
	pRT->w_rt_pg_get_ref_cnt(omni, &ref_cnt);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_REF_PRE, ref_cnt, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_ref_add
 * -------------------
 */

void chk_pg_rdbk_ref_add(UINT omni, UINT exp)
{
	UINT ref_addr;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Refresh Address");
	pRT->w_rt_pg_get_ref_addr(omni, &ref_addr);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_REF_ADD, ref_addr, exp);
	TPEIncTestCount(INC_LEL1);
}

/**********************************************************************
 *             Flags
 **********************************************************************/

/*
 * chk_pg_rdbk_flag
 * ----------------
 */

void chk_pg_rdbk_flag(UINT omni, UINT64 exp)
{
	UINT64 flag;

	pRT->w_rt_pg_get_flag(omni, &flag);

	dlg_SetSliceOffset(omni - OMNI0);
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Flag Register 32 LSBs");
	dlg_btest(A_PG_FLG0, (UINT)flag, (UINT)exp);
	TPEIncTestCount(INC_LEL1);

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Flag Register 8 MSBs");
	dlg_btest(A_PG_FLG1, flag >> 32, exp >> 32);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_flag_en
 * -------------------
 */

void chk_pg_rdbk_flag_en(UINT omni, UINT64 exp)
{
	UINT64 flag_en;

	pRT->w_rt_pg_get_flag_en(omni, &flag_en);

	dlg_SetSliceOffset(omni - OMNI0);
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Flag Enable Register 32 LSBs");
	dlg_btest(A_PG_FLG_EN0, (UINT)flag_en, (UINT)exp);
	TPEIncTestCount(INC_LEL1);

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Flag Enable Register 8 MSBs");
	dlg_btest(A_PG_FLG_EN1, flag_en >> 32, exp >> 32);
	TPEIncTestCount(INC_LEL1);
}

/**********************************************************************
 *             Communiction RAM
 **********************************************************************/

/*
 * chk_pg_rdbk_comm
 * ----------------
 */

void chk_pg_rdbk_comm(UINT omni, UINT startaddr, UINT endaddr, 
					  UINT64 *exp_list)
{
	UINT64 comm[S_PGCRAM];
	UINT   nElem = endaddr - startaddr + 1;
	UINT   i;
	UINT   addr;

	pRT->w_rt_pg_get_comm_ram(omni, startaddr, endaddr, comm);
	dlg_SetSliceOffset(omni - OMNI0);
	for (i = 0; i < nElem; i++) {
		addr = A_PG_COM_RAM0 + startaddr + i;
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Comm. RAM Address 0x%x - 32 LSBs", (startaddr + i));
		dlg_btest(addr, (UINT)comm[i], (UINT)exp_list[i]);
		TPEIncTestCount(INC_LEL1);

		addr = A_PG_COM_RAM1 + startaddr + i;
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Comm. RAM Address 0x%x - 8 MSBs", (startaddr + i));
		dlg_btest(addr, comm[i] >> 32, exp_list[i] >> 32);
		TPEIncTestCount(INC_LEL1);
	}
}

/**********************************************************************
 *             Counter Groups
 *             global variables: cg_z, cg_y, cg_x
 **********************************************************************/

static UINT cg_z, cg_y, cg_x;

/*
 * chk_pg_rdbk_cg
 * --------------
 */

void chk_pg_rdbk_cg(UINT omni, UINT cg, UINT64 exp)
{
	dlg_SetSliceOffset(omni - OMNI0);
	if (cg & RT_CGA) {
		pRT->w_rt_pg_get_cg_ctr(omni, RT_CGA, &cg_z, &cg_y, &cg_x);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG AX");
		dlg_btest(A_PG_CG_AX, cg_x, exp & M_PG_CG_AX);
		TPEIncTestCount (INC_LEL1);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG AY");
		dlg_btest(A_PG_CG_AY, cg_y, (exp >> 16) & M_PG_CG_AY);
		TPEIncTestCount (INC_LEL1);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG AZ");
		dlg_btest(A_PG_CG_AZ, cg_z, (exp >> 32) & M_PG_CG_AZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGB) {
		pRT->w_rt_pg_get_cg_ctr(omni, RT_CGB, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG BX");
		dlg_btest(A_PG_CG_BX, cg_x, exp & M_PG_CG_BX);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG BY");
		dlg_btest(A_PG_CG_BY, cg_y, (exp >> 16) & M_PG_CG_BY);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG BZ");
		dlg_btest(A_PG_CG_BZ, cg_z, (exp >> 32) & M_PG_CG_BZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGC) {
		pRT->w_rt_pg_get_cg_ctr(omni, RT_CGC, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG CX");
		dlg_btest(A_PG_CG_CX, cg_x, exp & M_PG_CG_CX);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG CY");
		dlg_btest(A_PG_CG_CY, cg_y, (exp >> 16) & M_PG_CG_CY);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG CZ");
		dlg_btest(A_PG_CG_CZ, cg_z, (exp >> 32) & M_PG_CG_CZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGD) {
		pRT->w_rt_pg_get_cg_ctr(omni, RT_CGD, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG DX");
		dlg_btest(A_PG_CG_DX, cg_x, exp & M_PG_CG_DX);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG DY");
		dlg_btest(A_PG_CG_DY, cg_y, (exp >> 16) & M_PG_CG_DY);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG DZ");
		dlg_btest(A_PG_CG_DZ, cg_z, (exp >> 32) & M_PG_CG_DZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGE) {
		pRT->w_rt_pg_get_cg_ctr(omni, RT_CGE, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG EX");
		dlg_btest(A_PG_CG_EX, cg_x, exp & M_PG_CG_EX);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG EY");
		dlg_btest(A_PG_CG_EY, cg_y, (exp >> 16) & M_PG_CG_EY);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG EZ");
		dlg_btest(A_PG_CG_EZ, cg_z, (exp >> 32) & M_PG_CG_EZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGF) {
		pRT->w_rt_pg_get_cg_ctr(omni, RT_CGF, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG FX");
		dlg_btest(A_PG_CG_FX, cg_x, exp & M_PG_CG_FX);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG FY");
		dlg_btest(A_PG_CG_FY, cg_y, (exp >> 16) & M_PG_CG_FY);
		TPEIncTestCount (INC_LEL1);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG FZ");
		dlg_btest(A_PG_CG_FZ, cg_z, (exp >> 32) & M_PG_CG_FZ);
		TPEIncTestCount (INC_LEL1);
	}
}

/*
 * chk_pg_rdbk_cg_ena
 * ------------------
 */

void chk_pg_rdbk_cg_ena(UINT omni, UINT cg, UINT64 exp)
{
	dlg_SetSliceOffset(omni - OMNI0);
	if (cg & RT_CGA) {
		pRT->w_rt_pg_get_cg_ena(omni, RT_CGA, &cg_z, &cg_y, &cg_x);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG A Enable");
		dlg_btest(A_PG_CG_EN_AX, cg_x, exp & M_PG_CG_EN_AX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_AY, cg_y, (exp >> 16) & M_PG_CG_EN_AY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_AZ, cg_z, (exp >> 32) & M_PG_CG_EN_AZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGB) {
		pRT->w_rt_pg_get_cg_ena(omni, RT_CGB, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG B Enable");
		dlg_btest(A_PG_CG_EN_BX, cg_x, exp & M_PG_CG_EN_BX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_BY, cg_y, (exp >> 16) & M_PG_CG_EN_BY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_BZ, cg_z, (exp >> 32) & M_PG_CG_EN_BZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGC) {
		pRT->w_rt_pg_get_cg_ena(omni, RT_CGC, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG C Enable");
		dlg_btest(A_PG_CG_EN_CX, cg_x, exp & M_PG_CG_EN_CX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_CY, cg_y, (exp >> 16) & M_PG_CG_EN_CY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_CZ, cg_z, (exp >> 32) & M_PG_CG_EN_CZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGD) {
		pRT->w_rt_pg_get_cg_ena(omni, RT_CGD, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG D Enable");
		dlg_btest(A_PG_CG_EN_DX, cg_x, exp & M_PG_CG_EN_DX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_DY, cg_y, (exp >> 16) & M_PG_CG_EN_DY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_DZ, cg_z, (exp >> 32) & M_PG_CG_EN_DZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGE) {
		pRT->w_rt_pg_get_cg_ena(omni, RT_CGE, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG E Enable");
		dlg_btest(A_PG_CG_EN_EX, cg_x, exp & M_PG_CG_EN_EX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_EY, cg_y, (exp >> 16) & M_PG_CG_EN_EY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_EZ, cg_z, (exp >> 32) & M_PG_CG_EN_EZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGF) {
		pRT->w_rt_pg_get_cg_ena(omni, RT_CGF, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG F Enable");
		dlg_btest(A_PG_CG_EN_FX, cg_x, exp & M_PG_CG_EN_FX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_FY, cg_y, (exp >> 16) & M_PG_CG_EN_FY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_EN_FZ, cg_z, (exp >> 32) & M_PG_CG_EN_FZ);
		TPEIncTestCount (INC_LEL1);
	}
}

/*
 * chk_pg_rdbk_cg_idx
 * ------------------
 */

void chk_pg_rdbk_cg_idx(UINT omni, UINT cg, UINT64 exp)
{
	dlg_SetSliceOffset(omni - OMNI0);
	if (cg & RT_CGA) {
		pRT->w_rt_pg_get_cg_idx(omni, RT_CGA, &cg_z, &cg_y, &cg_x);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG A Index");
		dlg_btest(A_PG_CG_IDX_AX, cg_x, exp & M_PG_CG_IDX_AX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_AY, cg_y, (exp >> 16) & M_PG_CG_IDX_AY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_AZ, cg_z, (exp >> 32) & M_PG_CG_IDX_AZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGB) {
		pRT->w_rt_pg_get_cg_idx(omni, RT_CGB, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG B Index");
		dlg_btest(A_PG_CG_IDX_BX, cg_x, exp & M_PG_CG_IDX_BX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_BY, cg_y, (exp >> 16) & M_PG_CG_IDX_BY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_BZ, cg_z, (exp >> 32) & M_PG_CG_IDX_BZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGC) {
		pRT->w_rt_pg_get_cg_idx(omni, RT_CGC, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG C Index");
		dlg_btest(A_PG_CG_IDX_CX, cg_x, exp & M_PG_CG_IDX_CX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_CY, cg_y, (exp >> 16) & M_PG_CG_IDX_CY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_CZ, cg_z, (exp >> 32) & M_PG_CG_IDX_CZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGD) {
		pRT->w_rt_pg_get_cg_idx(omni, RT_CGD, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG D Index");
		dlg_btest(A_PG_CG_IDX_DX, cg_x, exp & M_PG_CG_IDX_DX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_DY, cg_y, (exp >> 16) & M_PG_CG_IDX_DY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_DZ, cg_z, (exp >> 32) & M_PG_CG_IDX_DZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGE) {
		pRT->w_rt_pg_get_cg_idx(omni, RT_CGE, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG E Index");
		dlg_btest(A_PG_CG_IDX_EX, cg_x, exp & M_PG_CG_IDX_EX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_EY, cg_y, (exp >> 16) & M_PG_CG_IDX_EY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_EZ, cg_z, (exp >> 32) & M_PG_CG_IDX_EZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGF) {
		pRT->w_rt_pg_get_cg_idx(omni, RT_CGF, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG F Index");
		dlg_btest(A_PG_CG_IDX_FX, cg_x, exp & M_PG_CG_IDX_FX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_FY, cg_y, (exp >> 16) & M_PG_CG_IDX_FY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_IDX_FZ, cg_z, (exp >> 32) & M_PG_CG_IDX_FZ);
		TPEIncTestCount (INC_LEL1);
	}
}

/*
 * chk_pg_rdbk_cg_pre
 * ------------------
 */

void chk_pg_rdbk_cg_pre(UINT omni, UINT cg, UINT64 exp)
{
	dlg_SetSliceOffset(omni - OMNI0);
	if (cg & RT_CGA) {
		pRT->w_rt_pg_get_cg_pre(omni, RT_CGA, &cg_z, &cg_y, &cg_x);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG A Preset");
		dlg_btest(A_PG_CG_PRE_AX, cg_x, exp & M_PG_CG_PRE_AX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_AY, cg_y, (exp >> 16) & M_PG_CG_PRE_AY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_AZ, cg_z, (exp >> 32) & M_PG_CG_PRE_AZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGB) {
		pRT->w_rt_pg_get_cg_pre(omni, RT_CGB, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG B Preset");
		dlg_btest(A_PG_CG_PRE_BX, cg_x, exp & M_PG_CG_PRE_BX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_BY, cg_y, (exp >> 16) & M_PG_CG_PRE_BY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_BZ, cg_z, (exp >> 32) & M_PG_CG_PRE_BZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGC) {
		pRT->w_rt_pg_get_cg_pre(omni, RT_CGC, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG C Preset");
		dlg_btest(A_PG_CG_PRE_CX, cg_x, exp & M_PG_CG_PRE_CX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_CY, cg_y, (exp >> 16) & M_PG_CG_PRE_CY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_CZ, cg_z, (exp >> 32) & M_PG_CG_PRE_CZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGD) {
		pRT->w_rt_pg_get_cg_pre(omni, RT_CGD, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG D Preset");
		dlg_btest(A_PG_CG_PRE_DX, cg_x, exp & M_PG_CG_PRE_DX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_DY, cg_y, (exp >> 16) & M_PG_CG_PRE_DY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_DZ, cg_z, (exp >> 32) & M_PG_CG_PRE_DZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGE) {
		pRT->w_rt_pg_get_cg_pre(omni, RT_CGE, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG E Preset");
		dlg_btest(A_PG_CG_PRE_EX, cg_x, exp & M_PG_CG_PRE_EX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_EY, cg_y, (exp >> 16) & M_PG_CG_PRE_EY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_EZ, cg_z, (exp >> 32) & M_PG_CG_PRE_EZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGF) {
		pRT->w_rt_pg_get_cg_pre(omni, RT_CGF, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG F Preset");
		dlg_btest(A_PG_CG_PRE_FX, cg_x, exp & M_PG_CG_PRE_FX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_FY, cg_y, (exp >> 16) & M_PG_CG_PRE_FY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_PRE_FZ, cg_z, (exp >> 32) & M_PG_CG_PRE_FZ);
		TPEIncTestCount (INC_LEL1);
	}
}

/*
 * chk_pg_rdbk_cg_cmp
 * ------------------
 */

void chk_pg_rdbk_cg_cmp(UINT omni, UINT cg, UINT64 exp)
{
	dlg_SetSliceOffset(omni - OMNI0);
	if (cg & RT_CGA) {
		pRT->w_rt_pg_get_cg_cmp(omni, RT_CGA, &cg_z, &cg_y, &cg_x);
	    dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG A Compare");
		dlg_btest(A_PG_CG_CMP_AX, cg_x, exp & M_PG_CG_CMP_AX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_AY, cg_y, (exp >> 16) & M_PG_CG_CMP_AY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_AZ, cg_z, (exp >> 32) & M_PG_CG_CMP_AZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGB) {
		pRT->w_rt_pg_get_cg_cmp(omni, RT_CGB, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG B Compare");
		dlg_btest(A_PG_CG_CMP_BX, cg_x, exp & M_PG_CG_CMP_BX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_BY, cg_y, (exp >> 16) & M_PG_CG_CMP_BY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_BZ, cg_z, (exp >> 32) & M_PG_CG_CMP_BZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGC) {
		pRT->w_rt_pg_get_cg_cmp(omni, RT_CGC, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG C Compare");
		dlg_btest(A_PG_CG_CMP_CX, cg_x, exp & M_PG_CG_CMP_CX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_CY, cg_y, (exp >> 16) & M_PG_CG_CMP_CY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_CZ, cg_z, (exp >> 32) & M_PG_CG_CMP_CZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGD) {
		pRT->w_rt_pg_get_cg_cmp(omni, RT_CGD, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG D Compare");
		dlg_btest(A_PG_CG_CMP_DX, cg_x, exp & M_PG_CG_CMP_DX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_DY, cg_y, (exp >> 16) & M_PG_CG_CMP_DY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_DZ, cg_z, (exp >> 32) & M_PG_CG_CMP_DZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGE) {
		pRT->w_rt_pg_get_cg_cmp(omni, RT_CGE, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG E Compare");
		dlg_btest(A_PG_CG_CMP_EX, cg_x, exp & M_PG_CG_CMP_EX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_EY, cg_y, (exp >> 16) & M_PG_CG_CMP_EY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_EZ, cg_z, (exp >> 32) & M_PG_CG_CMP_EZ);
		TPEIncTestCount (INC_LEL1);
	}
	if (cg & RT_CGF) {
		pRT->w_rt_pg_get_cg_cmp(omni, RT_CGF, &cg_z, &cg_y, &cg_x);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "CG F Compare");
		dlg_btest(A_PG_CG_CMP_FX, cg_x, exp & M_PG_CG_CMP_FX);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_FY, cg_y, (exp >> 16) & M_PG_CG_CMP_FY);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(A_PG_CG_CMP_FZ, cg_z, (exp >> 32) & M_PG_CG_CMP_FZ);
		TPEIncTestCount (INC_LEL1);
	}
}

/**********************************************************************
 *             History RAMs - Storage
 **********************************************************************/

/*
 * chk_pg_rdbk_hist_stop_cntr
 * --------------------------
 */

void chk_pg_rdbk_hist_stop_cntr(UINT omni, UINT exp)
{
	UINT data;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Stop Counter Register");
	pRT->w_rt_hist_get_cyc_ctr(omni, &data);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_HST_STOP_CNTR, data, exp);
	TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_hist_32bit_or_less
 * -------------------------------
 * histPg    - individual history RAM (<= 32 bits wide)
 * HW_A_addr - A_ address including this individual history RAM field
 * startaddr - starting RAM offset
 * endaddr   - end RAM offset
 * exp_list  - array of expected data
 */

void chk_pg_rdbk_hist_32bit_or_less(UINT omni, ChkHistPg histPg,
				UINT HW_A_addr, UINT startaddr, UINT endaddr, 
				UINT *exp_list)
{
	UINT hist[S_PGHRAM];
	UINT nElem = endaddr - startaddr + 1;
	UINT i;
	UINT addr;

	/* get history RAM raw data and convert to meaningful data */
	switch (histPg) {
	case CHK_HIST_CCTR:
	case CHK_HIST_LC0:
	case CHK_HIST_LC1:
	case CHK_HIST_LC2:
	case CHK_HIST_LC3:
	case CHK_HIST_RPT:
	case CHK_HIST_REF:
	case CHK_HIST_LVM_ADDR:
	case CHK_HIST_LVM_CCTR:
		pRT->w_rt_hist_get_pg(omni, histPg, startaddr, endaddr, hist);
		break;
	case CHK_HIST_MATCH:
		pRT->w_rt_hist_get_pg(omni, RT_HIST_MATCH_URAM, startaddr, endaddr, hist);
		for (i = 0; i < nElem; i++)
			hist[i] = hist[i] >> 16;
		break;
	case CHK_HIST_URAM:
		pRT->w_rt_hist_get_pg(omni, RT_HIST_MATCH_URAM, startaddr, endaddr, hist);
		for (i = 0; i < nElem; i++)
			hist[i] = hist[i] & 0xffff;
		break;
	case CHK_HIST_STACK:
		pRT->w_rt_hist_get_pg(omni, RT_HIST_DATA4, startaddr, endaddr, hist);
		for (i = 0; i < nElem; i++)
			hist[i] = (hist[i] >> 24) & 0xf;
		break;
	case CHK_HIST_ARM_YES:
		pRT->w_rt_hist_get_pg(omni, RT_HIST_DATA4, startaddr, endaddr, hist);
		for (i = 0; i < nElem; i++)
			hist[i] = (hist[i] >> 28) & 0x1;
		break;
	case CHK_HIST_TRIG_YES:
		pRT->w_rt_hist_get_pg(omni, RT_HIST_DATA4, startaddr, endaddr, hist);
		for (i = 0; i < nElem; i++)
			hist[i] = (hist[i] >> 29) & 0x1;
		break;
	case CHK_HIST_REF16:
		pRT->w_rt_hist_get_pg(omni, RT_HIST_REF, startaddr, endaddr, hist);
		for (i = 0; i < nElem; i++)
			hist[i] = hist[i] & 0xffff;
		break;
	case CHK_HIST_DDUT:
		pRT->w_rt_hist_get_pg(omni, RT_HIST_REF, startaddr, endaddr, hist);
		for (i = 0; i < nElem; i++)
			hist[i] = (hist[i] >> 16) & 0xff;
		break;
	case CHK_HIST_FDUT:
		pRT->w_rt_hist_get_pg(omni, RT_HIST_REF, startaddr, endaddr, hist);
		for (i = 0; i < nElem; i++)
			hist[i] = hist[i] >> 24;
		break;
	default:
		CD_ERROR(chk_pg_rdbk_hist_32bit_or_less: invalid histPg);
		return;
	}

	/* data log */
	dlg_SetSliceOffset(omni - OMNI0);
	for (i = 0; i < nElem; i++) {
		addr = HW_A_addr + startaddr + i;
		dlg_btest(addr, hist[i], exp_list[i]);
		TPEIncTestCount (INC_LEL1);
	}
}

/*
 * chk_pg_rdbk_hist_more_than_32bit
 * ---------------------------------
 * histPg    - individual history RAM (> 32 bits wide)
 * startaddr - starting RAM offset
 * endaddr   - end RAM offset
 * exp_list  - array of expected data
 *
 * HW_A_addr_msb - A_ address including MSBs of this individual 
 *                 history RAM field
 * HW_A_addr_lsb - A_ address including LSBs of this individual 
 *                 history RAM field
 */
void chk_pg_rdbk_hist_more_than_32bit(UINT omni, ChkHistPg histPg,
				UINT startaddr, UINT endaddr, UINT64 *exp_list)
{
	UINT hist_msb[S_PGHRAM];
	UINT hist_lsb[S_PGHRAM];
	UINT RT_HIST_msb;
	UINT RT_HIST_lsb;
	UINT HW_A_addr_msb;
	UINT HW_A_addr_lsb;
	UINT nElem = endaddr - startaddr + 1;
	UINT i;
	UINT addr_msb, addr_lsb;
	UINT nLSB, hist_lsb_shft;
	UINT exp_lsb_mask, hist_msb_mask;

	switch (histPg) {
	case CHK_HIST_ADD_M:
		RT_HIST_msb   = RT_HIST_DATA1;
		RT_HIST_lsb   = RT_HIST_DATA0;
		HW_A_addr_msb = A_PG_HST_DAT1;
		HW_A_addr_lsb = A_PG_HST_DAT0;
		nLSB = 32;
		break;
	case CHK_HIST_ADD_N:
		RT_HIST_msb   = RT_HIST_DATA2;
		RT_HIST_lsb   = RT_HIST_DATA1;
		HW_A_addr_msb = A_PG_HST_DAT2;
		HW_A_addr_lsb = A_PG_HST_DAT1;
		nLSB = 24;
		break;
	case CHK_HIST_DAT_M:
		RT_HIST_msb   = RT_HIST_DATA3;
		RT_HIST_lsb   = RT_HIST_DATA2;
		HW_A_addr_msb = A_PG_HST_DAT3;
		HW_A_addr_lsb = A_PG_HST_DAT2;
		nLSB = 16;
		break;
	case CHK_HIST_DAT_N:
		RT_HIST_msb   = RT_HIST_DATA4;
		RT_HIST_lsb   = RT_HIST_DATA3;
		HW_A_addr_msb = A_PG_HST_DAT4;
		HW_A_addr_lsb = A_PG_HST_DAT3;
		nLSB = 12;
		break;
	default:
		CD_ERROR(chk_pg_rdbk_hist_more_than_32bit: invalid histPg);
			return;
	}

	/* read raw hardware */
	pRT->w_rt_hist_get_pg(omni, RT_HIST_msb, startaddr, endaddr, hist_msb);
	pRT->w_rt_hist_get_pg(omni, RT_HIST_lsb, startaddr, endaddr, hist_lsb);

	/* extract lsb and msb */
	hist_lsb_shft = 32 - nLSB;
	if ((histPg == CHK_HIST_ADD_M) || (histPg == CHK_HIST_ADD_N))
		hist_msb_mask = 0xffffffff >> (nLSB - 8);
	else
		hist_msb_mask = 0xffffffff >> (nLSB - 4);
	for (i = 0; i < nElem; i++) {
		hist_msb[i] = hist_msb[i] &  hist_msb_mask;
		hist_lsb[i] = hist_lsb[i] >> hist_lsb_shft;
	}

	/* datalog */
	exp_lsb_mask = 0xffffffff >> (32 - nLSB);
	dlg_SetSliceOffset(omni - OMNI0);
	for (i = 0; i < nElem; i++) {
		addr_msb = HW_A_addr_msb + startaddr + i;
		addr_lsb = HW_A_addr_lsb + startaddr + i;
		dlg_btest(addr_lsb, hist_lsb[i], ((UINT)exp_list[i]) & exp_lsb_mask);
		TPEIncTestCount (INC_LEL1);
		dlg_btest(addr_msb, hist_msb[i], (UINT)(exp_list[i] >> nLSB));
		TPEIncTestCount (INC_LEL1);
	}
}
/*
 * chk_pg_rdbk_hist_addr_m
 * -----------------------
 */

void chk_pg_rdbk_hist_addr_m(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Addr M: 32 LSBs and 8 MSBs");
	chk_pg_rdbk_hist_more_than_32bit(omni, CHK_HIST_ADD_M, startaddr, 
		endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_addr_n
 * -----------------------
 */

void chk_pg_rdbk_hist_addr_n(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Addr N: 24 LSBs and 16 MSBs");
	chk_pg_rdbk_hist_more_than_32bit(omni, CHK_HIST_ADD_N, startaddr, 
		endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_data_m
 * -----------------------
 */

void chk_pg_rdbk_hist_data_m(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Data M: 16 LSBs and 20 MSBs");
	chk_pg_rdbk_hist_more_than_32bit(omni, CHK_HIST_DAT_M, startaddr, 
		endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_data_n
 * -----------------------
 */

void chk_pg_rdbk_hist_data_n(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Data N: 12 LSBs and 24 MSBs");
	chk_pg_rdbk_hist_more_than_32bit(omni, CHK_HIST_DAT_N, startaddr, 
		endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_cyc
 * --------------------
 */

void chk_pg_rdbk_hist_cyc(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Cycle Counter");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_CCTR, A_PG_HST_CYC_CNTR, 
		startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_lc
 * -------------------
 */

void chk_pg_rdbk_hist_lc(UINT omni, UINT lc, UINT startaddr, 
						 UINT endaddr, UINT *exp_list)
{
	if (lc & RT_LC0) {
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Loop Counter 0");
		chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_LC0, 
			A_PG_HST_LC0, startaddr, endaddr, exp_list);
	}
	if (lc & RT_LC1) {
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Loop Counter 1");
		chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_LC1, 
			A_PG_HST_LC1, startaddr, endaddr, exp_list);
	}
	if (lc & RT_LC2) {
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Loop Counter 2");
		chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_LC2, 
			A_PG_HST_LC2, startaddr, endaddr, exp_list);
	}
	if (lc & RT_LC3) {
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Loop Counter 3");
		chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_LC3, 
			A_PG_HST_LC3, startaddr, endaddr, exp_list);
	}
}

/*
 * chk_pg_rdbk_hist_rpt
 * --------------------
 */

void chk_pg_rdbk_hist_rpt(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Repeat Counter");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_RPT, A_PG_HST_RPT, 
		startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_ref
 * --------------------
 */

void chk_pg_rdbk_hist_ref(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Refresh Counter");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_REF, A_PG_HST_REF, 
		startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_ref16
 * ----------------------
 */

void chk_pg_rdbk_hist_ref16(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Refresh Counter (16 LSBs)");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_REF16, A_PG_HST_REF, 
		startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_lvm_addr
 * -------------------------
 */

void chk_pg_rdbk_hist_lvm_addr(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM LVM Address");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_LVM_ADDR, 
		A_PG_HST_LVM_ADD, startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_lvm_cyc
 * ------------------------
 */

void chk_pg_rdbk_hist_lvm_cyc(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM LVM Cycle Counter");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_LVM_CCTR, 
		A_PG_HST_LVM_CYC, startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_match
 * ----------------------
 */

void chk_pg_rdbk_hist_match(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Match Counter");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_MATCH, A_PG_HST_MAT_URAM, 
		startaddr, endaddr, exp_list);
}
/*
 * chk_pg_rdbk_hist_pc
 * -------------------
 */

void chk_pg_rdbk_hist_pc(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM uRAM Address");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_URAM, 
		A_PG_HST_MAT_URAM, startaddr, endaddr, exp_list);
}


/*
 * chk_pg_rdbk_hist_stack_addr
 * ---------------------------
 */

void chk_pg_rdbk_hist_stack_addr(UINT omni, UINT startaddr, 
								 UINT endaddr, UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Stack Address");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_STACK, 
		A_PG_HST_DAT4, startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_arm_yes
 * ------------------------
 */

void chk_pg_rdbk_hist_arm_yes(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Arm Yes");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_ARM_YES, A_PG_HST_DAT4, 
		startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_trig_yes
 * -------------------------
 */

void chk_pg_rdbk_hist_trig_yes(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Trigger Yes");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_TRIG_YES, A_PG_HST_DAT4, 
		startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_ddut
 * ---------------------
 */

void chk_pg_rdbk_hist_ddut(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Dead DUT Register");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_DDUT, A_PG_HST_REF, 
		startaddr, endaddr, exp_list);
}

/*
 * chk_pg_rdbk_hist_fdut
 * ---------------------
 */

void chk_pg_rdbk_hist_fdut(UINT omni, UINT startaddr, UINT endaddr, 
						  UINT *exp_list)
{
	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "History RAM Fail DUT Register");
	chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_FDUT, A_PG_HST_REF, 
		startaddr, endaddr, exp_list);
}

/**********************************************************************
 *             Scrambler
 **********************************************************************/

/*
 * chk_pg_rdbk_scram_db_out
 * ------------------------
 */

void chk_pg_rdbk_scram_db_out(UINT omni, UINT scr, UINT exp47_32, UINT exp31_0) 
{
	UINT b47_32, b31_0;

	dlg_SetSliceOffset(omni - OMNI0);
	if (scr & RT_SCR_M) {
		pRT->w_rt_pg_get_scram_db_out(omni, RT_SCR_M, &b47_32, &b31_0);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Scrambler M - Out M1");
		dlg_btest(A_PG_SCR_OUT_M1, b47_32, exp47_32);
		TPEIncTestCount(INC_LEL1);	
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Scrambler M - Out M0");
		dlg_btest(A_PG_SCR_OUT_M0, b31_0, exp31_0);
		TPEIncTestCount(INC_LEL1);	
	}
	if (scr & RT_SCR_N) {
		pRT->w_rt_pg_get_scram_db_out(omni, RT_SCR_N, &b47_32, &b31_0);
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Scrambler N - Out N1");
		dlg_btest(A_PG_SCR_OUT_N1, b47_32, exp47_32);
		TPEIncTestCount(INC_LEL1);	
		dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Scrambler N - Out N0");
		dlg_btest(A_PG_SCR_OUT_N0, b31_0, exp31_0);
		TPEIncTestCount(INC_LEL1);	
	}
}

/**********************************************************************
 *             Multi DUT
 **********************************************************************/

void chk_pg_rdbk_fdut(UINT omni, UINT exp)
{
	UINT fdut;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Fail DUT Register");
	pRT->w_rt_pg_get_mdut_fdut(omni, &fdut);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_MD_FDUT, fdut, exp);
	TPEIncTestCount(INC_LEL1);
}

void chk_pg_rdbk_ddut(UINT omni, UINT exp)
{
	UINT ddut;

	dlg_hdr(HDR2|CD_SLICE(omni - OMNI0), "Dead DUT Register");
	pRT->w_rt_pg_get_mdut_ddut(omni, &ddut);
	dlg_SetSliceOffset(omni - OMNI0);
	dlg_btest(A_PG_MD_DDUT, ddut, exp);
	TPEIncTestCount(INC_LEL1);
}

/**********************************************************************
 *             Fail Counter A
 **********************************************************************/

/*
 * chk_pg_rdbk_fcnt_a
 * ------------------
 */
static void _rdbk_fcnt(BOOL isFcntA, UINT *vplist, UINT exp);

void chk_pg_rdbk_fcnt_a(UINT *vplist, UINT exp)
{
	_rdbk_fcnt(TRUE, vplist, exp);
}

void chk_pg_rdbk_fcnt_b(UINT *vplist, UINT exp)
{
	_rdbk_fcnt(FALSE, vplist, exp);
}

/* rdbk from either A or B fail counter */
static void _rdbk_fcnt(BOOL isFcntA, UINT *vplist, UINT exp)
{
	UINT *actlist;


	/* Dynamically allocate the block of memory for act_list
	   for vplist[0] number of channels using "calloc". */
	actlist = (UINT *)calloc(vplist[0], sizeof(UINT));

	if (pRT->w_rt_is_null_pointer(actlist, "actlist", isFcntA ? "chk_pg_rdbk_fcnt_a" : "chk_pg_rdbk_fcnt_b"))
		return;

	dlg_hdr(HDR2, "Fail Counter %s", isFcntA ? "A" : "B");

	if (isFcntA)
		pRT->w_rt_tg_get_a_fcnt(vplist, actlist);
	else
		pRT->w_rt_tg_get_b_fcnt(vplist, actlist);

	dlg_pbtest48(isFcntA ? A_TG_FP_FC_A : A_TG_FP_FC_B, vplist, actlist, exp);
	TPEIncTestCount(INC_LEL1);

	/* Frees the space pointed to by act_list. */
	free(actlist);
}

/*
 * dlg_hdr_by_vplist
 * -----------------
 * This function prints the header to appropriate slice window according
 * to the channels in vplist.
 * It handles normal channels only, no utility channels, no channel 
 * groups:
 *     chan 0-47 is slice 0, chan 48-95 is slice 1, etc.
 */

STATUS dlg_hdr_by_vplist(int which_hdr, UINT *vplist, const char *fmt, ...)
{
	BOOL *dlg_slices;
	int slice;
	int i;
	int rtn;
	char txt[500];
	va_list vaList;

	va_start(vaList, fmt);
	rtn = vsprintf(txt, fmt, vaList);
	va_end(vaList);
	if (rtn > 60)
		return ERROR;

	dlg_slices = (BOOL *)calloc(n_omni, sizeof(BOOL));

	/* init all slices that have not been dlg'ed */
	for (i = 0; i < n_omni; i++)
		dlg_slices[i] = FALSE;

	for (i = 1; i <= static_cast<int>(vplist[0]); i++) {
		slice = vplist[i] / N_OMNI_CHNL;
		if (slice < n_omni) {
			if (dlg_slices[slice] == FALSE) {
				dlg_hdr(which_hdr|CD_SLICE(slice), "%s", txt);
				dlg_slices[slice] = TRUE;
			}
		} else {
			rt_printf("CD_ERROR> dlg_hdr_by_vplist(): slice=%u is invalid\n", slice);
			free(dlg_slices);
			return ERROR;
		}
	}

	free(dlg_slices);
	return OK;
}

/**********************************************************************
 *             TG History Ram
 **********************************************************************/

/*
 * chk_pg_rdbk_tg_a_hist_fail
 * --------------------------
 * exp_list[location]: 1 bit UINT (0: no fail, 1: fail)
 */

void chk_pg_rdbk_tg_a_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list)
{
	UINT *act_list;
	UINT i, nAddr;
        UINT tot_rdbk_data;

	nAddr = endaddr - startaddr + 1;
        tot_rdbk_data = vplist[0] * nAddr;

	act_list = (UINT *)calloc(tot_rdbk_data, sizeof(UINT));
	if (pRT->w_rt_is_null_pointer(act_list, "act_list", "chk_pg_rdbk_tg_a_hist_fail"))
		return;

	dlg_hdr(HDR2, "TG A HST FAIL");

        /* 
         * After this rt function call, act_list will contain readback data of
         * TG_HST_RAM in the order of one-addr-all-channel-then-next-addr-all-channel.
         */
	pRT->w_rt_hist_get_tg_by_addr(vplist, startaddr, endaddr, act_list); /* get actual data */

	/* Keep only bit 4 (TG_A_HST_FAIL) of each actual data and move it to the lowest bit. */
	for (i = 0; i < tot_rdbk_data; i++)
		act_list[i] = (act_list[i] >> 4) & 1;

	for (i = 0; i < nAddr; i++) {
		dlg_pbtest48(A_TG_HST_RAM + startaddr + i, vplist, act_list + i * vplist[0], exp_list[i]);
		TPEIncTestCount(INC_LEL1);
	}

	free(act_list);
}

/*
 * chk_pg_rdbk_tg_b_hist_fail
 * --------------------------
 * exp_list[location]: 1 bit UINT (0: no fail, 1: fail)
 */

void chk_pg_rdbk_tg_b_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list)
{
	UINT *act_list;
	UINT i, nAddr;
        UINT tot_rdbk_data;

	nAddr = endaddr - startaddr + 1;
        tot_rdbk_data = vplist[0] * nAddr;

	act_list = (UINT *)calloc(tot_rdbk_data, sizeof(UINT));
	if (pRT->w_rt_is_null_pointer(act_list, "act_list", "chk_pg_rdbk_tg_b_hist_fail"))
		return;

	dlg_hdr(HDR2, "TG B HST FAIL");

        /* 
         * After this rt function call, act_list will contain readback data of
         * TG_HST_RAM in the order of one-addr-all-channel-then-next-addr-all-channel.
         */
	pRT->w_rt_hist_get_tg_by_addr(vplist, startaddr, endaddr, act_list); /* get actual data */

	/* Keep only bit 10 (TG_B_HST_FAIL) of each actual data and move it to the lowest bit. */
	for (i = 0; i < tot_rdbk_data; i++)
		act_list[i] = (act_list[i] >> 10) & 1;

	for (i = 0; i < nAddr; i++) {
		dlg_pbtest48(A_TG_HST_RAM + startaddr + i, vplist, act_list + i * vplist[0], exp_list[i]);
		TPEIncTestCount(INC_LEL1);
	}

	free(act_list);
}

/*
 * chk_pg_rdbk_tg_c_hist_fail
 * --------------------------
 * exp_list[location]: 1 bit UINT (0: no fail, 1: fail)
 */

void chk_pg_rdbk_tg_c_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list)
{
	UINT *act_list;
	UINT i, nAddr;
        UINT tot_rdbk_data;

	nAddr = endaddr - startaddr + 1;
        tot_rdbk_data = vplist[0] * nAddr;

	act_list = (UINT *)calloc(tot_rdbk_data, sizeof(UINT));
	if (pRT->w_rt_is_null_pointer(act_list, "act_list", "chk_pg_rdbk_tg_c_hist_fail"))
		return;

	dlg_hdr(HDR2, "TG C HST FAIL");

        /* 
         * After this rt function call, act_list will contain readback data of
         * TG_HST_RAM in the order of one-addr-all-channel-then-next-addr-all-channel.
         */
	pRT->w_rt_hist_get_tg_by_addr(vplist, startaddr, endaddr, act_list); /* get actual data */

	/* Keep only bit 16 (TG_C_HST_FAIL) of each actual data and move it to the lowest bit. */
	for (i = 0; i < tot_rdbk_data; i++)
		act_list[i] = (act_list[i] >> 16) & 1;

	for (i = 0; i < nAddr; i++) {
		dlg_pbtest48(A_TG_HST_RAM + startaddr + i, vplist, act_list + i * vplist[0], exp_list[i]);
		TPEIncTestCount(INC_LEL1);
	}

	free(act_list);
}

/*
 * chk_pg_rdbk_tg_d_hist_fail
 * --------------------------
 * exp_list[location]: 1 bit UINT (0: no fail, 1: fail)
 */

void chk_pg_rdbk_tg_d_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list)
{
	UINT *act_list;
	UINT i, nAddr;
        UINT tot_rdbk_data;

	nAddr = endaddr - startaddr + 1;
        tot_rdbk_data = vplist[0] * nAddr;

	act_list = (UINT *)calloc(tot_rdbk_data, sizeof(UINT));
	if (pRT->w_rt_is_null_pointer(act_list, "act_list", "chk_pg_rdbk_tg_d_hist_fail"))
		return;

	dlg_hdr(HDR2, "TG D HST FAIL");

        /* 
         * After this rt function call, act_list will contain readback data of
         * TG_HST_RAM in the order of one-addr-all-channel-then-next-addr-all-channel.
         */
	pRT->w_rt_hist_get_tg_by_addr(vplist, startaddr, endaddr, act_list); /* get actual data */

	/* Keep only bit 22 (TG_D_HST_FAIL) of each actual data and move it to the lowest bit. */
	for (i = 0; i < tot_rdbk_data; i++)
		act_list[i] = (act_list[i] >> 22) & 1;

	for (i = 0; i < nAddr; i++) {
		dlg_pbtest48(A_TG_HST_RAM + startaddr + i, vplist, act_list + i * vplist[0], exp_list[i]);
		TPEIncTestCount(INC_LEL1);
	}

	free(act_list);
}


/*
 * chk_pg_rdbk_tg_hist_fail
 * ------------------------
 * For each location, we expect:
 *      TG_A_HST_FAIL of all channels in vplist read back the same as bit 0 of expect[location];
 *      TG_B_HST_FAIL of all channels in vplist read back the same as bit 1 of expect[location];
 *      TG_C_HST_FAIL of all channels in vplist read back the same as bit 2 of expect[location];
 *      TG_D_HST_FAIL of all channels in vplist read back the same as bit 3 of expect[location];
 *
 * exp_list[location]: 4 bits UINT
 *
 * bit 0 of exp_list[]: TG_A_HST_FAIL (0: no fail, 1: fail)
 * bit 1 of exp_list[]: TG_B_HST_FAIL (0: no fail, 1: fail)
 * bit 2 of exp_list[]: TG_C_HST_FAIL (0: no fail, 1: fail)
 * bit 3 of exp_list[]: TG_D_HST_FAIL (0: no fail, 1: fail)
 */

void chk_pg_rdbk_tg_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list)
{
	UINT *act_list;
	UINT i, nAddr, tot_rdbk_data;

	nAddr = endaddr - startaddr + 1;
        tot_rdbk_data = vplist[0] * nAddr;

	act_list = (UINT *)calloc(tot_rdbk_data, sizeof(UINT));
	if (pRT->w_rt_is_null_pointer(act_list, "act_list", "chk_pg_rdbk_tg_hist_fail"))
		return;

	dlg_hdr(HDR2, "TG HST FAIL");

        /* 
         * After this rt function call, act_list will contain readback data of
         * TG_HST_RAM in the order of one-addr-all-channel-then-next-addr-all-channel.
         */
	pRT->w_rt_hist_get_tg_by_addr(vplist, startaddr, endaddr, act_list); /* get actual data */

	/* Keep only TG_A_HST_FAIL (bit 4), TG_B_HST_FAIL (bit 10), TG_C_HST_BAIL (bit 16), 
           TG_D_HST_FAIL (bit 22) of each act_list data element and move them to bit 0, 1, 2, 3 
           respectively.
	 */
	for (i = 0; i < tot_rdbk_data; i++)
		act_list[i] = ((act_list[i] >> 4) & 1) | ((act_list[i] >> (10-1)) & 2) |
                              ((act_list[i] >> (16-2)) & 4) | ((act_list[i] >> (22-3)) & 8);

	for (i = 0; i < nAddr; i++) {
		dlg_pbtest48(A_TG_HST_RAM + startaddr + i, vplist, act_list + i * vplist[0], exp_list[i]);
		TPEIncTestCount(INC_LEL1);
	}

	free(act_list);
}

/* 
 * chk_pg_rdbk_LFSR
 * ----------------
 * 
 * exp_list[] contains vplist[0] number of elements.
 *
 * exp_list[0] is the expect value of LFSR for channel vplist[1];
 * exp_list[1] is the expect value of LFSR for channel vplist[2];
 * ...
 *
 */

void chk_pg_rdbk_LFSR(UINT *vplist, UINT *exp_list)
{
        UINT chnl, omni, rdbk_data;

        if (!pRT->w_rt_is_valid_vplist(FALSE, vplist, "chk_pg_rdbk_LFSR"))
                return;

	dlg_hdr(HDR2, "Linear Feedback Shift Register");

        for (chnl=0; chnl<vplist[0]; chnl++)
        {
                omni = pRT->w_rt_get_omni_section(vplist[chnl+1]);
                pRT->w_rt_vp_set_vp(vplist[chnl+1]);
	        rdbk_data = pRT->w_K2read(omni, R_TG_FP_LF_SHFT);
	        dlg_btest(vplist[chnl+1], rdbk_data, exp_list[chnl]);
	        TPEIncTestCount(INC_LEL1);
        }

        pRT->w_rt_pg_set_null_vp();
}

/* 
 * chk_pg_rdbk_hidden_rld_sw_err
 * -----------------------------
 * err is the expected value for the MC hidden reload switch error
 */

void chk_pg_rdbk_hidden_rld_sw_err(UINT mcfpga, BOOL err)
{
        BOOL rdbk_data;

	dlg_hdr(HDR2, "MC Hidden Reload Switch Error");
        rdbk_data = pRT->w_rt_mc_get_sw_err(mcfpga, &rdbk_data);
        dlg_btest(A_MC_SW_ERR, (UINT)rdbk_data, (UINT)err);
        TPEIncTestCount(INC_LEL1);
}

/*
 * chk_pg_rdbk_fc_cyc_cntr
 * -----------------------
 */

void chk_pg_rdbk_fc_cyc_cntr(UINT mcfpga, UINT exp)
{
	UINT data;

	dlg_hdr(HDR2|CD_SLICE(mcfpga - MCFPGA0), "Fail Capture Cycle Counter");
	pRT->w_rt_mc_get_fc_cyc_cntr(mcfpga, &data);
	dlg_SetSliceOffset(mcfpga - MCFPGA0);
	dlg_btest(A_MC_FC_CYC, data, exp);
	TPEIncTestCount(INC_LEL1);
}

/* 
 * chk_pg_rdbk_fc_dram 
 * -------------------
 *
 * mcfpga: MCFPGA0, MCFPGA1
 * sAddr: starting physical address of the fail capture DRAM
 * nAddr: total number of physical addresses to read from the 
 *        fail capture DRAM
 * wdth: only RT_MC_BIT_X3 is valid right now
 *       RT_MC_BIT_X4, RT_MC_BIT_X1, RT_MC_BIT_X2 are all invalid
 * exp_list: array of expected fail capture data. The size of 
 *           the array should be equal to nAddr.
 *       typedef struct {
 *               uint64_t       dat[3]; // 48-bit channel fail capture data
 *               unsigned long  stil;   // STIL tag
 *       } RtMcFc;
 *       for 3-bit mode, only dat[0] is used.
 */

void chk_pg_rdbk_fc_dram(UINT mcfpga, UINT sAddr, UINT nAddr, 
                         RtMcBitMod wdth, RtMcFc *exp_list)
{
        UINT addr, word, index, exp_data;
        UINT num_32bit_data = RT_MC_FC_32_DAT_BIT_X3;
        UINT *pFC;

        // Only 3 bit mode is handled by this function as of 12/8/2004
        if (wdth != RT_MC_BIT_X3)
                return;

	dlg_hdr(HDR2, "MC Fail Capture DRAM%u", mcfpga-MCFPGA0);

        /* Set the correct bit mode. */
        //pRT->w_rt_mc_set_vec_wdth(mcfpga, wdth);

        /* Set MC_DM_MCRO to 1 since we need to access (read) the fail capture DRAM. */
        pRT->w_rt_mc_set_dram_mcro(mcfpga, TRUE);

        pFC = (UINT *)calloc(nAddr*num_32bit_data, sizeof(UINT));
	ASSERT(pFC);

        pRT->w_KEmuBurstRead(mcfpga, EMU_DRAM, sAddr, wdth, pFC, nAddr); 

        index = 0;
        for (addr=0; addr<nAddr; addr++)
        {
                for (word=0; word<num_32bit_data; word++)
                {
                        if (word == 0)
                                exp_data = (UINT)exp_list[addr].dat[0];
                        else
                                exp_data = (exp_list[addr].stil<<16) | ((UINT)(exp_list[addr].dat[0]>>32));

                        dlg_btest(sAddr+addr, pFC[index], exp_data);
                        TPEIncTestCount(INC_LEL1);

                        index++;
                }
        }

        /* Set MC_DM_MCRO back to 0 since this makes sure fail capture
         * pipe will work again. 
         */
        pRT->w_rt_mc_set_dram_mcro(mcfpga, FALSE);

        free(pFC);
}
