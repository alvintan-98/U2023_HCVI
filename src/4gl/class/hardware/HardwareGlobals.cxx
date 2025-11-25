/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: HardwareGlobals.cxx

    Created:  Mark Deome,  Date 9/13/90

    Purpose: Global data structures for HardwareTool.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	10/30/92  vas  Added EFM pin mode RTLSs
	  6/1/93  vas  Modified for Delta Series
	  6/2/93  vas  Reversed 'tcl' and 'tch' for "levels" RTLSs
	  7/7/93  vas  Added PPMU RTLSs
	 9/29/94  vas  Revised PMU/PPMU RTLSs parameters
	10/12/94  vas  Revised "test_current_ps" parameters
	10/14/94  vas  Revised "test/measure_voltage_adc" parameters
	 7/24/97  vas  Deleted obsolete RTLSs (SPR LTXtr12059)
	 4/01/99  vas  Added pattern verify global flag (LTXun03158)
	 5/25/00  vas  Added Scope Sync Markers (LTXun10606)
	 6/04/01  eyy  Added TRIGNT Log to the HWTool display (LTXun16803)

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#if !defined(PHASE_EV_LIB)
#endif
#include "rtus_stubs.h"
#include "HWT_Primitives.hxx"

#if defined(PHASE_EXEC_LIB)
#define EVh_SELECT_USAGE(xa,xb,xc,xd) { xa, xb, xc, xd }
#else
#define EVh_SELECT_USAGE(xa,xb,xc,xd) { xa, xb, xc, NULL }
#endif

struct evH_debug_comm_t evH_user_comms[] = {
  EVh_SELECT_USAGE( EVh_MAN,		"man"		, 3,	evH_help ),
  EVh_SELECT_USAGE( EVh_CONTINUE,	"continue"	, 2,	evH_continue ),
  EVh_SELECT_USAGE( EVh_RECORD,		"record"	, 3,	evH_capture ),
  EVh_SELECT_USAGE( EVh_CLOSE,		"close"		, 2,	evH_close ),
  EVh_SELECT_USAGE( EVh_PLAYBACK,	"playback"	, 2,	evH_playback ),
  EVh_SELECT_USAGE( EVh_TOGGLE,		"toggle"	, 2,	evH_toggle ),
  EVh_SELECT_USAGE( EVh_TRIGGER,	"trigger"	, 5,	evH_trigger ),
  EVh_SELECT_USAGE( EVh_PATTERN,	"pattern"	, 4,	evH_vectors ),
  EVh_SELECT_USAGE( EVh_MARKERS,	"markers"	, 3,	evH_markers ),
  EVh_SELECT_USAGE( EVh_PAT_LOG,	"pat_log"	, 5,	evH_pattern_log ),
  EVh_SELECT_USAGE( EVh_RESP_LOG,	"response_log"	, 3,	evH_response_log ),
  EVh_SELECT_USAGE( EVh_ACTION_LOG,	"action_log"	, 5,	evH_action_log ),
  EVh_SELECT_USAGE( EVh_READ,		"read"		, 1,	evH_reg_read ),
  EVh_SELECT_USAGE( EVh_WRITE,		"write"		, 1,	evH_reg_write ),
  EVh_SELECT_USAGE( EVh_QUIT,		"quit"		, 1,	evH_return ),
  EVh_SELECT_USAGE( EVh_BREAKPOINT,	"breakpoint"	, 3,	evH_breakpoint ),
  EVh_SELECT_USAGE( EVh_LOOP_PAT,	"loop_pat"	, 2,	evH_loop_pat ),
  EVh_SELECT_USAGE( EVh_STOP_PAT,	"stop_pat"	, 2,	evH_stop_pat ),
  EVh_SELECT_USAGE( EVh_PIN_SETUP,	"pin_setup"	, 2,	evH_pin_setup ),
  EVh_SELECT_USAGE( EVh_MEAS_VAL,	"measured_values"	, 3,	evH_measured_values ),
  EVh_SELECT_USAGE( EVh_SEQ,            "seq"           , 3,    evH_seq ),
  EVh_SELECT_USAGE( EVh_CPM,            "cpm"           , 3,    evH_cpm ),
  EVh_SELECT_USAGE( EVh_DPM,            "dpm"           , 3,    evH_dpm ),
  EVh_SELECT_USAGE( EVh_PATTERN_SELECT, "pat_select"    , 5,   evH_pattern_select),
  EVh_SELECT_USAGE( EVh_APG, 		"apg"           , 3,   evH_apg),
  EVh_SELECT_USAGE( EVh_SS_MARKERS,	"ss_markers"	, 3,	evH_ss_markers ),
  EVh_SELECT_USAGE( EVh_WHICH_TSINT,  	"tsint?"	, 6,	evH_which_tsint ),
  EVh_SELECT_USAGE( EVh_TSINT,  	"tsint"	        , 5,	evH_tsint ),
  EVh_SELECT_USAGE( EVh_WHICH_DOMAIN,  	"domain?"	, 7,	evH_which_domain ),
  EVh_SELECT_USAGE( EVh_DOMAIN,  	"domain"	, 6,	evH_domain ),
  EVh_SELECT_USAGE( EVh_MODE, 		"mode"		, 4, 	evH_mode ),
  EVh_SELECT_USAGE( EVh_WHICH_MODE,    	"mode?"		, 5, 	evH_which_mode ),
  // 32_to_64_porting
  EVh_SELECT_USAGE( EVh_HSIO_SDRAM_MEM,  "hsio_sdram"		, (int)strlen("hsio_sdram"), 	evH_hsio_sdram ),
  EVh_SELECT_USAGE( EVh_HSIO_BRAM_MEM,   "hsio_bram"		, (int)strlen("hsio_bram"), 	evH_hsio_bram ),
  EVh_SELECT_USAGE( EVh_HSIO_TX_SEQ_MEM,   "hsio_tx_sequencer", (int)strlen("hsio_tx_sequencer"),    evH_hsio_tx_sequencer ),
  EVh_SELECT_USAGE( EVh_HSIO_RX_SEQ_MEM,   "hsio_rx_sequencer", (int)strlen("hsio_rx_sequencer"),    evH_hsio_rx_sequencer ),
  EVh_SELECT_USAGE( EVh_HSIO_SEQUENCER,   "hsio_sequencer", (int)strlen("hsio_sequencer"),    evH_hsio_sequencer ),
};

#if defined(PHASE_EXEC_LIB)

FILE *evH_file;

struct evH_debug_tokens evH_db_com;
struct evH_globals_t evH_globs;

int evH_user_comm_size = (sizeof(evH_user_comms) / sizeof(struct evH_debug_comm_t));

union evH_data_temp_t evH_d[EVh_MAX_PARAMS];

struct evH_enum_funct_struct evH_enum_lookup[] = {
  { evR_get_state, 		EVp_UNIT_C },
  { evR_get_resource,		EVp_RESOURCE_CNTL },
  { evR_get_patt_control,	EVp_PATT_C },
  { evR_get_relay_cntl,		EVp_RELAY_CNTL },
  { evR_get_pin_state,		EVp_PIN_STATE },
  { evR_get_pin_type,		EVp_PIN_TYPE },
  { evR_get_pin_dir,		EVp_PIN_DIR },
  { evR_get_pin_mode,		EVp_PIN_MODE },
  { evR_get_pt_flags,		EVp_PT_FLAGS },
  { evR_get_driver_mode,	EVp_DRIVER_MODE },
  { evR_get_strobe_mode,	EVp_STROBE_MODE },
  { evR_get_drive_format_efm,	EVp_DRIVE_FORMAT_EFM },

  { NULL,			EVp_PARAM_END }
};

struct evH_rtls_template_struct evH_rtls_stub[] = {

 { WRITE_FLOAT			, "write_float",
	"  write_float(register, pin_number, value)", "               ",
	{ EVH_NONE, EVH_STATEM, EVH_REG,   EVH_INT,   EVH_FLOAT },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL } },

 { READ_FLOAT			, "read_float",
	"  read_float(register, pin_number)", "               ",
	{ EVH_FLOAT, EVH_STATEM, EVH_REG,   EVH_PIN },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL } },

 { WRITE_INT			, "write_int",
	"  write_int(register, pin_number, value)", "               ",
	{ EVH_NONE, EVH_STATEM, EVH_REG,   EVH_PIN,   EVH_INT },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL } },

 { READ_INT			, "read_int",
	"  read_int(register, pin_number)", "               ",
	{ EVH_INT, EVH_STATEM, EVH_REG,   EVH_PIN },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL } },

  { SYSTEM_RESET		, "system_reset",
	"  system_reset(control_bits)", "               ",
	{ EVH_NONE, EVH_STATEM, EVH_ENUM },
	{ NULL, NULL, evR_get_resource, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL } },

   { FOCUS_CAL		, "DumpTimingCal",
	" DumpTimingCal(pin_def, bft_number, tss_from, tss_to)", "              ",
	{ EVH_NONE, EVH_STATEM, EVH_PIN, EVH_INT, EVH_INT, EVH_INT},
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL } },
   { LAST_ID			, NULL, NULL, NULL,
	{ EVH_NONE },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL } }

};

#endif				/* if PHASE_EXEC_LIB */

