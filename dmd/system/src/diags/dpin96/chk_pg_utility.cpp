/**********************************************************************
 * Module:   chk_pg_utility.c
 * Author:   Joseff Phan
 * Date:     Created on 7/31/2001
 * Purpose:  This file contains the free functions that the pg diag 
 *           group can call to set up the pg and tg or to read some 
 *           often used resources like the tg fail counters or history 
 *           ram. This helps the group from duplicating each other's 
 *           work.
 **********************************************************************/

#include "cd_pg.h"
#include <stdlib.h>
#include <iostream>
#include <set>
#include <vector>
#include <map>
#include <memory>


CSCKalosRT* pRT = 0;
CSCDPIN96CardImp * pDPIN96 = 0;
std::shared_ptr<UINT> cd_vplist=0;
REAL cd_period = 0;

#if 0
static BOOL _chk_pg_is_valid_single_emu_config(UINT emu, UINT sram0_size, 
					UINT sram1_size, UINT dram_size, const char *funcName);

#endif

void chk_pg_cd_vplist_init(void)
{
   UINT i;

   // shared_ptr is used to avoid memory leaks.  The deleter is specified to
   // avoid mismatched free/delete.
   size_t const size = (n_chnl+1);   // number of UINT to allocate
   std::shared_ptr<UINT> _cd_vplist((new UINT[size]), std::default_delete<UINT []>() );
   cd_vplist = _cd_vplist;
   UINT *raw_ptr = cd_vplist.get();
   raw_ptr[0] = n_chnl;
   for (i=0; i<static_cast<UINT>(n_chnl); i++)
       raw_ptr[i+1] = i;
}

void chk_pg_1brd_cd_vplist_init(void)
{
   UINT i;

   // shared_ptr is used to avoid memory leaks.  The deleter is specified to
   // avoid mismatched free/delete.
   size_t const size = (n_chnl+1);   // number of UINT to allocate
   std::shared_ptr<UINT> _cd_vplist((new UINT[size]), std::default_delete<UINT []>() );
   cd_vplist = _cd_vplist;
   UINT *raw_ptr = cd_vplist.get();
   raw_ptr[0] = n_board_chnl;
   for (i=0; i<static_cast<UINT>(n_board_chnl); i++)
       raw_ptr[i+1] = i;
}

void chk_pg_1brd_offset_cd_vplist_init(int boardOffset)
{
   UINT i=0;

   // shared_ptr is used to avoid memory leaks.  The deleter is specified to
   // avoid mismatched free/delete.
   size_t const size = ((n_board_chnl+1));   // number of UINT to allocate
   std::shared_ptr<UINT> _cd_vplist((new UINT[size]) , std::default_delete<UINT []>() );
   cd_vplist = _cd_vplist;
   UINT *raw_ptr = cd_vplist.get();
   raw_ptr[0] = n_board_chnl;
   for (i=0; i<static_cast<UINT>(n_board_chnl); i++)
       raw_ptr[i+1] = i + (96*boardOffset);
}

void chk_pg_cd_period_init(void)
{
   /* Set cd_period to 10ns. */
   cd_period = 10*1e-9;
}

void chk_pg_cd_vplist_free(void)                    
{
   //free(cd_vplist);  not needed with std::shared_ptr
}

// std::ofstream f_out;
//
// STATUS chk_pg_file_open(void)
// {
//    f_out.open("f_out");
//    if (!f_out.is_open()) {
//       std::cerr << "Couldn't open file f_out" << std::endl;
//       return ERROR;
//       }
//
//    return OK;
// }
//
// void chk_pg_file_close(void)
// {
//    f_out.close();
// }


/* This function sets the pg to some default states and prepares it for 
    a burst. Among other things, it does the following:
    1. set cycle counter to count boc
	2. disable cycle counter compare stop
	3. disable all history arms and triggers except arm on refresh. At least one arm should
	    be used as a default because otherwise the history ram will arm and trigger in the first
		cycle and count down. The refresh arm is used because it is among the least used
		resources.
	4. disable history ram store on fail mode
	5. enable history ram store this vector mode
	6. enable history ram to store tg expect data
	7. enable history ram to store 32-bit refresh counter
	8. reset all counter groups
	9. enable all counter group bits to count
   10. reset interrupt request
   11. turn off static stop on fail.
   12. enable sf from multiple omnis.
 */
void chk_pg_pgsetup(void)
{
	RtHistCtrl HCtrl;
	UINT64 arm_val[1]={0xffffffff};
    RtTgOutMxSrc tg_out_mux_src[1]={RT_TG_OUT_MX_IN_A};

	/*set cycle counter control*/
	pRT->w_rt_pg_set_cyc_ctr_clk(OMNI, TRUE);/*cyc counter counts boc*/
	pRT->w_rt_pg_set_cyc_ctr_stop(OMNI, FALSE);/*cycle cmp stop disabled*/

	/*set history ram control*/
	pRT->w_rt_hist_set_arm_en(OMNI, RT_HIST_ARM_REF, RT_HIST_ARM_REF); /*enable arm on ref, see notes above*/
	pRT->w_rt_hist_set_arm_val(OMNI, RT_HIST_ARM_REF, arm_val);
	pRT->w_rt_hist_set_trig_en(OMNI, RT_HIST_TRIG_ALL, 0); /*disable all triggers*/

	HCtrl.stop_cyc_cnt=63;
	HCtrl.arm_first_cyc=FALSE;
	HCtrl.trig_first_cyc=FALSE;
	HCtrl.stv_on=TRUE; /*store this vector mode on*/
	HCtrl.sof_on=FALSE; /*store on fail mode off*/
	HCtrl.tga_exp=TRUE; /*store expect data*/
	HCtrl.tgb_exp=TRUE; 
	HCtrl.tgc_exp=TRUE; 
	HCtrl.tgd_exp=TRUE; 
	HCtrl.ref_sel_16bit=FALSE; /*store 32 bit ref counter*/
	pRT->w_rt_hist_set_ctrl(OMNI, HCtrl);

	/*prepare all counter groups*/
	pRT->w_rt_pg_set_cg_ctr(OMNI,  RT_CG_ALL, 0, 0, 0); /*reset all cg's*/
	pRT->w_rt_pg_set_cg_ena(OMNI,  RT_CG_ALL, 0xff, 0xffff, 0xffff); /*enable all bits to count*/

	/*reset interrupt request*/
	pRT->w_rt_pg_set_ir_global_mask(OMNI, 0);

	/*turn off static stop on fail*/
	pRT->w_rt_pg_set_stop_on_fail(OMNI, FALSE);

	/*total sync fail from multiple omnis*/
	pRT->w_rt_pg_set_tot_sf(OMNI0, FALSE);

        // Set up OMNI port D to take fail capture data from edge A.
        pRT->w_rt_tg_set_tg_out_mx(OMNI, RT_TG_OUT_MX_D, tg_out_mux_src);

}

// Commented out by lisa on 3/02/04 since EMU will be different on DPin96
// board.
#if 0

/***
This function is a general purpose for setting up all omnis for testing dbm
The channel based dg mux outputs are set for two omnis 96 channels.
***/
void chk_pg_dbmsetup(void)
{
	{
		UINT i;
		UINT bitlist[33]={32};
		UINT datalist[32];

		pRT->w_rt_pg_set_dbm_addr_src(OMNI, RT_DBM_ADDR_SRC_LOG_M);

		for (i=0; i<32; ++i) {
			bitlist[i+1]=i;
			datalist[i]=i; /*the first 16 bits take x bits, the next 16 take y bits*/ 
		}
		pRT->w_rt_pg_set_dbm_addr_mux(OMNI, bitlist, datalist);
	}

	/*set dbm add min/max*/
	pRT->w_rt_pg_set_dbm_addr_min(OMNI, 0);
	pRT->w_rt_pg_set_dbm_addr_max(OMNI, M_PG_DBM_ADD_MAX);

	/*set emu to combined mode and dbm*/
	pRT->w_rt_pg_set_emu_act_en(OMNI, RT_EMU_CFG0, TRUE);
	pRT->w_rt_pg_set_emu_addr_main_mod(OMNI, RT_EMU_MOD_DBM);
	/* Note that the OMNI alt address is not used in combined mode and 
	   background reload mode. It is only used in mixed mode. */
	pRT->w_rt_pg_set_emu_addr_alt_mod(OMNI, RT_EMU_MOD_ALG);
	pRT->w_rt_pg_set_emu_data_main_mod(OMNI, RT_EMU_ALL, RT_EMU_MOD_DBM);
	pRT->w_rt_pg_set_emu_data_alt_mod(OMNI, RT_EMU_ALL, RT_EMU_MOD_DBM);
	{	
		RtEmuDataMuxDbm sel;
		sel.dbm0_dgm=0;
		sel.dbm0_dgn=1;
		sel.dbm1_dgm=2;
		sel.dbm1_dgn=3;
		pRT->w_rt_pg_set_emu_data_mux_dbm(OMNI, RT_EMU_CFG_ALL, sel); /*four muxes select fifos a, b, c, d*/
	}
	pRT->w_rt_pg_set_emu_xae_en(OMNI, FALSE);


	/*onyx setup*/
	pRT->w_rt_ox_set_mod(EMU, RT_OX_COMB);
	pRT->w_rt_ox_set_sram_wdth(EMU, EMU_SRAM, RT_OX_DBM_X36);
	pRT->w_rt_ox_set_sram_mod(EMU, EMU_SRAM, RT_EMU_MOD_DBM);
	pRT->w_rt_ox_set_edge_mod(EMU, RT_OX_EDG_X1); /*1 bit/pin*/
	pRT->w_rt_ox_set_addr_swap(EMU, FALSE);
	pRT->w_rt_ox_set_data_swap(EMU, FALSE);
	/* Set the DBM data to come from port 0. */
	pRT->w_rt_ox_set_port(EMU, FALSE);

	/*set up dg to output dbm*/
	{
		RtDgCtrl ctrl;

		ctrl.aluFunc=0;
		ctrl.inA=RT_DG_inJ;
		ctrl.inB=RT_DG_inK;
		ctrl.aluShfSel=RT_DG_ALU;
		ctrl.shfIn=0;
		ctrl.shfMod=RT_DG_SHL;
		ctrl.shfSel=RT_DG_SHF_X36;
		ctrl.out=RT_DG_outRAM;
		ctrl.dbmSel0=RT_DG_SEL_DBM0;
		ctrl.dbmSel1=RT_DG_SEL_DBM1;
		
		pRT->w_rt_pg_pack_dgram_ctrl(ctrl);
		pRT->w_rt_pg_load_dgram(OMNI, RT_DG_ALL, 0, RT_DGRAM_CTRL); /*loc 0 outputs dbm*/
		/*dg ram location 1 sends dbm1 to dg m and dg n*/
		ctrl.dbmSel0=RT_DG_SEL_DBM1; /*send dbm1 data this way for the sake of recording in history ram*/
		ctrl.dbmSel1=RT_DG_SEL_DBM0;
		pRT->w_rt_pg_pack_dgram_ctrl(ctrl);
		pRT->w_rt_pg_load_dgram(OMNI, RT_DG_ALL, 1, RT_DGRAM_CTRL); /*loc 1 outputs dbm*/

		pRT->w_rt_pg_set_topo_off(OMNI, RT_TOPO_ALL, TRUE, TRUE); /*topo ram does not interfere*/
	}

	/*set up data muxes M&N*/
	{
		UINT i;
		UINT vplist[73]={1, RT_VP_ALL_CH}; 
		UINT datalist[72]={36};

		/*be default, all channels take input 36*/
		pRT->w_rt_pg_set_topo_out_mux(RT_TOPO_OUT_ALL, vplist, datalist);

		/*generate vplist of 72 channels consisting of 0-35 and 48-83*/
		vplist[0]=72;
		for (i=0; i<36; ++i) {
			vplist[i+1]=i;
			vplist[i+37]=i+48;
		}

		chk_pg_parse_vplist(vplist); /*check for enabled channels*/

		for (i=0; i<vplist[0]; ++i) {
			if (vplist[i+1]<36)
				datalist[i]=vplist[i+1]; /*data mux chan 0-35 take bits 0-35*/

			if ((vplist[i+1]>47)&&(vplist[i+1]<84))
				datalist[i]=vplist[i+1] - 48; /*data mux chan 48-83 take bits 0-35*/
		}
		
		/*chan 0-35 and 48-83 take bits 0-35. program only the enabled channels*/
		/*data mux M ch0=bit 0, ch1=bit 1*/
		/*data mux N ch2=bit 0, ch3=bit 1*/
		pRT->w_rt_pg_set_topo_out_mux(RT_TOPO_OUT_ALL, vplist, datalist);
	}

	/* disable RA fail counters */
	pRT->w_rt_ox_set_ra_en(EMU, FALSE);
}


/*This function prepares x9 dbm data to be loaded into dbm sram.
It receives 32 9-bit data in the form of array rawdat.
It then writes to 9 32-bit array elements in the form of packdat.
The caller should take care to declare the appropriate array elements.
This function for now does not do error checking*/
void chk_pg_dbm_packing_x9(UINT *rawdat, UINT *packdat)
{
	packdat[0]=rawdat[3]<<27 | rawdat[2]<<18 | rawdat[1]<<9 | rawdat[0];
	packdat[1]=rawdat[7]<<31 | rawdat[6]<<22 | rawdat[5]<<13 | rawdat[4]<<4 | rawdat[3]>>5;
	packdat[2]=rawdat[10]<<26 | rawdat[9]<<17 | rawdat[8]<<8 | rawdat[7]>>1;
	packdat[3]=rawdat[14]<<30 | rawdat[13]<<21 | rawdat[12]<<12 | rawdat[11]<<3 | rawdat[10]>>6;
	packdat[4]=rawdat[17]<<25 | rawdat[16]<<16 | rawdat[15]<<7 | rawdat[14]>>2;
	packdat[5]=rawdat[21]<<29 | rawdat[20]<<20 | rawdat[19]<<11 | rawdat[18]<<2 | rawdat[17]>>7;
	packdat[6]=rawdat[24]<<24 | rawdat[23]<<15 | rawdat[22]<<6 | rawdat[21]>>3;
	packdat[7]=rawdat[28]<<28 | rawdat[27]<<19 | rawdat[26]<<10 | rawdat[25]<<1 | rawdat[24]>>8;
	packdat[8]=rawdat[31]<<23 | rawdat[30]<<14 | rawdat[29]<<5 | rawdat[28]>>4;
}


/*This function prepares x18 dbm data to be loaded into dbm sram.
It receives 16 18-bit data in the form of array rawdat.
It then writes to 9 32-bit array elements in the form of packdat.
The caller should take care to declare the appropriate array elements.
This function for now does not do error checking*/
void chk_pg_dbm_packing_x18(UINT *rawdat, UINT *packdat)
{
	packdat[0]=rawdat[1]<<18 | rawdat[0];
	packdat[1]=rawdat[3]<<22 | rawdat[2]<<4 | rawdat[1]>>14;
	packdat[2]=rawdat[5]<<26 | rawdat[4]<<8 | rawdat[3]>>10;
	packdat[3]=rawdat[7]<<30 | rawdat[6]<<12 | rawdat[5]>>6;
	packdat[4]=rawdat[8]<<16 | rawdat[7]>>2;
	packdat[5]=rawdat[10]<<20 | rawdat[9]<<2 | rawdat[8]>>16;
	packdat[6]=rawdat[12]<<24 | rawdat[11]<<6 | rawdat[10]>>12;
	packdat[7]=rawdat[14]<<28 | rawdat[13]<<10 | rawdat[12]>>8;
	packdat[8]=rawdat[15]<<14 | rawdat[14]>>4;
}


/*This function prepares x36 dbm data to be loaded into dbm sram.
It receives 8 36-bit data in the form of array rawdat.
It then writes to 9 32-bit array elements in the form of packdat.
The caller should take care to declare the appropriate array elements.
This function for now does not do error checking*/
void chk_pg_dbm_packing_x36(UINT64 *rawdat, UINT *packdat)
{
	packdat[0]=(UINT) (rawdat[0]);
	packdat[1]=(UINT) (rawdat[1]<<4 | rawdat[0]>>32);
	packdat[2]=(UINT) (rawdat[2]<<8 | rawdat[1]>>28);
	packdat[3]=(UINT) (rawdat[3]<<12 | rawdat[2]>>24);
	packdat[4]=(UINT) (rawdat[4]<<16 | rawdat[3]>>20);
	packdat[5]=(UINT) (rawdat[5]<<20 | rawdat[4]>>16);
	packdat[6]=(UINT) (rawdat[6]<<24 | rawdat[5]>>12);
	packdat[7]=(UINT) (rawdat[7]<<28 | rawdat[6]>>8);
	packdat[8]=(UINT) (rawdat[7]>>4);
}


/*** 
This function is a general purpose for setting up omni 0 for testing ecr. 
***/
void chk_pg_ecrsetup(void)
{
	UINT i;
	UINT topo_addr_mux_bitlist[S_PG_TP_MX_M+1]={8,0,1,2,3,4,5,6,7};
	UINT topo_addr_mux_datalist[S_PG_TP_MX_M]={0,1,2,3,4,5,6,7};
	UINT dg_outram_datalist[S_PG_DG_RAM0_M*2]; /* 64 x 2 = 128 */
	RtDgCtrl dg_ctrl_datalist[S_PG_DG_RAM0_M];
	RtEmuCfgCtrl emu_cfg_datalist[1];
	UINT io_mux_bitlist[S_OX_IO_MX+1], io_mux_datalist[S_OX_IO_MX];
	RtTgOutMxSrc tg_out_mux_src[4];

	/* Set the 8 Topo Ram Address Muxes to select input 
	   bits 0 to 7 respectively. */
	pRT->w_rt_pg_set_topo_in_mux(OMNI, RT_TOPO_ALL, topo_addr_mux_bitlist, 
							 topo_addr_mux_datalist);

	/* Set the TOPO switch off mux selects. Choose Topo Ram M's output 
	   for DG M's upper set of 36 muxes and choose 36 bits of 0 for 
	   DG M's lower set of 36 muxes. Also, choose Topo Ram N's output 
	   for DG N's upper set of 36 muxes and choose 36 bits of 0 for 
	   DG N's lower set of 36 muxes. */
	pRT->w_rt_pg_set_topo_off(OMNI, RT_TOPO_ALL, FALSE, TRUE);

	/* Set up Data Generator M so that it always outputs
	   36 bits of 0. This way the ecr data from Topo Ram 
	   M will not be inverted at the Topo M's xor gate.
	   Only address 0 of DG M is set since we only use 
	   dset_m=0, i.e., UR_DS_M is always 0 (dset_m=0). */

	/* Set the 0th location of DG M/N data word ram (outram) to be 0. */
	for (i=0; i<2; i++) 
		dg_outram_datalist[i] = 0;
	pRT->w_rt_pg_set_dgram(OMNI, RT_DG_ALL, 0, 0, RT_DGRAM_outRAM_0 | RT_DGRAM_outRAM_1,
					   dg_outram_datalist);

	/* 1. Set the ALU switch on mux M to select input bit 1. 
	   2. Set the two DBM switch off muxes to select input bit 0. 
	   3. Set all other control bits to 0. */
	for (i=0; i<64; i++) {
		dg_ctrl_datalist[i].out = 1;
		dg_ctrl_datalist[i].dbmSel0 = 0;
		dg_ctrl_datalist[i].dbmSel1 = 0;
		dg_ctrl_datalist[i].aluFunc = 0;
		dg_ctrl_datalist[i].inA = 0;
		dg_ctrl_datalist[i].inB = 0;
		dg_ctrl_datalist[i].aluShfSel = 0;
		dg_ctrl_datalist[i].shfIn = 0;
		dg_ctrl_datalist[i].shfMod = 0;
		dg_ctrl_datalist[i].shfSel = 0;
	}
	pRT->w_rt_pg_set_dgram(OMNI, RT_DG_ALL, 0, 0, RT_DGRAM_CTRL, 
					  (UINT *)dg_ctrl_datalist);

	/* Set the EMU address controls. */

	/* Set the ECR maximum address register. */
	pRT->w_rt_pg_set_ecr_addr_max(OMNI, M_PG_ECR_ADD_MAX);

	/* Set the ECR minimum address register. */
	pRT->w_rt_pg_set_ecr_addr_min(OMNI, 0);

	/* Set the EMU main address mode mux select to ECR mode (3). */
	pRT->w_rt_pg_set_emu_addr_main_mod(OMNI, RT_EMU_MOD_ECR);

	/* Set the EMU alt address mode mux select to ECR mode (3). 
	   This may not be necessary when sram 1 is not used in 
	   the test. */
	pRT->w_rt_pg_set_emu_addr_alt_mod(OMNI, RT_EMU_MOD_ECR);

	/* Set the EMU data controls. */

	/* Set PG_EM0/1_MAIN_DAT_MOD which determines OMNI0/1 to EMU0/1 
	   main data exchange mode through emu fifo port 0. */
	pRT->w_rt_pg_set_emu_data_main_mod(OMNI, RT_EMU_ALL, RT_EMU_MOD_ECR);

	/* Set PG_EM0/1_ALT_DAT_MOD which determines OMNI0/1 to EMU0/1  
	   alt data exchange mode through emu fifo port 1. 
	   This may not be necessary when port 1 is not used in 
	   the test. */
	pRT->w_rt_pg_set_emu_data_alt_mod(OMNI, RT_EMU_ALL, RT_EMU_MOD_ECR);

	/* Set up PG_EMU_ACT0 to be 1. In the burst, always let
	   UR_EM_CFG_SEL to be 0 (cfgsel=0) so that PG_EMU_ACT0 is 
	   selected which enables the address control from OMNI 
	   to EMU. */
	/* This is the only structure member which is used in the 
	   ecr tests. */
	emu_cfg_datalist[0].act_en = TRUE;
	/* For the rest of the structure members which are not used
	   in the ecr tests, simply set them to 0. */
	emu_cfg_datalist[0].ftset_emu1 = 0;
	emu_cfg_datalist[0].dbm0_dgm = 0;
	emu_cfg_datalist[0].dbm0_dgn = 0;
	emu_cfg_datalist[0].dbm1_dgm = 0;
	emu_cfg_datalist[0].dbm1_dgn = 0;
	emu_cfg_datalist[0].lvm_m = 0;
	emu_cfg_datalist[0].lvm_n = 0;
	emu_cfg_datalist[0].lvm_o = 0;
	emu_cfg_datalist[0].lvm_p = 0;
	pRT->w_rt_pg_set_emu_cfg_ctrl(OMNI, RT_EMU_CFG0, emu_cfg_datalist);

	/* Set up all TG Out Muxes to have 48-bit input zero. */
	for (i=0; i<4; i++)
		tg_out_mux_src[i] = RT_TG_OUT_MX_IN_ZERO;
	pRT->w_rt_tg_set_tg_out_mx(OMNI, RT_TG_OUT_MX_ALL, tg_out_mux_src);

	/* Set up the ONYX registers. */

	/* 1 bit/pin */
	pRT->w_rt_ox_set_edge_mod(EMU, RT_OX_EDG_X1);

	/* Turn on read-modified-write. */
	pRT->w_rt_ox_set_rmw_disable(EMU, FALSE);

	/* No swap between omni_addr[15:0] and omni_addr[31:16]. */
	pRT->w_rt_ox_set_addr_swap(EMU, FALSE);

	pRT->w_rt_ox_set_data_swap(EMU, FALSE);

	/* Set the ECR data to come from port 0. */
	pRT->w_rt_ox_set_port(EMU, FALSE);

	/* Set the ECR IO mux. */
	io_mux_bitlist[0] = S_OX_IO_MX;
	for (i=0; i<S_OX_IO_MX; i++) {
		io_mux_bitlist[i+1] = i;
		io_mux_datalist[i] = i;
	}
	pRT->w_rt_ox_set_ox_io_mux(EMU, io_mux_bitlist, io_mux_datalist);

	/* Set EMU to be in combined mode which means that the 
	   the two srams on EMU are in the same data mode (ECR in 
	   this case. Please see rt_ox_set_sram_mod() below.) The two 
	   srams are treated as one big module and have one unified 
	   address space. */
	pRT->w_rt_ox_set_mod(EMU, RT_OX_COMB);

	/* Set the data mode of both srams on EMU to be ECR. */
	pRT->w_rt_ox_set_sram_mod(EMU, EMU_SRAM, RT_EMU_MOD_ECR);

	/* disable RA fail counters */
	pRT->w_rt_ox_set_ra_en(EMU, FALSE);
}

#endif

/* This function sets up the tg to run at the user selected period and 
 * generates a fail when f1 at fset=1 of a channel sees data=1 and generates a pass 
 * when a channel sees data=0. The format looks as follows:
 *                        fset 0: f1=DL, f2=DL, f3=DL, f4=DL;  tset 0: t1=t2=t3=t4=0ns
 *                        fset 1: f1=f1_expect, f2=DL, f3=DL, f4=DL;  
 */
void chk_pg_tgsetup(RtTgFmt f1_expect)
{
	UINT vplist_all[2]={1, RT_VP_ALL_CH};
	UINT vplist_sys[2]={1, RT_VP_SYS_CH};
	RtTgEnaDis data_ena[1]={RT_TG_ENABLE};
	UINT data_tim[1]={0};
	RtTgFmt data_fmt[1]={RT_FMT_DL};
	RtTgFrcDD dd_list[1]={RT_TG_FRC_DD_LO}; 
	RtTgFrcHIZ hiz_list[1]={RT_TG_FRC_HIZ_LO};
        /* lisa  03-04-2004  Modified the following line to avoid compilation
         * error. Also added RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI for enum type
         * RtTgErrLoop in rt_common.h.
	RtTgErrLoop data_err[1]={RT_TG_ERR_LOOP_DD_TO_COMP_HI|RT_TG_ERR_LOOP_DD_TO_COMP_LO};
        */
	RtTgErrLoop data_err[1]={RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI};

        /*enable all edges all channels*/
        pRT->w_rt_tg_set_chan_ena_dis_edge(vplist_sys, data_ena);

	/* Set 0 for TG_FMT_DRV_DD so that the drive data will be 0 
	   after the loop back. */
	pRT->w_rt_tg_set_pe_driver_state(vplist_sys, dd_list, hiz_list);

	/*set t1, t2, t3, t4 to 0 ps at addr 0*/
	pRT->w_rt_tg_set_t1(vplist_sys, 0, data_tim);
	pRT->w_rt_tg_set_t2(vplist_sys, 0, data_tim);
	pRT->w_rt_tg_set_t3(vplist_sys, 0, data_tim);
	pRT->w_rt_tg_set_t4(vplist_sys, 0, data_tim);

	/*f1=f2=f3=f4=drive low at addr=0*/ 
	pRT->w_rt_tg_set_f1(vplist_sys, 0, data_fmt);
	pRT->w_rt_tg_set_f2(vplist_sys, 0, data_fmt);
	pRT->w_rt_tg_set_f3(vplist_sys, 0, data_fmt);
	pRT->w_rt_tg_set_f4(vplist_sys, 0, data_fmt);
	/*f1=f2=f3=f4=drive low at addr=1*/
	pRT->w_rt_tg_set_f1(vplist_sys, 1, data_fmt);
	pRT->w_rt_tg_set_f2(vplist_sys, 1, data_fmt);
	pRT->w_rt_tg_set_f3(vplist_sys, 1, data_fmt);
	pRT->w_rt_tg_set_f4(vplist_sys, 1, data_fmt);
	/*f1=f1_expect at addr=1 for all the normal channels*/
	data_fmt[0]=f1_expect;
	pRT->w_rt_tg_set_f1(vplist_all, 1, data_fmt);

	pRT->w_rt_tg_set_period(OMNI, 0, (UINT) (cd_period*1e12));

	/*close error loop, a high from pg will create an error for that channel*/
	pRT->w_rt_set_err_loop(vplist_sys, data_err); 
}


// Commented out by lisa on 3/2/04 since EMU will be different on DPin96
// board.

#if 0

/* 
 * This function returns the size of EMU Sram 0, Sram 1 or Dram
 * on the specific slice. 
 *
 * emu - EMU0, EMU1, ...
 * ram - valid values are EMU_SRAM0, EMU_SRAM1, EMU_DRAM only.
 *
 */

UINT chk_pg_read_emu_ram_size(UINT emu, EmuRamId ram)
{
	UINT module;

	if (!pRT->w_rt_is_valid_emu(FALSE, emu, "chk_pg_read_emu_ram_size"))
		return 0;

	if ((ram != EMU_SRAM0) && (ram != EMU_SRAM1) && (ram != EMU_DRAM)) {
		rt_print_error("CD_ERROR> %s(): ram = %d (0x%x) is an invalid value.", "chk_pg_rdbk_ram_size", ram, ram);
		return 0;
	}

	/* Convert from EmuRamId to NvmModuleType. */
	if (ram == EMU_SRAM0)
		module = NV_SRAM0;
	else if (ram == EMU_SRAM1)
		module = NV_SRAM1;
	else       
		module = NV_DRAM;

	/* Choose which slice (emu-EMU0) to get the ram size. */
	/* NvmSelectSlot will modulate slice (emu-EMU0) by "n_emu". */
	if (NvmSelectSlot(emu-EMU0)) {

		if (Inhouse) 
			return((UINT)NvmGetEmuRamSize(module));
		else
			return((UINT)CfgGetEmuRamSize(module));

	} else {
		CD_ERROR(chk_pg_rdbk_ram_size(): slot can not be selected.);
		return 0;
	}
}


/* 
 * This function writes 0 to a block of emu ram. 
 *
 * emu - Which emu to clear. Valid values are EMU or EMU0, EMU1 ...
 * ram - Valid values are EMU_SRAM0, EMU_SRAM1, EMU_DRAM. 
 *       EMU_SRAM is an invalid value. 
 * sAddr - Starting address in the emu ram to clear (288bit wide).
 *         If the mode is combined mode, the value of sAddr for the 
 *         first address in sram1 is equal to the size of sram0.
 * nAddr - The total number of addresses (288 bit quantities) to 
 *         clear in the emu ram.
 * 
 */

/* max buffer size for emu burst write/read.
 * Each EmuRamData needs 288 bits so the buffer needs 288k heep memory
 * which is reasonable.
 * The burst write will break down into blocks if the buffer is larger
 * than the BIF burst limit which is 4096 bytes = 113 buffer size,
 * so as long as S_BST_BLK is larger than 113, the burst feature is 
 * fully used. */
#define S_BST_BLK     1024

void chk_pg_clear_emu_ram(UINT emu, EmuRamId ram, UINT sAddr, UINT nAddr)
{
	UINT i, j;
	EmuRamData *pData;
	UINT blkSize;

	if (!pRT->w_rt_is_valid_emu(TRUE, emu, "chk_pg_clear_emu_ram"))
		return;

	if ((ram>EMU_SRAM1) && (ram!=EMU_DRAM)) {
		CD_ERROR(chk_pg_clear_emu_ram(): Invalid value for ram.);
		return;
	}

	blkSize = (nAddr > S_BST_BLK) ? S_BST_BLK : nAddr;
	pData = (EmuRamData *)calloc(nAddr, sizeof(EmuRamData));

	if (pRT->w_rt_is_null_pointer((UINT *)pData, "pData", "chk_pg_clear_emu_ram"))
		return;

	for (i=0; i<blkSize; i++)
		for (j=0; j<EMU_RAM_NELEM; j++)
			pData[i][j] = 0;

	pRT->w_KEmuBurstWrite(emu, ram, sAddr, pData, blkSize, nAddr);

	free(pData);
}


/* 
 * This function checks if a single emu or all emus' configurations are valid.
 * It should be called at the beginning of each EMU related test program.
 *
 * emu        - Which emu to check. Valid values are EMU or EMU0, EMU1 ...
 * sram0_size - Minimum SRAM0 size required on "emu". 
 * sram1_size - Minimum SRAM1 size required on "emu". 
 * dram_size  - Minimum DRAM size required on "emu". 
 * funcName   - Calling function's name.
 *
 */
BOOL chk_pg_is_valid_emu_config(UINT emu, UINT sram0_size, UINT sram1_size, 
								UINT dram_size, const char *funcName)
{
	UINT i;

	if (!pRT->w_rt_is_valid_emu(TRUE, emu, "chk_pg_is_valid_emu_config"))
		return FALSE;

    if (emu == EMU) {
		for (i=0; i<n_emu; i++) {
			if (!_chk_pg_is_valid_single_emu_config(EMU0+i, sram0_size, sram1_size, dram_size, funcName))
				return FALSE;
		}

		return TRUE;
	} else 
		return(_chk_pg_is_valid_single_emu_config(emu, sram0_size, sram1_size, dram_size, funcName));
}


/* 
 * This function checks if a single emu's configuration is valid. 
 *
 * emu        - Which emu to check. Valid values are: EMU0, EMU1 ...
 * sram0_size - Minimum SRAM0 size required on "emu". 
 * sram1_size - Minimum SRAM1 size required on "emu". 
 * dram_size  - Minimum DRAM size required on "emu". 
 * funcName   - Name of the function which called chk_pg_is_valid_emu_config().
 *
 */
static BOOL _chk_pg_is_valid_single_emu_config(UINT emu, UINT sram0_size, 
					UINT sram1_size, UINT dram_size, const char *funcName)
{
	UINT ram_size;

	if (sram0_size > 0) {
		ram_size = chk_pg_read_emu_ram_size(emu, EMU_SRAM0);
		if (ram_size < sram0_size) {
			rt_print_error("CD_ERROR> %s(): Test aborted since SRAM0 size = %u (0x%x). It is smaller than the required size: %u (0x%x)", 
				funcName, ram_size, ram_size, sram0_size, sram0_size);
			return FALSE;
		}
	}

	if (sram1_size > 0) {
		ram_size = chk_pg_read_emu_ram_size(emu, EMU_SRAM1);
		if (ram_size < sram1_size) {
			rt_print_error("CD_ERROR> %s(): Test aborted since SRAM1 size = %u (0x%x). It is smaller than the required size: %u (0x%x)", 
				funcName, ram_size, ram_size, sram1_size, sram1_size);
			return FALSE;
		}
	}

	if (dram_size > 0) {
		ram_size = chk_pg_read_emu_ram_size(emu, EMU_DRAM);
		if (ram_size < dram_size) {
			rt_print_error("CD_ERROR> %s(): Test aborted since DRAM size = %u (0x%x). It is smaller than the required size: %u (0x%x)", 
				funcName, ram_size, ram_size, dram_size, dram_size);
			return FALSE;
		}
	}

	return TRUE;
}

#endif


#if 0   // Commented out by lisa on 3/2/04
void chk_pg_scan_setup(RtOxDataWdth data_wdth)
{
	pRT->w_rt_ox_set_mod(EMU0, RT_OX_COMB);
	pRT->w_rt_ox_set_sram_mod(EMU0, EMU_SRAM, RT_EMU_MOD_ECR);
	pRT->w_rt_ox_set_sram_wdth(EMU0, EMU_SRAM, data_wdth);
	pRT->w_rt_ox_set_edge_mod(EMU0, RT_OX_EDG_X1); /* 1 bit/pin */

	pRT->w_rt_ox_set_ra_en(EMU0, TRUE);
	pRT->w_rt_ox_set_scan_mod(EMU0, RT_OX_SCAN_NORM);
	pRT->w_rt_ox_set_scan_col_addr_min(EMU0, 0);
	pRT->w_rt_ox_set_scan_col_addr_max(EMU0, 0);
	pRT->w_rt_ox_set_scan_row_addr_min(EMU0, 0);
	pRT->w_rt_ox_set_scan_row_addr_max(EMU0, 0);
	pRT->w_rt_ox_set_scan_dir_dec(EMU0, FALSE);     /* increment */
	pRT->w_rt_ox_set_scan_dir_fast_col(EMU0, TRUE); /* fast Y    */
	chk_pg_set_mux_diagonal3(rt_ox_set_scan_addr_mux, EMU0, S_OX_RA_SCN_ADD_MX);
	pRT->w_rt_ox_clear_io_fc(EMU0);
	pRT->w_rt_ox_set_updt_mod(EMU0, RT_OX_UPDT_NO); /* no update of RA counters, but scan IO FC should still be updated */

	/* disable RA fail counters */
	pRT->w_rt_ox_set_ra_en(EMU0, FALSE);
}
#endif

