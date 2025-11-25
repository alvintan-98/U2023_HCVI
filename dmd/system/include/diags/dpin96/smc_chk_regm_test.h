#pragma once
#ifndef __SMC_CHK_REGM_CLASS__H__
#define __SMC_CHK_REGM_CLASS__H__

#include "CardImpBase.h"
#include <iostream>
#include "dcInterfaceDef.h"
#include "ktypes.h"

class CTaskBase;

#ifndef STEP_RESULT_VALS
    #define STEP_RESULT_VALS

    enum teStepResult
    {
        keSR_NONE    = keTR_NONE,
        keSR_PASSED  = keTR_PASSED,
        keSR_FAILED  = keTR_FAILED,
        keSR_ABORTED = keTR_ABORTED,
        keSR_STOPFAILED
    };

#endif
class SMChkRegm
{
protected:
    BOOL            m_regmemReadTrace;
    CTaskBase*      m_ptrTaskBase;
    unsigned int    m_uSlot;
    unsigned int    m_uSlice;

public:
    int m_K2burst_cnt;
    int m_K_cnt; /* total number of K2read and K2write. */

    SMChkRegm(CTaskBase* pTaskBase)  {  m_regmemReadTrace=FALSE; m_ptrTaskBase=pTaskBase; m_K2burst_cnt=m_K_cnt=0; }
    virtual ~SMChkRegm()  {}

    void setSlot(unsigned int slot) { m_uSlot=slot; }
    void setSlice(unsigned int slice) { m_uSlice=slice; }


private:
    void pbtest48_HeaderOutput();

/* Private Function Prototypes */
    teStepResult RegMemTest(UINT asic, RtAddress reg, BOOL isChan, unsigned int &testID);
    teStepResult DataUnique(UINT asic, RtAddress reg, UINT *fcnt, BOOL isChan, unsigned int &testID);
    teStepResult ZeroOneTest(UINT asic, RtAddress reg, UINT data, UINT *fcnt, BOOL isChan, unsigned int &testID, const char * comment);
    teStepResult Walk1Test(UINT asic, RtAddress reg, UINT mask, UINT *fcnt, BOOL isChan, unsigned int &testID, const char * comment);
    teStepResult AddrUnique(UINT asic, RtAddress reg, UINT size, UINT *fcnt, BOOL isChan, unsigned int &testID);
    void   WriteMaskToOneLocationZeroToRest(UINT asic, RtAddress reg,
                UINT addrWalk1, UINT mask, UINT size);
    teStepResult ReadbackMaskToOneLocationZeroToRest(UINT asic, RtAddress reg,
                UINT addrWalk1, UINT mask, UINT size,
                STATUS *fflg, UINT *fcnt, BOOL isChan, unsigned int testID, const char * comment);
    teStepResult CheckerBoard(UINT asic, RtAddress reg, UINT size, UINT *fcnt, BOOL isChan, unsigned int &testID);
    teStepResult ChkbrdOnePattern(UINT asic, RtAddress reg, UINT size, UINT dataEven,
                               UINT dataOdd, STATUS *fflg, UINT *fcnt, BOOL isChan, unsigned int &testID,
                               const char *comment);
    teStepResult ReadbackReg(UINT asic, RtAddress reg, UINT offset, UINT expData, STATUS *fflg, UINT *fcnt,
                             BOOL isChan, unsigned int testID, const char * comment);
    teStepResult ReadCentralReg(UINT asic, RtAddress reg, UINT offset, UINT expData,
                             STATUS *fflg, UINT *fcnt, unsigned int testID, const char * comment);
    void   ReadTracePrintf(UINT asic, UINT addr, UINT expData, UINT actData,
                            const char *detail, int chanNum);
    teStepResult ReadChannelReg(UINT asic, RtAddress reg, UINT offset, UINT expData,
                             STATUS *fflg, UINT *fcnt, unsigned int testID, const char * comment);
    teStepResult ReadChannelSerial(UINT asic, RtAddress reg, UINT offset,
                                UINT expData, STATUS *fflg, UINT *fcnt, unsigned int testID, const char * comment);
    teStepResult ReadChannelInvertParallel(UINT asic, RtAddress reg, UINT offset,
                                        UINT expData, STATUS *fflg, UINT *fcnt, unsigned int testID, const char * comment);

public:
    teStepResult chk_regm_cent(UINT asic, RtAddress reg, unsigned int &testID);
    teStepResult chk_regm_chan(UINT asic, RtAddress reg, unsigned int &testID);
    void ClearMemory(UINT asic, RtAddress reg);
    void BurstWriteTwoData(UINT asic, RtAddress reg, UINT dataEven, UINT dataOdd);
    teStepResult BurstReadCentralRam(UINT asic, RtAddress reg, UINT size,
                           UINT dataEven, UINT dataOdd, STATUS *fflg, UINT *fcnt,
                           unsigned int & testID, const char * comment);
    teStepResult BurstReadChannelRam(UINT asic, RtAddress reg, UINT size,
                           UINT dataEven, UINT dataOdd, STATUS *fflg, UINT *fcnt,
                           unsigned int & testID, const char * comment);

};


class SMCChkRegmOmni  : public SMChkRegm
{
    void init_vp_map (void);
public:
    SMCChkRegmOmni(CTaskBase* pTaskBase) : SMChkRegm(pTaskBase) {}
    virtual ~SMCChkRegmOmni() {}

    teTaskResult Run(unsigned int idSlot);

    teStepResult omni_anc(UINT omni, unsigned int &testID);
    teStepResult omni_bd_flipflop(UINT omni, unsigned int &testID);
    teStepResult omni_cal(UINT omni, unsigned int &testID);
    teStepResult omni_comm_ram(UINT omni, unsigned int &testID);
    teStepResult omni_cg(UINT omni, unsigned int &testID);
    teStepResult omni_dg(UINT omni, unsigned int &testID);
    teStepResult omni_dbm(UINT omni, unsigned int &testID);
    teStepResult omni_debug(UINT omni, unsigned int &testID);
    teStepResult omni_emu_fifo(UINT omni, unsigned int &testID);
    teStepResult omni_hist_ram_pg(UINT omni, unsigned int &testID);
    teStepResult omni_hist_ram_tg(UINT omni, unsigned int &testID);
    teStepResult omni_mdut_cent(UINT omni, unsigned int &testID);
    teStepResult omni_mdut_chan(UINT omni, unsigned int &testID);
    teStepResult omni_period_gen(UINT omni, unsigned int &testID);
    teStepResult omni_pg_reg(UINT omni, unsigned int &testID);
    teStepResult omni_scram(UINT omni, unsigned int &testID);
    //void _omni_spares(UINT omni);
    teStepResult omni_system(UINT omni, unsigned int &testID);
    teStepResult omni_tg_cent(UINT omni, unsigned int &testID);
    teStepResult omni_tg_chan(UINT omni, unsigned int &testID);
    teStepResult omni_top_circuit(UINT omni, unsigned int &testID);
    teStepResult omni_uram(UINT omni, unsigned int &testID);
    teStepResult omni_vp_ram(UINT omni, unsigned int &testID);

    // Boundary Flip Flop
    teStepResult omni_bd_flipflop_normal(UINT omni, unsigned int &testID);
    teStepResult omni_bd_flipflop_btm_in(UINT omni, unsigned int &testID);
    teStepResult omni_bd_flipflop_btm_out(UINT omni, unsigned int &testID);
    teStepResult omni_bd_flipflop_top_in(UINT omni, unsigned int &testID);
    teStepResult omni_bd_flipflop_top_out(UINT omni, unsigned int &testID);

    teStepResult regm_omni_cent(UINT omni, unsigned int &testID);
    teStepResult regm_omni_chan(UINT omni, unsigned int &testID);

};


class SMCChkRegmMC  : public SMChkRegm
{
public:
    SMCChkRegmMC(CTaskBase* pTaskBase) : SMChkRegm(pTaskBase) {}
    virtual ~SMCChkRegmMC() {}

    teTaskResult Run(unsigned int idSlot);

    bool mc_regmem_init(unsigned int slot);
    teStepResult regm_mc_cent(UINT chipID, unsigned int &testID);
    void mc_regmem_cleanup();

    teStepResult mc_conf(UINT chipID, unsigned int &testID);
    teStepResult mc_dram(UINT chipID, unsigned int &testID);
#if defined(DPIN96_REV_B)
    teStepResult mc_sram(UINT chipID, unsigned int &testID);
#endif
    teStepResult mc_sys(UINT chipID, unsigned int &testID);

    teStepResult mc_vmc_sys(UINT chipID, unsigned int &testID);
    teStepResult mc_vmc_capture(UINT chipID, unsigned int &testID);
    teStepResult mc_vload(UINT chipID, unsigned int &testID);

 private:
    csc::VecMemAddr m_vcMemSize;
};

#endif // __SMC_CHK_REGM_CLASS__H__

