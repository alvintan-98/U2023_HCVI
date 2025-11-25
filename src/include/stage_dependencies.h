/***********************************************************
	File: stage_dependencies.h

	Created: Don Organ, August 18, 1993

	Purpose: Declares enumerations and other types that
			must be "known" in earlier stages,
			but can't be defined until later
			stages.
		It is intended that each stage has its
			own copy of this file - the early
			stages will contain mostly stubs,
			the later stages will enlarge these
			stubs into full definitions. Its
			is imperative (and difficult to test)
			that the definitions in the later
			stages do not conflict with the
			earlier stages.
	Note: I'm not real happy with this concept - its a
		kluge that it pulls together all sorts of
		things that are otherwise unrelated, not a
		good idea from a Software Engineer perspective.
		However, a distributed approach would have
		this kluge in several different files (which
		I find more objectionable).  Hopefully a
		better way will present itself that can be
		retrofitted to replace this (DVO 8/18/93).

	History:
	------------------------------------------------------
	DVO 8/18/93 - First implementation - all stages in
			one file.
        11/30/93  vas  Added PATTERN_EXECUTION_PASS enum to ev_RTLS_func_fail_type
	03/07/94  vas  Revised EVp_PMU_VR and EVp_PMU_IR enums
	09/14/94  vas  Added EVp_PPMU_VR
	04/10/95  glt  Added PS_COMP enum
        04/11/95  vas  Revised EVp_PMU_VR and EVp_PMU_IR enums (SPR1816)
        04/17/95  gc   Added PATTERN_IN_CONTINUOUS_MODE enum
        04/19/96  vas  Added EVp_PMU_IMIN (SPR LTXtr05846)
        12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
        02-03-99  vas  Revised for Fusion HF Scope Sync (SPR LTXun02199).
        11-17-00  vas  Added APG memory types for TSI500 registers (SPR LTXun14439).
        03-05-01  vas  Reinstated DPS related enums for VX4 (SPR LTXun15824).
        05-01-01  eyy  Added EVr_CPM_ACTION for Action Bus (SPR LTXun15842).
        10-29-01  vas  Added EVr_CPM_APW and EVr_DPM_APW (SPR LTXun18941).
        12/11/05 -mpb- Changed VX6 include file name from VX6_stage_dependencies.h
                       to VX6_STAGE3_dependencies.h  (SPR 105428).
        02-05-07  jt   Move ev_RTLS_pin_type to UTLResource.hxx
 *************************************************************/

#pragma once

#include <tr_typedefs.h>
#include <register_names.h>
#include <reg_arrays.h>
#ifndef WIN32 //added for porting to ASLX
#include <UTLResource.hxx>
#endif // WIN32 //added for porting to ASLX

// May17,04 When increasing elements in enum please update corresponding bit-fields as well.
enum ev_AttrType {
        AttrNorm = 0,			/* AttrMcm, AttrD100, & AttrD50 */
        AttrX2,
        AttrMSD,
        AttrSpare4
        //AttrNoType = 4  -bad
};

// ev_AttrType is stored in a 2 bit field in TS_Attr, so we
// need to declare the iterator stop this way instead of at the end of the enum
const int AttrNoType = AttrSpare4 +1;

enum  ev_RTLS_pattern_type {
  EV_RTLS_NO_PATTERN_TYPE,
  CONTROL_PATTERN,
  DATA_PATTERN,
  ALGORITHMIC_PATTERN,
  EVr_MAX_PATTERN_TYPE
};

enum  ev_RTLS_func_fail_type {
  EV_RTLS_NO_FUNC_FAIL_TYPE,
  PATTERN_EXECUTION_PASS,
  EXTERNAL_SYNC_TIMEOUT_FAIL,
  CONTINUOUS_MODE_FAIL,
  STOP_MICRO_INST_FAIL,
  PATTERN_EXECUTION_FAIL,
  PATTERN_IN_CONTINUOUS_MODE,
  PATTERN_EXECUTION_PASS_KAP,
  PATTERN_EXECUTION_FAIL_KAP,
  PATTERN_IN_CONTINUOUS_MODE_CONFLICT,
  PATTERN_EXECUTION_KAP_CONFLICT
};

enum  ev_RTLS_expected {                  /* expected result codes */
  EV_DONT_CARE,
  EV_EX_PASS,
  EV_EX_FAIL,
  EX_NC = TR_NO_INT
};

enum  ev_RTLS_pin_direction {                  /* pin direction enumeration */
  INPUT_PIN,
  OUTPUT_PIN,
  BIDIRECT_PIN,
  FREERUN_CLOCK,
  GATED_CLOCK,
  INHIBIT_CLOCK,
  PD_NC = TR_NO_INT
};

enum  ev_RTLS_pin_mode {
  NO_TERMINATION,               /* No termination, Turn load on when driver is off */
  PULL_UP_PIN,
  PULL_DOWN_PIN,
  LOAD_ON_PIN,
  LOAD_OFF_PIN,
  DRIVE_LOW_PIN,
  DRIVE_HIGH_PIN,
  VTERM_PIN,
  PULL_UP_NO_LOAD,
  PULL_DOWN_NO_LOAD,
  DRIVE_LOW_NO_LOAD,
  DRIVE_HIGH_NO_LOAD,
  DRIVE_ON_NO_LOAD,
  ZRTD_PULL_UP_PIN,
  ZRTD_PULL_DOWN_PIN,
  LOAD_VTT,
  LOAD_HVTT,
  TERMINATION_NONE,             /* surviving digital pin type termination attribute in Unison; meaning No termination (or load) */
  ACTIVE_LOAD,                  /* surviving digital pin type termination attribute in Unison; uses the active load circuit, often refered to as PGL */
  PM_NC = TR_NO_INT
};

enum  ev_RTLS_func_results {
  FR_DONT_CARE,
  PASS_ACTIVE_WINDOW_LOW,
  PASS_ACTIVE_WINDOW_HI,
  PASS_EDGE_LOW_FLOAT,
  PASS_EDGE_HI_FLOAT,
  PASS_EDGE_LOW,
  PASS_EDGE_HI,
  PASS_EDGE_FLOAT,
  PASS_FLOAT_WINDOW,
  PASS_VALID_LEVEL,
  PASS_EDGE_VALID,
  FAIL_ACTIVE_WINDOW_LOW,
  FAIL_ACTIVE_WINDOW_HI,
  FAIL_EDGE_LOW,
  FAIL_EDGE_LOW_FLOAT,
  FAIL_EDGE_HI,
  FAIL_EDGE_HI_FLOAT,
  FAIL_EDGE_FLOAT,
  FAIL_FLOAT_WINDOW,
  FAIL_VALID_LEVEL,
  FAIL_EDGE_VALID,
  FR_INVALID_RESULT,
  MULTIPLE_STROBES_FAILED,
  MULTIPLE_STROBES_PASSES,
  PASS_NONDETERMINISTIC,
  FAIL_NONDETERMINISTIC,
  FAIL_LEVEL_HI_THAN_CVL,
  FAIL_LEVEL_LOW_THAN_CVH,
  FAIL_TRISTROBE_LEVEL_HI_THAN_CVH,
  FAIL_TRISTROBE_LEVEL_LOW_THAN_CVL
};

enum  ev_RTLS_patt_control {			/* test pattern datalog modes */
  EV_PATT_NORM,			/* normal get in and out */
  EV_PATT_FAILS,		/* collect x fails */
  EV_PATT_PINS,			/* collect failing pins only */
  EV_PATT_WF,			/* collect failing waveform */
  EV_NO_DLOG,			/* suppress datalog collection */
  EV_PATT_ALL,			/* collect waveform for all pins of failing vector */
  PC_NC = TR_NO_INT
};

enum EVP_TS_ExecMode {
    EVP_TS_ExecPreload,                         /* Used to generate stored states */
    EVP_TS_ExecLastPF,                          /* Repeat the last execution */
    EVP_TS_ExecLastFull,                        /* Repeat the last execution and process datalog info */
    EVP_TS_ExecPF,                              /* Do execution and return Pass / Fail status */
    EVP_TS_ExecFull,                            /* Do execution and process datalog info */
    EVP_TS_ExecOnly,                            /* Only do execution - no results */
    EVP_TS_ExecOnlyOF,                          /* Only do execution - overide fails */
    EVP_TS_DatalogOnly,                         /* Only do datalog - no execution */
    EVP_TS_ExecNoPolling,                       /* Start a pattern and return control right away */
    EVP_TS_ExecFinish,                          /* Finish a previously started pattern execution */
    EVP_TS_ContinuousPF,                        /* Test pattern continue in Pass / Fail mode */
    EVP_TS_ContinuousFull,                      /* Test pattern continue in datalog mode */
    EVP_TS_ExecFullCONT,                        /* Do MSDI execution, continue at fail, and process datalog */
    EVP_TS_ExecFullSOF                          /* Do MSDI execution, stop at fail, and process datalog */
};

enum  ev_PT_patt_types {
  EVr_CPM,					/* CPM memory */
  EVr_DPM,					/* DPM memory */
  EVr_APG,					/* APG memory */
  EVr_WCM,					/* WCM memory or EMM (DS) */
  EVr_TSSM,					/* TSSM memory or WTM (DS) */
  EVr_MAX_PTYPE,
  EVr_EFMCPM = EVr_MAX_PTYPE + EVr_CPM,		/* CPM in EFM mode .. so we can mod to the correct type */
  EVr_EFM = EVr_MAX_PTYPE + EVr_DPM,		/* DPM in EFM mode .. so we can mod to the correct type */
  EVr_CPM_INST,
  EVr_CPM_DATA,
  EVr_CPM_WID,
  EVr_CPM_ACTION,
  EVr_DPM_INST,
  EVr_DPM_WID,
  EVr_FWCM,
  EVr_RWCM,
  EVr_PSEL,
  EVr_FTSSM,
  EVr_RTSSM,
  EVr_PTSSM,
  EVr_ATTR,
  EVr_PER_MAP,
  EVr_WTM,				/* D100 - WTM memory */
  EVr_EMM,				/* D100 - EMM memory */
  EVr_PWTM,				/* DS - Period WTM memory */
  EVr_DPACM,		    		/* DS - Data Pattern Control Memory */
  EVr_CPM_LOG,
  EVr_DPM_LOG,
  EVr_WCS_LOG,
  EVr_PLOG,				/* Pattern Log */
  EVr_CPM_1,				/* Bit 1 of CPM for D50 */
  EVr_CPM_2,				/* Bit 2 of CPM for D50 */
  EVr_DPM_1,				/* Bit 1 of DPM for D50 */
  EVr_DPM_2,				/* Bit 2 of DPM for D50 */
  EVr_FLOG,				/* Fail Log */
  EVr_FAIL_COUNT,   			/* Fail count Log */
  EVr_WCS_LOG_EFM2,     		/* EFM Phase B WCS log */
  EVr_PLOG_EFM2,              		/* EFM Phase B Pattern Log */
  EVr_APG_CPM,                        	/* APCM memory */
  EVr_APG_INST,                       	/* APG Microinstrucation memory */
  EVr_APG_ALOG,                       	/* APG Address log memory */
  EVr_APG_DLOG,                       	/* APG Data log memory */
  EVr_APG_TOP_SCRM,           		/* APG Topological Scrambler memory */
  EVr_APG_SHADOW_MEM,  			/* APG Shadow memory */
  EVr_WFSRC_SEL,			/* DNT waveform source select */
  EVr_CPM_SYNC,                       	/* CPM Scope Sync memory */
  EVr_DPM_SYNC,                       	/* DPM Scope Sync memory */
  EVr_CPM_SSYNC,                       	/* CPM Scope Sync memory for diag.*/
  EVr_DPM_SSYNC,                       	/* DPM Scope Sync memory for diag.*/
  EVr_APG_PERIOD,                      	/* Period LTSA APG memory */
  EVr_APG_SYNC,                       	/* Scope Sync APG memory */
  EVr_CPM_APW,                       	/* CPM All-Pin-Write */
  EVr_DPM_APW,                       	/* DPM All-Pin-Write */
  EVr_KAP,				/* KAP memory */
  EVr_SEQ_TABLE,			/* SequenceTable memory */
  EVr_AUTO_GEN,				/* Autogen memory */
  EVr_CPM_VXTRIG,                       /* CPM VxTrigger */
  EVr_DPM_VXTRIG,                       /* DPM VxTrigger */  
  EVr_DIAG_REGSEND                      /* Diag regsend memory */  
};

enum evE_execution_type {
    EVE_INVALID = 999,			/* invalid or un-used pattern execution */
    EVE_DPM_RESTART = 0,		/* DPM with restart CPM vector */
    EVE_CPM_USER,			/* user specified CPM pattern */
    EVE_DPM_ONLY,			/* DPM with auto-gened CPM repeats per pattern */
    EVE_CPM_AUTO,			/* CPM generated by enVision */
    EVE_DPM_SEAMLESS,			/* Seamless DPM usage, DNT or greater */
    EVE_SCAN_AUTOGEN,
    EVE_MULTI_TEST_PATS,		/* Multiple executions of test pattern driver */
    EVE_SCAN_AUTO,                      /* CPM generated by enVision for scan patterns */
    EVE_GEN_USER,                       /* Execution of generic patterns, 3rd party */
    EVE_GEN_AUTO                        /* Generic patterns with auto generated sequencing */
};

enum EV_TM_TYPE {
	EVP_NONE = 999,
	EVP_DPM = 0,
	EVP_CPM,
	EVP_APG,
        EVP_SUPER,
        EVP_WAVEFORM,
        EVP_TIMING,
        EVP_BASEFILE,
	EVP_DPM_EFM,
	EVP_CPM_EFM,
	EVP_CPM_AUTO
};


#include "FX1_stage_dependencies.h"


struct ev_ThreadConfig {
    unsigned32 Pid      : 24;
    int32 Stat          : 6;
    boolean SBlock	: 1;
    boolean EBlock	: 1;
};

enum ev_wfr_TestState { EV_WaferNotest, EV_WaferPass, EV_WaferFail };
enum ev_wfr_DisplayMode { EVW_HWBin, EVW_SWBin, EVW_SerialNum, EVW_SiteNum };

