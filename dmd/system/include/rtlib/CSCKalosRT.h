#pragma once
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 1.2 $
//   $Date: 8/4/04 14:21a $
//   $Author: gschaps $
//
//****************************************************************************
//
//   $Workfile: CSCKalosRT.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:       1.0
//
//   Date:          11/14/03
//
//   Author:        Gary Schaps
//
//   Description:   Wrapper file for the Kalos RT library.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  	Description
//   -------- ----------   ------  	---------------------------------------
//  11/14/03  1.0	   Gary Schaps	Created
//  01/07/04  1.1          Gary Schaps  Changed from singleton to non-singleton
//  01/20/04  1.2          CKO          Changed to enum/macro encapsulate Kalos' enum
//  03/24/04  1.3          Hcai         Added functions for comparator mask/unmask
//  03/31/04  1.4          gschaps      Removed functions for emu
//  08/04/04  1.5          gschaps      Added getInstrumentInfo()
//=============================================================================
#ifndef __KalosRT_H_
#define __KalosRT_H_



#include "rt_common.h"
#include "OmniUramImage.h"
#include "testerbus/instrument/InstrumentInfo.h"

class CSCKalosRT {

	public:

        // default constructor
    CSCKalosRT( );

        ~CSCKalosRT();

        CSCKalosRT(unsigned int );

	csc_rt::STATUS setInstrumentInfo( LTXC::Core::InstrumentInfo const * instInfo );

	LTXC::Core::InstrumentInfo const * getInstrumentInfo( );

	    //
	    //  rt_convert.cpp
	    //

	    //
	    //  rt_i960.cpp
	    //
    const char* w_RtGetSectionName(csc_rt::UINT section);

            csc_rt::UINT w_RtGetBroadSection(csc_rt::UINT section);

            const char* w_RtGetRegName(RtAddress _reg);

            csc_rt::UINT w_RtGetRegAddress(RtAddress _reg);

            csc_rt::UINT w_RtGetRegMask(RtAddress _reg);

	    void w_RtSetRegMask(RtAddress _reg, csc_rt::UINT mask);

            csc_rt::UINT w_RtGetRegSize(RtAddress _reg);

	    csc_rt::UINT w_Kread(csc_rt::UINT section, csc_rt::UINT offset);

	    csc_rt::UINT w_K2read(csc_rt::UINT section, RtAddress _reg);

	    csc_rt::UINT w_K2readOffset(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT offset);

	    void w_K2burstread(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT offset,
			    csc_rt::UINT nElements, csc_rt::UINT* pResult);

	    void w_Kwrite(csc_rt::UINT section, csc_rt::UINT offset, csc_rt::UINT data);

	    void w_K2write(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT data);

	    void w_K2writeOffset(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT offset, csc_rt::UINT data);

	    void w_K2burstwrite(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT offset,
			    csc_rt::UINT nElements, csc_rt::UINT* pData);

	    void w_KmodifyWrite(csc_rt::UINT section, csc_rt::UINT offset, csc_rt::UINT mask, csc_rt::UINT data);


        // Lisa: 7/20/2004
	// csc_rt::STATUS w_rt_vp_init();
	    csc_rt::STATUS w_rt_vp_init(csc_rt::UINT board_offset);

	    csc_rt::STATUS w_rt_kalos_set_mode(enum RtKalosMode _newmode, csc_rt::UINT flags);

	    csc_rt::STATUS w_rt_init_vars();

	    //
	    // rt_pg_cg.cpp
	    //
    csc_rt::STATUS w_rt_pg_set_cg_ctr(csc_rt::UINT omni, csc_rt::UINT cg, csc_rt::UINT z, csc_rt::UINT y, csc_rt::UINT x);

            csc_rt::STATUS w_rt_pg_get_cg_ctr(csc_rt::UINT omni, csc_rt::UINT cg, csc_rt::UINT *z, csc_rt::UINT *y, csc_rt::UINT *x);

            csc_rt::STATUS w_rt_pg_set_cg_ena(csc_rt::UINT omni, csc_rt::UINT cg, csc_rt::UINT z, csc_rt::UINT y, csc_rt::UINT x);

	    //
	    // rt_pg_ctrl.cpp
	    //

	    csc_rt::STATUS w_rt_pg_start(csc_rt::UINT omni, csc_rt::UINT uram_addr, csc_rt::UINT reset, REAL timeout);

	    csc_rt::STATUS w_rt_pg_precondition_for_pat_burst(csc_rt::UINT omni, csc_rt::UINT uram_addr, csc_rt::UINT reset);

		csc_rt::STATUS w_rt_pg_stop();
	    csc_rt::STATUS w_rt_pg_get_busy(csc_rt::BOOL *busy);

	    csc_rt::STATUS w_rt_pg_set_stop_on_fail(csc_rt::UINT omni, csc_rt::BOOL sof);

	    csc_rt::STATUS w_rt_pg_set_tot_sf(csc_rt::UINT omni, csc_rt::BOOL sf_one);

	    csc_rt::STATUS w_rt_pg_pack_dgram_inJXor(csc_rt::UINT b35_18, csc_rt::UINT b17_0);


            csc_rt::STATUS w_rt_hist_set_arm_en(csc_rt::UINT omni, csc_rt::UINT arm, csc_rt::UINT arm_en);

	    csc_rt::STATUS w_rt_hist_set_arm_val(csc_rt::UINT omni, csc_rt::UINT arm, csc_rt::UINT64 *arm_val);

	    csc_rt::STATUS w_rt_hist_set_trig_en(csc_rt::UINT omni, csc_rt::UINT trig, csc_rt::UINT trig_en);

	    csc_rt::STATUS w_rt_hist_set_trig_val(csc_rt::UINT omni, csc_rt::UINT trig, csc_rt::UINT64 *trig_val);

	    csc_rt::STATUS w_rt_hist_set_ctrl(csc_rt::UINT omni, RtHistCtrl ctrl);

	    csc_rt::STATUS w_rt_hist_set_cyc_ctr(csc_rt::UINT omni, csc_rt::UINT cyc_cnt);

	    csc_rt::STATUS w_rt_hist_clear(csc_rt::UINT omni);

	    csc_rt::STATUS w_rt_hist_set_addr(csc_rt::UINT omni, csc_rt::UINT addr);

	    csc_rt::STATUS w_rt_hist_get_pg(csc_rt::UINT omni, csc_rt::UINT histPg, csc_rt::UINT startaddr,
		csc_rt::UINT endaddr, csc_rt::UINT* datalist);

	    csc_rt::STATUS w_rt_pg_set_loop_ctr(csc_rt::UINT omni, csc_rt::UINT lc, csc_rt::UINT loop_cnt);

	    csc_rt::STATUS w_rt_pg_set_cyc_ctr_clk(csc_rt::UINT omni, csc_rt::BOOL cyc_clk);

	    csc_rt::STATUS w_rt_pg_set_cyc_ctr_stop(csc_rt::UINT omni, csc_rt::BOOL stop_en);

            //
	    //  rt_pg_ctrl.cpp
	    //
    csc_rt::STATUS w_rt_pg_init();

	    csc_rt::STATUS rt_set_or_get_ram(csc_rt::BOOL isSetFunc, csc_rt::UINT section, RtAddress rAddr, csc_rt::UINT startOffset, csc_rt::UINT endOffset, csc_rt::UINT *datalist1, const char *datalist2, csc_rt::UINT mask, const char *funcName);

            csc_rt::STATUS w_rt_mc_wait(csc_rt::UINT emu, REAL timeout, const char *funcName, csc_rt::STATUS (*statusFunc)(csc_rt::UINT, csc_rt::BOOL *));

        //
	    // rt_pg_ir.cpp
	    //
            csc_rt::STATUS w_rt_pg_set_ir_global_mask(csc_rt::UINT omni, csc_rt::UINT gmask);

	    //
	    //  rt_tg.cpp
	    //
    void w_rt_ld_tset(csc_rt::UINT* vp, csc_rt::UINT es, REAL per, REAL t1, REAL t2, REAL t3, REAL t4);

	    void w_rt_ld_fset(csc_rt::UINT* vp, csc_rt::UINT es, RtTgFmt t1, RtTgFmt t2, RtTgFmt t3, RtTgFmt t4);

	    void w_rt_init_cal_ram();


            void w_rt_init_drv_exp_cal();


	    csc_rt::STATUS w_rt_tg_init();

	    csc_rt::STATUS w_rt_tg_set_pe_driver_state(csc_rt::UINT *vplist, RtTgFrcDD* dd_list, RtTgFrcHIZ *hiz_list);

	    csc_rt::STATUS w_rt_tg_set_t1(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal);

	    csc_rt::STATUS w_rt_tg_get_t1(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal);

	    csc_rt::STATUS w_rt_tg_set_t2(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal);

	    csc_rt::STATUS w_rt_tg_get_t2(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal);

	    csc_rt::STATUS w_rt_tg_set_t3(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal);

	    csc_rt::STATUS w_rt_tg_get_t3(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal);

	    csc_rt::STATUS w_rt_tg_set_t4(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal);

	    csc_rt::STATUS w_rt_tg_get_t4(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal);

            csc_rt::STATUS w_rt_tg_set_chan_ena_dis_edge(csc_rt::UINT* vplist, RtTgEnaDis* enaDisFlag);

            csc_rt::STATUS w_rt_tg_set_f1(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist);

            csc_rt::STATUS w_rt_tg_get_f1(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist);

            csc_rt::STATUS w_rt_tg_set_f2(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist);

            csc_rt::STATUS w_rt_tg_get_f2(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist);

            csc_rt::STATUS w_rt_tg_set_f3(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist);

            csc_rt::STATUS w_rt_tg_get_f3(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist);

            csc_rt::STATUS w_rt_tg_set_f4(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist);

            csc_rt::STATUS w_rt_tg_get_f4(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist);

	    csc_rt::STATUS w_rt_tg_get_period(csc_rt::UINT omni_section, csc_rt::UINT eset_addr, csc_rt::UINT *periodp);

	    csc_rt::STATUS w_rt_tg_set_period(csc_rt::UINT omni_section, csc_rt::UINT eset_addr, csc_rt::UINT period);

	    csc_rt::STATUS w_rt_tg_get_a_fcnt(csc_rt::UINT *vplist, csc_rt::UINT *FailCountList);

	    csc_rt::STATUS w_rt_tg_get_fcnt(RtTgFcounter counter, csc_rt::UINT *vplist, csc_rt::UINT *FailCountListA, csc_rt::UINT *FailCountListB);

            csc_rt::STATUS w_rt_set_err_loop(csc_rt::UINT *vplist, RtTgErrLoop* mask);

            csc_rt::STATUS w_rt_set_err_loop_same(csc_rt::UINT vp, RtTgErrLoop mask);

	    csc_rt::STATUS w_rt_tg_set_tg_out_mx(csc_rt::UINT omni_section, csc_rt::UINT mux, RtTgOutMxSrc *src);

	    void w_rt_set_mux_mode(const TVplist vplist, const RtTgMuxMode *valist);


   void w_rt_LFSR_init(csc_rt::reg16 _seed) ;
   csc_rt::reg16 w_rt_LFSR_calc(csc_rt::UINT num, csc_rt::RT_BIT *stream);


	    //
	    // rt_uram.cpp
	    //
    csc_rt::STATUS w_rt_pg_set_uram_addr(csc_rt::UINT omni, csc_rt::UINT uram_addr);

    csc_rt::STATUS w_rt_pg_get_uram_addr(csc_rt::UINT omni, csc_rt::UINT *uram_addr);

            //
            // rt_utility.cpp
            //
	    //
	    //  rt_vp.cpp
	    //
    csc_rt::STATUS w_rt_vp_set_vp(csc_rt::UINT vp);

            csc_rt::STATUS w_rt_vp_get_vp(csc_rt::UINT *vp);

            csc_rt::STATUS w_rt_vp_set_vp_map(csc_rt::UINT vp, csc_rt::UINT *pinList);

            //
            // rt_pg_asm.cpp
            //
            csc_rt::STATUS w_rt_asm_init(csc_rt::BOOL bDefaults);
            csc_rt::STATUS w_rt_asm_uram(const char* text);
            csc_rt::STATUS w_rt_asm_load(csc_rt::UINT omni, int uramStart);
	    const OmniUramImage& w_rt_asm_getUramImage( );

	    csc_rt::STATUS rt_asm_uram_image( OmniUramImage&            omniUramImage,
					      std::vector<std::string>& omniInstructions,
					      unsigned int              startAddress );



    //
    // rt_search.cpp
    //
    csc_rt::STATUS w_rt_search(SEARCH* src_pack);

    //
    //  rt_mc.cpp
    //
    csc_rt::STATUS w_rt_mc_reset(csc_rt::UINT emu);
	private:
        unsigned int m_ulSlot;

	LTXC::Core::InstrumentInfo const * m_pInstInfo;

};

#endif
