/******************************************************************
 *  Module:     chk_pg_brac_scf.c
 *  Author:     Lisa Xiang
 *  Purpose:    This test verifies for all channels the conditional
 *              branch based on present fail, branch on not present
 *              fail, branch on hold and ignore fail. Also tested
 *              the case when the present fail happens in the first
 *              cycle. This program runs for multiple DPIN96 board
 *              Diamond system.
 *  Document:   $/Kalos2/Doc/PatGenDiag.fm
 *
 *  Note: SPE incorporation changes marked with "//SPE"
 *  Old code is preserved after "//SPE Old" comments
 ******************************************************************/

#include <stdio.h>
//#include "cd_pg.h"
#include "smc_chk_pg_brac.h"
#include "system/include/diags/dpin96/temp_datalog.h"
#include "system/include/diags/dpin96/cd_global.h"
//#include "dcTaskBase.h"
//#include "CSCKalosRT.h"
#include "CSCCaldiagInit.h"
#include "UtilImpl.h"
#include <string>
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "PhxUtils.h"
#include "cosmos/cap/area/CapArea.h"


using namespace std;

#define test_1	0
#define test_2	1
#define test_3	2

//static void _pg_brac_scf(UINT which_test);
//static void _pg_brac_scf_uram_1(void);
//static void _pg_brac_scf_uram_2(void);
//static void _pg_brac_scf_uram_3(void);

//static void _brac_scf_rdbk_pc(UINT omni, UINT chan, UINT exp);
//static void _brac_scf_rdbk_hist_pc(UINT omni, UINT chan, UINT startaddr,
//					UINT endaddr, UINT *exp_list);
//static void _brac_scf_rdbk_cga(UINT omni, UINT chan, UINT64 exp);
//static void _brac_scf_hdr2(UINT omni, UINT chan, const char *hdr_msg);

//static void _free_memory(CSCKalosRT **pKRT, UINT total_num_dpin96_boards);



//SPE Old:
// int main()

CSCChkPgBracScf::CSCChkPgBracScf(CTaskBase *DCInterface):
    m_dpin96_configMap(0)
{
    m_DCInterface = DCInterface;
}

teStepResult CSCChkPgBracScf::branch_scf_Cfg_Run(unsigned int idSlot)
{
    if (PhxUtils::isPhoenixSystem())
    {
     LTXC::Cosmos::CapArea::Pointer
         root = LTXC::Cosmos::CapArea::rootArea(""),
         fold = root->getArea("TesterBus.Event.Folder");

    fold->cacheS("Create","PFsetting") ;
    fold->cacheS("Select","PFailGroup");

    LTXC::Cosmos::CapArea::Pointer
        pfail = fold->getArea("AddMessage"),
        intent = root->getArea("TesterBus.Event.Intent");
    char slot[10];

    sprintf (slot, "Slot%d", idSlot);
    intent->setS("HWContext.Resource", slot);
    intent->cacheS("Name","FailGroup");
    intent->setS("Value","PresentFail");
    pfail->setArea("Action", intent);
    fold->setS("HWContext.Resource", slot);
    fold->invoke("Allocate");
    fold->invoke("Register");

    teStepResult ret = branch_scf_Run(idSlot);

    fold->invoke("Release");
    return ret;
    }
    else
        return branch_scf_Run(idSlot);
}
//SPE added:
teStepResult CSCChkPgBracScf::branch_scf_Run(unsigned int idSlot)
{
    teStepResult overallResult = keSR_PASSED;
    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    if (pTHConfig->isStarBPM()){
      m_DCInterface->m_dlog->DLogTestMessage(1, "\nThis test is only for Bus Backplane.\n");
      return keSR_ABORTED;
   }
    unsigned i, board_index, slot;
    UINT vplist[2]={1, RT_VP_SYS_CH};
    RtTgEnaDis data_ena[1]={RT_TG_ENABLE};
    RtTgErrLoop data_err[1]={RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI};
    /* period is in pico second. */
    UINT period;
    UINT data_tim[1]={0};
    RtTgFmt data_fmt[1]={RT_FMT_DC};
    RtTgFrcDD dd_list[1]={RT_TG_FRC_DD_LO};
    RtTgFrcHIZ hiz_list[1]={RT_TG_FRC_HIZ_LO};

    // if (chk_pg_file_open() == ERROR)
    //    return keSR_ABORTED;

//    system("date");

    /* Set up the CSCKalosRT pointer m_pKRT and m_dpin96_configMap. */
    board_index = 0;
    m_dpin96_board_index = 0;
    m_pKRT = NULL;
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &configMap(itr->second);
        if (configMap.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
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
    } /* Now m_dpin96_board_index holds the total number of DPIN96 boards in the system. */

    /* No DPIN96 board is found in the system. */
    if (m_pKRT == NULL)
        return keSR_ABORTED;

#if 0
                    // disabled 6/16/06, BJW.
    chk_pg_cd_vplist_init();
#else
    chk_pg_1brd_cd_vplist_init();
#endif

    /* cd_period is in seconds. */
    chk_pg_cd_period_init();
    if (cd_period * 1e12 < PER_PF_MIN)  { /* SCF tests need a min period */
        period = 680000;   // 680 nanoseconds.  KRB 4-29-2011 for Phoenix
    }
    else {
    	/* period is in 1ps resolution. */
        period = (UINT) (cd_period * 1e12);
    }

//    dlg_hdr(HDR1|CD_SLICE_ALL, "Conditional Branch on Present Fail");
//    dlg_hdr(HDR2, "DUT period = %f(ns)", period / 1e3);
//SPE
    char buf[256];
    /*m_DCInterface->m_dlog->DLogTestMessage(1, "Conditional Branch on Present Fail\n");
    sprintf(buf, "DUT period = %f(ns)\n", period / 1e3);
    m_DCInterface->m_dlog->DLogTestMessage(1, buf);*/

    pRT = m_pKRT;
    pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());

    // initialize the board.   BJW, 2006-JUN-30
    CSCCaldiagInit * myInit = new CSCCaldiagInit();
    (void) myInit->init_one_board(m_uSlot, m_dpin96_configMap.get_m_instInfoPtr());

    pRT->w_rt_vp_init(m_dpin96_board_index);

    /* Set pg to default states. */
    chk_pg_pgsetup();

    /* Enable all edges for all channels. */
    pRT->w_rt_tg_set_chan_ena_dis_edge(vplist, data_ena);

    /* Close the internal loop. */
    pRT->w_rt_set_err_loop(vplist, data_err);

    /* Close the SF/PF loop. */
    pRT->w_K2write(IC0, R_IC_SF_BRD_LOOP_EN, 1); //loop back in BPM
    // pRT->w_K2write(IC0, R_IC_SF_BRD_LOOP_EN, 0); //loop back in IC

    /* Set 0 for TG_FMT_DRV_DD. */
    pRT->w_rt_tg_set_pe_driver_state(vplist, dd_list, hiz_list);

    pRT->w_rt_tg_set_period(OMNI, 0, period);

    for (i=0; i<1; i++) {
        pRT->w_rt_tg_set_t1(vplist, i, data_tim);
            pRT->w_rt_tg_set_t2(vplist, i, data_tim);
            pRT->w_rt_tg_set_t3(vplist, i, data_tim);
            pRT->w_rt_tg_set_t4(vplist, i, data_tim);
    }

    for (i=0; i<5; i++) {
        pRT->w_rt_tg_set_f1(vplist, i, data_fmt);
            pRT->w_rt_tg_set_f2(vplist, i, data_fmt);
            pRT->w_rt_tg_set_f3(vplist, i, data_fmt);
            pRT->w_rt_tg_set_f4(vplist, i, data_fmt);
    }

     //dlg_hdr(HDR1, " ");
     // dlg_hdr(HDR1, "Test #1: Present fail is in the middle of the burst.");
     overallResult = _pg_brac_scf(test_1);

#if 0 // Do we still need these two tests?
//     dlg_hdr(HDR1, " ");
//     dlg_hdr(HDR1, "Test #2: Present fail is in the first cycle.");
//SPE
     if (overallResult == keSR_PASSED){
         m_DCInterface->m_dlog->DLogTestMessage(1, "\nTest #2: Present fail is in the first cycle.\n");

        overallResult = _pg_brac_scf(test_2);
     }

//     dlg_hdr(HDR1, " ");
//     dlg_hdr(HDR1, "Test #3: Present fail is not in the first cycle.");
//SPE
     if (overallResult == keSR_PASSED){
        m_DCInterface->m_dlog->DLogTestMessage(1, "\nTest #3: Present fail is in the first cycle.\n");

        overallResult = _pg_brac_scf(test_3);
     }
#endif

    pRT = m_pKRT;
    pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());

    pRT->w_rt_vp_init(0);

    _free_memory();

    chk_pg_cd_vplist_free();

    // chk_pg_file_close();

//    system("date");

    return overallResult;
}

teStepResult CSCChkPgBracScf::_pg_brac_scf(UINT which_test)
{
    teStepResult overallResult = keSR_PASSED, Result = keSR_PASSED;

    UINT i, j, board_index/*, board_index_rdbk*/;
	UINT vplist[2]={1};
	RtTgFmt data_fmt_eh[1]={RT_FMT_EH};
	RtTgFmt data_fmt_dc[1]={RT_FMT_DC};
	UINT exp_list_1[10]={1, 3, 4, 6, 7, 10, 12, 14, 17, 18};
	UINT exp_list_2[2]={0, 2};
	UINT exp_list_3[2]={0, 1};
	char buf[100] = "";
//    CSCKalosRT *pRT_old;

    pRT = m_pKRT;
    pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());

    if (which_test == test_1)
    {
            /* Present fail happens in the middle of the burst. */
            _pg_brac_scf_uram_1();
    }
    else if (which_test == test_2)
    {
        /* Present fail happens in the first cycle. */
            _pg_brac_scf_uram_2();
    }
    else
    {
        /* Present fail does not happen in the first cycle. */
            _pg_brac_scf_uram_3();
    }
    if (pRT->w_rt_asm_load(OMNI, 0) == ERROR) {
            rt_print_error("chk_pg_brac_scf(): rt_asm_load error.");
            return keSR_ABORTED;

    }

	/* Clear the entire history ram. */
	pRT->w_rt_hist_clear(OMNI);

	for (i=0; i<cd_vplist.get()[0]; i++) {
	//for (i=0; i<1; i++) {

#if 0
		vplist[1] = cd_vplist.get()[i+1];
#else
        // Changed to support single-board SMC test environment.   BJW,
        // 2006-07-05.
        vplist[1] = cd_vplist.get()[i+1] + (m_dpin96_board_index*96);
#endif

#if 0
        board_index = vplist[1] / N_BOARD_CHNL;
#else
        // Changed to support single-board SMC test environment.   BJW,
        // 2006-07-05.
        board_index = m_dpin96_board_index;
#endif

        if ((int)board_index == m_dpin96_board_index)
        {
            pRT = m_pKRT;
            pRT->setInstrumentInfo(m_dpin96_configMap.get_m_instInfoPtr());

		    /*
		    fset=0 do nothing
		    fset=1 t1 generates fail
		    fset=2 t2 generates fail
		    fset=3 t3 generates fail
		    fset=4 t4 generates fail
		    */

		    pRT->w_rt_tg_set_f1(vplist, 1, data_fmt_eh);
		    pRT->w_rt_tg_set_f2(vplist, 2, data_fmt_eh);
		    pRT->w_rt_tg_set_f3(vplist, 3, data_fmt_eh);
		    pRT->w_rt_tg_set_f4(vplist, 4, data_fmt_eh);

		    if (which_test != test_1) {
			    /* Preset CG A enable register to 0xf. */
			    pRT->w_rt_pg_set_cg_ena(OMNI, RT_CGA, 0, 0, 0xf);

			    /* Preset CG A to 10 */
			    pRT->w_rt_pg_set_cg_ctr(OMNI, RT_CGA, 0, 0, 10);
		    }

		    /* Trigger to start patgen burst. */
#if 0
                    // disabled 6/16/06, BJW.
		    pRT->w_rt_trigger_pg_start(0, RT_RST_PG | RT_RST_FP, TIMEOUT_S);
#else
		    pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, -1.0);
                    CSCUtilImpl::DMD_wait(0.001);   // wait 1 msec for PG burst to finish.
#endif

                    /* Store pRT to pRT_old before doing readback. */
//            pRT_old = pRT;

    //      dlg_hdr(HDR1, " ");
    //SPE

            /* Lisa: 5/26/2004  Shmoo
		    sprintf(buf, "SCF Test %d -- Channel Number: %d", which_test+1, vplist[1]);
            */
            //sprintf(buf, "\nChannel: %lu\n", vplist[1]);

    //      dlg_hdr(HDR1|CD_SLICE(vplist[1]/N_OMNI_CHNL), buf);
    //SPE
            //m_DCInterface->m_dlog->DLogTestMessage(1, buf);

            TPESetTestCount(vplist[1] * CHAN_TEST);

		    /* Read back from all DPIN96 boards. */
//            for (board_index_rdbk=0; board_index_rdbk<dpin96_board_index; board_index_rdbk++)
//            {
    //          dlg_hdr(HDR1, " ");
                //sprintf(buf, "\nDPIN96 Board #%lu\n", (UINT)m_dpin96_board_index);
    //          dlg_hdr(HDR1, buf);
    //SPE
                //m_DCInterface->m_dlog->DLogTestMessage(1, buf);

//                pRT = pKRT[board_index_rdbk];
//                pRT->setInstrumentInfo(dpin96_configMap[board_index_rdbk].get_m_instInfoPtr());
                /* Read back from both OMNIs on each DPIN96 board. */
                unsigned int testID = 0;
		        for (j=OMNI0; j<static_cast<UINT>(n_omni); j++)
                {
                    m_uSlice = j;
			        if (which_test == test_1)
                    {
				        /* Read back:
				        1. PC should read back 18.
				        2. The history ram uram address should be in the following
					    sequence: 1, 3, 4, 6, 7, 10, 12, 14, 17, 18.
				        */
				        Result = _brac_scf_rdbk_pc(j, vplist[1], 18, testID, "Read Back 18");
                        if (Result == keSR_ABORTED  ||  Result == keSR_STOPFAILED)
                        {
                            overallResult = Result;
                            break;
                        }
                        else if (Result == keSR_FAILED)
                        {
                            overallResult = keSR_FAILED;
                        }
				        Result = _brac_scf_rdbk_hist_pc(j, vplist[1], 0, 9, exp_list_1, testID, "");
			        }
                    else if (which_test == test_2)
                    {
				        /* Read back:
				        1. PC should read back 2.
				        2. The history ram uram address should be in the following
					    sequence: 0, 2.
				        3. CG A should read back 11.
				        */
				        Result = _brac_scf_rdbk_pc(j, vplist[1], 2, testID, "Read Back 2");
                        if (Result == keSR_ABORTED  ||  Result == keSR_STOPFAILED)
                        {
                            overallResult = Result;
                            break;
                        }
                        else if (Result == keSR_FAILED)
                        {
                            overallResult = keSR_FAILED;
                        }
				        Result = _brac_scf_rdbk_hist_pc(j, vplist[1], 0, 1, exp_list_2, testID, "");
                        if (Result == keSR_ABORTED  ||  Result == keSR_STOPFAILED)
                        {
                            overallResult = Result;
                            break;
                        }
                        else if (Result == keSR_FAILED)
                        {
                            overallResult = keSR_FAILED;
                        }
				        Result = _brac_scf_rdbk_cga(j, vplist[1], UCONST64(11),testID, "");
			        }
                    else
                    {
                        /* which_test == test_3 */
				        /* Read back:
				        1. PC should read back 1.
				        2. The history ram uram address should be in the following
					    sequence: 0, 1.
				        3. CG A should read back 9.
				        */
					    Result = _brac_scf_rdbk_pc(j, vplist[1], 1, testID, "Read Back 9");
                        if (Result == keSR_ABORTED  ||  Result == keSR_STOPFAILED)
                        {
                            overallResult = Result;
                            break;
                        }
                        else if (Result == keSR_FAILED)
                        {
                            overallResult = keSR_FAILED;
                        }
					    Result = _brac_scf_rdbk_hist_pc(j, vplist[1], 0, 1, exp_list_3,testID, "");
                        if (Result == keSR_ABORTED  ||  Result == keSR_STOPFAILED)
                        {
                            overallResult = Result;
                            break;
                        }
                        else if (Result == keSR_FAILED)
                        {
                            overallResult = keSR_FAILED;
                        }
					    Result = _brac_scf_rdbk_cga(j, vplist[1], UCONST64(9),testID, "");
			        }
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
//		    }

                    /* Restore pRT to the old pRT. */
//                    pRT = pRT_old;
//                    pRT->setInstrumentInfo(dpin96_configMap[board_index].get_m_instInfoPtr());

		    /* Restore the format for the current channel to Don't Care
		    so that this channel will not generate fails any more. */
		    pRT->w_rt_tg_set_f1(vplist, 1, data_fmt_dc);
		    pRT->w_rt_tg_set_f2(vplist, 2, data_fmt_dc);
		    pRT->w_rt_tg_set_f3(vplist, 3, data_fmt_dc);
		    pRT->w_rt_tg_set_f4(vplist, 4, data_fmt_dc);

        } /* next i, i.e., next channel */
    }
    return overallResult;
}

/* Present fail happens in the middle of the burst. */
void CSCChkPgBracScf::_pg_brac_scf_uram_1(void)
{
	/* uram instructions */
	pRT->w_rt_asm_init(TRUE);
	pRT->w_rt_asm_uram("0: rpt lrp=18 ld@boc");
	/* es1 generates fail at t1 */
	pRT->w_rt_asm_uram("1: goto 3 if [pf] fset=1 scf hold stv"); /* TRUE */
	pRT->w_rt_asm_uram("2: stop stv");
	pRT->w_rt_asm_uram("3: goto 16 if [!pf] fset=1 scf stv"); /* FALSE */
	pRT->w_rt_asm_uram("4: goto 6 if [h pf] scf stv"); /* TRUE */
	pRT->w_rt_asm_uram("5: stop stv");
	pRT->w_rt_asm_uram("6: goto 9 if [pf] scf stv"); /* FALSE */
	pRT->w_rt_asm_uram("7: goto 10 if [!pf] scf stv"); /* TRUE */
	pRT->w_rt_asm_uram("8: stop stv");
	pRT->w_rt_asm_uram("9: stop stv");
	/* es2 generates fail at t2 */
	pRT->w_rt_asm_uram("10: goto 12 if [pf] fset=2 scf stv"); /* TRUE */
	pRT->w_rt_asm_uram("11: stop stv");
	/* es3 generates fail at t3 */
	pRT->w_rt_asm_uram("12: goto 14 if [pf] fset=3 scf stv"); /* TRUE */
	pRT->w_rt_asm_uram("13: stop stv");
	/* es4 generates fail at t4 */
	pRT->w_rt_asm_uram("14: goto 17 if [pf] fset=4 scf stv"); /* TRUE */
	pRT->w_rt_asm_uram("15: stop stv");
	pRT->w_rt_asm_uram("16: stop stv");
	pRT->w_rt_asm_uram("17: goto 19 if [pf] fset=4 scf ign stv"); /* FALSE */
	pRT->w_rt_asm_uram("18: stop stv");
	pRT->w_rt_asm_uram("19: stop stv");
}

/* Present fail happens in the first cycle. */
void CSCChkPgBracScf::_pg_brac_scf_uram_2(void)
{
	/* uram instructions */
	pRT->w_rt_asm_init(TRUE);
	/* es1 generates fail at t1 */
	pRT->w_rt_asm_uram("0: goto 2 if [pf] fset=1 scf lc=10 lgrps=[A] lsegs=[XYZ] stv"); /* TRUE */
	pRT->w_rt_asm_uram("1: main[A]=D stop stv");
	pRT->w_rt_asm_uram("2: main[A]=I stop stv");
}

/* Present fail does not happen in the first cycle. */
void CSCChkPgBracScf::_pg_brac_scf_uram_3(void)
{
	/* uram instructions */
	pRT->w_rt_asm_init(TRUE);
	pRT->w_rt_asm_uram("0: goto 2 if [pf] scf lc=10 lgrps=[A] lsegs=[XYZ] stv"); /* FALSE */
	pRT->w_rt_asm_uram("1: main[A]=D stop stv");
	pRT->w_rt_asm_uram("2: main[A]=I stop stv");
}

teStepResult CSCChkPgBracScf::_brac_scf_rdbk_pc(UINT omni, UINT chan, UINT exp, unsigned int &testID, const char *comment)
{
	UINT pc;
    int iRet;
    teStepResult overallResult = keSR_PASSED;
    teTaskResult result = keTR_PASSED;

	//_brac_scf_hdr2(omni, chan, "Uram Address");

    do
    {
	    pRT->w_rt_pg_get_uram_addr(omni, &pc);
        char comment2[50] = "";
        sprintf(comment2, "OMNI%u Uram %s ", omni, comment);

        result = (dlog_btest(A_PG_URAM_ADD, pc, exp, testID, chan, comment2)) ?  keTR_PASSED  :  keTR_FAILED;
        testID ++;
        iRet = m_DCInterface->ReportMsrmntResult(result);
    } while (iRet == keCMD_REPEAT_MEASUREMENT);

    TPEIncTestCount(INC_LEL1);

    if(iRet == keCMD_STOP)
    {
        overallResult = keSR_ABORTED;
    }
    else if(iRet == keCMD_MAX_FAIL)
    {
        overallResult = keSR_STOPFAILED;
    }
    if (result == keTR_FAILED)
    {
        overallResult = keSR_FAILED;
    }
    return overallResult;
}

bool CSCChkPgBracScf::dlog_btest(UINT addr, UINT act, UINT exp, unsigned int testID, int channel, const char *comment)
{
    assert(m_DCInterface);
    char address[50] = "";
    sprintf(address, " Address 0x%x",  addr);  

    bool pass = m_DCInterface->m_dlog->DLog(
        testID,
        comment,
        act,
        exp,
        exp,
        U_HEX32,
        address,
        DiagSupportLib::GetSlotNumber(),
        channel
            );

    return pass;
}


teStepResult CSCChkPgBracScf::_brac_scf_rdbk_hist_pc(UINT omni, UINT chan, UINT startaddr,
					UINT endaddr, UINT *exp_list, unsigned int &testID, const char* comment)
{
    //_brac_scf_hdr2(omni, chan, "History RAM uRAM Address");
    char comment2[50] = "";
    sprintf(comment2, "OMNI%u History RAM uRAM %s ", omni, comment); 

    teStepResult overallResult = chk_pg_rdbk_hist_32bit_or_less(omni, CHK_HIST_URAM,
		                            A_PG_HST_MAT_URAM, startaddr, endaddr, exp_list, testID, chan, comment2);

    return overallResult;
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

teStepResult CSCChkPgBracScf::chk_pg_rdbk_hist_32bit_or_less(UINT omni, ChkHistPg histPg,
				UINT HW_A_addr, UINT startaddr, UINT endaddr,
				UINT *exp_list, unsigned int &testID, int chan, const char * comment)
{
    teStepResult overallResult = keSR_PASSED;

	UINT hist[S_PGHRAM];
	UINT nElem = endaddr - startaddr + 1;
	UINT i, j = 0;
	UINT addr;

    teDcState smcCmd(keCMD_CONTINUE);

    do
    {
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
		    rt_print_error("chk_pg_rdbk_hist_32bit_or_less: invalid histPg");
		    return keSR_ABORTED;
	    }

	    /* data log */
	    dlg_SetSliceOffset(omni - OMNI0);
	    for (; j < nElem; j++) {
		    addr = HW_A_addr + startaddr + j;
		    if(!dlog_btest(addr, hist[j], exp_list[j], testID, chan, comment)){
                overallResult = keSR_FAILED;
            }
            testID ++;

//            if (hist[j] != exp_list[j]){
//                smcCmd = m_DCInterface->ReportMsrmntResult(keTR_FAILED);
//                overallResult = keSR_FAILED;
//            }
//            else {
//                smcCmd = m_DCInterface->ReportMsrmntResult(keTR_PASSED);
//            }
//
//            if(smcCmd == keCMD_REPEAT_MEASUREMENT)
//            {
//                break;
//            }
//            else if(smcCmd != keCMD_CONTINUE)
//                break;

		    TPEIncTestCount (INC_LEL1);
	    }
    } while(smcCmd == keCMD_REPEAT_MEASUREMENT);

    if(smcCmd == keCMD_STOP)
        return keSR_ABORTED;
    else if(smcCmd == keCMD_MAX_FAIL)
        return keSR_STOPFAILED;

    return overallResult;
}


teStepResult CSCChkPgBracScf::_brac_scf_rdbk_cga(UINT omni, UINT chan, UINT64 exp,
                                                 unsigned int &testID, const char * comment)
{
	UINT cg_z, cg_y, cg_x;
    teStepResult overallResult = keSR_PASSED;
    teDcState smcCmd = keCMD_REPEAT_MEASUREMENT;

    int tasksDone = 3;
    while(smcCmd == keCMD_REPEAT_MEASUREMENT)
    {
	    pRT->w_rt_pg_get_cg_ctr(omni, RT_CGA, &cg_z, &cg_y, &cg_x);

        if(tasksDone >= 3)
        {
            //_brac_scf_hdr2(omni, chan, "CG AX");
            char comment2[50] = "";
            sprintf(comment2,"OMNI%u CG AX %s ", omni, comment);  
	        if(!dlog_btest(A_PG_CG_AX, cg_x, exp & M_PG_CG_AX, testID, chan, comment2)){
                overallResult = keSR_FAILED;
            }
            testID++;

	        TPEIncTestCount (INC_LEL1);
//             if (cg_x != exp & M_PG_CG_AX)
//             {
//                 overallResult = keSR_FAILED;
//                 smcCmd = m_DCInterface->ReportMsrmntResult(keTR_FAILED);
//             }
//             else
//                 smcCmd = m_DCInterface->ReportMsrmntResult(keTR_PASSED);
//
//            if(smcCmd == keCMD_REPEAT_MEASUREMENT)
//                continue;
//            else if(smcCmd != keCMD_CONTINUE)
//                break;

            tasksDone = 2;
        }

        if(tasksDone >= 2)
        {
            //_brac_scf_hdr2(omni, chan, "CG AY");
            char comment2[50] = "";
            sprintf(comment2,"OMNI%u CG AY %s ", omni, comment);  
	        if(!dlog_btest(A_PG_CG_AY, cg_y, (exp >> 16) & M_PG_CG_AY, testID, chan, comment2)){
                overallResult = keSR_FAILED;
            }
            testID++;

	        TPEIncTestCount (INC_LEL1);
//             if (cg_y != (exp >> 16) & M_PG_CG_AY){
//                 overallResult = keSR_FAILED;
//                 smcCmd = m_DCInterface->ReportMsrmntResult(keTR_FAILED);
//             }
//             else
//                 smcCmd = m_DCInterface->ReportMsrmntResult(keTR_PASSED);
//
//            if(smcCmd == keCMD_REPEAT_MEASUREMENT)
//                continue;
//            else if(smcCmd != keCMD_CONTINUE)
//                break;

            tasksDone = 1;
        }

        if(tasksDone >= 1)
        {
            //_brac_scf_hdr2(omni, chan, "CG AZ");
            char comment2[50] = "";
            sprintf(comment2,"OMNI%u CG AZ %s ", omni, comment); 
	        if(!dlog_btest(A_PG_CG_AZ, cg_z, (exp >> 32) & M_PG_CG_AZ, testID, chan, comment2)){
                overallResult = keSR_FAILED;
            }
            testID++;

	        TPEIncTestCount (INC_LEL1);
//             if (cg_z != (exp >> 32) & M_PG_CG_AZ){
//                 overallResult = keSR_FAILED;
//                 smcCmd = m_DCInterface->ReportMsrmntResult(keTR_FAILED);
//             }
//             else
//                 smcCmd = m_DCInterface->ReportMsrmntResult(keTR_PASSED);
//
//            if(smcCmd == keCMD_REPEAT_MEASUREMENT)
//                continue;
//            else if(smcCmd != keCMD_CONTINUE)
//                break;

            tasksDone = 0;
        }
    }

    if(smcCmd == keCMD_STOP)
        return keSR_ABORTED;
    else if(smcCmd == keCMD_MAX_FAIL)
        return keSR_STOPFAILED;

    return overallResult;
}

void CSCChkPgBracScf::rt_print_error(const char* szStr)
{
    stringstream  sout;

        ASSERT(m_DCInterface);

    sout << getSlotStr() << endl;
    sout << "RT_ERROR: CD_ERROR> " << szStr << endl;
    m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
}

char* CSCChkPgBracScf::getSlotStr()
{
   static char buf[32];
   sprintf(buf, "S%d", (int)m_uSlot);

   return(buf);
}

/* Free memory with delete. */
void CSCChkPgBracScf::_free_memory()
{
    delete m_pKRT;
}
