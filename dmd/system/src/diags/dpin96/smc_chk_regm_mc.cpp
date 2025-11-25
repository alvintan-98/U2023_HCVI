/**********************************************************************
 * Module:  chk_regm_mc.c
 *
 * Author:  Ben White
 *          Copyright 2005, Credence Systems Corporation
 *
 * Purpose: DPIN96 Rev C Memory Controller Register/Memory Diagnostics
 *
 * Notes:
 *
 **********************************************************************/

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "cd_pg.h"

#include <set>
#include <vector>
#include <map>



//#define DPIN96_REV_C  1
#undef DPIN96_REV_C

//#include "chk_regm_mc.h"
#include "dcTaskBase.h"
#include "smc_chk_regm_test.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



#undef MC_REGMEM_SCAN_FEATURE

using namespace std;
using namespace LTXC;

//using namespace CSCchk_regm_mc;

//static void _mc_cache(UINT chipID);
//static void _mc_conf(UINT chipID);
//static void _mc_dram(UINT chipID);
//#if defined(DPIN96_REV_B)
//static void _mc_sram(UINT chipID);
//#endif
//static void _mc_sys(UINT chipID);


/**********************************************************************
 * Top Level Test Block
 * --------------------
 * chk_regm_mc -- Test read/write of all memories:
 *                  both channel and central.
 **********************************************************************/

teTaskResult SMCChkRegmMC::Run(unsigned int idSlot)
{
    teStepResult overallResult = keSR_PASSED;
    teStepResult result;
    unsigned int testID = 0;

    if(mc_regmem_init((unsigned int)idSlot))
    {
        setSlot(idSlot);

        setSlice(0);
        result = regm_mc_cent(MCFPGA0, testID);
        if(result != keSR_ABORTED  ||  result != keSR_STOPFAILED)
        {
            if(result == keSR_FAILED)
                overallResult = keSR_FAILED;

            if (n_omni>1) {
                setSlice(1);
                result = regm_mc_cent(MCFPGA1, testID);
            }
            if(result == keSR_FAILED)
                overallResult = keSR_FAILED;
        }
    }
    else
    {
        result = keSR_ABORTED;
    }
    mc_regmem_cleanup();

    switch(result) {
    case keSR_STOPFAILED:   // Max fail count has reached
    case keSR_FAILED:       return keTR_FAILED;  // possible if no DPIN96 found in given slot
    case keSR_ABORTED:      return keTR_ABORTED;  // possible if no DPIN96 found in given slot
     // just not to give warning during the build
    case keSR_NONE:
    case keSR_PASSED:
    default:  ;
    }

    return (overallResult == keSR_PASSED  ?  keTR_PASSED  :  keTR_FAILED);
}

//int main()
//{
//
//        UINT i;
//
//        if (chk_pg_file_open() == ERROR)
//           return 1;
//
//        system("date");
//
//        K_cnt = 0;
//        K2burst_cnt = 0;
//
//        // Which instrument (device) to test?  Loop through all boards
//        // in the testhead, and test those which are Dpin96 type.
//        CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
//        CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
//        for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
//           if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
//              Core::InstrumentInfo const * instInfo = itr->second.get_m_instInfoPtr();
//              int slot = itr->second.get_m_slot();
//              pRT = new CSCKalosRT(slot);
//              pRT->setInstrumentInfo(instInfo);
//              setSlot(slot);
//
//              cout << "Running MC regmem for DPIN96 (slot) (" << slot << ")" << endl;
//
//              f_out << "Running MC regmem for DPIN96 (slot) (" << slot << ")" << endl;
//
//              cout << "n_board_chnl=" << n_board_chnl << " n_omni=" << n_omni << endl;
//
//              setSlice(0);
//              _regm_mc_cent(MCFPGA0);
//              if (n_omni>1) {
//                setSlice(1);
//                _regm_mc_cent(MCFPGA1);
//              }
//
//              delete pRT;
//           }
//        }
//
//        regm_print_cnt(FALSE, K_cnt);
//        regm_print_cnt(TRUE, K2burst_cnt);
//
//        chk_pg_file_close();
//
//        system("date");
//
//        return 0;
//}
//
//#endif   // defined(STANDALONE_DIAG)

bool SMCChkRegmMC::mc_regmem_init(unsigned int slot)
{
   stringstream sout;

//   if (chk_pg_file_open() == ERROR)
//     return 1;

//   system("date");

   m_K_cnt = 0;
   m_K2burst_cnt = 0;

   // Which instrument (device) to test?  Loop through all boards
   // in the testhead, and test those which are Dpin96 type.
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
     CSCTHConfigMap::SlotConfigMap const &configMap(itr->second);
     if (configMap.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
        if (slot == configMap.get_m_slot()) {
           Core::InstrumentInfo const *instInfo(configMap.get_m_instInfoPtr());
           pRT = new CSCKalosRT(slot);
           pRT->setInstrumentInfo(instInfo);
           setSlot(slot);

           /*sout << "Initializing MC regmem for DPIN96 (slot) (" << slot << ")" << endl;

           sout << "n_board_chnl=" << n_board_chnl << " n_omni=" << n_omni << endl;

           m_ptrTaskBase->LogMessage(1,sout);*/

	   CSCDPIN96CardImp dpin96CardImp(instInfo, slot, "");

	   m_vcMemSize = dpin96CardImp.getVMemDepth();

           return true;
        }
     }
   }

   sout << "No DPin96 board is found at slot " << slot << "." << endl;
   sout << "Terminating the task." << endl;
   m_ptrTaskBase->LogMessage(1,sout);

   return false;
}

void SMCChkRegmMC::mc_regmem_cleanup()
{
   //regm_print_cnt(FALSE, m_K_cnt);
   //regm_print_cnt(TRUE, m_K2burst_cnt);
   if (pRT != 0)  {
      delete pRT;
   }

//   chk_pg_file_close();

//   system("date");
//   return 0;
}


/* regm_print_cnt
 * --------------
 */
//SPE removed (this function defined in chk_regm_omni.cpp
/*
void regm_print_cnt(BOOL isBstRegm, int cnt)
{
#ifdef DEBUG_MODE
        dlg_hdr(HDR1, "---------------------------------------");
        if (isBstRegm)
                dlg_hdr(HDR1, "Total number of K2burstread and K2burstwrite is %u", cnt);
        else
                dlg_hdr(HDR1, "Total number of K2read and K2write is %u", cnt);
        dlg_hdr(HDR1, "---------------------------------------");
#endif
}
*/

/**********************************************************************
 * Tests that call chk_regm_cent and chk_regm_chan
 **********************************************************************/

teStepResult SMCChkRegmMC::regm_mc_cent(UINT chipID, unsigned int &testID)
{
   teStepResult overallResult = keSR_PASSED;
   teStepResult result;

   // TODO:  need to scrub all the chk_regm source code, and make
   // all the appropriate functions return a pass/fail result.

    if ((n_omni == 1) && (chipID == MCFPGA1)) {
        return(keSR_PASSED);
    }

    setSlice(chipID-MCFPGA0);

	int rev = pRT->w_K2read(chipID, R_MC_REV);

    /*stringstream sout;
    sout << "MC_REV = " << hex << showbase << rev << endl;
    m_ptrTaskBase->LogMessage(1,sout);*/

#if defined(DPIN96_REV_C)
        // Initialize:  make sure cache pipe control has been turned
        // off, per Dennis Meyer, 2005-APR-25.
	pRT->w_K2write(chipID, R_MC_CACHE_PIPE_CONTROL, 0x04);

    result = mc_cache(chipID, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;
#endif

    result = mc_conf(chipID, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = mc_dram(chipID, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

#if defined(DPIN96_REV_B)
    result = mc_sram(chipID, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

#endif
    result = mc_sys(chipID, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = mc_vmc_sys(chipID, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = mc_vmc_capture(chipID, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

    result = mc_vload(chipID, testID);
    if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
        return result;
    if(result == keSR_FAILED)
        overallResult = keSR_FAILED;

   return overallResult;
}

/*
 * CONF
 */
teStepResult SMCChkRegmMC::mc_conf(UINT chipID, unsigned int &testID)
{
   RtAddress addrSet[] = {  R_MC_FC_MOD,
#if defined(DPIN96_REV_B)
                            R_MC_RLD_CNT,
                            R_MC_VEC_WDTH,
                            R_MC_VEC_XOR_MOD,
#endif
                            NULL    // corresponds to R_SYS_RESET, but we do not use it here.
                                    // so, use NULL as end-indicator
                          };

    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   addrSet[i] != NULL;   i++)
    {
	    result = chk_regm_cent(chipID, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;

#if 0  // old code (Andranik, May 2006)
    chk_regm_cent(chipID, R_MC_FC_MOD);
  #if defined(DPIN96_REV_B)
    chk_regm_cent(chipID, R_MC_RLD_CNT);
    chk_regm_cent(chipID, R_MC_VEC_WDTH);
    chk_regm_cent(chipID, R_MC_VEC_XOR_MOD);
  #endif
#endif

}


/*
 * DRAM
 */
teStepResult SMCChkRegmMC::mc_dram(UINT chipID, unsigned int &testID)
{
   RtAddress addrSet[] = {  //R_MC_DM_MCRO,

#if defined(DPIN96_REV_B)
                            R_MC_DM_ADD_MAX,
                            R_MC_DM_ADD_MIN,
#endif

#if defined(DPIN96_REV_C)
                            R_MC_DM_ADD_START_SCAN,
                            R_MC_DM_ADD_START_FC,
                            R_MC_DM_ADD_STOP,
                            R_MC_DM_ADD_START_MAIN,
#if 0
// still causing a bug
                            R_MC_DM_SCAN_CONFG_BASE,
#endif

#endif

#if defined(MC_REGMEM_SCAN_FEATURE)
                            R_MC_DM_SCAN_EMU_A_CFG,
                            R_MC_DM_SCAN_EMU_B_CFG,
                            R_MC_DM_SCAN_EMU_C_CFG,
#endif
                            NULL    // corresponds to R_SYS_RESET, but we do not use it here.
                                    // so, use NULL as end-indicator
                         };

    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   addrSet[i] != NULL;   i++)
    {
	    result = chk_regm_cent(chipID, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;


#if 0  // old code (Andranik, May 2006)
    chk_regm_cent(chipID, R_MC_DM_MCRO);

    #if defined(DPIN96_REV_B)
        chk_regm_cent(chipID, R_MC_DM_ADD_MAX);
        chk_regm_cent(chipID, R_MC_DM_ADD_MIN);
    #endif

    #if defined(DPIN96_REV_C)
        chk_regm_cent(chipID, R_MC_DM_ADD_START_SCAN);
        chk_regm_cent(chipID, R_MC_DM_ADD_START_FC);
        chk_regm_cent(chipID, R_MC_DM_ADD_STOP);
        chk_regm_cent(chipID, R_MC_DM_ADD_START_MAIN);
    #if 0
    // still causing a bug
        chk_regm_cent(chipID, R_MC_DM_SCAN_CONFG_BASE);
    #endif

    #endif

    #if defined(MC_REGMEM_SCAN_FEATURE)
        chk_regm_cent(chipID, R_MC_DM_SCAN_EMU_A_CFG);
        chk_regm_cent(chipID, R_MC_DM_SCAN_EMU_B_CFG);
        chk_regm_cent(chipID, R_MC_DM_SCAN_EMU_C_CFG);
    #endif
#endif // of #if 0  // old code (Andranik, May 2006)
}

/*
 * sram
 */
#if defined(DPIN96_REV_B)
 teStepResult SMCChkRegmMC::mc_sram(UINT chipID, unsigned int &testID)
 {
   RtAddress addrSet[] = {
                            // Lisa 3/29/2005
                            // This will start priming from DRAM to SRAM.
                            // R_MC_PRIM_SM,
                            R_MC_SM_SEL,
                            R_MC_SM_ADD_MIN,
                            R_MC_SM_ADD_MAX,
                            R_MC_SM_SIZE,
                            NULL    // corresponds to R_SYS_RESET, but we do not use it here.
                                    // so, use NULL as end-indicator
                         };

    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   addrSet[i] != NULL;   i++)
    {
	    result = chk_regm_cent(chipID, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
 #if 0  // old code (Andranik, May 2006)

    /* Lisa 3/29/2005
        This will start priming from DRAM to SRAM.
    chk_regm_cent(chipID, R_MC_PRIM_SM);
    */
    chk_regm_cent(chipID, R_MC_SM_SEL);
    chk_regm_cent(chipID, R_MC_SM_ADD_MIN);
    chk_regm_cent(chipID, R_MC_SM_ADD_MAX);
    chk_regm_cent(chipID, R_MC_SM_SIZE);
 #endif // of #if 0  // old code (Andranik, May 2006)
 }
#endif

/*
 * sys
 */
teStepResult SMCChkRegmMC::mc_sys(UINT chipID, unsigned int &testID)
{
/* Lisa  3/29/2005  This register is not used in Diamond.
   chk_regm_cent(chipID, R_MC_CNT_SEL);
 */
    return keSR_PASSED;
}

/*
 * VMC_SYS
 */

teStepResult SMCChkRegmMC::mc_vmc_sys(UINT chipID, unsigned int &testID)
{
   RtAddress addrSet[] = {  R_VMC_TEST_REG,
                            NULL    // corresponds to R_SYS_RESET, but we do not use it here.
                                    // so, use NULL as end-indicator
                          };

    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   addrSet[i] != NULL;   i++)
    {
	    result = chk_regm_cent(chipID, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}


/*
 * VMC_CAPTURE
 */

teStepResult SMCChkRegmMC::mc_vmc_capture(UINT chipID, unsigned int &testID)
{
   RtAddress addrSet[] = {  R_VMC_CAPTURE_COUNT,
                            R_VMC_CLC_PTR,
                            R_VMC_DCM_RANGE_START,
                            R_VMC_DCM_RANGE_STOP,
                            NULL    // corresponds to R_SYS_RESET, but we do not use it here.
                                    // so, use NULL as end-indicator
                          };

    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   addrSet[i] != NULL;   i++)
    {
	csc_rt::UINT oldMask(0);
	if ( CSCCardImpBase::VM_16M == m_vcMemSize )
	    {
		oldMask = pRT->w_RtGetRegMask( addrSet[i] );
		pRT->w_RtSetRegMask ( addrSet[i], 0xFFFFFF );
	    }

	result = chk_regm_cent(chipID, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;

	if ( CSCCardImpBase::VM_16M == m_vcMemSize )
	    {
		pRT->w_RtSetRegMask ( addrSet[i], oldMask );
	    }
    }

    return overallResult;
}


/*
 * VMC_VLOAD
 */

teStepResult SMCChkRegmMC::mc_vload(UINT chipID, unsigned int &testID)
{
   RtAddress addrSet[] = {  R_VMC_VLD_PTR,
                            NULL    // corresponds to R_SYS_RESET, but we do not use it here.
                                    // so, use NULL as end-indicator
                          };

    teStepResult result;
    teStepResult overallResult = keSR_PASSED;
    int i;
    for(i = 0;   addrSet[i] != NULL;   i++)
    {
	    result = chk_regm_cent(chipID, addrSet[i], testID);
        if(result == keSR_ABORTED  ||  result == keSR_STOPFAILED)
            return result;
        if(result == keSR_FAILED)
            overallResult = keSR_FAILED;
    }

    return overallResult;
}

