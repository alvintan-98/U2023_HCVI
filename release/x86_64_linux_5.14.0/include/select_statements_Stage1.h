/*******************************************************************************************************


	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	select_statements.h 

	Maintenance Information:
		The entire enVision software system must be recompiled
		whenever their are changes (additions or deletions
		especially)are made to this file or any of the include files
                that are used by this file. This file is included in 
                include/statement_id.h and tpa_lib/common/enum_names.c 
                ( at the time of this writing)

	Created: Todd Kemmerling, March 2, 1992
    
	History:
          2-2-92   TRK  Creation. This file and the sub-files are used to generate
                        the information contained in statement_id.h and the SELECT
                        section of enum_names.c. The reason for breaking this out
                        in this fashion is two fold. First a change of some sort
                        was required for the port to Delta-Series, the second is
                        to eliminate some maintainence. In the past to add a SELECT
                        to enum_names.c you had two edit statement_id.h also, now
                        you only edit this file or one of the sub-files and the
                        changes are reflected in both enum_names.c and statement_id.h
         3-16-93   vas  Modified for Delta Series, moved entries from MM_select.h to here.
         5-13-93   GLT  Modified to add to the enum list entrys for Pattern object TR_DEBUGS
         17-8-95   JWY  add Calibration object
	 27-1-97   RT   add AutoProfiler in primitives
         12-03-97  RST  add DynamicLink_Method in 4gl
         09-15-99  JHJ  LTXun04604: Added Enhanced Test Tool.
         03-11-02  JT   add Internal Cadence Stack object
         08/31/06  JT   Rename Decision Table to Limit Table

********************************************************************************************************/

#ifndef SELECT
#define SELECT(a,b,c,d,e,f)
#endif

	/* 								Callback		TPA-RPC */
	/* Name				Enumeration			for rtls_log		handler */

    /* miscellaneous high-level functions         */
    /* ------------------------------------------ */
SELECT( "rtls_identify",		RTLS_IDENTIFY, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "sur_main",			SUR_MAIN, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "rtm",				RTM,	 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "cm",				CM,	 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "ev_control",			EV_CONTROL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "ev_central",			EV_CENTRAL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "tr_dbg_proc",			TR_DBG_PROC, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "tr_malloc",			TR_MALLOC,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "get_shmem_ptr",		GET_SHMEM_PTR,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "pcbb",				PCBB,			FALSE,	NULL,			NULL,	NULL	)

    /* primitives                                 */
    /* ------------------------------------------ */
SELECT( "shmptr",			SHMPTR,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "expr",				EXPR,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "expr_b",			EXPR_B,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "expr_table",			EXPR_TABLE,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "aoa",				AOA,		        FALSE,	NULL,			NULL,	NULL	)
SELECT( "test_id",			TEST_ID,	        FALSE,	NULL,			NULL,	NULL	)
SELECT( "base_shared_object",		BASE_SHARED_OBJECT,     FALSE,	NULL,			NULL,	NULL	)
SELECT( "base_typed_object",		BASE_TYPED_OBJECT,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "base_status_obj",		BASE_STATUS_OBJ,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "base_symbol",			BASE_SYMBOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "get_file_list",		GET_FILE_LIST,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "time_stamp",			TIME_STAMP,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "profiler",  		        PROFILER,  		FALSE,	NULL,			NULL,	NULL	)
SELECT( "array_id",			ARRAY_ID,		FALSE,	NULL,			NULL,	NULL	)

    /* Diag Objects                               */
    /* ------------------------------------------ */

SELECT( "DiagTestOpt",			DIAG_TEST_OPT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "DiagOpVar",			DIAG_OP_VAR,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "DiagSpec",			DIAG_SPEC,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "DiagTable",			DIAG_TABLE,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "DiagText",			DIAG_TEXT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "DiagDatalog",			DIAG_DATALOG,		FALSE,	NULL,			NULL,	NULL	)

    /* 4GL modules                                */
    /* ------------------------------------------ */

SELECT( "symbol_table",			SYMBOL_TABLE,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "testprog_cache",		TESTPROG_CACHE,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "spec_support",			SPEC_SUPPORT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "device_support",		DEVICE_SUPPORT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "levels_support",		LEVELS_SUPPORT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "flow_support",			FLOW_SUPPORT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "new_flow",			    NEW_FLOW,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "sub_flow",			    SUB_FLOW,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "shared_sub_flow",	    SHARED_SUB_FLOW,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "flow_node",            FLOW_NODE,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "shared_flow_node",     SHARED_FLOW_NODE,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "bin",			        BIN,				FALSE,	NULL,			NULL,	NULL	)
SELECT( "timing_support",		TIMING_SUPPORT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "test_support",			TEST_SUPPORT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "micro_flow",			MICRO_FLOW,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "testprog_support",		TESTPROG_SUPPORT,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "window_notify",		WINDOW_NOTIFY,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "trigger",			TRIGGER,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "calibration",			CALIBRATION,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "oint",				OINT,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "lookup",			LOOKUP,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "ghost",			GHOST,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "icon",				ICON,			FALSE,	NULL, 			NULL,	NULL	)
SELECT( "com",				COM,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "log",				LOG,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "ui_support",			UI_SUPPORT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "pseq_support",			PSEQ_SUPPORT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "super_pat",			SUPER_PAT,		FALSE,	NULL,			NULL,	NULL	)
#ifndef WIN32 //added for porting to ASLX
SELECT( "pattern",			PATTERN,		FALSE,	NULL,			NULL,	NULL	)
#endif // WIN32 //added for porting to ASLX
SELECT( "patfileio",			PATFILEIO,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "pat_label",			PAT_LABEL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "pat_sim",			PAT_SIM,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "ps_client",			PS_CLIENT,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "objload",			EV_OBJLOAD,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "applib_build",			EV_APPLIBBLD,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "pattern_build",		PATTERNBLD,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "hardware_support",		HARDWARE_SUPPORT,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "flex_file",			FLEX_FILE, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "ti_pattern",			TI_PATTERN,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "pattern_lv",			PATTERN_LV,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "pattern_ws",			PATTERN_WS,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "pattern_map",			PATTERN_MAP,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "wftable",			WFTABLE,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "wftable1",			WFTABLE1,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "wftable2",			WFTABLE2,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "wfcell",			WFCELL,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "wfcell1",			WFCELL1,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "wfcell2",			WFCELL2,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "wfcompiler",			WFCOMPILER,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "wfcompiler1",			WFCOMPILER1,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "wfcompiler2",			WFCOMPILER2,		FALSE,	NULL,			NULL,	NULL	)
SELECT(	"tr_pin_grp_debug",		TR_PIN_GRP_DEBUG,	FALSE,	NULL,			NULL,	NULL	)


SELECT( "plot",				PLOT,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "axis",				AXIS,			FALSE,	NULL,			NULL,	NULL	)
SELECT( "search_support",		SEARCH_SUPPORT, 	FALSE,	NULL,			NULL,	NULL	)
SELECT( "state_machine",		STATE_MACHINE, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "mid_base",			MID_BASE, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "mid_basetm",			MID_BASETM, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "mid_tm",			MID_TM, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "mid_dl",			MID_DL, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "mid_uf",			MID_UF, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "mid_mf",			MID_MF, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "mid_ei",			MID_EI, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "if_daemon",			IF_DAEMON, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "TRASSERT",			TRASSERT, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "DynamicLink_Method",  		DYNAMIC_LINK_MID,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "cadence",			CADENCE,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "LimitTable",           LIMIT_TABLE,          FALSE, NULL, NULL, NULL )
SELECT( "GDT",                     GDT,                     FALSE, NULL, NULL, NULL )
SELECT( "PatSetup",                     PAT_SETUP,              FALSE,  NULL,                   NULL,   NULL    )
SELECT( "PatSeq",                       PAT_SEQ,                FALSE,  NULL,                   NULL,   NULL    )
SELECT( "TimeSet",                      TIME_SET,               FALSE,  NULL,                   NULL,   NULL    )
SELECT( "TimingResolver",               TIMING_RESOLVER,        FALSE,  NULL,                   NULL,   NULL    )
SELECT( "SyncReference",                SYNC_REFERENCE,         FALSE,  NULL,                   NULL,   NULL    )
SELECT( "DataSequencer",                DATA_SEQUENCER,         FALSE,  NULL,                   NULL,   NULL    )
SELECT( "ExternalRef",         		EXTERNAL_REF,     	FALSE,	NULL,			NULL,	NULL	)
SELECT( "cad_stack",       		CAD_STACK,      	FALSE,	NULL,			NULL,	NULL	)

    /* 4GL Tools                                  */
    /* ------------------------------------------ */

SELECT( "spec_tool",        		SPEC_TOOL,          	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "device_tool",      		DEVICE_TOOL,        	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "levels_tools",     		LEVELS_TOOL,        	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "flow_tool",        		FLOW_TOOL,          	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "lwf_tool",         		LWF_TOOL,           	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "lam_tool",         		LAM_TOOL,           	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "test_tool",        		TEST_TOOL,          	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "error_processor",  		ERROR_PROCESSOR,    	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "test_method",       		TEST_METHOD,        	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "operator_tool",    		OPERATOR_TOOL,      	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "shmoo_tool",       		SHMOO_TOOL,         	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "pattern_tool",     		PATTERN_TOOL,       	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "config_tool",      		CONFIG_TOOL,        	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "tool_class",       		TOOL_CLASS,         	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "photo_edit",       		PHOTO_EDIT,         	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "pseq_tool",       		PSEQ_TOOL,         	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "log_tool",       		LOG_TOOL,         	FALSE,	NULL,           	NULL    ,NULL	)
SELECT( "trigger_tool",			TRIGGER_TOOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "plot_tool",			PLOT_TOOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "plot_data_tool",		PLOT_DATA_TOOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "plot_view_tool",		PLOT_VIEW_TOOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "hardware_tool",		HARDWARE_TOOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "axis_tool",			AXIS_TOOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "expression_tool",		EXPR_TOOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "microflow_tool",		MICROFLOW_TOOL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "bin_tool",			BIN_TOOL,		FALSE,	NULL,			NULL,	NULL	)        
SELECT( "etest_tool",        		ETEST_TOOL,          	FALSE,	NULL,           	NULL,	NULL	)


/* ***************************************************************************** */
/* Stored State Stuff */
SELECT( "ev_stored_state",		EV_STORED_STATE,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "ev_stored_block",		EV_STORED_BLOCK,	FALSE,	NULL,			NULL,	NULL	)

    /* run-time language support (rtls,NULL	)           */
    /* ------------------------------------------ */

SELECT( "load_config",			LOAD_CONFIG,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "initialize_tester",		INITIALIZE_TESTER,	FALSE,	NULL,			NULL,	NULL	)
SELECT( "system_config",		SYSTEM_CONFIG,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "quick_diag",			QUICK_DIAG,		FALSE,	NULL,			NULL,	NULL	)

    /* Calibration and Diagnostics                */
    /* ------------------------------------------ */

SELECT( "timing_cal",			TIMING_CAL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "std_cal",			STD_CAL,		FALSE,	NULL,			NULL,	NULL	)
SELECT( "ev_cal_debug",			EV_CAL_DEBUG,		FALSE,	NULL,			NULL,	NULL	)





SELECT( "ev_new_rtls",			EV_NEW_RTLS,		FALSE,	NULL,			NULL,	NULL	)


/* SPARE ids for general use                                     */
SELECT( "EV_SID_SPARE1",		EV_SID_SPARE1, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "EV_SID_SPARE2",		EV_SID_SPARE2, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "dpro_support",			DPRO_SUPPORT, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "dpro_runtime",			DPRO_RUNTIME, 		FALSE,	NULL,			NULL,	NULL	)


SELECT( "envif",			ENVIF, 			FALSE,	NULL,			NULL,	NULL	)

SELECT( "tc_drivers",			TC_DRIVERS, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "EV_SID_SPARE7",		EV_SID_SPARE7, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "EV_SID_SPARE8",		EV_SID_SPARE8, 		FALSE,	NULL,			NULL,	NULL	)
SELECT( "EV_SID_SPARE9",		EV_SID_SPARE9, 		FALSE,	NULL,			NULL,	NULL	)

