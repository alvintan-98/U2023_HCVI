/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Shah Alam
 * evx_typedefs.hxx
 *
 *
 *  Created by moving most of the typedefs from tr_typedefs.h so
 *  that both envision and cadence can benefit from common
 *  typedefs.
 *
 *  01-01-09  vas  Increased the pin group start value from 8192 to 12288
 *  02-01-2010 Lew Resolved signed/unsigned conflict for Linux/Windows,
 *                 by overiding default and forcing "int8" to be signed.
 *                 One compiler makes "char" signed, the other unsigned.
 *
 *******************************************************************************
 */
#ifndef EVX_TYPEDEFS_HXX
#define EVX_TYPEDEFS_HXX

#include <inttypes.h>
#include "limits.h"

/* Use the following derived types instead of the simple type
   where size is important. This is for portability reasons;
   when the software is ported, these typedefs may have to
   change, but software using them will not.  */

typedef int int32;
typedef short int16;
typedef signed   char int8;
typedef unsigned int unsigned32;
typedef unsigned short unsigned16;
typedef unsigned char unsigned8;
typedef float tr_float_t;
typedef double tr_float_int32;	  /* float capable of passing an int32 */
typedef float float32;
typedef double float64;


#ifndef INT_64_IS_DEFINED_ALREADY
#define INT_64_IS_DEFINED_ALREADY
/*
 * Both Diamond S/W and Envision have their own definitions for int64, the compilation 
 * error will be called out when both of them are included.
 */
typedef int64_t int64;
typedef uint64_t unsigned64;
#endif



/* PARAMETER DEFAULT VALUES FROM PRE-PROCESSOR */
/* ------------------------------------------- */
/* note: take caution in changing the float values below.  The values
used are in base 2 so the the differences between the numbers is in
the exponent range and not the mantissa range of the IEEE floating
point standards. This is required so these numbers are the same on
a float (32 bit FPN) and a double (64 bit FPN).

Diana, 7/18/02, LTXun21974 - Increased the values of EV_MIN/MAX_CONSTRAINT
so that engineering units in the Exa range (10 to the 18th) work. Originally
was going to increase all the constants below for better consistency. But we
decided it was too risky to change the value of TR_NO_FLOAT. Note that if
TR_NO_FLOAT ever needs to be changed, the new value needs to be selected such
that if it is in a union with a shmptr, the shmptr will have an offset of zero.
The first power of 2 after 10 to the 19th that satisfies this is 2 to the 81st.
The new values of min/max constraint were chosen as if TR_NO_FLOAT is
2 to the 81st, and each constant below is the next consequtive power of 2.

*/

#define  AUTO_RANGE_OPTION 987500000.00000
#define  TR_AUTO_RANGE	    4.294967296e9	/* Used to request RTTS auto-range selection 	- 2 to the 32th power */
#define  TR_NO_FLOAT        8.589934592e9	/* Used to specify a floating point NOP 	- 2 to the 33th power */
#define  BAD_FLOAT_NUMBER   1.7179869184e10	/* Used to identify an error in floating point	- 2 to the 34th power */
#define  TR_MULTI_FLOAT  3.4359738368e10	/* Used to specify a conflict or ambiguity	- 2 to the 35th power */
#define  TR_MIN_PARAM_LIMIT -6.8719476736e10 	/* Used to specify a NULL minimum constraint	- -2 to the 36th power */
#define  TR_MAX_PARAM_LIMIT 6.8719476736e10 	/* Used to specify a NULL maximum constraint	- 2 to the 36th power */
#define  EV_MIN_CONSTRAINT  -3.8685626227668133590597632e+25	/* Used to specify a NULL minimum constraint	- -2 to the 85th power */
#define  EV_MAX_CONSTRAINT  3.8685626227668133590597632e+25	/* Used to specify a NULL maximum constraint	- 2 to the 85th power */

#define  EV_SVM_IDENTIFIER 2.3283064365386962890625000e-10	/* 2 to the -32 power */
#define  EV_DVM_IDENTIFIER 1.1641532182693481445312500e-10	/* 2 to the -33 power */
#define  EV_DVM2_IDENTIFIER 5.8207660913467407226562500e-11	/* 2 to the -34 power */
#define  EV_DVM3_IDENTIFIER 2.9103830456733703613281250e-11	/* 2 to the -35 power */
#define  EV_DVM4_IDENTIFIER 1.4551915228366851806640625e-11	/* 2 to the -36 power */

#define  EXPR_SVM_STRING  "SVM"
#define  EXPR_DVM_STRING  "DVM"
#define  EXPR_DVM2_STRING "DVM2"
#define  EXPR_DVM3_STRING "DVM3"
#define  EXPR_DVM4_STRING "DVM4"

#define  TR_NO_INT          (INT_MAX - 17)	/* Used to specify an integer or enum NOP */
#define  TR_NO_SHORT        (SHRT_MAX - 16)	/* Used to specify a short NOP */
#define  TR_NO_LONG         (LONG_MAX - 15)	/* Used to specify a long NOP (can differ from int on other platforms) */
#define  TR_MULTI_INT       (INT_MAX - 14)	/* Used to specify a conflict or ambiguity */
#define  TR_NULL_PIN 99999			/* Used to specify a NULL pin number */
#define  TR_NULL_GROUP 99998			/* Used to specify a NULL pin group number */

/* SERDES Support */
#define EXPR_K285_ID_STRING 	"K28_5"		/* Identifier for a specific value representing K28.5 */
#define EXPR_K285_STRING	"1010000011"	/* K28.5 actual value (jhgfiedcba), LSB on right, MSB on left */
#define EV_HSIO_K28_5_VALUE_P   0x283
#define EV_HSIO_K28_5_VALUE_N   0x17C
#define EV_HSIO_K28_1_VALUE_P   0x183
#define EV_HSIO_K28_1_VALUE_N   0x27C
#define EV_HSIO_K28_7_VALUE_P   0x383
#define EV_HSIO_K28_7_VALUE_N   0x07C

#define  EV_ONE_DPS_ICC_MAX 999.9e-3        /* Used to specify hardware constraint for a single DPS board */
#define  EV_COMP_DPS_CUTOFF 960e-3		/* Used to calculate DPS parameter check values */
#define  EV_DPS_MAX_ICC_MAX (EV_COMP_DPS_CUTOFF * 12)  /* Used to specify hardware constraint for all DPS board (12 DPSs x 1.0A = 12.0A) */
#define  EV_DPS_ICLAMP_MULTIPLIER (1/EV_COMP_DPS_CUTOFF) /* Used to determine number of DPSs in a composite based on user data */

#define EV_GROUP_INVALID 65535	/* Alternative NULL pin group number, matches -1 but cast through a short */
#define EV_GROUP_START 32768    /* pin_groups start */
#define EV_GROUP_END (EV_GROUP_INVALID - 1)      /* maximum number, it is just a random high */
#define EV_GROUP_OFFSET 0       /* there is no offset now */

#define ev_InvalidLtsid -1                      /* moved from ZipperTable.hxx 3-9-92 .MED. */

/*
 * String representation of non-valued output
 */
#define EXPR_BAD_VALUE_STRING "???"
        /* Returned from char*GetValue() to indicate an illegal value */
        /* also used by feng */

#define EXPR_NO_VALUE_STRING "??"
        /* Returned from char*GetValue() to indicate an no value (unspecified) */
        /* also used by feng */


//#ifdef __i386__
// NOTE: On Linux gcc doubles are not aligned on 8-bytes, they're on 4-bytes
typedef int32 tr_alignment_t;
//#else
//typedef double tr_alignment_t;
//#endif
#define ALIGNMENT_BOUNDARY sizeof(tr_alignment_t)       /* Minimum byte alignment required for the most complex data
				          		   type to be encountered by the CPU. */

typedef tr_float_t tr_voltage_t;
typedef tr_float_t tr_current_t;
typedef tr_float_t tr_time_t;
typedef tr_float_t tr_frequency_t;
typedef tr_float_t tr_capacitance_t;

enum  ev_tpa_num {
  NO_TPA,
  TPA_0 = 0x1,
  TPA_1 = 0x2,
  TPA_2 = 0x4,
  TPA_3 = 0x8,
  TPA_4 = 0x10,
  TPA_5 = 0x20,
  TPA_6 = 0x40,
  TPA_7 = 0x80,
  ALL_TPAS = TPA_0 | TPA_1 | TPA_2 | TPA_3 | TPA_4 | TPA_5 | TPA_6 | TPA_7
};

typedef int32 *tr_int_array;		/* the following are used by the RTTSs and RPC compiler */
typedef tr_float_t *tr_float_array;
typedef int32 tr_send_block_size;
typedef int32 tr_read_block_size;
/* typedef ev_tpa_num tr_tpa_number; */
typedef int32 tr_tpa_number;
#define TPA_RPC(handler_name,send_struct_name,receive_struct_name,ret_val_merge,ret_param_merge,system_identifier)

enum  DTINDEX {
    DT1_SIM,
    DT2_SIM,
    DT3_SIM,
    DT4_SIM,
    CT1_SIM,
    CT2_SIM
};

#define HOSTLEN    64   /* a generic hostname buffer size */

#include <mtplib/ev_type.h>

/*
 *  ev_actions is used exclusiveily for window notify.
 *  when used, it should be "or'd" with one of the above
 *  types. For example:
 *      WN.Notify(EV_LEVELS | EV_RENAME);
 *      WN.Notify(EV_LEVELS | EV_INSERT_COLUMN, 5);
 *  the first indicates a rename of the current levels object,
 *  and the second indicates that a column was inserted at position
 *  5.
 *
 */

#define SHIFT(a) ((a) << 6)
/*  This macro is used to ensure that all the bits
 *  of the ev_actions types are greater than the
 *  bits in ev_type
 *
 */
/*
 * Since the above type of Notify is not implemented, we can just start with
 * EV_END_VALUES as the first value. I keep the first three lines of older way
 * of definitions here as historic display.
 * typedef enum {
 *     EV_BEGIN_ACTIONS = SHIFT(1),
 *     EV_RENAME = SHIFT(2),
 *     EV_DELETE = SHIFT(3),
 *     EV_END_ACTIONS = SHIFT(4)
 * } ev_action;
 *  
 * Because of Ev_exec and ev_central need to process window_notify events for 
 * Foreman process, I combine all message events into one and put them here.
 * Hence ev_action includes window_notify events, Ev_exec commands and 
 * ev_central commands.
 * Ivy Chow 10/18/93  
******************************************************************************
** ATTENTION: Whenever you update ev_action, ev_enum.cxx in primitives need **
** to be updated also. A routine EV_Name_ev_action() translates ev_action   **
** to char strings.                                                         **
******************************************************************************
 */
enum  ev_action {
    EV_BEGIN_ACTIONS = EV_END_VALUES,

    /* window_notify events are ev_type enums and following enums */
    EV_RENAME,
    EV_DELETE,                 /* Shut down tool */
    EV_CHANGE,
    EV_CURSOR_CHANGE,
    EV_QUIT,
    EV_GLOBAL_REFRESH,
    EV_KEY_PRESS,
    EV_QUEUED_EVENTS,
    EV_OBJECT_NEW,    /* When object is constructed */
    EV_OBJECT_DEL,    /* When object is destructed */
    EV_CHANGE_USER_MODE,
    EV_EXPR_ATTR_CHANGE,
    EV_INTERTOOL,        /* added 5-11-92 VG for intertool communication */
    EV_START_OF_WAFER,	       /* EVO_TestProg::StartOfWafer() announces a new wafer. */
    EV_END_OF_WAFER,	       /* EVO_TestProg::EndOfWafer() announces a new wafer. */
    EV_START_OF_LOT,	       /* EVO_TestProg::StartOfLot() announces a new lot. */
    EV_END_OF_LOT,	       /* EVO_TestProg::EndOfLot() announces the completion of the current lot. */
    EV_DISPLAY_SITE_CHANGE,	/* DVO 10/17/94 - indicates that EV_CURTP->DisplayableSite changed. This
					may affect the values of some expressions that should be displayed. */
    EV_LOADED_SITE_CHANGE, /* indicates that EV_CURTP->LoadedSites changed. */
    EV_ENABLED_SITE_CHANGE,
    EV_SELECTED_SITE_CHANGE,
    EV_BREAKPOINT_CHANGE,      /* window_notify event for changes to the breakpoint (EV_TP_NT_TRIG
                                * is used for the global switches to maintain existing behavior) */
    /* license window_notify */
    EV_GET_ENG_LICENSE,
    EV_REL_ENG_LICENSE,
    EV_GET_TM_LICENSE,
    EV_REL_TM_LICENSE,
    EV_CHANGE_LICENSE,
    EV_NOTIFY_LICENSE,

    /* control notify: ev_central sends these events to control processes
     * to show its state. A control process is a process wants to send a 
     * command to Ev_exec to execute a command. The OperatorTool or Foreman
     * are control processes. 
     */
    EV_START,                  /* control notify: ev_central is starting */
    EV_QUITTING,               /* control notify: ev_central is quitting */
    EV_DISCONNECT,             /* control notify: ev_central exits */
    EV_SWITCH_TP,              /* control notify: ev_central is switching */
    EV_END_SWITCH_TP,          /* control notify: switching is finished */
    EV_LOAD_TP,                /* control notify: ev_central is loading a tp */
    EV_END_LOAD_TP,            /* control notify: loading is finished */
    EV_SAVE_TP,                /* control notify: ev_central is saving a tp */
    EV_END_SAVE_TP,            /* control notify: saving is finished */
    EV_START_OF_TEST,          /* ev_exec notify foreman : ev_exec starts a test,
					also sent be Ev_exec at the start of a test program execution - passes
					along X and Y wafer coordinates. */
    EV_END_OF_TEST,            /* ev_exec notify foreman: test is finished, aslo
					sent by Ev_exec at the end of a test program execution - passes along
					the Software bin #. */
    EV_RESET,                  /* control notify: start reset */
    EV_END_RESET,              /* control notify: end of reset */
    EV_DELETING_TP,            /* control notify: start of delete */
    EV_TP_DELETE,              /* control notify: end of deleting a tp */
    EV_RELEASE_RESOURCE,       /* control notify: releasing resources */
    EV_ERROR_REPORT,           /* control notify: error has happened */

    /* ev_central commands: Control process sends a command to ev_central */
    EV_CENTRAL_LOAD,           /* command  to load a tp */
    EV_CENTRAL_SAVE,           /* command  to load a tp */
    EV_CENTRAL_RELEASE,        /* command to release resources */
    EV_CENTRAL_SWITCH,         /* command to switch a tp */
    EV_CENTRAL_DELETE,         /* command to delete a tp */
    EV_CENTRAL_QUIT,           /* command to quit enVision */
    EV_CENTRAL_DOTEST,         /* command to exec a test */
    EV_CENTRAL_DORETEST,       /* command to exec a retest */
    EV_CENTRAL_DORESET,        /* command to reset the Ev_exec */	
    EV_CENTRAL_MID,            /* command to exec a mid method */
    EV_CENTRAL_SPAWN_OT,       /* command to spawn an operator tool */
    EV_CENTRAL_SPAWN_EXEC,     /* command to spawn an Ev_exec */
    EV_CENTRAL_KILL_EXEC,      /* command to kill an Ev_exec */
    EV_CENTRAL_EXEC,           /* command to exec an object */
    EV_CENTRAL_EIMID_CHANGE,   /* external interface mid changed */
    EV_WINDOW_NOTIFY,          /* central receives window_notify */
    EV_TESTPROG_AOA,           /* command to get test prog data, see central_
                                * msg.hxx for the more information */
    EV_NULL_RPC,               /* central receives null data */
    EV_BAD_PROGNO,             /* central receives bad program number */
    EV_BAD_RPC,                /* central receives null test program rpc */ 
    EV_FOREMAN_QUIT,           /* Foreman exiting */

    /* Interrupt Daemon commands */
    EV_INTRD_REGISTER,          /* Ev_exec register with interrupt daemaon */
    EV_INTRD_UNREGISTER,        /* Ev_exec unregister with interrupt daemon */
    EV_INTRD_TABLE,             /* Ev_exec gets interrupt daemon's table */
    EV_INTRD_ADD,               /* Interrupt daemon add a new fd */
    EV_INTRD_REMOVE,            /* Interrupt daemon remove a fd */

    /* Ev_exec commands */
    EXEC_OBJECT,                /* execute object on hardware */
    EXEC_CONTINUE,              /* continue from breakpoint */
    EXEC_RESET,                 /* do a soft reset */
    EXEC_BREAK_DEBUG,           /* cause a breakpoint debug */
    EXEC_PCBB_READ,             /* cause a pcbb read from tester */
    EXEC_PCBB_WRITE,            /* write pcbb info to tester */
    EXEC_PRELOAD,               /* preload pattern, cal, stored-states */
    EXEC_QDIAG,                 /* quick diagnostic execution */
    EXEC_HWDRIVER,              /* pattern edit HW driver execution */
    EXEC_HWTOOL,                /* Hardware Tool entry */
    EXEC_GDTTOOL,               /* GDT execution 107227 */
    EXEC_FLOWNODE,              /* FlowNode run-time executive (until it 
                                 * becomes BaseSymbol) */
    EXEC_HW_RESET,              /* Causes a Hardware Reset to a specific 
                                 * configuration */
    EXEC_DELETE_TPO,            /* Tell the Ghost that Test Program Object 
                                 * is being deleted and Ghost should delete 
                                 * TPA test context and then Go Away */
    EXEC_DELETE_TPA,            /* tell ghost to remove tpa process */
    EXEC_OUTPUT_CHANGE,         /* Output files are changed */
    EXEC_DLMID_CHANGE,          /* Datalog mids are changed */

    EXEC_START_PROGRAM_LOAD,    /* envif notify EvTC program starting load (i.e. a session starts) */
    EXEC_PROGRAM_LOAD,          /* Immediately after a program has been 
                                 * loaded ( after the ObjectManager has 
                                 * completed. */
    EXEC_PROGRAM_UNLOAD,        /* Immediately after a program delete request,
                                 * before any shared memory objects are 
                                 * destructed. */
    EXEC_START_OF_WAFER,        /* Execute start of wafer flow */
    EXEC_END_OF_WAFER,          /* Execute end of wafer flow  */
    EXEC_START_OF_LOT,          /* Execute start of lot flow */
    EXEC_END_OF_LOT,            /* Execute end of lot flow  */
    EXEC_SUMMARY,
    EXEC_SAVE_CALFILE,          /* save the calfiles, requested from operator 
                                 * tool. */
    EXEC_RESTORE_CALFILE,       /* restore the calfiles. */
    EXEC_PARAM_CHECK,           /* Parameter check in test methods */
    EXEC_MF_PARAM_CHECK,        /* Parameter check in microflow methods */
    EXEC_MF_START_AT_INDEX,     /* Execute a MicroFlow starting at a particular row */
    EXEC_MF_SINGLE_ROW,         /* Execute only a single row in MicroFlow */
    EXEC_RECAPTURE_RTLS,        /* Create a MicroFlow from the RTLS routinesin the RtlsLog. */
    EXEC_RECALIBRATION,         /* Executed from operator tool to recalibrate flow nodes. */
                                /* Useful when a load board is changed, but DUT
                                 * load board stays the same. */
    EXEC_USERCAL_LINK,          /* Used in flow walk to set the UserDefault Cal
                                 * and all nodes */
                                /* using ApplyUserDefault will point to new cal table. */
    EXEC_CONFIG_UPDATE,         /* Used by ConfigTool to force an update of the
                                 * hardware configuration
                                 */
    EXEC_PLOT_RESTORE,		/* restore plot parameters to their original value */
    EXEC_DELETE_METHOD_PTR,     /* Delete the method ptr in virtual memory */
    EXEC_FOREMAN,               /* inits foreman functions */
    EXEC_EIMID_CHANGE,          /* External interface mid changed */
    EXEC_EXTINTF_INPUT,         /* process external interface inputs */
    EXEC_EXTINTF_UPDATE,        /* Interrupt Daemon table changed */
    EXEC_FOREMAN_GENERIC,       /* exec foreman generic mid */
    EXEC_FLOW_ENTRYPOINT,       /* executes the passed in entrypoint on the
				active flow */
    EXEC_TEST_FLOW_ENTRYPOINT,  /* executes the passed in entrypoint on the
				active flow - supports dlog/binning */
    EXEC_PATTERN_TRANSLATE,     /* Causes the PatternLV object to be completely translated */
    EXEC_GENERIC_PATTERN_TRANSLATE,     /* Causes the PatternLV object to be completely translated */
    EXEC_GENERIC_PATTERN_TRANSLATE_VEC, /* Causes a vector change in the pattern to be translated. */

    EV_FOREMAN_RECONNECT,       /* reconnect to restarted Foreman */
    EXEC_AUTOPROFILER,          /* executes the AutoProfiler */
    EV_CENTRAL_END_LOAD_TP,     /* Notify central that Ev_exec finished loading tp */
    EXEC_END_LOAD_TP,           /* ev_central acknowledges Ev_exec's end of program load */
    EXEC_EXPR_ACTION,		/* Used to pass expression actions into Ev_exec for processing */
    EV_COMPOUND_MSG,            /* Send central a compound message */
    EXEC_DLL_METHOD,            /* executes the dynamic link stuff */
    EXEC_CUSTOM_ACTION,         /* Used to call a custom action on a Symbol from EV_LIB */
    EXEC_BUILD_CADENCE_MID,     /* communicate with led and get info about
                                ** cadence proc and build an EVO_TMMid object
                                ** that describes the arguments for a test.
                                */
    EXEC_CONNECT_SOCKET,        /* connect to given socket or fids. */
    EXEC_EXTINTF_COMMAND,       /* send a interface command to EIM_Proc. */
    EXEC_EXTINTF_DATA,          /* Get interface data from EIM_Proc  */
    
    EXEC_TMS_PACKET,            /* Packet from the TMS */
    EXEC_BEFORE_CAL_DONE,	/* Tells evtc that eimproc is done with before cal stuff. */
    EXEC_AFTER_CAL_DONE,	/* Tells evtc that eimproc is done with after cal stuff. */

    EXEC_DIE,                   /* the main thread tells the execution thread to die */
    
    EXEC_FLOW_ENTRYPOINT_WITH_RESET,   /* executes the passed in entrypoint on the active flow */
    EV_SRC_DEBUG_ON, EV_SRC_DEBUG_OFF, EV_SRC_DEBUG_BREAK, // 118619
    EXEC_UNISON_IDE,		/* Unison IDE access to variables */
    EXEC_FUNCTION_CALL,         /* Execute a UTL_FunctionCall */
    PREPARE_RECORD_FFF,
    SAVE_FFF,
    TERMINATE_RECORD_FFF,
    LOAD_UDS_SETUP_XMLFILES,
    LOAD_UDS_SETUPLIST,
    UNLOAD_UDS_LIBRARY,         // 163665
    EXEC_SMC_COMMAND,
    EXEC_UNISON_DEBUG_DUMP,     /* send command to utlrt to do a DebugDump.*/
    EXEC_LOAD_SEARCH_PATH_LIBS,  // to load libraries in the last search path
    EXEC_PATTERN_SETUP,          // to force translation object setup prior to translation
    EXEC_TRANSLATE_UTEST_ASCII,     // to call the translation method in utest tm family
    EXEC_TRANSLATE_TESTGROUP_ASCII, // do same translation as above for test groups
    EXEC_REMOVE_DATALOG,            // remove the given DatalogMethod.
    EXEC_SHMOO_CLEANUP,             // execute shmoo cleanup
    EXEC_DESTRUCT_PATTERN,          // sbadalya 157757 06-01-2015. remove pattern
    EXEC_DESTRUCT_PATTERNLV,        // sbadalya 157757 06-01-2015. remove pattrenlv
    EXEC_REMAP_PATTERN,             // cause the downstairs PatternLVs to be remapped to the upf file.
    EXEC_OBJECT_PROCESSOR,
    EXEC_DUMP_VSA,                  // dump the VirtualSegmentAllocator object.
    EXEC_UNISON_VERIFY_PATTERN,     // verify pattern object is loaded correctly.
    EV_PAT_FIND_STATUS,
    EXEC_CONTINUE_NEXT,             // continue from breakpoint, stop at next breakpoint
    STUFF_OUTPUTREF_STRINGS,        // evaluate the display strings for output ref expressions
    EV_END_ACTIONS
};

/******* Window Notify Sub-fields **********/
/* The above ev_action are used as the first data field in a ClientMessage.
 * Here are definitions for sub-fields (data used in the subsequent
 * data fields of the ClientMessage event).
 */
enum ev_action_fields {
	EV_DEFAULT_ACTION_FIELD = -1,
	EV_NO_ACTION_FIELD = 0,
	EV_TIMING_PAT_STATUS,		/* 2nd parameter to a EV_CHANGE - used only for CycleFormats
						to indicate the status of a timing pattern has changed. */
	EV_LAST_ACTION_FIELD
};


/******* Define fixed length buffer **********/
#define EV_TIMEBUF 26            /* UNIX time buffer */
#define EV_NEWTIMEBUF 80         /* Long UNIX time buffer */

enum  evs_basic_type {	/* USED FOR Log and EV_LogComposite objects */
    EVS_TYPE_FIRST = 2000,
    EVS_TYPE_NONE,
    EVS_TYPE_EXPR, /* Use for floating point values */
    EVS_TYPE_PIN,
    EVS_TYPE_INT,
    EVS_TYPE_STRING,
    EVS_TYPE_COLOR_INDEX,
    EVS_TYPE_RESULT,
    EVS_TYPE_COMPOSITE,
    EVS_TYPE_UINT,
    EVS_TYPE_LAST
};
enum  evs_color_index {
    EVS_LOG_COLOR_NONE = -1,
    EVS_LOG_COLOR0,
    EVS_LOG_COLOR1,
    EVS_LOG_COLOR2,
    EVS_LOG_COLOR3,
    EVS_LOG_COLOR4,
    EVS_LOG_COLOR_LAST
};

enum  evs_log_result {
    EVS_LOG_RESULT_UNKNOWN = -1,
    EVS_LOG_RESULT_FAIL,
    EVS_LOG_RESULT_PASS,
    EVS_LOG_RESULT_OTHER,
    EVS_LOG_RESULT_LAST
};

/* Following definition are used by installation of user datalog
   functions to datalog events.
*/
#define EV_NoDefaultDlog   -1  /* one of the return values from 
                                  EV_DlogBase::GetDefaultDlogStatus() */    
#define EV_UserDlogFuncOverFlow -1  /* one of the return values from
                                       InstallUserImmediateDlog() and 
                                       InstallUserBufferedDlog() in all
                                       datalog classes. */
#define EV_UninstallAllUserFuncs -1  /* a passed value to 
                                       UninstallUserImmediateDlog() and
                                       UninstallUserBufferedDlog() from
                                       all datalog classes. This means 
                                       erase all user functions installed. */
#define EV_DEFAULT_DLOG_HEAP_SIZE 100000  /* a default datalog buffer size */    

/* Following are datalog events,if this enum is updated, TriggerTool
   TestProg.cxx,datalog software and rtls need to be changed */

enum EV_DATALOG_ENUM {
    EV_ENABLE_DLOG_EVENT = -2,
    EV_VIRTUAL_DLOG_EVENT = -1,
    EV_EXEC_START_DLOG = 0,
    EV_EXEC_END_DLOG,
    EV_SETUP_DLOG,
    EV_TEST_DLOG,
    EV_END_TEST_DLOG,
    EV_RESET_DLOG,
    EV_SUMMARY_DLOG,
    EV_WAFERMAP_DLOG,
    EV_CHARACTERIZE_DLOG,
    EV_RELEASE_DLOG,
    EV_VOLTAGE_PMU_DLOG,
    EV_VOLTAGE_ADC_DLOG,
    EV_CURRENT_PMU_DLOG,
    EV_CURRENT_PS_DLOG,
    EV_CURRENT_PS_PATTERN_DLOG,
    EV_PATTERNS_DLOG,
    EV_PINS_DLOG,
    EV_PINS_SEQ_DLOG,
    EV_PINS_TYPE_DLOG,
    EV_FLOAT_DLOG,
    EV_INT_DLOG,
    EV_CURRENT_PPMU_DLOG,
    EV_VOLTAGE_PPMU_DLOG,
    EV_LINEARITY_DLOG,
    EV_REDUNDANCY_DLOG,
    EV_FREQUENCY_DLOG,
    EV_CAPACITANCE_DLOG,
    EV_TEXT_DLOG
};

/* license bitmap definitions, used by UpdateCMLicense() in ConnectTool and
   any tool which the usage of the tool is restricted by a license feature
   will need these bitmaps to parse license info */ 
#define ENG_LICENSE  0
#define TM_LICENSE   1

#define NO_LICENSE   0
#define HAVE_LICENSE 1

/* following definitions for param1 in the EV_Command(), it is also the value
   of msgstruct param1 when type is EXEC_SUMMARY. See ghost_msgstruct.hxx */
enum ev_summary_param1 {
    EV_CLEAR_PARTIAL,
    EV_OUTPUT_PARTIAL,
    EV_CLEAR_FINAL,
    EV_OUTPUT_FINAL,
    EV_CLEAR_BIN,
    EV_OUTPUT_BIN
};

#define EV_NULL_CONFIG -1       /* unallocated resource */

/* From rtls_bit_codes.h (DVO 9/22/93) */
typedef struct ev_block_struct_t *ev_block_array;

/* From reg_arrays.h (which was generated by rdbu) DVO 9/23/93 */
union  ev_param_union_t { /* used in /vobs/src and /vobs/testscape, also seems no endian issue */
    int iv;
    float fv;
    int *ivp;
    float *fvp;
};


/* moved from ghost_msgstruct.hxx - shah
   shmptr does not make sense to foreman msgs
   The spaces for shmptr can be used by some interger data such
   as ev_central port number or test program serial number */
struct exec_msg {
        enum ev_action mtype;
        int p1;
        int p2;
        int p3;
        int16 param1;
        int16 param2;
        int16 param3;
        int16 param4;
        int16 sender_id; 
        int16 command_id;
        int16 tcid; 
        int16 progno;
};


/*Create an enum for the different external interface ports.
  This will be used with the extIntf commands to determine
  which type of port the command is sent for.
*/
enum ExtIntfPort {
     EXTINTF_GPIB = 0,
     EXTINTF_SERIAL
     };

enum EVP_OverrideMode {
	EVP_NoState		= 0x0,
	EVP_OverrideNotDefined	= 0x1,	/* Override has been defined
					   At PatternLV level - for current PatternLV
					   At Thread    level - for all it's PatternLV's
					   At Seqeunce  level - for all it's Thread's all PatternLV's
					   At Program   level - for all it's Seqeunce's all Thread's all PatternLV's
					 */
	EVP_OverrideDefined	= 0x2,	/* No Override has been defined
					   At PatternLV level - for current PatternLV
					   At Thread    level - for all it's PatternLV's
					   At Seqeunce  level - for all it's Thread's all PatternLV's
					   At Program   level - for all it's Seqeunce's all Thread's all PatternLV's
					 */
	EVP_AmbigousOverride	= 0x3	/* Ambigous Override has been defined
					   At PatternLV level - not possible
					   At Thread    level - some PatternLV's have Override defined, where as some are without it
					   At Seqeunce  level - some PatternLV's have Override defined, where as some are without it
					   At Program   level - some PatternLV's have Override defined, where as some are without it
					 */
};

const int EVX_MAX_HWBIN_SIZE	= 64;  /* 64 slots for HW Bin Names. */

#endif
