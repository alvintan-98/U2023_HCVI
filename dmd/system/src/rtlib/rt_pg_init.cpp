/*
 * File Name: rt_pg_init.c
 * Date of creation: 7/24/2001
 * note???: may consider clearing scram ram, topo ram, block fail ram, 
 *          dset ram for real chip
 */

#include "rt_pg.h"
#include "system/src/rtlib/rt_pg_internal.h"
#include "rt_system.h" 
#include "rt_i960.h"
#include <stdlib.h>


STATUS rt_pg_init(void)
{
	UINT dummy;
	UINT i;
	UINT buf[64];

        //printf("PG Init Start...\n");

	/*db_write delay: no delay for Kalos2 architecture*/
    //cko 
	//K2write(OMNI, R_PG_DEL_MX, 0x0);

    // cko
	//rt_pg_init_multislice();

	/*allow emu transfer from omni to emu*/
	K2write(OMNI, R_PG_EM_ACT0, 0x1);
	K2write(OMNI, R_PG_EM_ACT1, 0x1);
	K2write(OMNI, R_PG_EM_ACT2, 0x1);
	K2write(OMNI, R_PG_EM_ACT3, 0x1);

	/*clear pg history ram*/
	rt_hist_clear(OMNI);

	/*clear comm ram*/
	rt_pg_clear_comm_ram(OMNI);

	/* PG debug registers */
	K2write(OMNI, R_PG_DBG_MOD, 0);
	K2write(OMNI, R_PG_DBG_CMP, 0);

	/*Setting topo RAM input muxes to select zero*/
	for (i = 0; i < 8; i++) {
		buf[i] = 40;
	}
	K2burstwrite(OMNI, R_PG_TP_MX_M, 0, 8, buf);
	K2burstwrite(OMNI, R_PG_TP_MX_N, 0, 8, buf);

	/*switch off influence of topo ram on dut data*/
	K2write(OMNI, R_PG_TP_SW_M, 0x1);
	K2write(OMNI, R_PG_TP_SW_N, 0x1);
	K2write(OMNI, R_PG_TP_SW_O, 0x1);
	K2write(OMNI, R_PG_TP_SW_P, 0x1);

	/*block fail*/
	K2write(OMNI, R_PG_BLK_CNTR_SEL0, 0x0); /*mux outputs 0*/
	K2write(OMNI, R_PG_BLK_CNTR_SEL1, 0x0); 
	K2write(OMNI, R_PG_BLK_MD_EN, 0x0); /*total fail from all omnis*/

	/*MultiDut defaults*/
	K2write(OMNI, R_PG_MD_FDUT,     0xff);
	K2write(OMNI, R_PG_MD_DDUT,     0x0);
	K2write(OMNI, R_PG_MD_DUT_EN,   0xff);
	K2write(OMNI, R_PG_MD_CFG0,     0x4);
	K2write(OMNI, R_PG_MD_CFG1,     0xb);
	K2write(OMNI, R_PG_MD_PFSF_SEL, 0x1);
	K2write(OMNI, R_PG_MD_STOP_EN,  0x0);
	K2write(OMNI, R_PG_MD_DF_INV,   0xfc);
	K2write(OMNI, R_PG_MD_LD_SEL,   0x0);
	K2write(OMNI, R_PG_MD_RST_EN,   0x0);
	K2write(OMNI, R_PG_TOT_SF_SEL,  0x0);

	/*MD*/
	rt_vp_set_vp(RT_VP_ALL_CH); /*set vp to all channels*/
	K2write(OMNI, R_PG_MD_MX_WE,   0x8);
	K2write(OMNI, R_PG_MD_MX_IGNF, 0x8);
	rt_pg_set_null_vp();

	/*topo flex gate*/
	K2write(OMNI, R_PG_TP_MIX_M, 0x3c3c);
	K2write(OMNI, R_PG_TP_MIX_N, 0x3c3c);

	/*misc emu controller*/
	K2write(OMNI, R_PG_DBM_ADD_MIN, 0x0);
	K2write(OMNI, R_PG_DBM_ADD_MAX, 0xffffffff);
	K2write(OMNI, R_PG_ECR_ADD_MIN, 0x0);
	K2write(OMNI, R_PG_ECR_ADD_MAX, 0xffffffff);
	K2write(OMNI, R_PG_LVM_ADD_MIN, 0x0);
	K2write(OMNI, R_PG_LVM_ADD_MAX, 0xffffffff);

	/*emu fifo cleared at location 0 and put in read mode*/
	K2write(OMNI, R_PG_EM0_DB_FF_A, 0x0);
	K2write(OMNI, R_PG_EM0_DB_FF_AM, 0x0);
	K2write(OMNI, R_PG_EM0_DB_FF_B, 0x0);
	K2write(OMNI, R_PG_EM0_DB_FF_BM, 0x0);
	K2write(OMNI, R_PG_EM0_DB_FF_ES, 0x0);
	K2write(OMNI, R_PG_EM1_DB_FF_C, 0x0);
	K2write(OMNI, R_PG_EM1_DB_FF_CM, 0x0);
	K2write(OMNI, R_PG_EM1_DB_FF_D, 0x0);
	K2write(OMNI, R_PG_EM1_DB_FF_DM, 0x0);
	K2write(OMNI, R_PG_EM1_DB_FF_ES, 0x0);

	K2read(OMNI, R_PG_EM0_DB_FF_A);
	K2read(OMNI, R_PG_EM0_DB_FF_AM);
	K2read(OMNI, R_PG_EM0_DB_FF_B);
	K2read(OMNI, R_PG_EM0_DB_FF_BM);
	K2read(OMNI, R_PG_EM0_DB_FF_ES);
	K2read(OMNI, R_PG_EM1_DB_FF_C);
	K2read(OMNI, R_PG_EM1_DB_FF_CM);
	K2read(OMNI, R_PG_EM1_DB_FF_D);
	K2read(OMNI, R_PG_EM1_DB_FF_DM);
	K2read(OMNI, R_PG_EM1_DB_FF_ES);

	K2write(OMNI, R_PG_EM_PRT_PSV0, 0x0);
	K2write(OMNI, R_PG_EM_PRT_PSV1, 0x0);
	K2write(OMNI, R_PG_EM_PRT_PSV2, 0x0);
	K2write(OMNI, R_PG_EM_PRT_PSV3, 0x0);

	/*all these MD muxes are set to output 0*/
	for (i = 0; i < 24; i++) {
		buf[i] = 48;
	}
	K2burstwrite(OMNI, R_PG_MD_MX_DUT0, 0, 24, buf);
	K2burstwrite(OMNI, R_PG_MD_MX_DUT1, 0, 24, buf);
	K2burstwrite(OMNI, R_PG_MD_MX_DUT2, 0, 16, buf);
	K2burstwrite(OMNI, R_PG_MD_MX_DUT3, 0, 12, buf);
	K2burstwrite(OMNI, R_PG_MD_MX_DUT4, 0,  9, buf);
	K2burstwrite(OMNI, R_PG_MD_MX_DUT5, 0,  8, buf);
	K2burstwrite(OMNI, R_PG_MD_MX_DUT6, 0,  6, buf);
	K2burstwrite(OMNI, R_PG_MD_MX_DUT7, 0,  6, buf);

	/*refresh counter stored in hist ram is 32 bits*/
	K2write(OMNI, R_PG_REF_HI16, 0x0); 

	/*cycle counter*/
	K2write(OMNI, R_PG_CYC_MOD, 0x1); /*count dut cycles*/
	K2write(OMNI, R_PG_CYC_CMP_STOP_EN, 0); /*cmp stop disabled*/
	K2write(OMNI, R_PG_CYC_CMP, 0xffffffff); /*cmp set to max*/

	/*loop counters*/
	K2write(OMNI, R_PG_LC0, 0); /*reset*/
	K2write(OMNI, R_PG_LC1, 0); 
	K2write(OMNI, R_PG_LC2, 0); 
	K2write(OMNI, R_PG_LC3, 0); 

	/*reset repeat counter*/
	K2write(OMNI, R_PG_RPT, 0); 

	/*counter groups*/
	K2write(OMNI, R_PG_CG_AX, 0);
	K2write(OMNI, R_PG_CG_AY, 0);
	K2write(OMNI, R_PG_CG_AZ, 0);
	K2write(OMNI, R_PG_CG_BX, 0);
	K2write(OMNI, R_PG_CG_BY, 0);
	K2write(OMNI, R_PG_CG_BZ, 0);
	K2write(OMNI, R_PG_CG_CX, 0);
	K2write(OMNI, R_PG_CG_CY, 0);
	K2write(OMNI, R_PG_CG_CZ, 0);
	K2write(OMNI, R_PG_CG_DX, 0);
	K2write(OMNI, R_PG_CG_DY, 0);
	K2write(OMNI, R_PG_CG_DZ, 0);
	K2write(OMNI, R_PG_CG_EX, 0);
	K2write(OMNI, R_PG_CG_EY, 0);
	K2write(OMNI, R_PG_CG_EZ, 0);
	K2write(OMNI, R_PG_CG_FX, 0);
	K2write(OMNI, R_PG_CG_FY, 0);
	K2write(OMNI, R_PG_CG_FZ, 0);

	K2write(OMNI, R_PG_CG_EN_AX, 0);
	K2write(OMNI, R_PG_CG_EN_AY, 0);
	K2write(OMNI, R_PG_CG_EN_AZ, 0);
	K2write(OMNI, R_PG_CG_EN_BX, 0);
	K2write(OMNI, R_PG_CG_EN_BY, 0);
	K2write(OMNI, R_PG_CG_EN_BZ, 0);
	K2write(OMNI, R_PG_CG_EN_CX, 0);
	K2write(OMNI, R_PG_CG_EN_CY, 0);
	K2write(OMNI, R_PG_CG_EN_CZ, 0);
	K2write(OMNI, R_PG_CG_EN_DX, 0);
	K2write(OMNI, R_PG_CG_EN_DY, 0);
	K2write(OMNI, R_PG_CG_EN_DZ, 0);
	K2write(OMNI, R_PG_CG_EN_EX, 0);
	K2write(OMNI, R_PG_CG_EN_EY, 0);
	K2write(OMNI, R_PG_CG_EN_EZ, 0);
	K2write(OMNI, R_PG_CG_EN_FX, 0);
	K2write(OMNI, R_PG_CG_EN_FY, 0);
	K2write(OMNI, R_PG_CG_EN_FZ, 0);

	/*set all flags to 0*/
	K2write(OMNI, R_PG_FLG0, 0);
	K2write(OMNI, R_PG_FLG1, 0);

	/*reset interrupt request mask*/
	K2write(OMNI, R_PG_IR_MSKG, 0);

	/*reset stop on fail*/
	K2write(OMNI, R_PG_STOP_SF, 0);

	/*clear the uram*/
	rt_uram_init();

	/* set URAM output to known state, so branch_cond registers is reset
	 * Need to keep the simulation (hardware too???) from generating unknown */
	dummy = K2read(OMNI, R_PG_URAM0);
	dummy = K2read(OMNI, R_PG_URAM1);
	dummy = K2read(OMNI, R_PG_URAM2);
	dummy = K2read(OMNI, R_PG_URAM3);
	dummy = K2read(OMNI, R_PG_URAM4);
	dummy = K2read(OMNI, R_PG_URAM5);
	dummy = K2read(OMNI, R_PG_URAM6);
	dummy = K2read(OMNI, R_PG_URAM7);
	dummy = K2read(OMNI, R_PG_URAM8);
	dummy = K2read(OMNI, R_PG_URAM9);
	dummy = K2read(OMNI, R_PG_URAM10);
	dummy = K2read(OMNI, R_PG_URAM11);
	dummy = K2read(OMNI, R_PG_URAM12);
	dummy = K2read(OMNI, R_PG_URAM13);

	/*wait for all writes to finish... OC 8/29/01*/
	/* change read from R_OM_RST to read from R_OM_VP_RAM0 because rst is write-only .. LH 6/28/02 */
	dummy = K2read(OMNI0, R_OM_VP_RAM0);

    // cko
    // EMU controller set up

    rt_pg_set_emu_addr_main_mod(OMNI, RT_EMU_MOD_LVM );

    rt_pg_set_emu_data_main_mod(OMNI, RT_EMU_ALL, RT_EMU_MOD_LVM );

    rt_pg_set_emu_addr_alt_mod(OMNI, RT_EMU_MOD_ECR );

    // Changed from RT_EMU_ALL to RT_EMU0. Lisa  12/6/2004
    rt_pg_set_emu_data_alt_mod(OMNI, RT_EMU0, RT_EMU_MOD_LVM );

    // Added by Lisa, 12/6/2004
    rt_pg_set_emu_data_alt_mod(OMNI, RT_EMU1, RT_EMU_MOD_ECR);

    rt_pg_set_emu_xae_en(OMNI, FALSE); // Added by Lisa, 10/4/2004

    // RT_EMU_CFG0 means EM_FF_EX_MX0 for this function
    // Note DPIN96 doesn't use EM_FF_ES_MX1, EM_FF_ES_MX2, EM_FF_ES_MX3
    rt_pg_set_emu_ftset_sel(OMNI, RT_EMU_CFG_ALL, FALSE);
      
    // Note that DPIN96 doesn't use DBM mode.

    RtEmuDataMuxLvm sel;

    sel.lvm_m= 0;
    sel.lvm_n= 1;
    sel.lvm_o= 2;
    sel.lvm_p= 3;
    rt_pg_set_emu_data_mux_lvm( OMNI, RT_EMU_CFG_ALL, sel);

    // cko
    // set OMNI to arm fist cycle
	rt_hist_set_arm_first_cyc(OMNI, 1 );

    // cko
    // set OMNI to trigger first cycle
    rt_hist_set_trig_first_cyc(OMNI, 1);

    // cko
    // set cycle counter to 63
    rt_hist_set_cyc_ctr(OMNI, 63);

    return OK;
}


STATUS
rt_uram_init(void)
{
	UINT nAddr;
	UINT *pData;
	UINT i;

	/* simulation:    load uram with defaults for the first 20 locations
	 * real hardware: load uram with defaults for all locations */
	if (g_tester_mapped==FALSE)
		nAddr=20;
	else
		nAddr=S_PGURAM;

	/*
	 * Create the data
	 */
	pData = (UINT*)malloc(nAddr*sizeof(UINT));
	ASSERT(pData);
	for (i=0; i<nAddr; i++)
		pData[i] = 0;

	/*
	 * Fill the memory
	 */
	K2burstwrite(OMNI, R_PG_URAM0,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM1,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM2,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM3,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM4,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM5,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM6,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM7,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM8,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM9,  0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM10, 0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM11, 0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM12, 0, nAddr, pData);
	K2burstwrite(OMNI, R_PG_URAM13, 0, nAddr, pData);

	/*
	 * Cleanup
	 */
	free(pData);

	return OK;
}


#define OMNI_DELAY_MAX    30
#define N_OMNI_PER_BOARD   2





