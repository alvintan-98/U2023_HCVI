//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 1.2 $
//   $Date: 8/4/04 14:11a $
//   $Author: gschaps $
//
//****************************************************************************
//
//   $Workfile: CSCKalosRT.cpp $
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
//  2/13/04  1.0	   Gary Schaps	bug fix
//=============================================================================
#include "CSCKalosRT.h"
#include "dmdInterface.h"

#include "rt_i960.h"
#include "rt_pg.h"
#include "rt_mc.h"
#include "rt_pg_uram.h"
#include "rt_system.h"
#include "rt_search.h"

using namespace std;
using namespace csc_rt;
using namespace LTXC;

//##ModelId=3FCF969601EE
CSCKalosRT::CSCKalosRT( ):
    m_ulSlot(0)
{
 //   cout << "CSCKalosRT constructor is called." << endl;
    rt_init_vars();
}

//##ModelId=4036378E022D
CSCKalosRT::CSCKalosRT(unsigned int slot )
{
    m_ulSlot   = slot;
    rt_init_vars();

}

//##ModelId=3FCF968E010F
CSCKalosRT::~CSCKalosRT()
{

}

//##ModelId=4036378F0008
csc_rt::STATUS
CSCKalosRT::setInstrumentInfo( Core::InstrumentInfo const * instInfo )
{
   m_pInstInfo = instInfo;
   return rt_set_device_driver(instInfo);
}

Core::InstrumentInfo const *
CSCKalosRT::getInstrumentInfo( )
{
   return m_pInstInfo;
}

//
// rt_convert.cpp
//

//
// rt_i960.cpp
//
//##ModelId=3FCF968E01EB
const char*
CSCKalosRT::w_RtGetSectionName(csc_rt::UINT section){

    return RtGetSectionName(section);
}

//##ModelId=3FCF968E020B
const char*
CSCKalosRT::w_RtGetRegName(RtAddress _reg){

    return RtGetRegName(_reg);
}

//##ModelId=3FCF968E0227
csc_rt::UINT
CSCKalosRT::w_RtGetRegAddress(RtAddress _reg){

    return RtGetRegAddress(_reg);
}

//##ModelId=3FCF968E0231
csc_rt::UINT
CSCKalosRT::w_RtGetRegMask(RtAddress _reg){

    return RtGetRegMask(_reg);
}
void
CSCKalosRT::w_RtSetRegMask(RtAddress _reg, csc_rt::UINT mask){

    RtSetRegMask(_reg, mask);
}

//##ModelId=3FCF968E0233
csc_rt::UINT
CSCKalosRT::w_RtGetRegSize(RtAddress _reg){

    return RtGetRegSize(_reg);
}


//##ModelId=3FCF968E0279
csc_rt::UINT
CSCKalosRT::w_Kread(csc_rt::UINT section, csc_rt::UINT offset){

    return Kread(section, offset);
}

//##ModelId=3FCF968E0283
csc_rt::UINT
CSCKalosRT::w_K2read(csc_rt::UINT section, RtAddress _reg){

    return K2read(section, _reg);
}

//##ModelId=3FCF968E02AB
csc_rt::UINT
CSCKalosRT::w_K2readOffset(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT offset){

    return K2readOffset(section, _reg, offset);
}

//##ModelId=3FCF968E02BF
void
CSCKalosRT::w_K2burstread(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT offset,
			    csc_rt::UINT nElements, csc_rt::UINT* pResult){

    K2burstread(section, _reg, offset, nElements, pResult);
}

//##ModelId=3FCF968E02DC
void
CSCKalosRT::w_Kwrite(csc_rt::UINT section, csc_rt::UINT offset, csc_rt::UINT data){

    Kwrite(section, offset, data);
}

//##ModelId=3FCF968E02FB
void
CSCKalosRT::w_K2write(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT data){

    K2write(section, _reg, data);
}

//##ModelId=3FCF968E030E
void
CSCKalosRT::w_K2writeOffset(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT offset, csc_rt::UINT data){

    K2writeOffset(section, _reg, offset, data);
}

//##ModelId=3FCF968E0323
void
CSCKalosRT::w_K2burstwrite(csc_rt::UINT section, RtAddress _reg, csc_rt::UINT offset,
			    csc_rt::UINT nElements, csc_rt::UINT* pData){

    K2burstwrite(section, _reg, offset, nElements, pData);
}

//##ModelId=3FCF968E03C3
void
CSCKalosRT::w_KmodifyWrite(csc_rt::UINT section, csc_rt::UINT offset, csc_rt::UINT mask, csc_rt::UINT data){

    KmodifyWrite(section, offset, mask, data);
}

//##ModelId=3FCF968F00DE
csc_rt::STATUS
CSCKalosRT::w_rt_vp_init(csc_rt::UINT board_offset){

    rt_set_device_driver(m_pInstInfo);
    return rt_vp_init(board_offset);
}

//##ModelId=3FCF968F00E0
csc_rt::STATUS
CSCKalosRT::w_rt_kalos_set_mode(enum RtKalosMode _newmode, csc_rt::UINT flags){

    return w_rt_kalos_set_mode(_newmode, flags);
}

//##ModelId=3FCF968F00F2
csc_rt::STATUS
CSCKalosRT::w_rt_init_vars(){

    rt_set_device_driver(m_pInstInfo);
    return rt_init_vars();
}

//
// rt_pg_cg.cpp
//
//##ModelId=3FCF968F00F3
csc_rt::STATUS
CSCKalosRT::w_rt_pg_set_cg_ctr(csc_rt::UINT omni, csc_rt::UINT cg, csc_rt::UINT z, csc_rt::UINT y, csc_rt::UINT x){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_set_cg_ctr(omni, cg, z, y, x);
}

//##ModelId=3FCF968F011B
csc_rt::STATUS
CSCKalosRT::w_rt_pg_get_cg_ctr(csc_rt::UINT omni, csc_rt::UINT cg, csc_rt::UINT *z, csc_rt::UINT *y, csc_rt::UINT *x){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_get_cg_ctr(omni, cg, z, y, x);
}

//##ModelId=3FCF968F01B2
csc_rt::STATUS
CSCKalosRT::w_rt_pg_set_cg_ena(csc_rt::UINT omni, csc_rt::UINT cg, csc_rt::UINT z, csc_rt::UINT y, csc_rt::UINT x){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_set_cg_ena(omni, cg, z, y, x);
}

//
//  rt_pg_ctrl.cpp
//

csc_rt::STATUS
CSCKalosRT::w_rt_pg_start(csc_rt::UINT omni, csc_rt::UINT uram_addr, csc_rt::UINT reset, REAL timeout){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_start(omni, uram_addr, reset, timeout);
}

csc_rt::STATUS
CSCKalosRT::w_rt_pg_precondition_for_pat_burst(csc_rt::UINT omni, csc_rt::UINT uram_addr, csc_rt::UINT reset){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_precondition_for_pat_burst(omni, uram_addr, reset);
}

csc_rt::STATUS
CSCKalosRT::w_rt_pg_stop()
{
    rt_set_device_driver(m_pInstInfo);
	return rt_pg_stop();
}
//##ModelId=3FCF968F0323
csc_rt::STATUS
CSCKalosRT::w_rt_pg_get_busy(csc_rt::BOOL *busy){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_get_busy(busy);
}

//##ModelId=3FCF968F032D
csc_rt::STATUS
CSCKalosRT::w_rt_pg_set_stop_on_fail(csc_rt::UINT omni, csc_rt::BOOL sof){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_set_stop_on_fail(omni, sof);
}

//##ModelId=3FCF968F0369
csc_rt::STATUS
CSCKalosRT::w_rt_pg_set_tot_sf(csc_rt::UINT omni, csc_rt::BOOL sf_one){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_set_tot_sf(omni, sf_one);
}

//##ModelId=3FCF969000A5
csc_rt::STATUS
CSCKalosRT::w_rt_pg_pack_dgram_inJXor(csc_rt::UINT b35_18, csc_rt::UINT b17_0){

    return w_rt_pg_pack_dgram_inJXor(b35_18, b17_0);
}


//##ModelId=3FCF96910041
csc_rt::STATUS
CSCKalosRT::w_rt_hist_set_arm_en(csc_rt::UINT omni, csc_rt::UINT arm, csc_rt::UINT arm_en){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_set_arm_en(omni, arm, arm_en);
}

//##ModelId=3FCF9691006A
csc_rt::STATUS
CSCKalosRT::w_rt_hist_set_arm_val(csc_rt::UINT omni, csc_rt::UINT arm, csc_rt::UINT64 *arm_val){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_set_arm_val(omni, arm, arm_val);
}

//##ModelId=3FCF969100A5
csc_rt::STATUS
CSCKalosRT::w_rt_hist_set_trig_en(csc_rt::UINT omni, csc_rt::UINT trig, csc_rt::UINT trig_en){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_set_trig_en(omni, trig, trig_en);
}

//##ModelId=3FCF969100C4
csc_rt::STATUS
CSCKalosRT::w_rt_hist_set_trig_val(csc_rt::UINT omni, csc_rt::UINT trig, csc_rt::UINT64 *trig_val){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_set_trig_val(omni, trig, trig_val);
}

//##ModelId=3FCF96910100
csc_rt::STATUS
CSCKalosRT::w_rt_hist_set_ctrl(csc_rt::UINT omni, RtHistCtrl ctrl){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_set_ctrl(omni, ctrl);
}

//##ModelId=3FCF9691016D
csc_rt::STATUS
CSCKalosRT::w_rt_hist_set_cyc_ctr(csc_rt::UINT omni, csc_rt::UINT cyc_cnt){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_set_cyc_ctr(omni, cyc_cnt);
}

//##ModelId=3FCF96910255
csc_rt::STATUS
CSCKalosRT::w_rt_hist_clear(csc_rt::UINT omni){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_clear(omni);
}

//##ModelId=3FCF9691025F
csc_rt::STATUS
CSCKalosRT::w_rt_hist_set_addr(csc_rt::UINT omni, csc_rt::UINT addr){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_set_addr(omni, addr);
}

//##ModelId=3FCF96910286
csc_rt::STATUS
CSCKalosRT::w_rt_hist_get_pg(csc_rt::UINT omni, csc_rt::UINT histPg, csc_rt::UINT startaddr,
		csc_rt::UINT endaddr, csc_rt::UINT* datalist){

    rt_set_device_driver(m_pInstInfo);
    return rt_hist_get_pg(omni, histPg, startaddr, endaddr, datalist);
}

//##ModelId=3FCF969200C6
csc_rt::STATUS
CSCKalosRT::w_rt_pg_set_loop_ctr(csc_rt::UINT omni, csc_rt::UINT lc, csc_rt::UINT loop_cnt){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_set_loop_ctr(omni, lc, loop_cnt);
}

//##ModelId=3FCF969200ED
csc_rt::STATUS
CSCKalosRT::w_rt_pg_set_cyc_ctr_clk(csc_rt::UINT omni, csc_rt::BOOL cyc_clk){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_set_cyc_ctr_clk(omni, cyc_clk);
}

//##ModelId=3FCF96920120
csc_rt::STATUS
CSCKalosRT::w_rt_pg_set_cyc_ctr_stop(csc_rt::UINT omni, csc_rt::BOOL stop_en){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_set_cyc_ctr_stop(omni, stop_en);
}

//
// rt_pg_init.cpp
//
//##ModelId=3FCF969201AC
csc_rt::STATUS
CSCKalosRT::w_rt_pg_init(){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_init();
}

//##ModelId=3FCF969203E6
csc_rt::STATUS
CSCKalosRT::w_rt_pg_set_ir_global_mask(csc_rt::UINT omni, csc_rt::UINT gmask){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_set_ir_global_mask(omni, gmask);
}

//
//  rt_tg.cpp
//
//##ModelId=3FCF9693038D
void
CSCKalosRT::w_rt_ld_tset(csc_rt::UINT* vp, csc_rt::UINT es, REAL per, REAL t1, REAL t2, REAL t3, REAL t4){

    rt_set_device_driver(m_pInstInfo);
    rt_ld_tset(vp, es, per, t1, t2, t3, t4);
}

//##ModelId=3FCF969303AC
void
CSCKalosRT::w_rt_ld_fset(csc_rt::UINT* vp, csc_rt::UINT es, RtTgFmt t1, RtTgFmt t2, RtTgFmt t3, RtTgFmt t4){

    rt_set_device_driver(m_pInstInfo);
    rt_ld_fset(vp, es, t1, t2, t3, t4);
}

//##ModelId=3FCF969303E7
void
CSCKalosRT::w_rt_init_cal_ram(){

    rt_init_cal_ram();
}


//##ModelId=3FCF969303E9
void
CSCKalosRT::w_rt_init_drv_exp_cal(){

    rt_init_drv_exp_cal();
}


//##ModelId=3FCF9694000A
csc_rt::STATUS
CSCKalosRT::w_rt_tg_init(){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_init();
}

//##ModelId=3FCF9694000B
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_pe_driver_state(csc_rt::UINT *vplist, RtTgFrcDD* dd_list, RtTgFrcHIZ *hiz_list){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_pe_driver_state(vplist, dd_list, hiz_list);
}

//##ModelId=3FCF96940046
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_t1(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_t1(vplist, tset_addr, timVal);
}

//##ModelId=3FCF9694005A
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_t1(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_t1(vplist, tset_addr, timVal);
}

//##ModelId=3FCF96940077
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_t2(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_t2(vplist, tset_addr, timVal);
}

//##ModelId=3FCF9694008B
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_t2(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_t2(vplist, tset_addr, timVal);
}

//##ModelId=3FCF96940096
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_t3(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_t3(vplist, tset_addr, timVal);
}

//##ModelId=3FCF969400A9
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_t3(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_t3(vplist, tset_addr, timVal);
}

//##ModelId=3FCF969400BD
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_t4(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_t4(vplist, tset_addr, timVal);
}

//##ModelId=3FCF969400C9
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_t4(csc_rt::UINT *vplist, csc_rt::UINT tset_addr, csc_rt::UINT* timVal){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_t4(vplist, tset_addr, timVal);
}

//##ModelId=3FCF969400DC
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_chan_ena_dis_edge(csc_rt::UINT* vplist, RtTgEnaDis* enaDisFlag){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_chan_ena_dis_edge(vplist, enaDisFlag);
}

//##ModelId=3FCF9694010E
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_f1(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_f1(vplist, fset_addr, fmtlist);
}

//##ModelId=3FCF9694011A
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_f1(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_f1(vplist, fset_addr, fmtlist);
}

//##ModelId=3FCF96940137
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_f2(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_f2(vplist, fset_addr, fmtlist);
}

//##ModelId=3FCF9694014A
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_f2(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_f2(vplist, fset_addr, fmtlist);
}

//##ModelId=3FCF9694015E
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_f3(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_f3(vplist, fset_addr, fmtlist);
}

//##ModelId=3FCF96940169
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_f3(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_f3(vplist, fset_addr, fmtlist);
}

//##ModelId=3FCF96940190
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_f4(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_f4(vplist, fset_addr, fmtlist);
}

//##ModelId=3FCF9694019B
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_f4(csc_rt::UINT *vplist, csc_rt::UINT fset_addr, RtTgFmt *fmtlist){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_f4(vplist, fset_addr, fmtlist);
}

//##ModelId=3FCF969401AF
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_period(csc_rt::UINT omni_section, csc_rt::UINT eset_addr, csc_rt::UINT *periodp){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_period(omni_section, eset_addr, periodp);
}

//##ModelId=3FCF969401C2
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_period(csc_rt::UINT omni_section, csc_rt::UINT eset_addr, csc_rt::UINT period){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_period(omni_section, eset_addr, period);
}

//##ModelId=3FCF9694024E
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_a_fcnt(csc_rt::UINT *vplist, csc_rt::UINT *FailCountList){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_a_fcnt(vplist, FailCountList);
}

//##ModelId=3FCF96940263
csc_rt::STATUS
CSCKalosRT::w_rt_tg_get_fcnt(RtTgFcounter counter, csc_rt::UINT *vplist, csc_rt::UINT *FailCountListA, csc_rt::UINT *FailCountListB){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_get_fcnt(counter, vplist, FailCountListA, FailCountListB);
}

//##ModelId=3FCF969402A0
csc_rt::STATUS
CSCKalosRT::w_rt_set_err_loop(csc_rt::UINT *vplist, RtTgErrLoop* mask){

    rt_set_device_driver(m_pInstInfo);
    return rt_set_err_loop(vplist, mask);
}

//##ModelId=3FCF969402B2
csc_rt::STATUS
CSCKalosRT::w_rt_set_err_loop_same(csc_rt::UINT vp, RtTgErrLoop mask){

    rt_set_device_driver(m_pInstInfo);
    return rt_set_err_loop_same(vp, mask);
}

//##ModelId=3FCF9695014B
csc_rt::STATUS
CSCKalosRT::w_rt_tg_set_tg_out_mx(csc_rt::UINT omni_section, csc_rt::UINT mux, RtTgOutMxSrc *src){

    rt_set_device_driver(m_pInstInfo);
    return rt_tg_set_tg_out_mx(omni_section, mux, src);
}

void  CSCKalosRT::w_rt_LFSR_init(csc_rt::reg16 _seed)
{
   rt_LFSR_init(_seed);
}

csc_rt::reg16  CSCKalosRT::w_rt_LFSR_calc(csc_rt::UINT num, csc_rt::RT_BIT *stream)
{
   return rt_LFSR_calc(num, stream);
}


csc_rt::STATUS
CSCKalosRT::w_rt_pg_get_uram_addr(csc_rt::UINT omni, csc_rt::UINT *uram_addr){

    rt_set_device_driver(m_pInstInfo);
    return rt_pg_get_uram_addr(omni, uram_addr);
}

//
// rt_utility.cpp
//
//
//  rt_vp.cpp
//
//##ModelId=3FCF96960176
csc_rt::STATUS
CSCKalosRT::w_rt_vp_set_vp(csc_rt::UINT vp){

    rt_set_device_driver(m_pInstInfo);
    return rt_vp_set_vp(vp);
}

//##ModelId=3FCF96960180
csc_rt::STATUS
CSCKalosRT::w_rt_vp_get_vp(csc_rt::UINT *vp){

    rt_set_device_driver(m_pInstInfo);
    return rt_vp_get_vp(vp);
}

//##ModelId=3FCF9696018A
csc_rt::STATUS
CSCKalosRT::w_rt_vp_set_vp_map(csc_rt::UINT vp, csc_rt::UINT *pinList){

    rt_set_device_driver(m_pInstInfo);
    return rt_vp_set_vp_map(vp, pinList);
}


//
// rt_pg_asm.cpp
//
csc_rt::STATUS
CSCKalosRT::w_rt_asm_init(csc_rt::BOOL bDefaults){

    rt_set_device_driver(m_pInstInfo);
    return rt_asm_init(bDefaults);
}

csc_rt::STATUS
CSCKalosRT::w_rt_asm_uram(const char* text){

    rt_set_device_driver(m_pInstInfo);
    return rt_asm_uram(text);
}

csc_rt::STATUS
CSCKalosRT::w_rt_asm_load(csc_rt::UINT omni, int uramStart){

    rt_set_device_driver(m_pInstInfo);
    return rt_asm_load(omni, uramStart);
}

const OmniUramImage&
CSCKalosRT::w_rt_asm_getUramImage( )
{
    rt_set_device_driver(m_pInstInfo);
    return rt_asm_getUramImage( );
}

csc_rt::STATUS
CSCKalosRT::rt_asm_uram_image( OmniUramImage&       omniUramImage,
			       std::vector<string>& omniInstructions,
			       unsigned int         startAddress)
{
    return rt_asm_uram_image ( omniUramImage, omniInstructions, startAddress);
}

//
// rt_search.cpp
//
csc_rt::STATUS
CSCKalosRT::w_rt_search(SEARCH* src_pack){

    rt_set_device_driver(m_pInstInfo);
    return rt_search(src_pack);
}



//
//  rt_mc.cpp
//

csc_rt::STATUS
CSCKalosRT::w_rt_mc_reset(csc_rt::UINT emu){
    rt_set_device_driver(m_pInstInfo);
        return rt_mc_reset(emu);
}

// Added by Ben White, 2005-APR-26
// This will embed a version string in the compiled code.
#if defined(DPIN96_REV_B)
static const char *versB =  "RT library compiled for DPIN96_REV_B";
#endif

#if defined(DPIN96_REV_C)
static const char *versC =  "RT library compiled for DPIN96_REV_C";
#endif

#if defined(DEBUG_MODE)
static const char *debugMode =  "RT library compiled for FLAVOR=debug";
#endif

#if defined(RELEASE_MODE)
static const char *releaseMode =  "RT library compiled for FLAVOR=release";
#endif

