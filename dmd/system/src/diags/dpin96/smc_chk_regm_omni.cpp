/**********************************************************************
 * Module:  chk_regm_omni.c
 *
 * Author:  Lisa Xiang
 *          Copyright 2000-2001, Credence Systems Corporation
 *          Accomodated to SMC interface by Andranik Araratyan, 2006
 *
 * Purpose: Kalos II Register/Memory Diagnostics for OMNI
 *
 * Notes:
 *
 **********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include "chk_regm_test.h"
#include "cd_pg.h"
#include "system/include/diags/dpin96/temp_datalog.h"
#include "system/include/diags/dpin96/cd_global.h"
#include "CSCCaldiagInit.h"
#include "smc_chk_regm_test.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



//static void _omni_anc(UINT omni);
//static void _omni_bd_flipflop(UINT omni);
//static void _omni_cal(UINT omni);
//static void _omni_comm_ram(UINT omni);
//static void _omni_cg(UINT omni);
//static void _omni_dg(UINT omni);
//static void _omni_dbm(UINT omni);
//static void _omni_debug(UINT omni);
//static void _omni_emu_fifo(UINT omni);
//static void _omni_hist_ram_pg(UINT omni);
//static void _omni_hist_ram_tg(UINT omni);
//static void _omni_mdut_cent(UINT omni);
//static void _omni_mdut_chan(UINT omni);
//static void _omni_period_gen(UINT omni);
//static void _omni_pg_reg(UINT omni);
//static void _omni_scram(UINT omni);
////static void _omni_spares(UINT omni);
//static void _omni_system(UINT omni);
//static void _omni_tg_cent(UINT omni);
//static void _omni_tg_chan(UINT omni);
//static void _omni_top_circuit(UINT omni);
//static void _omni_uram(UINT omni);
//static void _omni_vp_ram(UINT omni);
//
//static void _regm_omni_cent(UINT omni);
//static void _regm_omni_chan(UINT omni);

// SPE these variables are already defined in elswere in libDiags.a
//SPE int K2burst_cnt;
//SPE int K_cnt; /* total number of K2read and K2write. */

/**********************************************************************
 * Top Level Test Block
 * --------------------
 * chk_regm_omni -- Test read/write of all Omni memories:
 *                  both channel and central.
 **********************************************************************/

/* lisa
void
chk_regm_omni(void)
*/
//SPE int main()
teTaskResult SMCChkRegmOmni::Run(unsigned int idSlot)
{
    UINT i, slot;
    teStepResult result = keSR_FAILED;
    teTaskResult overallResult = keTR_PASSED;

    std::stringstream sout;

//    if (chk_pg_file_open() == ERROR)
//        return keTR_FAILED;

//        system("date");

	m_K_cnt = 0;
	m_K2burst_cnt = 0;
    unsigned int testID = 0;

#if 0 /* lisa */
#ifdef DEBUG
	/* Initialize the optional subset of registers
	 * to test only for the DEBUG configurations.  */
	InitRegmemNameList();
#endif
#endif

    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &configMap(itr->second);
        if (configMap.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
            slot = configMap.get_m_slot();
            //SPE
            if(slot == idSlot)
            {
                pRT = new CSCKalosRT(slot);
                pRT->setInstrumentInfo(configMap.get_m_instInfoPtr());

                setSlot(slot);

                CSCCaldiagInit * myInit = new CSCCaldiagInit();
                (void) myInit->init_one_board(slot, configMap.get_m_instInfoPtr());

//SPE                               std::cout << std::endl << "Running omni_regmem diag for DPIN96 (slot:" <<
                /*sout << std::endl << "Running omni_regmem diag for DPIN96 (slot:" <<
                            slot << ")" << std::endl;
                m_ptrTaskBase->LogMessage(1,sout);*/

//                f_out << std::endl << "Running omni_regmem diag for DPIN96 (slot:" << slot << ")" << std::endl;

            // The following line is for debugging only
//SPE                               std::cout << "n_chnl=" << n_chnl << "  n_omni=" << n_omni << std::endl;
                /*sout << "n_chnl=" << n_chnl << "  n_omni=" << n_omni << std::endl;
                m_ptrTaskBase->LogMessage(1,sout);*/

//                f_out << "n_chnl=" << n_chnl << "  n_omni=" << n_omni << std::endl;

                chk_pg_1brd_cd_vplist_init();
                init_vp_map();

                chk_pg_cd_period_init();


//                      chk_regm_cent(IC0, R_IC_TIMER4_RNG);

                TPESetTestCount(NON_CHAN);
                /*smcLogOutput("==================================");
                  smcLogOutput(" OMNI0 Central Register/Memory");
                  smcLogOutput("=================================="); */
                setSlice(OMNI0);
                result = regm_omni_cent(OMNI0, testID);

                if(result != keSR_ABORTED  &&  result != keSR_STOPFAILED)
                {
                    if(result == keSR_FAILED)
                        overallResult = keTR_FAILED;

                    TPESetTestCount(MLT_CHAN);
                    /*smcLogOutput("=================================");
                      smcLogOutput(" OMNI0 Channel Register/Memory");
                      smcLogOutput("=================================");*/
                    setSlice(OMNI0);
                    result = regm_omni_chan(OMNI0, testID);

                    if(result != keSR_ABORTED  &&  result != keSR_STOPFAILED)
                    {
                        if(result == keSR_FAILED)
                            overallResult = keTR_FAILED;

                        if (n_omni > 1)
                        {
                            /*smcLogOutput("==================================");
                              smcLogOutput(" OMNI1 Central Register/Memory");
                              smcLogOutput("==================================");*/
                            setSlice(OMNI1);
                            result = regm_omni_cent(OMNI1, testID);

                            if(result != keSR_ABORTED  &&  result != keSR_STOPFAILED)
                            {
                                if(result == keSR_FAILED)
                                    overallResult = keTR_FAILED;

                                /*smcLogOutput("=================================");
                                  smcLogOutput(" OMNI1 Channel Register/Memory");
                                  smcLogOutput("=================================");*/
                                setSlice(OMNI1);
	                            result = regm_omni_chan(OMNI1, testID);

                                if(result == keSR_FAILED)
                                    overallResult = keTR_FAILED;
                            }
                        }
                    }
                }

                chk_pg_cd_vplist_free();

                delete pRT;
                    //SPE exit loop
                    break;
#if 0
            // 2005-05-12:  This causes a hangup when the diag exits.
                (void) myInit->init_one_board(slot, configMap.get_m_instInfoPtr());
#endif
                delete myInit;
                myInit = 0;
            }

        }
    }

    //regm_print_cnt(FALSE, m_K_cnt);
    //regm_print_cnt(TRUE, m_K2burst_cnt);

//    chk_pg_file_close();

    //        system("date");

    switch(result) {
    case keSR_STOPFAILED:   // Max fail count has reached
    case keSR_FAILED:       return keTR_FAILED;  // possible if no DPIN96 found in given slot
    case keSR_ABORTED:      return keTR_ABORTED;  // possible if no DPIN96 found in given slot
     // just not to give warning during the build
    case keSR_NONE:
    case keSR_PASSED:
    default:  ;
    }

    return overallResult;
}

/**********************************************************************
 * Tests that call chk_regm_cent and chk_regm_chan
 **********************************************************************/

teStepResult SMCChkRegmOmni::regm_omni_cent(UINT omni, unsigned int &testID)
{
    teStepResult overallResult = keSR_PASSED;

    teStepResult result = omni_anc(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_bd_flipflop(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_comm_ram(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_cg(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_dg(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_dbm(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_debug(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_emu_fifo(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_hist_ram_pg(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_mdut_cent(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_period_gen(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_pg_reg(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_scram(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_system(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_tg_cent(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_top_circuit(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_uram(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_vp_ram(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    return overallResult;
}

teStepResult SMCChkRegmOmni::regm_omni_chan(UINT omni, unsigned int &testID)
{
    teStepResult overallResult = keSR_PASSED;

    teStepResult result;
    result = omni_cal(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_hist_ram_tg(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_mdut_chan(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

//	_omni_spares(omni);
    result = omni_tg_chan(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    return overallResult;
}

/*
 * ANC
 */
teStepResult SMCChkRegmOmni::omni_anc(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[3] = { R_PG_ANC_ACML_RAM,
                             R_PG_ANC_ACML_RAM_ADDR,
                             R_PG_ANC_ACML_OVFL };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 3;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}


teStepResult SMCChkRegmOmni::omni_bd_flipflop(UINT omni, unsigned int &testID)
{
    teStepResult overallResult = keSR_PASSED;

    teStepResult result = omni_bd_flipflop_normal(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_bd_flipflop_btm_in(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_bd_flipflop_btm_out(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_bd_flipflop_top_in(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = omni_bd_flipflop_top_out(omni, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    return overallResult;
}

teStepResult SMCChkRegmOmni::omni_bd_flipflop_normal(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[4] = { R_PG_DB_DRV_EM_BTM_IN,
                             R_PG_DB_DRV_EM_BTM_OUT,
                             R_PG_DB_DRV_EM_TOP_IN,
                             R_PG_DB_DRV_EM_TOP_OUT };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 4;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

teStepResult SMCChkRegmOmni::omni_bd_flipflop_btm_in(UINT omni, unsigned int &testID)
{
	/* set BTM_IN */
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_IN, 1);

    RtAddress addrSet[10] = { R_PG_IN_ANC_BSY,
                             R_PG_IN_ANC_FAIL,
                             R_PG_IN_EM1_C_DAT,
                             R_PG_IN_EM1_C_DAT_EN,
                             R_PG_IN_EM1_C_DAT_MS,
                             R_PG_IN_EM1_D_DAT,
                             R_PG_IN_EM1_D_DAT_EN,
                             R_PG_IN_EM1_D_DAT_MS,
                             R_PG_IN_EM1_ECR_FLG,
                             R_PG_IN_EM1_ES_EXT
                            };

    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 10;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        {

	        /* Resume the default value. */
	        pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_IN, 0);
            return result;
        }
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

	/* Resume the default value. */
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_IN, 0);

    return overallResult;
}

teStepResult SMCChkRegmOmni::omni_bd_flipflop_btm_out(UINT omni, unsigned int &testID)
{
	/* set BTM_OUT */
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_OUT, 1);

    RtAddress addrSet[6] = { R_PG_OUT_EM1_BDIR_C,
                             R_PG_OUT_EM1_BDIR_D,
                             R_PG_OUT_EM1_CH_1_SF,
                             R_PG_OUT_EM1_CH_1_SF_MS,
                             R_PG_OUT_EM1_CH_2_SF,
                             R_PG_OUT_EM1_CH_2_SF_MS
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 6;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        {
	        /* Resume the default value. */
	        pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_OUT, 0);
            return result;
        }
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

	/* Resume the default value. */
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_OUT, 0);

    return overallResult;
}


teStepResult SMCChkRegmOmni::omni_bd_flipflop_top_in(UINT omni, unsigned int &testID)
{
	/* set TOP_IN */
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_IN, 1);

    RtAddress addrSet[9] = { R_PG_IN_DRAM_BSY,
                             R_PG_IN_EM0_A_DAT,
                             R_PG_IN_EM0_A_DAT_EN,
                             R_PG_IN_EM0_A_DAT_MS,
                             R_PG_IN_EM0_B_DAT,
                             R_PG_IN_EM0_B_DAT_EN,
                             R_PG_IN_EM0_B_DAT_MS,
                             R_PG_IN_EM0_ECR_FLG,
                             R_PG_IN_EM0_ES_EXT
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 9;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

	/* Resume the default value. */
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_IN, 0);

    return overallResult;
}

teStepResult SMCChkRegmOmni::omni_bd_flipflop_top_out(UINT omni, unsigned int &testID)
{
	/* set TOP_OUT */
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_OUT, 1);

    RtAddress addrSet[15] = { R_PG_OUT_EM0_BDIR_A,
                             R_PG_OUT_EM0_BDIR_B,
                             R_PG_OUT_EM0_ADD,
                             R_PG_OUT_EM0_ADD_ALT,
                             R_PG_OUT_EM0_CH_1_SF,
                             R_PG_OUT_EM0_CH_1_SF_MS,
                             R_PG_OUT_EM0_CH_2_SF,
                             R_PG_OUT_EM0_CH_2_SF_MS,
                             R_PG_OUT_EM_ALT_XFR,
                             R_PG_OUT_EM_ALT_XFR2,
                             R_PG_OUT_EM_DRAM_STRT,
                             R_PG_OUT_EM_MEM_SEL,
                             R_PG_OUT_EM_XFR,
                             R_PG_OUT_EM_XFR2,
                             R_PG_OUT_FLG_DEL
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 15;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        {
	        /* Resume the default value. */
	        pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_OUT, 0);

            return result;
        }
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

	/* Resume the default value. */
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_OUT, 0);

    return overallResult;
}

/*
 * Cal
 * ---
 * Do not test:
 *     TG_CAL_RAM - same address space as TG_CAL_RAM0-3
 *                  It's kept just for hardware engr to generate db_define.v
 *                  Software shall always use TG_CAL_RAM0-3.
 *     TG_CLK10_2P5_CAL_RDBK - read only
 *     TG_CLK10_2P5_CAL_CNTR - read only
 *     TG_A_DRV_VRN_CFG	- not designed
 *     TG_A_EXP_VRN_CFG	- not designed
 *     TG_B_DRV_VRN_CFG	- not designed
 *     TG_B_EXP_VRN_CFG	- not designed
 *     TG_C_DRV_VRN_CFG	- not designed
 *     TG_C_EXP_VRN_CFG	- not designed
 *     TG_D_DRV_VRN_CFG	- not designed
 *     TG_D_EXP_VRN_CFG	- not designed
 */

teStepResult SMCChkRegmOmni::omni_cal(UINT omni, unsigned int &testID)
{
	std::vector<UINT> pData;

    RtAddress addrSet1[7] = { R_TG_ALL_VRN_CAL_RAM,
                             R_TG_CAL_MOD,
                             R_TG_CAL_RAM0,
                             R_TG_CAL_RAM1,
                             R_TG_CAL_RAM2,
                             R_TG_CAL_RAM3,
                             R_TG_CLK10_2P5_CAL_MOD
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i = 1;
	if (DSIMACTIVE)
        i = 0;

    for(;   i < 7;   i++)
    {
	    result = chk_regm_chan(omni, addrSet1[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

        /* lisa
	if (regmem_enable("TG_CLK10_2P5_CAL_VAL")) {
        */
		chk_regm_save_chan(OMNI, R_TG_CLK10_2P5_CAL_VAL, pData);

        result = chk_regm_chan(omni, R_TG_CLK10_2P5_CAL_VAL, testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;

        chk_regm_rstr_chan(OMNI, R_TG_CLK10_2P5_CAL_VAL, pData);
        /* lisa
	}
	if (regmem_enable("TG_EVEN_ODD_CH_MX_MOD")) {
        */
		chk_regm_save_chan(OMNI, R_TG_EVEN_ODD_CH_MX_MOD, pData);

        result = chk_regm_chan(omni, R_TG_EVEN_ODD_CH_MX_MOD, testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;

        chk_regm_rstr_chan(OMNI, R_TG_EVEN_ODD_CH_MX_MOD, pData);
        /* lisa
	}
        */

    RtAddress addrSet2[17] = { R_TG_VRN_SDB_MOD,

	                          /* TG A */
                              R_TG_A_DRV_CAL,
                              R_TG_A_DRV_VRN_CAL_RAM,
                              R_TG_A_EXP_CAL,
                              R_TG_A_EXP_VRN_CAL_RAM,

	                          /* TG B */
                              R_TG_B_DRV_CAL,
                              R_TG_B_DRV_VRN_CAL_RAM,
                              R_TG_B_EXP_CAL,
                              R_TG_B_EXP_VRN_CAL_RAM,

	                          /* TG C */
                              R_TG_C_DRV_CAL,
                              R_TG_C_DRV_VRN_CAL_RAM,
                              R_TG_C_EXP_CAL,
                              R_TG_C_EXP_VRN_CAL_RAM,

	                          /* TG D */
                              R_TG_D_DRV_CAL,
                              R_TG_D_DRV_VRN_CAL_RAM,
                              R_TG_D_EXP_CAL,
                              R_TG_D_EXP_VRN_CAL_RAM
                            };

    for(i = 0;   i < 17;   i++)
    {
	    result = chk_regm_chan(omni, addrSet2[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Communication Ram
 */
teStepResult SMCChkRegmOmni::omni_comm_ram(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[3] = { R_PG_COM_RAM0,
                             R_PG_COM_RAM_ADD_CNTR,
                             R_PG_COM_RAM1
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 3;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Counters
 */
teStepResult SMCChkRegmOmni::omni_cg(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[96] = { R_PG_CYC_CMP,
                             R_PG_CYC_CNTR,
                             R_PG_LC0,
                             R_PG_LC1,
                             R_PG_LC2,
                             R_PG_LC3,

                             /* Counter A */
                             R_PG_CG_CMP_AX,
                             R_PG_CG_CMP_AY,
                             R_PG_CG_CMP_AZ,
                             R_PG_CG_EN_AX,
                             R_PG_CG_EN_AY,
                             R_PG_CG_EN_AZ,
                             R_PG_CG_IDX_AX,
                             R_PG_CG_IDX_AY,
                             R_PG_CG_IDX_AZ,
                             R_PG_CG_PRE_AX,
                             R_PG_CG_PRE_AY,
                             R_PG_CG_PRE_AZ,
                             R_PG_CG_AX,
                             R_PG_CG_AY,
                             R_PG_CG_AZ,

                             /* Counter B */
                             R_PG_CG_CMP_BX,
                             R_PG_CG_CMP_BY,
                             R_PG_CG_CMP_BZ,
                             R_PG_CG_EN_BX,
                             R_PG_CG_EN_BY,
                             R_PG_CG_EN_BZ,
                             R_PG_CG_IDX_BX,
                             R_PG_CG_IDX_BY,
                             R_PG_CG_IDX_BZ,
                             R_PG_CG_PRE_BX,
                             R_PG_CG_PRE_BY,
                             R_PG_CG_PRE_BZ,
                             R_PG_CG_BX,
                             R_PG_CG_BY,
                             R_PG_CG_BZ,

                             /* Counter C */
                             R_PG_CG_CMP_CX,
                             R_PG_CG_CMP_CY,
                             R_PG_CG_CMP_CZ,
                             R_PG_CG_EN_CX,
                             R_PG_CG_EN_CY,
                             R_PG_CG_EN_CZ,
                             R_PG_CG_IDX_CX,
                             R_PG_CG_IDX_CY,
                             R_PG_CG_IDX_CZ,
                             R_PG_CG_PRE_CX,
                             R_PG_CG_PRE_CY,
                             R_PG_CG_PRE_CZ,
                             R_PG_CG_CX,
                             R_PG_CG_CY,
                             R_PG_CG_CZ,

                             /* Counter D */
                             R_PG_CG_CMP_DX,
                             R_PG_CG_CMP_DY,
                             R_PG_CG_CMP_DZ,
                             R_PG_CG_EN_DX,
                             R_PG_CG_EN_DY,
                             R_PG_CG_EN_DZ,
                             R_PG_CG_IDX_DX,
                             R_PG_CG_IDX_DY,
                             R_PG_CG_IDX_DZ,
                             R_PG_CG_PRE_DX,
                             R_PG_CG_PRE_DY,
                             R_PG_CG_PRE_DZ,
                             R_PG_CG_DX,
                             R_PG_CG_DY,
                             R_PG_CG_DZ,

                             /* Counter E */
                             R_PG_CG_CMP_EX,
                             R_PG_CG_CMP_EY,
                             R_PG_CG_CMP_EZ,
                             R_PG_CG_EN_EX,
                             R_PG_CG_EN_EY,
                             R_PG_CG_EN_EZ,
                             R_PG_CG_IDX_EX,
                             R_PG_CG_IDX_EY,
                             R_PG_CG_IDX_EZ,
                             R_PG_CG_PRE_EX,
                             R_PG_CG_PRE_EY,
                             R_PG_CG_PRE_EZ,
                             R_PG_CG_EX,
                             R_PG_CG_EY,
                             R_PG_CG_EZ,

                             /* Counter F */
                             R_PG_CG_CMP_FX,
                             R_PG_CG_CMP_FY,
                             R_PG_CG_CMP_FZ,
                             R_PG_CG_EN_FX,
                             R_PG_CG_EN_FY,
                             R_PG_CG_EN_FZ,
                             R_PG_CG_IDX_FX,
                             R_PG_CG_IDX_FY,
                             R_PG_CG_IDX_FZ,
                             R_PG_CG_PRE_FX,
                             R_PG_CG_PRE_FY,
                             R_PG_CG_PRE_FZ,
                             R_PG_CG_FX,
                             R_PG_CG_FY,
                             R_PG_CG_FZ
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 96;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Data Generator
 */
teStepResult SMCChkRegmOmni::omni_dg(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[38] = { /* Generator M */
                             R_PG_DG_MX_IN_J_M,
                             R_PG_DG_MX_IN_K_M,
                             R_PG_DG_MX_COIN_IN_X_M,
                             R_PG_DG_MX_COIN_IN_Y_M,
                             R_PG_TP_MIX_M,
                             R_PG_TP_MX_M,
                             R_PG_TP_RAM0_M,
                             R_PG_TP_RAM1_M,
                             R_PG_TP_SW_M,
                             R_PG_TP_SW_O,

                             /* DSET RAM M */
                             R_PG_DG_RAM0_M,
                             R_PG_DG_RAM1_M,
                             R_PG_DG_RAM2_M,
                             R_PG_DG_RAM3_M,
                             R_PG_DG_RAM4_M,
                             R_PG_DG_RAM5_M,
                             R_PG_DG_RAM6_M,
                             R_PG_DG_RAM7_M,
                             R_PG_DG_RAM8_M,

                             /* Generator M */
                             R_PG_DG_MX_IN_J_N,
                             R_PG_DG_MX_IN_K_N,
                             R_PG_DG_MX_COIN_IN_X_N,
                             R_PG_DG_MX_COIN_IN_Y_N,
                             R_PG_TP_MIX_N,
                             R_PG_TP_MX_N,
                             R_PG_TP_RAM0_N,
                             R_PG_TP_RAM1_N,
                             R_PG_TP_SW_N,
                             R_PG_TP_SW_P,

                             /* DSET RAM N */
                             R_PG_DG_RAM0_N,
                             R_PG_DG_RAM1_N,
                             R_PG_DG_RAM2_N,
                             R_PG_DG_RAM3_N,
                             R_PG_DG_RAM4_N,
                             R_PG_DG_RAM5_N,
                             R_PG_DG_RAM6_N,
                             R_PG_DG_RAM7_N,
                             R_PG_DG_RAM8_N
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 38;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * DBM
 */
teStepResult SMCChkRegmOmni::omni_dbm(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[4] = { R_PG_DBM_ADD_MAX,
                             R_PG_DBM_ADD_MIN,
                             R_PG_DBM_ADD_MX,
                             R_PG_DBM_ADD_SRC
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 4;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Debug
 */
teStepResult SMCChkRegmOmni::omni_debug(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[2] = { R_PG_DBG_CMP,
                             R_PG_DBG_MOD
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 2;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * EMU fifo
 */
teStepResult SMCChkRegmOmni::omni_emu_fifo(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[37] = { R_PG_ECR_ADD_MAX,
                             R_PG_ECR_ADD_MIN,
                             R_PG_EM0_ALT_DAT_MOD,
                             R_PG_EM0_MAIN_DAT_MOD,
                             R_PG_EM1_ALT_DAT_MOD,
                             R_PG_EM1_MAIN_DAT_MOD,
                             R_PG_EM_ALT_ADD_MOD,
                             R_PG_EM0_DB_FF_A,
                             R_PG_EM0_DB_FF_AM,
                             R_PG_EM0_DB_FF_B,
                             R_PG_EM0_DB_FF_BM,
                             R_PG_EM0_DB_FF_ES,
                             R_PG_EM1_DB_FF_C,
                             R_PG_EM1_DB_FF_CM,
                             R_PG_EM1_DB_FF_D,
                             R_PG_EM1_DB_FF_DM,
                             R_PG_EM1_DB_FF_ES,
                             R_PG_EM_FF_DAT_MX0,
                             R_PG_EM_FF_DAT_MX1,
                             R_PG_EM_FF_DAT_MX2,
                             R_PG_EM_FF_DAT_MX3,
                             R_PG_EM_FF_ES_MX0,
                             R_PG_EM_FF_ES_MX1,
                             R_PG_EM_FF_ES_MX2,
                             R_PG_EM_FF_ES_MX3,
                             R_PG_EM_MAIN_ADD_MOD,
                             R_PG_EM_ACT0,
                             R_PG_EM_ACT1,
                             R_PG_EM_ACT2,
                             R_PG_EM_ACT3,
                             R_PG_EM_PRT_PSV0,
                             R_PG_EM_PRT_PSV1,
                             R_PG_EM_PRT_PSV2,
                             R_PG_EM_PRT_PSV3,
                             R_PG_K2_XA,
                             R_PG_LVM_ADD_MAX,
                             R_PG_LVM_ADD_MIN
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 37;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * History RAM
 * -----------
 * Do not test:
 *     PG_HST_RAM_ALL - write only
 *     PG_HST_OVER    - ready only
 */
teStepResult SMCChkRegmOmni::omni_hist_ram_tg(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[2] = { R_TG_HST_ADD,
                             R_TG_HST_RAM
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 2;   i++)
    {
	    result = chk_regm_chan(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

teStepResult SMCChkRegmOmni::omni_hist_ram_pg(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[121] = {  R_PG_BAD_BLK_RAM0,
                                R_PG_BAD_BLK_RAM1,
                                R_PG_ERL_FF_CYC_CNTR,
                                R_PG_ERL_FF_LC0,
                                R_PG_ERL_FF_LC1,
                                R_PG_ERL_FF_LC2,
                                R_PG_ERL_FF_LC3,
                                R_PG_ERL_FF_LVM_ADD,
                                R_PG_ERL_FF_LVM_CYC,
                                R_PG_ERL_FF_MAT_URAM,
                                R_PG_ERL_FF_REF,
                                R_PG_ERL_FF_RPT,
                                R_PG_HST_ADD,
                                R_PG_HST_CYC_CNTR,
                                R_PG_HST_DAT0,
                                R_PG_HST_DAT1,
                                R_PG_HST_DAT2,
                                R_PG_HST_DAT3,
                                R_PG_HST_DAT4,
                                R_PG_HST_LC0,
                                R_PG_HST_LC1,
                                R_PG_HST_LC2,
                                R_PG_HST_LC3,
                                R_PG_HST_LVM_ADD,
                                R_PG_HST_LVM_CYC,
                                R_PG_HST_MAT_URAM,
                                R_PG_HST_REF,
                                R_PG_HST_RPT,
                                R_PG_HST_MOD_SOF,
                                R_PG_HST_STOP_CNTR,
                                R_PG_HST_MOD_STV,
                                R_PG_LT_FF_CYC_CNTR,
                                R_PG_LT_FF_DAT0,
                                R_PG_LT_FF_DAT1,
                                R_PG_LT_FF_DAT2,
                                R_PG_LT_FF_DAT3,
                                R_PG_LT_FF_DAT4,
                                R_PG_LT_FF_LC0,
                                R_PG_LT_FF_LC1,
                                R_PG_LT_FF_LC2,
                                R_PG_LT_FF_LC3,
                                R_PG_LT_FF_LVM_ADD,
                                R_PG_LT_FF_LVM_CYC,
                                R_PG_LT_FF_MAT_URAM,
                                R_PG_LT_FF_REF,
                                R_PG_LT_FF_RPT,

	                                /* Arm */
                                R_PG_ARM_MOD,
                                R_PG_ARM_CYC_EN,
                                R_PG_ARM_CYC_CMP,
                                R_PG_ARM_ADD_M_CMP0,
                                R_PG_ARM_ADD_M_CMP1,
                                R_PG_ARM_ADD_M_EN,
                                R_PG_ARM_ADD_N_CMP0,
                                R_PG_ARM_ADD_N_CMP1,
                                R_PG_ARM_ADD_N_EN,
                                R_PG_ARM_DAT_M_CMP0,
                                R_PG_ARM_DAT_M_CMP1,
                                R_PG_ARM_DAT_M_EN,
                                R_PG_ARM_DAT_N_CMP0,
                                R_PG_ARM_DAT_N_CMP1,
                                R_PG_ARM_DAT_N_EN,
                                R_PG_ARM_LC0_EN,
                                R_PG_ARM_LC0_CMP,
                                R_PG_ARM_LC1_EN,
                                R_PG_ARM_LC1_CMP,
                                R_PG_ARM_LC2_EN,
                                R_PG_ARM_LC2_CMP,
                                R_PG_ARM_LC3_EN,
                                R_PG_ARM_LC3_CMP,
                                R_PG_ARM_LVM_ADD_EN,
                                R_PG_ARM_LVM_ADD_CMP,
                                R_PG_ARM_LVM_CYC_EN,
                                R_PG_ARM_LVM_CYC_CMP,
                                R_PG_ARM_MAT_EN,
                                R_PG_ARM_MAT_CMP,
                                R_PG_ARM_REF_EN,
                                R_PG_ARM_REF_CMP,
                                R_PG_ARM_RPT_EN,
                                R_PG_ARM_RPT_CMP,
                                R_PG_ARM_STK_EN,
                                R_PG_ARM_STK_CMP,
                                R_PG_ARM_URAM_EN,
                                R_PG_ARM_URAM_CMP,

	                                /* Trigger */
                                R_PG_TRIG_CYC_EN,
                                R_PG_TRIG_CYC_CMP,
                                R_PG_TRIG_ADD_M_CMP0,
                                R_PG_TRIG_ADD_M_CMP1,
                                R_PG_TRIG_ADD_M_EN,
                                R_PG_TRIG_ADD_N_CMP0,
                                R_PG_TRIG_ADD_N_CMP1,
                                R_PG_TRIG_ADD_N_EN,
                                R_PG_TRIG_DAT_M_CMP0,
                                R_PG_TRIG_DAT_M_CMP1,
                                R_PG_TRIG_DAT_M_EN,
                                R_PG_TRIG_DAT_N_CMP0,
                                R_PG_TRIG_DAT_N_CMP1,
                                R_PG_TRIG_DAT_N_EN,
                                R_PG_TRIG_LC0_EN,
                                R_PG_TRIG_LC0_CMP,
                                R_PG_TRIG_LC1_EN,
                                R_PG_TRIG_LC1_CMP,
                                R_PG_TRIG_LC2_EN,
                                R_PG_TRIG_LC2_CMP,
                                R_PG_TRIG_LC3_EN,
                                R_PG_TRIG_LC3_CMP,
                                R_PG_TRIG_LVM_ADD_EN,
                                R_PG_TRIG_LVM_ADD_CMP,
                                R_PG_TRIG_LVM_CYC_EN,
                                R_PG_TRIG_LVM_CYC_CMP,
                                R_PG_TRIG_MAT_EN,
                                R_PG_TRIG_MAT_CMP,
                                R_PG_TRIG_REF_EN,
                                R_PG_TRIG_REF_CMP,
                                R_PG_TRIG_RPT_EN,
                                R_PG_TRIG_RPT_CMP,
                                R_PG_TRIG_SF_EN,
                                R_PG_TRIG_STK_EN,
                                R_PG_TRIG_STK_CMP,
                                R_PG_TRIG_MOD,
                                R_PG_TRIG_URAM_EN,
                                R_PG_TRIG_URAM_CMP
                             };

    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 121;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;

}

/*
 * Multi DUT
 */
teStepResult SMCChkRegmOmni::omni_mdut_chan(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[2] = { R_PG_MD_MX_IGNF,
                             R_PG_MD_MX_WE
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 2;   i++)
    {
	    result = chk_regm_chan(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

teStepResult SMCChkRegmOmni::omni_mdut_cent(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[18] = {   R_PG_MD_CFG0,
                                R_PG_MD_CFG1,
                                R_PG_MD_DDUT,
                                R_PG_MD_DF_INV,
                                R_PG_MD_DUT_EN,
                                R_PG_MD_FDUT,
                                R_PG_MD_LD_SEL,
                                R_PG_MD_STOP_EN,
                                R_PG_MD_PFSF_SEL,
                                R_PG_MD_MX_DUT0,
                                R_PG_MD_MX_DUT1,
                                R_PG_MD_MX_DUT2,
                                R_PG_MD_MX_DUT3,
                                R_PG_MD_MX_DUT4,
                                R_PG_MD_MX_DUT5,
                                R_PG_MD_MX_DUT6,
                                R_PG_MD_MX_DUT7,
                                R_PG_MD_RST_EN
                            };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 18;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Period Generator
 * ----------------
 * Do not test:
 *     TG_DFLT_PER_VAL
 *     TG_FRC_DFLT_PER
 *     TG_STRT_PER - write only
 */
teStepResult SMCChkRegmOmni::omni_period_gen(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[3] = { R_TG_PER_EXP_RAM,
                             R_TG_PER_RAM,
                             R_TG_SCF_CMP
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 3;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * PG Registers
 * ------------
 * Do not test:
 *     PG_IR_OUT     - read only
 *     PG_CLR_FLG0   - write only
 *     PG_CLR_FLG1   - write only
 *     PG_STAT       - read only
 *     PG_SET_FLG0   - write only
 *     PG_SET_FLG1   - write only
 */
teStepResult SMCChkRegmOmni::omni_pg_reg(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[43] = { R_PG_BLK_CNTR_SEL0,
                             R_PG_BLK_CNTR_SEL1,
                             R_PG_BLK_FAIL_CFG0,
                             R_PG_BLK_FAIL_CFG1,
                             R_PG_BRA_COND0,
                             R_PG_BRA_COND1,
                             R_PG_BLK_MD_EN,
                             R_PG_BLK_PFSF_SEL,
                             R_PG_DRAM_BSY_BACK_DEL,
                             R_PG_DRAM_BSY_DEL,
                             R_PG_DRAM_BSY_END,
                             R_PG_DRAM_BSY_STRT,
                             R_PG_IR_MSK0,
                             R_PG_IR_MSK1,
                             R_PG_IR_MSKG,
                             R_PG_IR_REG,
                             R_PG_PF_END,
                             R_PG_PF_STRT,
                             R_PG_RAM_SUB_RTN_STCK,
                             R_PG_SHTC_DG_FF,
                             R_PG_SHTC_DG_FF_MSB,
                             R_PG_TOT_SF_SEL,
                             R_PG_CYC_MOD,
                             R_PG_DEL_MX,
                             R_PG_ECR_ADD_FF,
                             R_PG_ECR_ADD_MX,
                             R_PG_ECR_ADD_SRC,
                             R_PG_FLG_DEL_SEL,
                             R_PG_FLG_EN0,
                             R_PG_FLG_EN1,
                             R_PG_FLG0,
                             R_PG_FLG1,
                             R_PG_MAT_FF_EARLY,
                             R_PG_MAT_FF_LATE,
                             R_PG_REF_ADD,
                             R_PG_REF_MOD,
                             R_PG_REF_HI16,
                             R_PG_REF_PRE,
                             R_PG_RPT,
                             R_PG_SCOP_MX,
                             R_PG_STOP_COND,
                             R_PG_STOP_SF,
                             R_PG_CYC_CMP_STOP_EN
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 43;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Scramble
 * --------
 * Do not test:
 *     PG_SCR_OUT_M0 - read only
 *     PG_SCR_OUT_M1 - read only
 *     PG_SCR_OUT_N0 - read only
 *     PG_SCR_OUT_N1 - read only
 */
teStepResult SMCChkRegmOmni::omni_scram(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[20] = { /* Scramble M */
                             R_PG_SCR_MX_MA,
                             R_PG_SCR_MX_MB,
                             R_PG_SCR_MX_MC,
                             R_PG_SCR_DB_MX_EN_M,
                             R_PG_SCR_DB_MX_DAT_MX,
                             R_PG_SCR_DB_MX_DAT_MY,
                             R_PG_SCR_DB_MX_DAT_MZ,
                             R_PG_SCR_RAM_MA,
                             R_PG_SCR_RAM_MB,
                             R_PG_SCR_RAM_MC,

                             /* Scramble N */
                             R_PG_SCR_MX_NA,
                             R_PG_SCR_MX_NB,
                             R_PG_SCR_MX_NC,
                             R_PG_SCR_DB_MX_EN_N,
                             R_PG_SCR_DB_MX_DAT_NX,
                             R_PG_SCR_DB_MX_DAT_NY,
                             R_PG_SCR_DB_MX_DAT_NZ,
                             R_PG_SCR_RAM_NA,
                             R_PG_SCR_RAM_NB,
                             R_PG_SCR_RAM_NC
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 20;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Spares
 * ------
 * Reserved hardware for future use. Not in design.
 */
#if 0
static void _omni_spares(UINT omni)
{
    RtAddress addrSet[18] = { R_TG_RAM_SPARE0,
                             R_TG_RAM_SPARE1,
                             R_TG_RAM_SPARE2,
                             R_TG_RAM_SPARE3,
                             R_TG_RAM_SPARE4,
                             R_TG_RAM_SPARE5,
                             R_TG_RAM_SPARE6,
                             R_TG_RAM_SPARE7,
                             R_TG_SPARE0,
                             R_TG_SPARE1,
                             R_TG_SPARE2,
                             R_TG_SPARE3,
                             R_TG_SPARE4,
                             R_TG_SPARE5,
                             R_TG_SPARE6,
                             R_TG_SPARE7,
                             R_TG_SPARE8,
                             R_TG_SPARE9
                           };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 18;   i++)
    {
	    result = chk_regm_chan(omni, addrSet[i]);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}
#endif

/*
 * System
 * ------
 * Do not test:
 *     OM_DUM (SYS_DUMMY) - A write or read operation to this register does nothing.
 *     OM_INV_RD (INVERT_RB) - It's already tested in all channel regmem test.
 *     OM_PG_STRT (SYS_PG_START) - write only
 *     OM_PG_STOP (SYS_PG_STOP) - write only
 *     OM_RST (SYS_RESET) - never test reset
 */
teStepResult SMCChkRegmOmni::omni_system(UINT omni, unsigned int &testID)
{
	/*
	 * Select a non-null vpin so kwrite is safe during
	 * the test.
	 */
	pRT->w_rt_vp_set_vp(0);
	teStepResult result = chk_regm_cent(omni, R_OM_CH_REG, testID);
	pRT->w_rt_vp_set_vp(RT_VP_NULL); /* back to NULL */

    return result;
}

teStepResult SMCChkRegmOmni::omni_tg_cent(UINT omni, unsigned int &testID)
{
	return chk_regm_cent(omni, R_TG_DBG_SW_CFG, testID);
}

/*
 * TG
 * --
 * Do not test:
 *     TG_DBG_SS_DATA_RDBK  - read only
 *     TG_FP_ACCU_FAIL      - read only
 *     TG_A_FP_STB_RD		- read only
 *     TG_B_FP_STB_RD		- read only
 *     TG_C_FP_STB_RD		- read only
 *     TG_D_FP_STB_RD		- read only
 *     TG_DBG_CMPR_EN		- Not used any more. Will be removed from bitchart.
 *     TG_DBG_LO_CMPR       - write only
 *     TG_DBG_HI_CMPR       - write only
 */
teStepResult SMCChkRegmOmni::omni_tg_chan(UINT omni, unsigned int &testID)
{
#if 0 //lisa 4/16/2004
	UINT *pData;
#endif

	//pRT->w_K2write(OMNI, R_OM_INV_RD, 0); // reset invert rdbk bit

    RtAddress addrSet1[5] = {   R_TG_EDGES_DIS,
                                R_TG_HST_MOD,
                                R_TG_FAIL_MX_PF,
                                R_TG_LATE_FF_RAM,
                                R_TG_SW_CLK_SRC
                            };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 5;   i++)
    {
	    result = chk_regm_chan(omni, addrSet1[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

	/* Debug */
        /* lisa
	if (CfgGetSysInfo(CFG_KSIMACTIVE)) {
         */

    RtAddress addrSet2[51] = {  R_TG_DBG_HI_CMPR,
                                R_TG_DBG_LO_CMPR,
                                R_TG_DBG_SW_MX,
                                R_TG_DBG_SS_DATA_MX,

                                /* Fset/Tset */
                                R_TG_FS_RAM,
                                R_TG_FS_RAM_A,
                                R_TG_FS_RAM_B,
                                R_TG_FS_RAM_C,
                                R_TG_FS_RAM_D,
                                R_TG_TS_RAM_A,
                                R_TG_TS_RAM_B,
                                R_TG_TS_RAM_C,
                                R_TG_TS_RAM_D,

                                /* Fail Processing */
                                R_TG_FP_FC_A,
                                R_TG_FP_FC_B,
                                R_TG_FP_LF_SHFT,

                                /* FIFO rams */
                                R_TG_A_FF_DRV_DAT,
                                R_TG_A_FF_DRV_VRN,
                                R_TG_A_FF_EXP_DAT,
                                R_TG_A_FF_EXP_VRN,
                                R_TG_A_FF_STB,
                                R_TG_B_FF_DRV_DAT,
                                R_TG_B_FF_DRV_VRN,
                                R_TG_B_FF_EXP_DAT,
                                R_TG_B_FF_EXP_VRN,
                                R_TG_B_FF_STB,
                                R_TG_C_FF_DRV_DAT,
                                R_TG_C_FF_DRV_VRN,
                                R_TG_C_FF_EXP_DAT,
                                R_TG_C_FF_EXP_VRN,
                                R_TG_C_FF_STB,
                                R_TG_D_FF_DRV_DAT,
                                R_TG_D_FF_DRV_VRN,
                                R_TG_D_FF_EXP_DAT,
                                R_TG_D_FF_EXP_VRN,
                                R_TG_D_FF_STB,

                                /* Formatter */
                                R_TG_FMT_DRV_DD,
                                R_TG_FMT_DRV_HIZ,

                                R_TG_FMT_FAIL_MOD,
                                R_TG_FMT_HIZ_MOD,
                                R_TG_FMT_EXP_HIZ,

                                /* Data restriction has been given when TG_FMT_EXP_WIND
                                   need to be tested. Now, only two data 0_0000 and 1_1111
                                   should be tested for that register.
                                chk_regm_chan(omni, R_TG_FMT_EXP_WIND);
                                */

                                R_TG_FMT_LOG_RAM0,
                                R_TG_FMT_LOG_RAM1,
                                R_TG_FMT_RST_EN,

                                /* Input Data Mux */
                                R_TG_IN_MX_DAT_M,
                                R_TG_IN_MX_DAT_N,
                                R_TG_IN_MX_DAT_O,
                                R_TG_IN_MX_DAT_P,
                                R_TG_IN_MX_ADD_M,
                                R_TG_IN_MX_ADD_N,

                                /* Sset */
                                R_TG_SS_RAM
                            };
    i = 2;
	if (DSIMACTIVE) // Skip R_TG_DBG_HI_CMPR and R_TG_DBG_LO_CMPR
        i = 0;

    for(;   i < 51;   i++)
    {
	    result = chk_regm_chan(omni, addrSet2[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;

#if 0  // Andranik 05/05/2006
	if (DSIMACTIVE) {
		chk_regm_chan(omni, R_TG_DBG_HI_CMPR);
		chk_regm_chan(omni, R_TG_DBG_LO_CMPR);
	}
	chk_regm_chan(omni, R_TG_DBG_SW_MX);
	chk_regm_chan(omni, R_TG_DBG_SS_DATA_MX);

	/* Fset/Tset */
	chk_regm_chan(omni, R_TG_FS_RAM);
	chk_regm_chan(omni, R_TG_FS_RAM_A);
	chk_regm_chan(omni, R_TG_FS_RAM_B);
	chk_regm_chan(omni, R_TG_FS_RAM_C);
	chk_regm_chan(omni, R_TG_FS_RAM_D);
	chk_regm_chan(omni, R_TG_TS_RAM_A);
	chk_regm_chan(omni, R_TG_TS_RAM_B);
	chk_regm_chan(omni, R_TG_TS_RAM_C);
	chk_regm_chan(omni, R_TG_TS_RAM_D);

	/* Fail Processing */
	chk_regm_chan(omni, R_TG_FP_FC_A);
	chk_regm_chan(omni, R_TG_FP_FC_B);
	chk_regm_chan(omni, R_TG_FP_LF_SHFT);

	/* FIFO rams */
	chk_regm_chan(omni, R_TG_A_FF_DRV_DAT);
	chk_regm_chan(omni, R_TG_A_FF_DRV_VRN);
	chk_regm_chan(omni, R_TG_A_FF_EXP_DAT);
	chk_regm_chan(omni, R_TG_A_FF_EXP_VRN);
	chk_regm_chan(omni, R_TG_A_FF_STB);
	chk_regm_chan(omni, R_TG_B_FF_DRV_DAT);
	chk_regm_chan(omni, R_TG_B_FF_DRV_VRN);
	chk_regm_chan(omni, R_TG_B_FF_EXP_DAT);
	chk_regm_chan(omni, R_TG_B_FF_EXP_VRN);
	chk_regm_chan(omni, R_TG_B_FF_STB);
	chk_regm_chan(omni, R_TG_C_FF_DRV_DAT);
	chk_regm_chan(omni, R_TG_C_FF_DRV_VRN);
	chk_regm_chan(omni, R_TG_C_FF_EXP_DAT);
	chk_regm_chan(omni, R_TG_C_FF_EXP_VRN);
	chk_regm_chan(omni, R_TG_C_FF_STB);
	chk_regm_chan(omni, R_TG_D_FF_DRV_DAT);
	chk_regm_chan(omni, R_TG_D_FF_DRV_VRN);
	chk_regm_chan(omni, R_TG_D_FF_EXP_DAT);
	chk_regm_chan(omni, R_TG_D_FF_EXP_VRN);
	chk_regm_chan(omni, R_TG_D_FF_STB);

	/* Formatter */
	chk_regm_chan(omni, R_TG_FMT_DRV_DD);
	chk_regm_chan(omni, R_TG_FMT_DRV_HIZ);

#if 0 //lisa 4/16/2004
	pData = chk_regm_save_chan(omni, R_TG_SW_CLK_SRC);
	{ /* replace with RT function if available */
		pRT->w_rt_vp_set_vp(RT_VP_CD0);
		pRT->w_K2write(omni, R_TG_SW_CLK_SRC, 0);
		pRT->w_rt_vp_set_vp(RT_VP_NULL);
	}
	chk_regm_chan(omni, R_TG_FMT_DRV_MISC);
	chk_regm_rstr_chan(omni, R_TG_SW_CLK_SRC, pData);
#endif

	chk_regm_chan(omni, R_TG_FMT_FAIL_MOD);
	chk_regm_chan(omni, R_TG_FMT_HIZ_MOD);
	chk_regm_chan(omni, R_TG_FMT_EXP_HIZ);

	/* Data restriction has been given when TG_FMT_EXP_WIND
       need to be tested. Now, only two data 0_0000 and 1_1111
   	   should be tested for that register.
	chk_regm_chan(omni, R_TG_FMT_EXP_WIND);
	*/

	chk_regm_chan(omni, R_TG_FMT_LOG_RAM0);
	chk_regm_chan(omni, R_TG_FMT_LOG_RAM1);
	chk_regm_chan(omni, R_TG_FMT_RST_EN);

	/* Input Data Mux */
	chk_regm_chan(omni, R_TG_IN_MX_DAT_M);
	chk_regm_chan(omni, R_TG_IN_MX_DAT_N);
	chk_regm_chan(omni, R_TG_IN_MX_DAT_O);
	chk_regm_chan(omni, R_TG_IN_MX_DAT_P);
	chk_regm_chan(omni, R_TG_IN_MX_ADD_M);
	chk_regm_chan(omni, R_TG_IN_MX_ADD_N);

	/* Sset */
	chk_regm_chan(omni, R_TG_SS_RAM);
#endif  //  Andranik 05/05/2006
}

/*
 * Top Circuit
 * Do not test:
 * PG_ANC_BSY_CLCT	- hardware use only
 * PG_DRAM_BSY_CLCT	- hardware use only
 * PG_SF_CLCT		- hardware use only
 */
teStepResult SMCChkRegmOmni::omni_top_circuit(UINT omni, unsigned int &testID)
{
    RtAddress addrSet1[16] = {  R_PG_ANC_BSY_BACK_DEL,
                                R_PG_ANC_BSY_BACK_OUT_DEL,
                                R_PG_ANC_BSY_DEL,
                                R_PG_ANC_BSY_END,
                                R_PG_ANC_BSY_IN_DEL,
                                R_PG_ANC_BSY_STRT,
                                R_PG_DRAM_BSY_BACK_OUT_DEL,
                                R_PG_DRAM_BSY_IN_DEL,
                                R_PG_SF_BACK_OUT_DEL,
                                R_PG_SF_IN_DEL,
                                R_PG_SF_BACK_DEL,
                                R_PG_SF_BACK_DEL_2,
                                R_PG_SF_DEL,
                                R_PG_SF_DEL_2,
                                R_PG_SF_END,
                                R_PG_SF_STRT
                              };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 16;   i++)
    {
        result = chk_regm_cent(omni, addrSet1[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    /* BTM_IN */
    pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_IN, 1); // enable BTM_IN
    result = chk_regm_cent(omni, R_PG_ANC_BSY_IN_BACK_REG, testID);
    pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_IN, 0); // disable BTM_IN
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    /* BTM_OUT */
    pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_OUT, 1); // enable BTM_OUT
    result = chk_regm_cent(omni, R_PG_ANC_BSY_OUT_REG, testID);
    pRT->w_K2write(omni, R_PG_DB_DRV_EM_BTM_OUT, 0); // disable BTM_OUT
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    /* TOP_IN */
    pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_IN, 1); // enable TOP_IN
    result = chk_regm_cent(omni, R_PG_SF_IN_BACK_REG, testID);
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;
    if(result != keSR_ABORTED  &&  result != keSR_STOPFAILED)
	    result = chk_regm_cent(omni, R_PG_DRAM_BSY_IN_BACK_REG, testID);
	pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_IN, 0); // disable TOP_IN
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    /* TOP_OUT */
    pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_OUT, 1); // enable TOP_OUT
    result = chk_regm_cent(omni, R_PG_SF_OUT_REG, testID);
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;
    if(result != keSR_ABORTED  &&  result != keSR_STOPFAILED)
        result = chk_regm_cent(omni, R_PG_DRAM_BSY_OUT_REG, testID);
    pRT->w_K2write(omni, R_PG_DB_DRV_EM_TOP_OUT, 0); // disable TOP_OUT
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    /* TOPO channel mux sel */
    RtAddress addrSet2[4] = {   R_TG_OUT_MX_A,
                                R_TG_OUT_MX_B,
                                R_TG_OUT_MX_C,
                                R_TG_OUT_MX_D
                             };

    for(i = 0;   i < 4;   i++)
    {
        result = chk_regm_cent(omni, addrSet2[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Uram
 */
teStepResult SMCChkRegmOmni::omni_uram(UINT omni, unsigned int &testID)
{
    RtAddress addrSet[15] = {   R_PG_URAM_ADD,
                                R_PG_URAM0,
                                R_PG_URAM1,
                                R_PG_URAM2,
                                R_PG_URAM3,
                                R_PG_URAM4,
                                R_PG_URAM5,
                                R_PG_URAM6,
                                R_PG_URAM7,
                                R_PG_URAM8,
                                R_PG_URAM9,
                                R_PG_URAM10,
                                R_PG_URAM11,
                                R_PG_URAM12,
                                R_PG_URAM13
                            };
    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   i < 15;   i++)
    {
	    result = chk_regm_cent(omni, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

/*
 * Virtual Pin RAM
 */
teStepResult SMCChkRegmOmni::omni_vp_ram(UINT omni, unsigned int &testID)
{
    teStepResult overallResult = keSR_PASSED;

    teStepResult result = chk_regm_cent(omni, R_OM_VP_RAM0, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
    {
        init_vp_map();
        return result;
    }
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = chk_regm_cent(omni, R_OM_VP_RAM1, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED || result == keSR_FAILED)
        overallResult = result;

    init_vp_map();
    return overallResult;
}

void SMCChkRegmOmni::init_vp_map (void)
{
    pRT->w_rt_vp_init(0);
    pRT->w_rt_vp_set_vp_map(RT_VP_CD0, cd_vplist.get());
}
