/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: tester_ready.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the tester_ready() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-17-93  vas  Revised for Delta Series
       10-15-93  vas  Updated for system configuration improvements
       11-09-93  vas  Corrected error of using default config in simulation mode
       11-18-93  vas  Added run-time config board array data
        1-11-94  vas  Re-enabled read of board IDS for real hardware
       12-19-96  vas  Revised for Delta NT (SPR LTXtr08407)
       07-28-98  vas  Revised for Fusion HF configuration (SPR LTXsj20758)
       08-04-98  jmd  Added sim mode reconfig for EVG_PH_CHANGE
	9-22-99  vas  Provide for diagnostic two headed execution (SPR LTXun06519)
       10-08-99  vas  Correct diagnostic two headed calibration load (SPR LTXun06519)
       11-03-99  vas  Correct timing cal file load for cal diag (SPR LTXun06519)
       12-09-99  vas  Create function ev_ReadyCalLoad() (SPR LTXun06519)
       

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include <stdlib.h>
#include <rtls_stubs.h>
#include "include/rtts_stubs.h"
#include <rtus_stubs.h>
#include <std_cal.h>
#include <tpa_stage3.h>
//#include <TestHeadSetup.hxx>
#define DIAG_TPID_OFFSET 50

#include "testerbus/manager/TesterBusIf.h"

void ev_ReadyCalLoad();

static unsigned32 GetTPAUserControls()
{
    unsigned32 ret = 0;
    return ret;
}

static void ev_ReadyPTS ()
{
    if (reg_limits[PTS_PER].sp_func_1 != NULL)
    	reg_limits[PTS_PER].sp_func_1 (PTS_PER, 0, 1.0e-9, EV_SP_DOUBLE);
}

static void PackDigitalPinUsed( int32* digital_pin_used )
{   // initialize the array first
   for( int ii = 0; ii < EV_NUM_LOGIC_PINS/32; ii++ )
      digital_pin_used[ii] = 0;

   UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
   int desc_num = UtlResourceManager->GetDescriptorNum();
   for (int di = 0; di < desc_num; di++) {
       UTL_RESOURCE_DESCRIPTOR *desc = UtlResourceManager->GetDescriptorByIndex(di);
       if (desc != NULL) {
           const char *name = desc -> GetResourceTypeName();
           if ((name != NULL) && ((strcmp(name, "FX1") == 0) || (strcmp(name, "FX2") == 0) || (strcmp(name, "FXHS") == 0) || (strcmp(name, "FXHV") == 0)))  {
               int first_res = desc -> GetFirstResource();
               int nres = desc -> GetResourceNum();
               for (int ii = 0; ii < nres; ii++) {
                   int tpin = desc -> GetInstance(first_res + ii);
                   digital_pin_used[tpin/32] |= (1 << (tpin & 0x1F));
               }
           }
       }
    }
}

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */

void tester_ready()
{
  struct system_config_struct *cf;
  int ii;
  int32 tpa;
  tr_tpa_number tpa_id;
  unsigned int change_bits = 0;

/* *****************************************************************************
	We must first check the ev_ts structure for a configuration change
	instruction. This instruction will come from CM or from the initialization
	of shared memory. The possible change instructions are:
		EVc_CT_CHANGE:		A change from the local CT (ConfigTool).
		EVc_CM_CHANGE:		A change from CM (Configuration Manager).
		EVc_PH_CHANGE:		A change in the physical hardware.
   ***************************************************************************** */

  for (tpa = 0, tpa_id = TPA_0; tpa < MAX_TPA; tpa++, tpa_id =(tr_tpa_number)(tpa_id << 1))
    if (tr_sp->s_tpa & tpa_id) {
      switch(tr_sp->user_config_key[tpa]) {
         case EVc_CT_CHANGE:
         change_bits |= EVG_CT_CHANGE; break;
         case EVc_CM_CHANGE:
         change_bits |= (EVG_CM_CHANGE | EVG_CT_CHANGE); break;
         case EVc_PH_CHANGE:
         current_test_program->SetChangeFlags(EVG_PH_CHANGE); break;
	default: break;
      }
      tr_sp->user_config_key[tpa] = EVc_NO_CHANGE;		/* reset flag */
    }
  
/* *****************************************************************************
	If any change instructions are detected, it is necessary to register the
	changes with every test program running under this user's id (TCID).
   ***************************************************************************** */

  if (change_bits) {					/* flag all programs in this TCID */
     change_bits |= EVG_CONFIG_CHANGE;			/* this causes Ghost to call this routine */
      int size = EV_NumOfTestProgs();
      for (ii = 0; ii < size; ii++) {
        EV_TestProg *tp = EV_GetTestProgPtr(ii);
        if (tp != NULL)
          tp->SetChangeFlags(change_bits);
      }
   }

  change_bits = current_test_program->GetChangeFlags();	/* Get the change flags for this test program */

/* *****************************************************************************
	If running on hardware the physical change request normally comes from
	initialize_tester detecting a board_id change. Since the nature of the
	change is not known, the physical configuration is recalculated and passed
	to CM for management. 
   ***************************************************************************** */

  if (change_bits & EVG_PH_CHANGE) {			/* physical hardware change */
    tr_sp->change_keys[EVg_GHOST_ONLINE] = (boolean)EVc_CONFIG_KEY;	/* signal to OT that we're busy */
    current_test_program->ResetChangeFlags(EVG_PH_CHANGE);
    if (tr_sp->execute_mode == EVx_USING_HW) {		/* running on the hardware */
       cf = &(ev_ts->TesterHWConfig);
       evC_physical_config(EVc_READ_AND_UPDATE,cf);	/* get physical config from hardware */
        evC_report_to_CM(cf); 				/* update CM with this structure */
	ev_ReadyPTS ();
        PackDigitalPinUsed( cf->tester_config.digital_pin_used );
	cf->tester_config.user_controls_low = GetTPAUserControls();
        ev_load_tpa_config(EVc_PHYSICAL_CONFIG, &(cf->tester_config), sizeof(struct tester_config_struct));
      if (evC_done_with_CM() == TRUE)			/* config did actually change */
        tester_ready();					/* call me again to process change */
      else						/* prevent Ghost from updating the world */
        current_test_program->ResetChangeFlags(EVG_CONFIG_CHANGE);
    }
    else if (tr_sp->execute_mode == EVx_USING_SIM) {
       cf = &(ev_ts->TesterHWConfig);
       evC_physical_config(EVc_READ_AND_UPDATE,cf);     /* get physical config from hardware */
       evC_report_to_CM(cf);                           /* update CM with this structure */
       ev_ReadyPTS ();
       PackDigitalPinUsed( cf->tester_config.digital_pin_used );
       cf->tester_config.user_controls_low = GetTPAUserControls();
       ev_load_tpa_config(EVc_PHYSICAL_CONFIG, &(cf->tester_config), sizeof(struct tester_config_struct));
       system_reset (ev_RTLS_sys_resources (RESET_NORM | INIT_HW), __FILE__, __LINE__);
       if (evC_done_with_CM() == TRUE)                   /* config did actually change */
          tester_ready();                                 /* call me again to process change */
       else                                              /* prevent Ghost from updating the world */
          current_test_program->ResetChangeFlags(EVG_CONFIG_CHANGE);
       }
    }


/* ***************************************************************************** 
	If CM detects a configuration change, the CM change flag will be set by
	the first tester_ready call to encounter it. Each process must then ask
	CM for their new configuration record and load it to ev_ts. The only
	reason this is processed for the simulator is so an initial value can
	be read from the running simulator process.
   ***************************************************************************** */

  if (change_bits & EVG_CM_CHANGE) {			/* update from config manager needed */
    tr_sp->change_keys[EVg_GHOST_ONLINE] = (boolean)EVc_CONFIG_KEY;	/* signal to OT that we're busy */
    current_test_program->ResetChangeFlags(EVG_CM_CHANGE);
    switch(tr_sp->execute_mode) {
      case EVx_USING_HW:				/* running on the hardware */
      if (ev_ts->UserConfig.full_config_loaded == FALSE) {
         cf = &(ev_ts->TesterHWConfig);
         evC_physical_config(EVc_READ_AND_UPDATE,cf);	/* get physical config from hardware */
          evC_report_to_CM(cf); 			/* update CM with this structure */
          ev_ReadyPTS ();
          PackDigitalPinUsed( cf->tester_config.digital_pin_used );
	  cf->tester_config.user_controls_low = GetTPAUserControls();
          ev_load_tpa_config(EVc_PHYSICAL_CONFIG, &(cf->tester_config), sizeof(struct tester_config_struct));
          evC_load_full_config(cf);			/* load it to ev_ts */
      } else {
          cf = (struct system_config_struct *)malloc(sizeof(struct system_config_struct));
          evC_get_CM_config(cf);			/* get config from CM */
          ev_ReadyPTS ();
          PackDigitalPinUsed( cf->tester_config.digital_pin_used );
	  cf->tester_config.user_controls_low = GetTPAUserControls();
	  ev_load_tpa_config(EVc_PHYSICAL_CONFIG, &(cf->tester_config), sizeof(struct tester_config_struct));
          evC_load_full_config(cf);			/* load it to ev_ts */
          free((char *) cf);
        }
        system_reset (ev_RTLS_sys_resources (RESET_NORM | INIT_HW), __FILE__, __LINE__);
        break;
      case EVx_USING_SIM:				/* running on the simulator */
        if (ev_ts->UserConfig.full_config_loaded == FALSE) {
           cf = &(ev_ts->TesterHWConfig);
           evC_physical_config(EVc_READ_AND_UPDATE,cf);	/* get physical config from simulated hardware */
          evC_report_to_CM(cf); 			/* update CM with this structure */
          ev_ReadyPTS ();
          PackDigitalPinUsed( cf->tester_config.digital_pin_used );
	  cf->tester_config.user_controls_low = GetTPAUserControls();
          ev_load_tpa_config(EVc_PHYSICAL_CONFIG, &(cf->tester_config), sizeof(struct tester_config_struct));
          evC_load_full_config(cf);			/* load it to ev_ts */
        } else { 
          cf = (struct system_config_struct *)malloc(sizeof(struct system_config_struct));
          evC_get_CM_config(cf);			/* get config from CM */
          ev_ReadyPTS ();
          PackDigitalPinUsed( cf->tester_config.digital_pin_used );
	  cf->tester_config.user_controls_low = GetTPAUserControls();
          ev_load_tpa_config(EVc_PHYSICAL_CONFIG, &(cf->tester_config), sizeof(struct tester_config_struct));
          evC_load_full_config(cf);			/* load it to ev_ts */
          free((char *) cf);
        }
	if (TR_DEBUG (TESTER_READY, BIT_4, 0))
           system_reset (ev_RTLS_sys_resources (RESET_NORM | INIT_HW), __FILE__, __LINE__);
        break;
      default:
      if (ev_ts->UserConfig.full_config_loaded == FALSE) {
	  cf = &(ev_ts->TesterHWConfig);
          evC_default_config(cf);			/* get default config */
          evC_load_full_config(cf);			/* load it to ev_ts */
        }
        break;
      }
  }

  if ((change_bits & EVG_LOADBOARD_SWAP) && !(change_bits & EVG_CM_CHANGE)) {			/* check diag reset */
//        cout<<"resetting first head -- Loadboard swap"<<endl;
        system_reset (ev_RTLS_sys_resources (RESET_NORM | INIT_HW), __FILE__, __LINE__);
        if (EV_CURTP->IsDiagProg() == EV_DIAG_PROG_TWO_CONTEXT)
        {
//           cout<<"resetting second head -- Loadboard swap"<<endl;
           tr_tpa_cxt_set (EV_CURTP -> GetProgNumber() + DIAG_TPID_OFFSET);  // set context for test head 2
           system_reset (ev_RTLS_sys_resources (RESET_NORM | INIT_HW), __FILE__, __LINE__);
           tr_tpa_cxt_set (EV_CURTP -> GetProgNumber());  // reset context to test head 1
        }
  }

/* *****************************************************************************
	If a change had occurred either from a CM update or a CT (Config Tool)
	update, the TPA and dynamic config structures need to be updated with
	any changes.
   ***************************************************************************** */

  if (change_bits & EVG_CT_CHANGE) {			/* update from config tool needed */
    current_test_program->ResetChangeFlags(EVG_CT_CHANGE);
    cf = (struct system_config_struct *)malloc(sizeof(struct system_config_struct));
    evC_get_CM_config(cf);				/* get config from CM */
    cf->tester_config.user_controls_low = GetTPAUserControls();
    ev_load_tpa_config(EVc_USER_CONFIG, &(cf->tester_config), sizeof(struct tester_config_struct));
    evD_config_reset();					/* reset RTLS dynamic config */
    evC_load_full_config(cf);				/* load it to ev_ts */
    free((char *) cf);
  }

/* *****************************************************************************
	If the TPA needs standard calibration for this test head - then go load it 
   ***************************************************************************** */
  int DS_ld_cal = 0;  // = FALSE
  int bit;
  int int_tpa_id;  /* Added this to replace tpa_id since in C++3.0 enums cannot be incremented   Neela */
  for (int_tpa_id=(ev_tpa_num)0, bit=1; int_tpa_id<MAX_TPA; int_tpa_id++, bit<<=1)
      if (tr_sp->s_tpa & bit)
	  {	
	      DS_ld_cal |= ((tr_tpa[(tr_tpa_number)int_tpa_id].tpa_dpr->shmem_struct_area.change_keys[EVg_STD_CAL1_UTD] == FALSE) ||
			    (tr_tpa[(tr_tpa_number)int_tpa_id].tpa_dpr->shmem_struct_area.change_keys[EVg_STD_CAL2_UTD] == FALSE));
	  }

  if (DS_ld_cal)
      ev_ReadyCalLoad();  // Load cal factors from files into the TPA

  return;
}	/* tester_ready() */

/* ***************************************************************************** */

const char* vx250_cal_prog_name = "digital_cal";

// Load cal factors from files into the TPA server

void ev_ReadyCalLoad()
{
    boolean is_cal_prog = FALSE;  // default to non-calibration diagnostic test program

    if (EV_CURTP->GetProgName())
        is_cal_prog = strcmp(EV_CURTP->GetProgName(), vx250_cal_prog_name) == 0 ? TRUE : FALSE;

    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    for (int key = 0; key < EVk_MAX_KEY; key++) {

        if (EV_CURTP->IsUserTypeProgram())  // normal device test program
        {
           //__FIX_ME__
           //SPR 138331 - Remove timing load for Phoenix systems for now.
           if (((key == EVk_TIMING_KEY) && (testerType != "PHX")) ||
               (key != EVk_TIMING_KEY))
              evK_diskload_std_cal( (evK_std_cal_indexes)key, ev_ts->UserConfig.test_head );
        }

	else if(EV_CURTP->IsDiagProg() == EV_CHECKER_PROG)//checker program - load default calfactors
	    evK_load_default_cal( (evK_std_cal_indexes)key, ev_ts->UserConfig.test_head );

	else    // diagnostic programs use diag timing calibration files and load both test heads when configured

	    if (EV_CURTP->IsDiagProg() == EV_DIAG_PROG)   // diag loaded to a single test head
	        if ((key == EVk_TIMING_KEY) && !is_cal_prog)  // calibration programs use standard cal factors
		    evK_diskload_std_cal(EVk_TIMING_KEY, ev_ts->UserConfig.test_head, "diag_STD");
		else
		    evK_diskload_std_cal((evK_std_cal_indexes)key, ev_ts->UserConfig.test_head);
	    else
	        if (EV_CURTP->IsDiagProg() == EV_DIAG_PROG_TWO_CONTEXT) { // for two test heads, load the diag cal data for both test heads
		    tr_tpa_cxt_set (EV_CURTP -> GetProgNumber());  // set context for test head 1
		    if ((key == EVk_TIMING_KEY) && !is_cal_prog)
		        evK_diskload_std_cal(EVk_TIMING_KEY, 0, "diag_STD");
		    else
		        evK_diskload_std_cal((evK_std_cal_indexes)key, 0);

		    tr_tpa_cxt_set (EV_CURTP -> GetProgNumber() + DIAG_TPID_OFFSET);  // set context for test head 2
		    if ((key == EVk_TIMING_KEY) && !is_cal_prog)
		        evK_diskload_std_cal(EVk_TIMING_KEY, 1, "diag_STD");
		    else
		        evK_diskload_std_cal((evK_std_cal_indexes)key, 1);

		    tr_tpa_cxt_set (EV_CURTP -> GetProgNumber());  // reset context to test head 1
		}
    }
}

/* ***************************************************************************** */
