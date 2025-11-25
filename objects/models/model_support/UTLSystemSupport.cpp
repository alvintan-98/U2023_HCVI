// ---------------------------------------------------------------------------
// UTLSystemSupport.cpp
// System level model support library functions and classes
// ---------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>

#ifndef UTL_SYSTEM__SUPPORT_H
#include <dev/UTLSystemSupport.h>
#endif

#ifndef SHMEM_STRUCT_H
#endif

#ifndef FIFO_H
#endif

#ifndef TPA_STRUCT_H
#endif

#ifndef TR_SW_TEST_H
#include <tr_sw_test.h>
#endif

#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif

#ifndef TESTER_CONFIG_H
#endif

#ifndef TESTER_STRUCT_H
#endif

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#ifndef RTUS_STUBS_H
#include <rtus_stubs.h>
#endif

#ifndef SIMREG_HXX
#include <simreg.hxx>
#endif

#include "tpa_stage3.h"

extern boolean tpa_read_digital_bds;

// ---------------------------------------------------------------------------

extern int tr_sw_test_program;
extern int ev_i_am_ghost;
extern bool LtxSoftwareUnitTest;  // true for SUT and EUT
extern bool LtxUnitTestProgram;   // true for all UT (including SUT, EUT, HUT, ...)

#define TPA_TIME_OUT 120               /* Number of seconds for the TC to wait for a TPA interrupt */

// ---------------------------------------------------------------------------

void
UTL_XS_SystemDriver (const UTL_XS_SYSTEM_DRIVER_EVENT event)
{
    switch (event) {
        case UTL_XS_SYSTEM_DRIVER_INIT_TPA:
            {
                bool hw_flag = false;        // true if we are running on hardware (real tester)
                bool tpa_simulator = false;  // true if we are using simulator
                if (tr_sp != NULL) {
                    if ((tr_sp -> tester_name != NULL) && (strlen(tr_sp -> tester_name) > 0)) {
                        if (strstr (tr_sp -> tester_name, "_sim")) //simulator
                            tpa_simulator = true;
                        else if (!tr_sw_test_program) //real tester
                            hw_flag = TRUE;
                    }
                    else if (LtxSoftwareUnitTest == true)
                        tpa_simulator = true;
                    else if (LtxUnitTestProgram == true)
                        hw_flag = true;

                    /* Initialize the the tester hardware communication link (i.e. the fifos to the TPA) */
                    if (ev_i_am_ghost && hw_flag) {
                        tr_sp -> execute_mode = EVx_USING_HW;
                        tr_sp -> tester_tcid = (tr_sp -> tester_tcid > 0) ? tr_sp -> tester_tcid : tr_sp -> tcid;
                        extern void init_tpa_globals(int tpa_num, int tcid);
                        init_tpa_globals(tr_sp -> s_tpa, tr_sp -> tcid);
                        extern int tr_init_tpa (int32, int, fifo_ptr *, fifo_ptr *, tpa_struct *, int);  // Defined in $ms/tpa_lib/common/tpa_init.cxx
                        if (tr_init_tpa (tr_sp -> s_tpa, tr_sp -> tester_tcid, &global_tc_to_tpa_fifo, &micro_fifo, tr_tpa, TPA_TIME_OUT) == -1) {
                            perror ("Tpa init");
                            exit (1);
                        }                              /* if tr_init_tpa */
                        TR_DEBUG2 (SUR_MAIN, BIT_0, 0, "Initialized TPA Communications TC to TPA: %08x Micro FIFO: %08x", global_tc_to_tpa_fifo, micro_fifo);
                    }                                  /* hw_flag */

                    if (ev_i_am_ghost && tpa_simulator) {
                        tr_sp -> execute_mode = EVx_USING_SIM;
                        tr_sp -> sim_tcid = (tr_sp -> sim_tcid > 0) ? tr_sp -> sim_tcid : tr_sp -> tcid;
                        extern void init_tpa_globals(int tpa_num, int tcid);
                        init_tpa_globals(tr_sp -> s_tpa, tr_sp -> tcid);
                        extern void tr_shmem_tpa_init (int32, int, fifo_ptr *, fifo_ptr *, tpa_struct *); // Defined in $ms/tpa_lib/common/tpa_init.cxx
                        tr_shmem_tpa_init (tr_sp -> s_tpa, tr_sp -> sim_tcid, &global_tc_to_tpa_fifo, &micro_fifo, tr_tpa);
                        TR_DEBUG2 (SUR_MAIN, BIT_0, 0, "Initialized Simulated TPA Communications TC to TPA: %08x Micro FIFO: %08x", global_tc_to_tpa_fifo, micro_fifo);
                        tr_sp->sim_tester_type = 0; //asign type
                    }                                  /* tpa_simulator */

                    // Update tr_sp flags hwp_to_reg_sim, hwp_to_hw (based on whether we are in simulator or not)
                    if (tpa_simulator == true) {
                        if (tr_sp -> hwp_to_reg_sim == false) {
                            tr_sp -> hwp_to_reg_sim = true;
                            // If we changed the simulator flag, call simreg_init () to initialize the simulator register database
                            registerbuf.simreg_init ();
                        } // if (tr_sp -> hwp_to_reg_sim == false)
                        if (tr_sp -> hwp_to_hw == true) {
                            tr_sp -> hwp_to_hw = false;
                        } // if (tr_sp -> hwp_to_hw == true)
                    } // if (tpa_simulator == true)
                    else {
                        if (tr_sp -> hwp_to_reg_sim == true) {
                            tr_sp -> hwp_to_reg_sim = false;
                        } // if (tr_sp -> hwp_to_reg_sim == false)
                        if (tr_sp -> hwp_to_hw == false) {
                            tr_sp -> hwp_to_hw = true;
                        } // if (tr_sp -> hwp_to_hw == true)
                    } // else part of if (tpa_simulator == true)

                    if ((ev_i_am_ghost) && (tr_sw_test_tester || tr_sw_test_simulator)) {       /* only for ART tests */
                        if (current_test_program -> tpa_up_to_date == FALSE) {
                            for (int ii = 0; ii < MAX_TPA; ii++)
                                if (tr_sp -> tpa_map[ii] > EV_NULL_CONFIG) {
                                    ev_PackedSiteInfo TmpSites(current_test_program->GetLoadedSites());
                                    tr_tpa_cxt_init (ii, tr_sp -> tpa_map[ii], current_test_program -> GetProgNumber (), 0, tr_sp->s_tpa, TmpSites);
                                    tr_tpa_cxt_set (current_test_program -> GetProgNumber ());
                                }
                            current_test_program -> tpa_up_to_date = TRUE;
                        }

                        {                              /* separate blocks for grab and release of semaphores */
                            ev_ts -> dc_conf_key = 0;  /* cause update of dynamic config */
                            SharedMemory::lock shmLock; /* get TPA semaphore */ // changed in SPR159972
                            tr_system_reset (RESET_NORM | INIT_HW | CPM_MEM);

                            tester_ready ();           /* resolve configuration */
                        }

                        {                              /* only for ART tests */
                            SharedMemory::lock shmLock; /* get TPA semaphore */

                            tr_tester_start (CONN);    /* setup pin states */
//                          ev_dut_connections (CONN); /* connect DCLs */
                        }
                    }
                } // if (tr_sp != NULL)

                {
                    SharedMemory::lock shmLock;
                    // Moved from envision_evtc_exec_init ()
                    evD_config_init();  // reinitialize dynamic config and ev_hwcs (use shared memory)
                }
                extern int test_tpa_status ();  // Defined in $ms/exec/ghost/Ghost.cxx
                test_tpa_status ();

                SharedMemory::lock shmLock; /* get TPA semaphore*/
                tr_system_reset (RESET_NORM | INIT_HW | CPM_MEM);

            } // case UTL_XS_SYSTEM_DRIVER_INIT_TPA:
            break;
        case UTL_XS_SYSTEM_DRIVER_PRE_LOAD:
            {
                SharedMemory::lock shmLock;
                tr_system_reset (RESET_NORM);
            } // case UTL_XS_SYSTEM_DRIVER_PRE_LOAD:
            break;
        case UTL_XS_SYSTEM_DRIVER_POST_LOAD:
            {
                SharedMemory::lock shmLock;
                tr_system_reset (RESET_NORM | RESET_PWT);
            } // case UTL_XS_SYSTEM_DRIVER_POST_LOAD:
            break;
        case UTL_XS_SYSTEM_DRIVER_END_OF_TEST:
            {
                SharedMemory::lock shmLock;
                tr_system_reset (RESET_NORM);
            } // case UTL_XS_SYSTEM_DRIVER_POST_LOAD:
            break;
        default:
            break;
    } // switch (event)
} // UTL_XS_SystemDriver ()

// ---------------------------------------------------------------------------

void
UTL_XS_InitSystemPinAttr ()
{
    for (int ii = 0; ii < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE); ii++) {
        ev_ts -> TesterHWConfig.tester_config.FXSlot32ModeChanMap [ii] = FALSE;
        ev_ts -> UserConfig.FXSlot32ModeChanMap [ii] = FALSE;
    } // for (int ii = 0; ...)
} // UTL_XS_InitSystemPinAttr ()

// ---------------------------------------------------------------------------

static void
XS_SetSlot32PinModeChannel (int tpin)
{
    if ((tpin >= 512) && (tpin < 1024)) {
        if (ev_ts -> TesterHWConfig.tester_config.FX_BoardChan_Map [tpin] == EVb_PECFX2) {
            int slot = (tpin & FX1_512PIN_MASK) / PINS_PER_PE;
            ev_ts -> TesterHWConfig.tester_config.FXSlot32ModeChanMap [slot] = TRUE;
            ev_ts -> UserConfig.FXSlot32ModeChanMap [slot] = TRUE;
        } // if (ev_ts -> TesterHWConfig.tester_config.FX_BoardChan_Map [tpin] == EVb_PECFX2)
    } // if ((tpin >= 512) && ...)
} // XS_SetSlot32PinModeChannel ()

// ---------------------------------------------------------------------------

void
UTL_XS_AddPinAttr (int pin, int tpin, int site)
{
    evTestChAttr *TestChAttrPtr = EV_CURTP -> GetTesterChannelAttr (tpin);
    if (TestChAttrPtr != NULL) {
        EV_CURTP -> AddPinAttr (pin, *TestChAttrPtr, (ev_SiteNumber)site);
    } // if (TestChAttrPtr != NULL)
    // Set the 16TCH/32TCH mode
    if ((tpin >= 512) && (tpin < 1024)) {
        XS_SetSlot32PinModeChannel (tpin);
    } // if ((tpin >= 512) && ...)
} // UTL_XS_AddPinAttr ()

// ---------------------------------------------------------------------------

void
UTL_XS_UpdateSystemPinAttr ()
{
    // START OF TEMP. CODE FOR S/W VERIFICATION
    // NOTE: Following code has been added for SWEngr. and SA group to use existing program and make
    //       them run on FX2 hardware opearting in 32 TCH mode withtout any AdapterBoard change.
    // User will set environment variable EV_FORCE_FX2_32TCH_MODE with bit-field identifying PEC-HD (FX2) board
    // which needs to be set in 32TCH mode. If its not a PEC-HD that bit is ignored.
    const char *force_board_env_string = getenv ("EV_FORCE_FX2_32TCH_MODE");
    if (force_board_env_string != NULL) {
        long long force_board_ids = strtoll (force_board_env_string, (char **)NULL, 16);
        for (int board_id_index = 0; board_id_index < 32; board_id_index++) {
            unsigned int board_id_mask = (0x1 << board_id_index);
            if (force_board_ids & board_id_mask) {
                // Compute the board upper tester channel and mark it usage
                int tpin = (board_id_index * PINS_PER_PE) + (FX1_512PIN_MASK + 1);
                XS_SetSlot32PinModeChannel (tpin);
                // Reset the board bit as no longer needed
                force_board_ids &= (~board_id_mask);
            } // if (force_board_ids & board_id_bit)
        } // for (int board_id_index = 0; ...)
    } // if (force_board_env_string != NULL)
    // END OF TEMP. CODE FOR S/W VERIFICATION
    for (int ii = 0; ii < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE); ii++) {
        if (ev_ts -> TesterHWConfig.tester_config.FX_BoardChan_Map [ii * PINS_PER_PE] == EVb_PECFX2) {
            if (ev_ts -> TesterHWConfig.tester_config.FXSlot32ModeChanMap [ii]) {
                for (int jj = 0; jj < PINS_PER_PE; jj++) {
                    evTestChAttr AddTestChAttrObj (evAttr_PECHD, evAttr_MD32CH);
                    int channel = (ii * PINS_PER_PE) + jj;
                    EV_CURTP -> AddTesterChannelAttr (channel, AddTestChAttrObj);
                    EV_CURTP -> AddTesterChannelAttr ((channel + FX1_MAX_TESTER_PINS), AddTestChAttrObj);
                } // for (int jj = 0; ...)
            } // if (ev_ts -> TesterHWConfig.tester_config.FXSlot32ModeChanMap [ii])
            else {
                for (int jj = 0; jj < PINS_PER_PE; jj++) {
                    evTestChAttr DelTestChAttrObj (evAttr_MD32CH);
                    evTestChAttr AddTestChAttrObj (evAttr_PECHD);
                    int channel = (ii * PINS_PER_PE) + jj;
                    EV_CURTP -> DelTesterChannelAttr (channel, DelTestChAttrObj);
                    EV_CURTP -> DelTesterChannelAttr (channel + FX1_MAX_TESTER_PINS, DelTestChAttrObj);
                    EV_CURTP -> AddTesterChannelAttr (channel, AddTestChAttrObj);
                    EV_CURTP -> AddTesterChannelAttr ((channel + FX1_MAX_TESTER_PINS), AddTestChAttrObj);
                } // for (int jj = 0; ...)
            } // else part of if (ev_ts -> TesterHWConfig.tester_config.FXSlot32ModeChanMap [ii])
        } // if (ev_ts -> TesterHWConfig.tester_config.FX_BoardChan_Map [ii * PINS_PER_PE] == EVb_PECFX2)
    } // for (int ii = 0; ...)
    // Now recompute the system ChAttr
    EV_CURTP -> ReComputeSystemTestChAttr ();
    // Download the newly generated 32 TCH configuration to TPA
    ev_load_tpa_config (EVc_FX2_PIN_CONFIG, &(ev_ts -> UserConfig), sizeof(struct tester_config_struct));
} // UTL_XS_UpdateSystemPinAttr ()

/* ************************************************************************** */
/* Update routines to sync the tpa system software and the Ev_exec */

extern void evGetTester(ev_action action);
extern void evReleaseTester (boolean exec_system_reset, ev_action action, bool processUTLEvent = true);

static void UpdateContext()
{
    TR_DEBUG0 (GHOST, BIT_0, 0, "UpdateContext: New Context is created");
    for (int tpa_num = 0; tpa_num < MAX_TPA; tpa_num++)
	if (tr_sp->tpa_map[tpa_num] != EV_NULL_CONFIG)	// for each configured tpa
	{
	    TR_DEBUG1 (GHOST, BIT_0, 0,
		       "  Update Context for TPA #%d", tpa_num);
	    ev_PackedSiteInfo loaded_sites (EV_CURTP -> GetLoadedSites ());
	    tr_tpa_cxt_init (tpa_num, tr_sp -> tpa_map[tpa_num],
			     EV_CURTP -> GetProgNumber (),
			     ev_ts -> UserConfig.test_head,
			     tr_sp->s_tpa, loaded_sites );
	}

    {
	SharedMemory::lock shmLock; /* get TPA semaphore */ // changed in SPR159972
	tr_tpa_cxt_set (EV_CURTP -> GetProgNumber ()); // set TPA contexts
	evGetTester(EV_BEGIN_ACTIONS);	// get control of the tester
			// clear the stored state ID's
	ClearStoredStateId ();
			// clear the PGID
	ClearPinGroupId ();
	evReleaseTester(FALSE, EV_BEGIN_ACTIONS);    /* no longer required */
    }
    EV_CURTP -> SetCapCalFlag (FALSE);  /* capacitance calibration factors are cleared */
}

extern void generate_sys_bid_array(); //exec_sys_config.cxx

static void
UpdateConfig()
{
    TR_DEBUG0 (GHOST, BIT_0, 0, "UpdateConfig: Configuration require reloading");
    for (int tpa_num = 0; tpa_num < MAX_TPA; tpa_num++)
	if (tr_sp->tpa_map[tpa_num] != EV_NULL_CONFIG)	// for each configured tpa
	{
	    TR_DEBUG1 (GHOST, BIT_0, 0,
		       "  Reload TPA #%d",
		       tpa_num);
	    tr_sp -> user_config_key[tpa_num] = EVc_CM_CHANGE;
			// force a configuration update
	    tr_tpa[tpa_num].tpa_dpr->shmem_struct_area.change_keys[EVg_TPA_UP_TO_DATE] =
		boolean (EVc_CONFIG_KEY);
            generate_sys_bid_array (); //for VX4 and above, no need to send to tpa, just generate for evtc
	    // load board ID array to the TPA
	}

    {
	SharedMemory::lock shmLock; /* get TPA semaphore */ // changed in SPR159972

	evGetTester(EV_BEGIN_ACTIONS);	// get control of the tester
	EV_CURTP -> SetChangeFlags (EVG_CONFIG_CHANGE |
				    EVG_LOADBOARD_CHANGE |
				    EVG_PIN_TYPE_CHANGE);

	tester_ready();
	evReleaseTester(TRUE, EV_BEGIN_ACTIONS);    /* no longer required */
    }
}


static void
FirstEv_execConext()
{
	TR_DEBUG0 (GHOST, BIT_0, 0, "FirstEv_execConext: First Ev_exec");
	UpdateContext();
}

// ---------------------------------------------------------------------------
/* Test and setup tpa and tester */

int test_tpa_status ()
{
	SharedMemory::lock shmLock; /* get TPA semaphore */ // changed in SPR159972
    if (EV_CURTP->TestChangeFlags(EVG_SAVE_TO_CACHE))
       shmem_struct::BumpghostPid();

    if (EV_CURTP->TPA_Dirty.Check(tr_tpa[0].TPA_Dirty))
			// The multiple TPA is handled internally
    {
	TR_DEBUG0 (GHOST, BIT_0, 0,
		   "test_tpa_status() : TPA Not up to date! ");
			// if anything changed start checking the various flags
	EV_CURTP->TPA_Dirty.Check(tr_tpa[0].TPA_Dirty,
				  TPA_ChangeFlag::Context,
				  UpdateContext, FirstEv_execConext);
	EV_CURTP->TPA_Dirty.Check(tr_tpa[0].TPA_Dirty,
				  TPA_ChangeFlag::Config,
				  UpdateConfig, UpdateConfig);
    } // end if ...

    EV_CURTP -> tpa_up_to_date = TRUE;
    return ((int) EV_CURTP -> tpa_up_to_date);
}

