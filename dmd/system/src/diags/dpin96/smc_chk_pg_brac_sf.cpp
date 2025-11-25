/**********************************************************************
 *  Module:     chk_pg_brac_sf.c
 *  Purpose:    This file contains the diagnostic functions for 
 *              testing Kalos2 PG Conditional Branch on SF 
 *              (Synchronized Fail).
 *  Document:   $/Kalos2/Doc/Diag/PatGenDiag.fm
 *
 **********************************************************************/

//#include "cd_pg.h"
#include "smc_chk_pg_brac.h"
#include "system/include/diags/dpin96/temp_datalog.h"
#include "system/include/diags/dpin96/cd_global.h"
//#include "dcTaskBase.h"
//#include "CSCKalosRT.h"
#include "CSCCaldiagInit.h"
#include "UtilImpl.h"
#include <string>

#define N_ESET_ADDR        5
#define URAM_LD_ADDR_BRASF 0

using namespace std;

/*
 * This test verifies that for each channel the conditional branch on 
 * Sync Fail, on no SF and on held condition on SF. It also verifies
 * that all four edges of each channel can generate fails.
 */


CSCChkPgBracSf::CSCChkPgBracSf(CTaskBase *DCInterface):
    m_dpin96_configMap(0)
	
{
    m_DCInterface = DCInterface;

    m_dpin96_board_index = 0;
}

teStepResult CSCChkPgBracSf::branch_sf_Run(unsigned int idSlot, double* pPeriod, int* pChannel)
{
    UINT i, board_index, slot;
    int channel=-1;
    teStepResult overallResult = keSR_PASSED, Result = keSR_PASSED;

    // if (chk_pg_file_open() == ERROR)
    //    return keSR_ABORTED;

//    system("date");

    /* Set up the CSCKalosRT pointer m_pKRT and m_dpin96_configMap. */
//        wxASSERT(configMapSize <= 1);

    m_pKRT = NULL;
    board_index = 0;
    m_dpin96_board_index = 0;
    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &configMap(itr->second);
        if (configMap.get_m_instrumentType() == csc::keInstrumentType_DPin96) 
        {
            slot = configMap.get_m_slot();

            //SPE added this if(...):
            if(slot == idSlot)
            {
                m_pKRT = new CSCKalosRT(slot);
                m_dpin96_configMap = configMap;

                m_uSlot = slot;

                break;
            }
            m_dpin96_board_index++;
        }
        board_index++;
    }
    if (m_pKRT == NULL)
    {
        /* No DPIN96 board is found in the system. */
        return keSR_ABORTED;
    }
    chk_pg_cd_vplist_init();
//    chk_pg_1brd_offset_cd_vplist_init(m_dpin96_board_index);

    chk_pg_cd_period_init();
    cd_period *= 2;

//SPE old

    // SPE added:
    // Take a period if any is given:
    if(pPeriod)
    {
            cd_period = *pPeriod;  // in nano-second
            // cd_period has to be larger than 10ns.
            if (cd_period < 10)
               cd_period = 10;
            // Convert cd_period from nano-second to second.
            cd_period *= 1e-9;
    }

    // Take a channel if any is given:
    if(pChannel)
    {
            channel = *pChannel;
            // "channel" can be only either channel 0 or channel 50
            // If channel is not either 0 or 50, force it to be -1 which 
            // means both channel 0 and channel 50 will be run.
            if ((channel != 0) && (channel != 50) && (channel != 100) && (channel != 150))
               channel = -1;
    }
// end of SPE added part

//    dlg_hdr(HDR1|CD_SLICE_ALL, "Conditional Branch on Sync Fail");
//    dlg_hdr(HDR2, "DUT period = %f(ns)", cd_period * 1e9);
//SPE
    char buf[256];
    m_DCInterface->LogMessage("Conditional Branch on Sync Fail\n", keDCLOG_ALL);
    sprintf(buf, "DUT period = %f(ns)\n", cd_period * 1e9);
    m_DCInterface->LogMessage(buf, keDCLOG_ALL);

//        wxASSERT(m_dpin96_board_index > 0);

    pRT = m_pKRT;
    pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());

    // initialize the board.   BJW, 2006-JUN-30
    CSCCaldiagInit * myInit = new CSCCaldiagInit();
    (void) myInit->init_one_board(m_uSlot, m_dpin96_configMap.get_m_instInfoPtr());

    pRT->w_rt_vp_init(m_dpin96_board_index);
    
    /* Close the SF/PF loop in IC. This is needed for:
        1. hardware
        2. PCI mode simulation
        3. DB mode simulation if both OMNIs are involved
        */
    pRT->w_K2write(IC0, R_IC_SF_BRD_LOOP_EN, 1); //loop back inside BPM          
    // pRT->w_K2write(IC0, R_IC_SF_BRD_LOOP_EN, 0); //loop back inside IC           

    if (_brac_sf_load_uram() == ERROR) {
            rt_print_error("chk_pg_brac_sf(): rt_asm_load() failed");
            _free_memory();
            return keSR_ABORTED;
    }

    _brac_sf_setup();

//#if 0 //lisa  6/4/2004
    for (i = 1; i <= cd_vplist.get()[0]; i++) {
        board_index = cd_vplist.get()[i] / N_BOARD_CHNL;
        if ((int)board_index == m_dpin96_board_index)
        {
            pRT = m_pKRT;
            pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());
        
//        dlg_hdr(HDR2, " ");
//        dlg_hdr(HDR2, "Channel %u", cd_vplist.get()[i]);
            //SPE
            sprintf(buf, "\nChannel %u\n", cd_vplist.get()[i]);//32_to_64_porting
            m_DCInterface->LogMessage(buf, keDCLOG_ALL);

            Result = _brac_sf_one_chnl(cd_vplist.get()[i]);
            if (Result == keSR_ABORTED  ||  Result == keSR_STOPFAILED)
            {
                overallResult = Result;
                break;
            }
            else if (Result == keSR_FAILED)
            {
                overallResult = keSR_FAILED;
            }
        }
    } 
//#endif  //lisa  6/4/2004

    // Test only channel 0, 50, 100 and 150 which are 
    // located on each of the OMNIs of the two DPIN96 boards.
#if 0 
    if ((channel == 0) || (channel == -1))
    {
        if (overallResult == keSR_PASSED){
            board_index = 0;
            pRT = m_pKRT;
            pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());
        
//          dlg_hdr(HDR2, " ");
//          dlg_hdr(HDR2, "Channel %u", cd_vplist.get()[1]);
            //SPE
            sprintf(buf, "\nChannel %u\n", cd_vplist.get()[1]);
            m_DCInterface->LogMessage(buf, keDCLOG_ALL);

            overallResult = _brac_sf_one_chnl(cd_vplist.get()[1]);
        }
    }
    if ((channel == 50) || (channel == -1))
    {
        if (overallResult == keSR_PASSED){
            board_index = 0;
            pRT = m_pKRT;
            pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());

    //        dlg_hdr(HDR2, " ");
    //        dlg_hdr(HDR2, "Channel %u", cd_vplist.get()[51]);
            //SPE
            sprintf(buf, "\nChannel %u\n", cd_vplist.get()[51]);
            m_DCInterface->LogMessage(buf, keDCLOG_ALL);

            overallResult = _brac_sf_one_chnl(cd_vplist.get()[51]);
        }
    }
    if ((channel == 100) || (channel == -1))
    {
        if (overallResult == keSR_PASSED){
            board_index = 1;
            pRT = m_pKRT;
            pRT->setInstrumentInfom_dpin96_configMap.get_m_instInfoPtr());
        
//        dlg_hdr(HDR2, " ");
//        dlg_hdr(HDR2, "Channel %u", cd_vplist.get()[101]);
            //SPE
            sprintf(buf, "\nChannel %u\n", cd_vplist.get()[101]);
            m_DCInterface->LogMessage(buf, keDCLOG_ALL);

            overallResult = _brac_sf_one_chnl(cd_vplist.get()[101]);
        }
    }
    if ((channel == 150) || (channel == -1))
    {
        if (overallResult == keSR_PASSED){
            board_index = 1;
            pRT = m_pKRT;
            pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());
        
//          dlg_hdr(HDR2, " ");
//          dlg_hdr(HDR2, "Channel %u", cd_vplist.get()[151]);
            //SPE
            sprintf(buf, "\nChannel %u\n", cd_vplist.get()[151]);
            m_DCInterface->LogMessage(buf, keDCLOG_ALL);

            overallResult = _brac_sf_one_chnl(cd_vplist.get()[151]);
        }
    }
#endif 

    /* Clean up after the test. */
    pRT = m_pKRT;
    pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());

    pRT->w_rt_vp_init(0);
        
    _free_memory();
    
    chk_pg_cd_vplist_free();
    
    // chk_pg_file_close();

//    system("date");

    return overallResult;
}

/*
 * _brac_sf_setup_chnl_independ
 * ----------------------------
 */

void CSCChkPgBracSf::_brac_sf_setup(void)
{
        UINT i;
        /* lisa  following is the original code. 
        UINT     vplist[2]   = {1, RT_VP_ALL_CH};
        */
        UINT vplist[2] = {1, RT_VP_SYS_CH};
        RtTgFmt data_fmt[1] = {RT_FMT_DC};
    
	chk_pg_pgsetup();
        // use total SF from all OMNIs
	pRT->w_rt_pg_set_tot_sf(OMNI, FALSE); 
        // Lisa: added on 5/27/2004. Brian's idea: SF loops back internal OMNI0.
	//pRT->w_rt_pg_set_tot_sf(OMNI, TRUE);
	pRT->w_rt_hist_clear(OMNI);
	chk_pg_tgsetup(RT_FMT_DC);

	/* Fset RAM addr 1-4 all channel setup */
	for (i = 1; i < N_ESET_ADDR; i++) {
		/* f1, f2, f3, f4 = don't care */
		pRT->w_rt_tg_set_f1(vplist, i, data_fmt);
		pRT->w_rt_tg_set_f2(vplist, i, data_fmt);
		pRT->w_rt_tg_set_f3(vplist, i, data_fmt);
		pRT->w_rt_tg_set_f4(vplist, i, data_fmt);
	}

}

/*
 * _brac_sf_one_chnl
 * -----------------
 * Test one channel of conditional branch on Sync Fail.
 */

teStepResult CSCChkPgBracSf::_brac_sf_one_chnl(UINT chnl)
{
    UINT     vplist[2] = {1};
    RtTgFmt  data_fmt[1];

	/* single channel setup
	 * f1/2/3/4 = expect high for addr 1/2/3/4 */
	vplist[1] = chnl;
	data_fmt[0] = RT_FMT_EH;
	pRT->w_rt_tg_set_f1(vplist, 1, data_fmt);
	pRT->w_rt_tg_set_f2(vplist, 2, data_fmt);
	pRT->w_rt_tg_set_f3(vplist, 3, data_fmt);
	pRT->w_rt_tg_set_f4(vplist, 4, data_fmt);

	//pRT->w_rt_trigger_pg_start(URAM_LD_ADDR_BRASF, RT_RST_PG | RT_RST_FP, TIMEOUT_S);
	//pRT->w_rt_trigger_pg_start(URAM_LD_ADDR_BRASF, RT_RST_PG | RT_RST_FP, -1.0);
        pRT->w_rt_pg_start(OMNI, URAM_LD_ADDR_BRASF, RT_RST_PG | RT_RST_FP, -1.0);
        CSCUtilImpl::DMD_wait(0.001);   // wait 1 msec for PG burst to finish.

        /* Restore the format for the current channel to Don't Care. */
	data_fmt[0] = RT_FMT_DC;
	pRT->w_rt_tg_set_f1(vplist, 1, data_fmt);
	pRT->w_rt_tg_set_f2(vplist, 2, data_fmt);
	pRT->w_rt_tg_set_f3(vplist, 3, data_fmt);
	pRT->w_rt_tg_set_f4(vplist, 4, data_fmt);

	return _brac_sf_rdbk(chnl);
}

/*
 * _brac_sf_load_uram
 * ------------------
 */

STATUS CSCChkPgBracSf::_brac_sf_load_uram(void)
{
	pRT->w_rt_asm_init(TRUE);

	pRT->w_rt_asm_uram("0:			lrp=18 ld@boc  rpt            ");
	pRT->w_rt_asm_uram("1:			llc=66 lsegs=[0]  ld@boc         stv");
        /*Lisa: 5/27/2004  Brian's idea. SF loops back internal OMNI0.
	pRT->w_rt_asm_uram("1:			llc=34 lsegs=[0]  ld@boc         stv");
        */
	pRT->w_rt_asm_uram("2:			fset=1                     stv"); // generate a fail in TG
	pRT->w_rt_asm_uram("3:			fset=2                     stv"); // generate a fail in TG
	pRT->w_rt_asm_uram("4:			fset=3                     stv"); // generate a fail in TG
	pRT->w_rt_asm_uram("5:			fset=4                     stv"); // generate a fail in TG
	pRT->w_rt_asm_uram("6:		next                              ");
	pRT->w_rt_asm_uram("7:			fset=1                     stv"); // generate a fail in TG
	pRT->w_rt_asm_uram("8:			fset=1  ign                stv"); // gen a fail in TG but ignore it
	pRT->w_rt_asm_uram("9:		next if [lc0]                     ");
	pRT->w_rt_asm_uram("10:	goto 12 if [!sf]   !scf  hold  stv"); // TRUE, no sf has arrived yet
	pRT->w_rt_asm_uram("11:		stop                       stv");
	pRT->w_rt_asm_uram("12:	goto 14 if [sf]    !scf  hold  stv"); // TRUE, sf from fset=1
	pRT->w_rt_asm_uram("13:		stop                       stv");
	pRT->w_rt_asm_uram("14:	goto 16 if [sf]    !scf        stv"); // TRUE, sf from fset=2
	pRT->w_rt_asm_uram("15:		stop                       stv");
	pRT->w_rt_asm_uram("16:	goto 18 if [sf]    !scf        stv"); // TRUE, sf from fset=3
	pRT->w_rt_asm_uram("17:		stop                       stv");
	pRT->w_rt_asm_uram("18:	goto 20 if [sf]    !scf        stv"); // TRUE, sf from fset=4
	pRT->w_rt_asm_uram("19:		stop                       stv");
	pRT->w_rt_asm_uram("20:	goto 22 if [sf h]  !scf        stv"); // TRUE, sf from hold
	pRT->w_rt_asm_uram("21:		stop                       stv");
	pRT->w_rt_asm_uram("22:	goto 29 if [!sf]   !scf  hold  stv"); // FALSE, sf from fset=1
	pRT->w_rt_asm_uram("23:	goto 30 if [sf]    !scf        stv"); // FALSE because of "ign"
	pRT->w_rt_asm_uram("24:	goto 26 if [!sf]   !scf        stv"); // TRUE, no more sf
	pRT->w_rt_asm_uram("25:		stop                       stv");
	pRT->w_rt_asm_uram("26:	goto 31 if [sf]    !scf        stv"); // FALSE, no more sf
	pRT->w_rt_asm_uram("27:	goto 32 if [!sf h] !scf        stv"); // FALSE, sf from hold
	pRT->w_rt_asm_uram("28:		stop                       stv"); // correct stop
	pRT->w_rt_asm_uram("29:		stop                       stv");
	pRT->w_rt_asm_uram("30:		stop                       stv");
	pRT->w_rt_asm_uram("31:		stop                       stv");
	pRT->w_rt_asm_uram("32:		stop                       stv");

	if (pRT->w_rt_asm_load((n_omni<2)?OMNI0:OMNI, URAM_LD_ADDR_BRASF) == ERROR)
		return ERROR;

         //Lisa: 5/21/2004  for debugging only
         //pRT->w_rt_asm_dump();

	return OK;
}

/*
 * _brac_sf_rdbk
 * -------------
 */

teStepResult CSCChkPgBracSf::_brac_sf_rdbk(UINT chnl_n)
{
	UINT i, /*board_index, */slot;
	UINT pc;
    int iRet;
    teStepResult overallResult = keSR_PASSED;
    teTaskResult result;
    TPESetTestCount(CHAN_TEST * chnl_n);

    /* Read back from all DPIN96 boards. */
    //for (board_index=0; board_index<m_dpin96_board_index; board_index++)
    //{
//      dlg_hdr(HDR1, " ");
//      dlg_hdr(HDR2, "DPIN96 Board #%u", board_index);
        //SPE
        char buf[256];
        sprintf(buf,  "\nDPIN96 Board #%u\n", (UINT)m_dpin96_board_index);//32_to_64_porting
        m_DCInterface->LogMessage(buf, keDCLOG_ALL);

        m_pKRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());

        slot = m_dpin96_configMap.get_m_slot();
        setSlot(slot);

        for (i = 0; i < static_cast<UINT>(n_omni); i++) 
        {
            setSlice(OMNI0+i);

            m_uSlice = OMNI0+i;

//          dlg_hdr(HDR3|CD_SLICE(chnl_n / N_OMNI_CHNL), "Uram Address - OMNI %u", i);
            //SPE
            sprintf(buf, "Uram Address - OMNI %u\n", i);//32_to_64_porting
            m_DCInterface->LogMessage(buf, keDCLOG_ALL);

            iRet = keCMD_REPEAT_MEASUREMENT;

            while (iRet == keCMD_REPEAT_MEASUREMENT)
            {
                m_pKRT->w_rt_pg_get_uram_addr(OMNI0 + i, &pc);
                dlog_btest(A_PG_URAM_ADD, pc, 28);

                result = (pc == 28) ? keTR_PASSED  :  keTR_FAILED; // determination of the test result
                iRet = m_DCInterface->ReportMsrmntResult(result);
            }
            TPEIncTestCount(1);
            if(iRet == keCMD_STOP)
            {
                overallResult = keSR_ABORTED;
                break;
            }
            else if(iRet == keCMD_MAX_FAIL)
            {
                overallResult = keSR_FAILED;
                break;
            }
            if (result == keTR_FAILED)
            {
                overallResult = keSR_FAILED;
            }
        }
	//}
    return overallResult;
}

void CSCChkPgBracSf::dlog_btest(UINT addr, UINT act, UINT exp)
{
  static BOOL only_once = FALSE;
  static BOOL show_pass = FALSE;
  stringstream sout;
  teDcLogLevel logLevel;

  if (!only_once) {
     only_once = TRUE;
     show_pass = (getenv("NOPASS") == NULL);
  }

  if ((show_pass) || (act != exp)) {  // Lisa: 9/21/2004 no "PASS"

     sout << getSlotSlice() << "  ";
     sout << hex;
     sout << addr << "  " << act << "  " << exp << "  ";

     if (act == exp) 
     {
          sout << "PASS";
          logLevel = keDCLOG_PASS;
     }
     else
     {
          sout << "**FAIL**";
          logLevel = keDCLOG_FAIL;
     }

     sout << endl << dec;

     m_DCInterface->LogMessage(sout, logLevel);
  }
}

const char* CSCChkPgBracSf::getSlotSlice()
{
   static char buf[32];
   sprintf(buf, "S%ds%d", (int)m_uSlot, (int)m_uSlice);

   return(buf);
}

void CSCChkPgBracSf::rt_print_error(const char* szStr)
{
    stringstream  sout;

        ASSERT(m_DCInterface);

    sout << getSlotStr() << endl;
    sout << "RT_ERROR: CD_ERROR> " << szStr << endl;
    m_DCInterface->LogMessage(sout, keDCLOG_ALL );
}

char* CSCChkPgBracSf::getSlotStr()
{
   static char buf[32];
   sprintf(buf, "S%d", (int)m_uSlot);

   return(buf);
}

/* Free memory with delete. */
void CSCChkPgBracSf::_free_memory()
{
    delete m_pKRT;
}
