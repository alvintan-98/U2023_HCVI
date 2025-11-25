#pragma once
// - smc_chk_pg_brac.h

#ifndef SMC_CHK_PG_BRAC_H
#define SMC_CHK_PG_BRAC_H

#include "cd_pg.h"
#include "dcTaskBase.h"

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

class CSCChkPgBracSf
{
public:

    CSCChkPgBracSf(CTaskBase *DCInterface);
    ~CSCChkPgBracSf(){}

    teStepResult branch_sf_Run(unsigned int idSlot, double* pPeriod, int* pChannel);
private:
	CSCKalosRT* m_pKRT;
    CTaskBase*  m_DCInterface;

    UINT m_uSlot;
    UINT m_uSlice;

    int m_dpin96_board_index;
    CSCTHConfigMap::SlotConfigMap m_dpin96_configMap;

    void dlog_btest(UINT addr, UINT act, UINT exp);
    const char *getSlotSlice();
    void _brac_sf_setup(void);
    teStepResult _brac_sf_one_chnl(UINT chnl);
    teStepResult _brac_sf_rdbk(UINT chnl_n);
    STATUS _brac_sf_load_uram(void);
    void _free_memory();
    void rt_print_error(const char* szStr);
    char* getSlotStr();
};

class CSCChkPgBracScf
{
public:
    CSCChkPgBracScf(CTaskBase *DCInterface);
    ~CSCChkPgBracScf(){}

    teStepResult branch_scf_Cfg_Run(unsigned int idSlot);
private:
    teStepResult branch_scf_Run(unsigned int idSlot);
    CSCKalosRT* m_pKRT;
    CTaskBase*  m_DCInterface;

    UINT m_uSlot;
    UINT m_uSlice;

    int m_dpin96_board_index;
    CSCTHConfigMap::SlotConfigMap m_dpin96_configMap;

    teStepResult _pg_brac_scf(UINT which_test);
    void _pg_brac_scf_uram_1(void);
    void _pg_brac_scf_uram_2(void);
    void _pg_brac_scf_uram_3(void);
    teStepResult _brac_scf_rdbk_pc(UINT omni, UINT chan, UINT exp, unsigned int &testID, const char *comment);
    teStepResult _brac_scf_rdbk_hist_pc(UINT omni, UINT chan, UINT startaddr, UINT endaddr,
                                        UINT *exp_list, unsigned int &testID, const char* comment);
    teStepResult _brac_scf_rdbk_cga(UINT omni, UINT chan, UINT64 exp, unsigned int &testID, const char * comment);
    bool dlog_btest(UINT addr, UINT act, UINT exp, unsigned int testID, int channel, const char *comment);
    teStepResult chk_pg_rdbk_hist_32bit_or_less(UINT omni, ChkHistPg histPg, UINT HW_A_addr,
                                                UINT startaddr, UINT endaddr, UINT *exp_list,
                                                unsigned int &testID, int chan, const char * comment);
    void rt_print_error(const char* szStr);
    char* getSlotStr();

    void _free_memory();
};


#endif // SMC_CHK_PG_BRAC_H
