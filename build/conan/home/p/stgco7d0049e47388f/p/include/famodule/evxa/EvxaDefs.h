#pragma once

///////////////////////////////////////////////////////////////////////////////////////////////
// This is content duplicated from EVXA header files for the ProgramControl compatibity wrapper
// This is for use from famodules only

#include <vector>
#include <list>
#include <string>
#include <aio.h>

inline namespace FAMODULE // prevent symbol name conflicts with libevxa if that happens to get linked in
{

/////////////////////////////////////////////////////
// Miscellaneous defines copied from unison headers

const int              MAX_PATH_LEN = 1024; // ltx_lib.h
typedef int            INT;                 // from ltx_std.h
typedef unsigned short WORD;                // from ltx_std.h
//////////////////////////////////
// mtp_boolean.h

typedef int            BOOL;                
typedef int            boolean;
#undef FALSE
#define FALSE 0

#undef TRUE
#define TRUE 1

///////////////////////////////////////////////
// evx_typedefs.hxx

/*Create an enum for the different external interface ports.
  This will be used with the extIntf commands to determine
  which type of port the command is sent for.
*/
enum ExtIntfPort
{ 
    EXTINTF_GPIB = 0,
    EXTINTF_SERIAL
};

enum EVP_OverrideMode
{
    EVP_NoState            = 0x0,
    EVP_OverrideNotDefined = 0x1, /* Override has been defined
					   At PatternLV level - for current PatternLV
					   At Thread    level - for all it's PatternLV's
					   At Seqeunce  level - for all it's Thread's all PatternLV's
					   At Program   level - for all it's Seqeunce's all Thread's all PatternLV's
					 */
    EVP_OverrideDefined    = 0x2, /* No Override has been defined
					   At PatternLV level - for current PatternLV
					   At Thread    level - for all it's PatternLV's
					   At Seqeunce  level - for all it's Thread's all PatternLV's
					   At Program   level - for all it's Seqeunce's all Thread's all PatternLV's
					 */
    EVP_AmbigousOverride   = 0x3  /* Ambigous Override has been defined
					   At PatternLV level - not possible
					   At Thread    level - some PatternLV's have Override defined, where as some are without it
					   At Seqeunce  level - some PatternLV's have Override defined, where as some are without it
					   At Program   level - some PatternLV's have Override defined, where as some are without it
					 */
};


/* This constant defines how many flow entry point currently exist. */
const int MAX_FLOW_ENTRY_POINT = 32;

/* This is the name of the flow entry points. Any changes(add or delete) make to
   the following list, please update the MAX_ENTRY_POINT above. */
enum evo_flow_entry_point
{
    EVOF_NOT_ENTRY_POINT = -1,
    EVOF_ON_START,
    EVOF_ON_RESTART,
    EVOF_ON_LOAD,
    EVOF_ON_UNLOAD,
    EVOF_ON_RESET,
    EVOF_ON_RUNTIME_ERROR,
    EVOF_ON_HALT,
    EVOF_ON_FAULT,
    EVOF_ON_POWERDOWN,
    EVOF_ON_BEGIN_LOT,
    EVOF_ON_END_LOT,
    EVOF_ON_DEBUG,
    EVOF_ON_GPIB_SRQ,
    EVOF_ON_INIT_FLOW,
    EVOF_ON_AFTER_BIN,
    EVOF_START_OF_WAFER,
    EVOF_END_OF_WAFER,
    EVOF_BIN_OVERFLOW,
    EVOF_SUSPEND,
    EVOF_RESUME,
    EVOF_USR_CAL,  /*JWY 9-19-95, UsrCal */
    EVOF_ON_END_OF_SITE,
    EVOF_USR_DEF_0,
    EVOF_USR_DEF_1,
    EVOF_USR_DEF_2,
    EVOF_USR_DEF_3,
    EVOF_USR_DEF_4,
    EVOF_USR_DEF_5,
    EVOF_USR_DEF_6,
    EVOF_USR_DEF_7,
    EVOF_USR_DEF_8,
    EVOF_USR_DEF_9,
    EVOF_LAST_EVENT
};


enum EVX_LOT_TYPE_SUMMARY
{
   EVX_SUBLOT_SUMMARY,
   EVX_LOT_SUMMARY
};

// envision operation modes.
enum EVX_OPERATION_MODE
{
    INVALID_OPERATION_MODE = 0,
    EVX_PRODUCTION_MODE    = 1,
    EVX_ENGINEERING_MODE   = 2
};

// enVision tester modes.
enum EVX_TESTER_MODE
{
    INVALID_TESTER_MODE = 0,
    EVX_SIM_MODE        = 1,
    EVX_HW_MODE         = 2
};

// enVision expression display modes.
enum EVX_EXPR_DISPLAY_MODE
{
    EVX_SHOW_EXPRESSION,
    EVX_SHOW_VALUE,
    EVX_SHOW_MULTI_VALUE,
    EVX_SHOW_MULTI_RANGE
};

// enVision comment types.
enum EVX_COMMENT_TYPE
{
    EVX_CommentProgramHeader, 
    EVX_CommentProgramComment, 
    EVX_CommentDatalogHeader, 
    EVX_CommentDatalogComment, 
    EVX_CommentSummaryHeader, 
    EVX_CommentSummaryComment, 
    EVX_CommentInitializationHeader, 
    EVX_CommentInitializationComment
};

// enVision lot information.
enum EVX_LOTINFO_TYPE
{
    EVX_LotDevice, 
    EVX_LotNextSerial,
    EVX_LotLotID,
    EVX_LotSublotID,
    EVX_LotLotState,
    EVX_LotLotStatus,
    EVX_LotLotDescription,
    EVX_LotProductID,
    EVX_LotFabricationID,
    EVX_LotWaferID,
    EVX_LotProberHandlerID,
    EVX_LotUser,
    EVX_LotStartTime,
    EVX_LotOperator,
    EVX_LotShift,
    EVX_LotHead,
    EVX_LotTestMode,
    EVX_LotProtectionCode,
    EVX_LotCommandMode,
    EVX_LotTcName,
    EVX_LotTesterType,
    EVX_LotFileName,
    EVX_LotFileNameRev,
    EVX_LotSystemName,
    EVX_LotTargetName,
    EVX_LotTestPhase,
    EVX_LotTestTemp,
    EVX_LotUserText,
    EVX_LotAuxDataFile,
    EVX_LotPackage,
    EVX_LotDateCode,
    EVX_LotTestFacility,
    EVX_LotTestFloor,
    EVX_LotOperFreq,
    EVX_LotTestSpecName,
    EVX_LotTestSpecRev,
    EVX_LotActiveFlowName,
    EVX_LotTestSetup,
    EVX_LotDesignRev,
    EVX_LotEngrLotId,
    EVX_LotRomCode,
    EVX_LotTesterSerNum,
    EVX_LotSupervisor,
    EVX_LotDispCode,
    EVX_LotExecDesc,
    EVX_LotHandlerType,
    EVX_LotCardType,
    EVX_LotCardId,
    EVX_LotLoadBrdType,
    EVX_LotLoadBrdId,
    EVX_LotDIBType,
    EVX_LotActiveLoadBrdName,
    EVX_LotIfCableType,
    EVX_LotIfCableId,
    EVX_LotContactorType,
    EVX_LotContactorId,
    EVX_LotLaserType,
    EVX_LotLaserId,
    EVX_LotExtEquipType,
    EVX_LotExtEquipId,
    EVX_LotFabWaferId,
    EVX_LotFabWaferFrame,
    EVX_LotWaferMask,
    EVX_LotWaferUserDesc,
    EVX_LotActiveWaferMapName
};

// enVision performance states.
enum EVX_PERFORMANCE_STATE
{
    EVX_PerformanceParameter,
    EVX_PerformanceOverrideConfiguration,
    EVX_PerformanceFlownodeSpecs,
    EVX_PerformanceUseStoredStates,
    EVX_PerformancePseqCache,
    EVX_PerformanceTpaLoadFlag
};

// enVision performance properties.
enum EVX_PERFORMANCE_TYPE
{
    EVX_PerformanceSMSize, 
    EVX_PerformanceVMSize,
    EVX_PerformanceProgramSize,
    EVX_PerformanceStoredStates,
    EVX_PerformanceProgramLoad,
    EVX_PerformancePatternLoad,
    EVX_PerformanceTimingResolve,
    EVX_PerformanceFocusCalibration,
    EVX_Performance1stExecution,
    EVX_PerformanceExecution
};

// enVision active object types.
enum EVX_ACTIVEOBJECT_TYPE
{
    EVX_ActiveAdapter,
    EVX_ActiveBinmap,
    EVX_ActiveFlow,
    EVX_ActiveTrigger,
    EVX_ActiveWafer,
    EVX_ActivePatternMap,
    EVX_ActiveLimitTable
};

// Error Handler Definition.
enum EVX_ERROR_LEVEL
{
    EVX_FIRST_SEVERITY,    /* Not for external use */
    EVX_NO_LOG,            /* do not save in log file */
    EVX_ADVISORY,          /* display without acknowledge */
    EVX_EVERROR,           /* wait continue is pushed */
    EVX_CONTINUE,          /* wait continue is pushed */
    EVX_YES_NO,            /* wait yes/no is pushed */
    EVX_SEVERE,            /* wait reset/continue is pushed */
    EVX_XSEVERE,           /* wait reset is pushed */
    EVX_FATAL,             /* wait ack is pushed */
    EVX_INTERRUPT,         /* tpa interrupt acknowledgement */
    EVX_UNKNOWN_SEVERITY,  /* Not for external use */
    EVX_LAST_SEVERITY      /* Not for external use */
};

// enVision datalog and breakpoint options.
enum EVX_Filter
{
    EVX_FilterOn,
    EVX_FilterOff,
    EVX_FilterFail,
    EVX_FilterTrigger,
    EVX_FilterFailFunWave,
    EVX_FilterFailFunPat,
    EVX_FilterClear
};

// enVision++ flow policy options.
enum EVX_FlowPolicy
{
    EVX_FlowPolicyFastBin,
    EVX_FlowPolicyRunToEnd,
    EVX_FlowPolicyOverrideFails,
    EVX_FlowPolicyOverrideTrigger
};

// enVision tools.
//
// If you modify or add to this enum type, you must also update the
// s_evx_tool_names string array in ProgramControl.cxx to keep it in synch.
// Also note that these enum numbers are what you would use in optool.uic
// to spawn the tool in question.
enum EVX_Tool
{
    EVX_axis 		= 0,
    EVX_bin 		= 1,
    EVX_config       	= 2,
    EVX_dataviewer	= 3,
    EVX_device		= 4,
    EVX_error		= 5,
    EVX_expr		= 6,
    EVX_flow		= 7,
    EVX_hardware	= 8,
    EVX_levels		= 9,
    EVX_log		= 10,
    EVX_method		= 11,
    EVX_microflow	= 12,
    EVX_objectmanager	= 13,
    EVX_operator	= 14,
    EVX_pattern		= 15,
    EVX_pattern_edit	= 16,
    EVX_photo_edit	= 17,
    EVX_plot_data	= 18,
    EVX_plot_view2d	= 19,
    EVX_pseq		= 20,
    EVX_spec		= 21,
    EVX_test		= 22,
    EVX_trigger		= 23,
    EVX_vary		= 24,
    EVX_wf_capture	= 25,
    EVX_wafer		= 26,
    EVX_waveform	= 27,
    EVX_wfcell		= 28,
    EVX_pinstate	= 29,
    EVX_margin		= 30,
    EVX_expr_context	= 31,
    EVX_break		= 32,
    EVX_memory		= 33,
    EVX_bitmap		= 34,
    EVX_etest		= 35,
    EVX_reserved	= 36, // i.e. will spawn xterm
    EVX_pattern_debug	= 37, // 74288 5-30-03 VG
    EVX_gdt            	= 38, // 107227 6-18-06 VG
    EVX_psetup       = 39, // 111292 11-20-2006 MEM
    EVX_ide		= 40, // 116002 2007-09-18 MEM
    EVX_spare_10	= 41,
    EVX_led		= 42,
    EVX_local_editor    = 43,
    EVX_awt             = 44, // 128415
    EVX_rts             = 45, // 133835
    EVX_smcplus		= 46,
    EVX_last_tool	= 47
};

// enVision load status.
enum EVX_LOAD_STATUS
{
    EVX_LOAD_SUCCEEDED,
    EVX_LOAD_FAILED,
    EVX_LOAD_NO_INFO
};

// This enum is used for each process to report back to 
// tester_health it's status.
// The order of the enum does matter.
// Good health is on top and bad health is bottom of enum.
enum EVX_PROCESS_HEALTH_STATE 
{
    EVX_PROCESS_IDLE  	= 0,
    EVX_PROCESS_NOT_IDLE,
    EVX_PROCESS_NOT_HUNG,
    EVX_PROCESS_AT_BREAKPT,
    EVX_PROCESS_AT_ERROR,
    EVX_PROCESS_WAIT_SEM,
    EVX_PROCESS_AT_INPUT,
    EVX_PROCESS_MAYBE_HUNG,
    EVX_PROCESS_UNKNOWN,
    EVX_PROCESS_CRASH,
    EVX_PROCESS_HUNG,
    EVX_PROCESS_END_STATE

};

// enVision states for state notification.
// If you modify or add to this enum type, you must also update the
// TesterStateNames string array in tester_health.cxx to keep it
// in synch.
enum  EVX_STATE 
{ 
    EVX_PROGRAM_CHANGE      = 0, 
    EVX_PROGRAM_RUN_DONE    = 1, 
    EVX_TC_BOOTING          = 2, 
    EVX_TESTER_READY        = 3, 
    EVX_EXPRESSION_CHANGE   = 4, 
    EVX_DLOG_CHANGE    	    = 5, 
    EVX_STREAM_CHANGE       = 6, 
    EVX_OBJECT_CHANGE 	    = 7,
    EVX_MODEVAR_CHANGE      = 8,
    EVX_GEM_RUNNING         = 9,
    EVX_ALARM_CHANGE        = 10,
    EVX_WAFER_CHANGE        = 11,
    EVX_LOT_CHANGE          = 12,
    EVX_TESTER_STATE_CHANGE = 13,
    EVX_SELECTED_SITES_CHANGE = 14,
    EVX_LOADED_SITES_CHANGE = 15,
    EVX_TESTER_MESSAGE	    = 16, 
    EVX_GEM_STATE_CHANGE    = 17,
    EVX_GEM_TERMINAL_MESSAGE = 18,
    // The following have been depricated
    // don't reuse the values since it will break compatibility.
    EVX_RECIPE_DECODE       = 19,  // Depricated
    EVX_DECODED_RECIPE      = 20,  // Depricated
    EVX_RECIPE_STATUS       = 21,  // Depricated
    // Done with Depricated values
    EVX_DATALOG_CHANGE      = 22,
    EVX_SUSPEND_START       = 23,
    MAX_EVX_STATE           = 24
}; 

// enVision sub-states for EVX_PROGRAM_CHANGE State Notification.
//
// If you modify or add to this enum type, you must also update the
// ProgramStateNames string array in tester_health.cxx to keep it
// in synch.
// 02-07-23  phud:     Added EVX_ENVISION_UNLOADED state notification.
//                     This new state notification will be used in envif
//                     to send to EIM_Proc after envif terminates Ev_exec
//                     so EIM_Proc can start releasing the current program
//                     resources and EIMs.  See LTXun19034.
enum EVX_PROGRAM_STATE 
{ 
    EVX_PROGRAM_LOADING             = 0, 
    EVX_SESSION_STARTING            = 1, 
    EVX_CADENCE_LOADING             = 2, 
    EVX_ENVISION_LOADING            = 3, 
    EVX_CADENCE_LOADED              = 4, 
    EVX_ENVISION_LOADED             = 5, 
    EVX_PROGRAM_LOADED              = 6, 
    EVX_PROGRAM_UNLOADED            = 7, 
    EVX_PROGRAM_SAVING              = 8, 
    EVX_CADENCE_SAVING              = 9, 
    EVX_ENVISION_SAVING             = 10, 
    EVX_PROGRAM_SAVED               = 11,
    EVX_PROGRAM_UNLOADING           = 12,
    EVX_PROGRAM_LOAD_FAILED         = 13,
    EVX_PROGRAM_NAME_CHANGED        = 14,
    EVX_PROGRAM_PATHNAME_CHANGED    = 15,
    EVX_PROGRAM_START               = 16,
    EVX_PROGRAM_RESET               = 17,
    EVX_PROGRAM_RESET_DONE          = 18,
    EVX_PROGRAM_CALIBRATING         = 19,
    EVX_PROGRAM_PATLOADING          = 20,
    EVX_PROGRAM_CALFILE_LOAD        = 21,
    EVX_PROGRAM_CALFILE_SAVE        = 22,
    EVX_PROGRAM_TRANSLATING         = 23,
    EVX_PROGRAM_RESOLVING           = 24,
    EVX_PROGRAM_EIM_CHANGE          = 25,
    EVX_ENVISION_DLOG_CHANGE        = 26,
    EVX_PROGRAM_OVERRIDE_CHANGE     = 27,
    EVX_PROGRAM_BREAK_CHANGE        = 28,
    EVX_PROGRAM_TRACE_CHANGE        = 29,
    EVX_PROGRAM_CALIBRATING_DONE    = 30,
    EVX_PROGRAM_TRANSFER_PROFILE    = 31,
    EVX_PROGRAM_READY               = 32,
    EVX_PROGRAM_RUNNING             = 33,
    EVX_USER_DEFINED                = 34,
    EVX_PROGRAM_LOAD_CONT           = 35,
    EVX_PROGRAM_VALIDATING          = 36,
    EVX_PROGRAM_ON_DEMAND_CONT      = 37,
    EVX_PROGRAM_ON_LOAD_CONT        = 38,
    EVX_PROGRAM_SAVE_CONT           = 39,
    EVX_PROGRAM_OVERLAY_CONT        = 40,
    EVX_AT_CADENCE_BREAKPOINT       = 41,
    EVX_AT_EVX_BREAKPOINT           = 42,
    EVX_SUMMARY_COMPLETE            = 43,
    EVX_ENVISION_UNLOADED           = 44,
    EVX_PROGRAM_OPERATOR_CHANGE     = 45,
    EVX_PROGRAM_LOT_ID_CHANGE       = 46,
    EVX_PROGRAM_SUBLOT_ID_CHANGE    = 47,
    EVX_PROGRAM_WAIT_DATA	    = 48,
    EVX_PROGRAM_BEGIN_CALIBRATION   = 49,  
    EVX_POWER_FAULT                 = 50,
    EVX_PROGRAM_CAD                 = 51,   // No longer generated
    EVX_PROGRAM_UTL                 = 52,
    EVX_PROGRAM_LIBCOMPILING        = 53,
    EVX_PROGRAM_LIBCOMPILED         = 54,
    EVX_PROGRAM_ROBOT_CHANGE        = 55,
    EVX_PROGRAM_NONE                = 56,
    DMD_PROGRAM_RUN_STOPPING        = 57,
    DMD_PROGRAM_RUN_STOPPED         = 58, 
    DMD_PROGRAM_RUN_PAUSING         = 59, 
    DMD_PROGRAM_RUN_ERROR           = 60,   
    EVX_PROGRAM_SET_OPVAR_DONE      = 61,   
    EVX_PROGRAM_PATCOMPILING        = 62,
    EVX_PROGRAM_PATCOMPILED         = 63,
    EVX_PROGRAM_WAFER_START         = 64,
    EVX_PROGRAM_WAFER_END           = 65,
    EVX_PROGRAM_LOT_START           = 66,
    EVX_PROGRAM_LOT_END             = 67,
    EVX_PROGRAM_ABORT_LOAD          = 68,
    MAX_EVX_PROGRAM_STATE      	    = 69
}; 

// enVision sub-states for EVX_DLOG_CHANGE State Notification.
enum EVX_DLOG_STATE 
{ 
    EVX_CADENCE_DLOG_OFF            = 0, 
    EVX_CADENCE_DLOG_ON             = 1, 
    EVX_CADENCE_DLOG_FILTER_CHANGE  = 2, 
    EVX_CADENCE_DLIST_OFF           = 3, 
    EVX_CADENCE_DLIST_ON            = 4, 
    EVX_CADENCE_DLIST_PRINTER_ON    = 5, 
    EVX_CADENCE_DLIST_PRINTER_OFF   = 6, 
    EVX_CADENCE_DLIST_FILTER_CHANGE = 7, 
    EVX_DLOG_OFF                    = 8, 
    EVX_DLOG_ON                     = 9, 
    EVX_DLOG_FILTER_CHANGE          = 10,
    EVX_DLIST_OFF                   = 11, 
    EVX_DLIST_ON                    = 12,    
    MAX_EVX_DLOG_STATE              = 13 
}; 


// enVision sub-states for EVX_ALARM_CHANGE state notification
enum EVX_ALARM_STATE
{
  EVX_ALARM_SET       = 0,
  EVX_ALARM_CLEAR     = 1,
  MAX_EVX_ALARM_STATE = 2
};

// enVision sub-states for EVX_WAFER_CHANGE state notification
enum EVX_WAFER_STATE
{
  EVX_WAFER_START     = 0,
  EVX_WAFER_END       = 1,
  MAX_EVX_WAFER_STATE = 2
};

// enVision sub-states for EVX_LOT_CHANGE state notification
enum EVX_LOT_STATE
{
  EVX_LOT_START     = 0,
  EVX_LOT_END       = 1,
  MAX_EVX_LOT_STATE = 2
};

// enVision sub-states for EVX_TESTER_STATE_CHANGE state notification
enum EVX_TESTER_STATE
{
  EVX_TESTER_PAUSED             = 0,
  EVX_TESTER_RESUMED            = 1,
  EVX_TESTER_POLLING_STARTED    = 2,
  EVX_TESTER_POLLING_STOPPED    = 3,
  MAX_EVX_TESTER_STATE          = 4
};


// enVision Summary types.
enum EVX_SUMMARY_TYPE
{
  EVX_UpdateFinal,
  EVX_UpdateBreakout,
  EVX_ClearPartial,
  EVX_ClearFinal,
  MAX_EVX_SUMMARY_TYPE
};

// ILQA, Production or Complete Summary Type
enum EVX_SUMMARY_QA_PROD
{
  EVX_ILQA_SUMMARY,
  EVX_PROD_SUMMARY,
  EVX_COMPLETE_SUMMARY
};

// enVision TestID types for strings.
enum EVX_TESTID_TYPE
{
  EVX_CurrentTestID,
  EVX_MajorID,
  EVX_MinorID,
  EVX_TestIDConcatStr,
  EVX_GeneratorStr
};

// enVision TestID types for integers.
enum EVX_TESTID_INT_TYPE
{
  EVX_CurrentIntTestID,
  EVX_IntMajorID,
  EVX_IntMinorID,
  EVX_NextMajorIDdefault,
  EVX_GetMajorIDdefault
};

// enVision TestID types for integer types.
enum EVX_TESTID_DATATYPE
{
  EVX_Integer,
  EVX_String,
  EVX_IllegalType
};

// enVision TestID types for integer modes.
enum EVX_TESTID_INTEGERMODE
{
  EVX_Concat,
  EVX_Add,
  EVX_IllegalMode
};

// unison EVX_TESTER_MESSAGE_TYPE
enum EVX_TESTER_MESSAGE_TYPE
{
    EVX_MSG_MESSAGE = 0,
    EVX_MSG_ADVISORY,
    EVX_MSG_STATUS
};

// enVision data structure for operator variables.
typedef struct 
{
    char *name;               // name of opvar
    char *value_expression;   // expression string
    char *value_value;        // resolved value
    char *value_multivalue;   // expression multivalue
    char *value_multirange;   // expression multirange
    char *comment;            // comment string
    int direction;            // input or output
    int mode;                 // eng or production
    int internal;             // for internal use only
}OpVarStruct;

// enVision load percentage states
enum LOAD_CONT_PERCENTAGE
{
  //EVX_TPA_START          = 0,           //not used in the new process model
  EVX_ERRORTOOL_START    = 10,           // errorTool starting up
  EVX_EVEXEC_START       = 15,          // evtc execution thread starting up
  EVX_LED_START          = 30,          // led starting up
  EVX_LED_WAIT           = 35,          // wait for led
  EVX_FILEIO_START       = 40,          // fileio starting up
  EVX_OBJMGR_START       = 45,          // The start percentage allocated to ObjectMgr
  EVX_OBJMGR_END         = 90,          // The end percentage allocated to ObjectMgr
  EVX_BINTOOL_START      = 97,          // binTool starting up
  EVX_LOAD_CONT_DONE     = 100          // completion of loading before OnLoadFlow
};


// enVision ObjectManager abort types
enum EVX_OBJMAN_ABORT_TYPE
{
  EVX_OBJMAN_ABORT_SAVE      = 0,   // Abort for save actions 
  EVX_OBJMAN_ABORT_TIMECAL   = 1,   // Abort for timing cal actions.
  EVX_OBJMAN_ABORT_MAX       = 2
};


// enVision digital crate types
// Note: If you update this, please update GetTesterName() in
//       /vobs/src/4gl/base/expr/func_table.cxx
// added CX digital as a separate type, the information is read directly from
// user_config file (done in mtplib/mtbf_log.cxx), so we don't need a tc_config file
//Note: if you update this enum, please also update DigitalCrateTypeName in
//       /vobs/ltx_sys/pwrup/proc_env_lib.cxx
enum EVX_DIGITAL_CRATE_TYPE
{
  EVX_VX125   =  0, // Obsolete
  EVX_VX250   =  1,
  EVX_VX500   =  2,
  EVX_VX4     =  3,
  EVX_VX5     =  4,
  EVX_VX5_EPC =  5,
  EVX_VX6     =  6,
  EVX_CX      =  7,  
  EVX_FX1     =  8,
  EVX_FX2     =  9,
  EVX_DX      = 10,
  EVX_MX      = 11,
  EVX_EX      = 12,
  EVX_MX20C   = 13
};

enum EVX_TEST_HEAD_TYPE {
    EVX_HF_HEAD     	= 0,
    EVX_HFi_HEAD    	= 1,
    EVX_CX_HEAD     	= 2,
    EVX_DX_HEAD     	= 3,
    EVX_MX_HEAD     	= 4,
    EVX_EX_HEAD     	= 5,
    EVX_MX20C_HEAD  	= 6,
    EVX_LX_HEAD     	= 7,
    EVX_GENERIC_HEAD	= 8
};

enum EVX_PROFILER_MODE
{
   EVX_PROFILER_OFF,
   EVX_PROFILER_AUTOMATIC,
   EVX_PROFILER_MANUAL,
   EVX_PROFILER_TEST,
   EVX_PROFILER_PROGRAM,
   EVX_PROFILER_LAST
};


// enVision flow walk scope for the operation
enum EVX_FLOW_WALK_MODE
{
    EVX_ACTIVE_FLOW_SCOPE,	// Only do operation on objects in current active flow
    EVX_TEST_PROGRAM_SCOPE	// Do operation on all the objects in current test program
};


// enVision Base Period convertion modes
enum EVX_CONVERT_USER_MODE
{
    EVX_CONVERT_PERIOD_ADDERS    = 0x01,
    EVX_CONVERT_ALL_BASE_PERIOD  = 0x02
};


// Following enums EVC_* have been moded from /vobs/src/include/evc_RunTime.hxx to
// here, as ProgramValidate needs to be supported via EVXA as well. As these enums
// have already been used in evc_RunTime, not changing them over to EVXA (due to the
// fact that there might be customer programs using those enum values).

// enVision ProgramValidate header modes.
enum EVC_HeaderType
{
    EVC_HEADER_OFF,
    EVC_HEADER_ON,
    EVC_HEADER_ON_ERROR
};


// enVision ProgramValidate abort modes.
enum EVC_AbortMode
{
    EVC_CONTINUE_ON_ERROR,
    EVC_ABORT_ON_ERROR
};


// enVision ProgramValidate modes.
enum EVC_ProgramValidation
{
    EVC_NO_VALIDATION        = 0x000,
    EVC_TIMING_VALIDATE      = 0x001,
    EVC_LEVELS_VALIDATE      = 0x002,
    EVC_EXPRESSION_VALIDATE  = 0x004,
    EVC_PINTYPE_VALIDATE     = 0x008,
    EVC_LEVELS_DUPLICATE     = 0x010,
    EVC_WAVEFORM_DUPLICATE   = 0x020,
    EVC_TESTER_COMPATIBILITY = 0x040,	/* Not supported */
    EVC_PINMODES_DUPLICATE   = 0x080,
    EVC_PKG_SAMEPIN_ASSIGN   = 0x100,
    EVC_ALL_VALIDATION       = (EVC_TIMING_VALIDATE      |
                                EVC_LEVELS_VALIDATE      |
                                EVC_EXPRESSION_VALIDATE  |
                                EVC_PINTYPE_VALIDATE     |
                                EVC_LEVELS_DUPLICATE     |
                                EVC_WAVEFORM_DUPLICATE   |
                                EVC_PINMODES_DUPLICATE   |
                                EVC_PKG_SAMEPIN_ASSIGN)
};

// Unison/Cadence Session types
enum EVX_SESSION_TYPE
{
    EVX_CADENCE_SESSION_TYPE   = 0, // No longer used
    EVX_UNISON_SESSION_TYPE    = 1,
    EVX_BOTH_SESSION_TYPES     = 2, // No longer used
    EVX_NO_SESSION_TYPE        = -1
};

typedef struct {
    std::string  name;
    BOOL         selected;
} EVX_BREAKPOINT;

typedef std::list<EVX_BREAKPOINT> EVX_BREAKPOINT_LIST;


enum EVX_FAPROC_SERVER_CONNECTION
{
    EVX_FAPROC_STARTUP = 0,
    EVX_FAPROC_QUIT    
};

// Test result status for each site
typedef enum {
	NoTestStatus = 0,
	TstPass,
	TstFail
} DmdTestStatus;


// Type of test executive
enum TestExecType{
	TestExecNotLoaded,
	TestExecDmd,
	TestExecUtl,
	TestExecUnknown
};

enum DmdCaptureSource {
	HRAM,
	DCM
};

typedef enum {
	GemLocal = 0,
	GemRemote
} GemControlMode;


// enum to determine if error client is internal or external (evxa)
enum EVX_ERROR_CONNECTION
{
    EVX_ERR_CONNECT_NONE = 0,
    EVX_ERR_CONNECT_INTERNAL,	// inside system software use
    EVX_ERR_CONNECT_EXTERNAL		// outside system software using evxa
};


// enum for evx error severity for evxa clients
// See /vobs/ltx_ui/evxa/EvxioErrorClientTypes.hxx for a map of errors to responses.
enum EVX_ERR_SEVERITY
{
    // Invalid severity. Used for reserved or undefined error codes.
    // Should be handled like the critical severity.
    EVX_ERR_UNKNOWN = 0,

    // An advisory. No dialog. No focus. No program termination.   
    EVX_ERR_ADVISORY,

    // A warning in focus. No dialog. No program termination.
    EVX_ERR_WARNING,

    // A recoverable fault (e.g. parameter check fault) in focus. No
    // dialog. Terminate program with soft reset.
    EVX_ERR_CRITICAL,

    // A system fault. Confirmation dialog. Terminate program with hard reset.
    EVX_ERR_FATAL,

    // A yes/no/reset dialog. Reset will terminate program with a soft reset.
    EVX_ERR_DIALOG_YES_NO,

    // A OK dialog
    EVX_ERR_DIALOG_OK,
};

// enum for mtype response to error message
enum EVX_ERROR_MTYPE
{
    EVX_NORMAL_TYPE = 0,
    EVX_BAD_QUEUE_TYPE,
    EVX_ABORT_TYPE,
    EVX_USER_TYPE,
    EVX_NON_RETURN_COMMAND	/* Error tool requesting the client to execute a command. Error tool stays active. */
};

// enum for button type response to error message
enum EVX_ERROR_BUTTON_TYPE
{
    EVX_NO_BUTTON_PRESS = 0,	// EVX_ERR_WARNING, EVX_ERR_CRITICAL, 
    EVX_YES_BUTTON,		// EVX_ERR_DIALOG_YES_NO
    EVX_NO_BUTTON,		// EVX_ERR_DIALOG_YES_NO
    EVX_RESET_BUTTON,		// EVX_ERR_DIALOG_YES_NO, EVX_ERR_FATAL
    EVX_CONT_BUTTON, 
    EVX_CONT1_BUTTON,
    EVX_ABORT_BUTTON,
    EVX_RESET1_BUTTON,
    EVX_ACK_BUTTON,		// EVX_ERR_DIALOG_OK
    EVX_CLEAR_BUTTON,		// ERR_NO_LOG, ERR_ADVISORY
};


// GEM ENUMS
//-------------------------------------------------------------------------

enum EVX_GemStatus
{
    EVX_GEM_GOOD,
    EVX_GEM_IPCERROR,
    EVX_GEM_APIERROR,
    EVX_GEM_BADTESTER,
    EVX_GEM_NOCONNECT
};

enum EVX_GemLinkState
{
    EVX_linkDisabled = 0,
    EVX_notCommunicating,
    EVX_communicating,
    EVX_linkNoConnect
};

enum EVX_GemControlState
{
    EVX_controlDisabled = 0,
    EVX_equipOffline,
    EVX_attemptOnline,
    EVX_hostOffline,
    EVX_onlineLocal,
    EVX_onlineRemote,
    EVX_controlNoConnect
};

enum EVX_GemSpoolState
{
    EVX_spoolDisabled = 0,
    EVX_spoolInactive,
    EVX_spoolActive,
    EVX_spoolNoConnect
};

enum EVX_RecipeExtensionState
{
    EVX_ExtensionNotDefined, // Depricated, Not Used
    EVX_ExtensionMultplyDefined, // Depricated, Not Used
    EVX_ExtensionGood // Depricated, Not Used
};

enum EVX_WAFER_UNIT
{
    EVX_UnknownUnits = 0,
    EVX_InchUnits,
    EVX_CentimeterUnits,
    EVX_MillimeterUnits,
    EVX_MilUnits
};

typedef EVX_WAFER_UNIT EVX_SUBSTRATE_UNIT;

enum EVX_SUBSTRATE_ORIGIN
{
    EVX_LowerLeft = 0,   // default
    EVX_UpperRight,
    EVX_LowerRight,
    EVX_UpperLeft,
    EVX_Center
};

enum EVX_DATALOG_STATE
{
    EVX_DATALOG_OPEN = 0,
    EVX_DATALOG_CLOSE,
    EVX_MAX_DATALOG_STATE
};

enum EVX_QA_MODE 
{
    EVX_QA_OFF,
    EVX_QA_INLINE, // default
    EVX_QA_100PCT
};

// unison commands for evxa clients.
// Used by the CommandNotification class.
enum  EVX_NOTIFY_COMMANDS 
{ 
    EVX_CMD_RECIPE_DECODE_AVAILABLE	= 0,
    EVX_CMD_RECIPE_DECODE,
    EVX_CMD_RECIPE_STATUS,
    EVX_MAX_CMD_NOTIFY

};

// If you modify or add to this enum type, you must also update the
// RecipeParseStatusNames string array in CommandNotification.cxx to keep it
// in synch.
enum EVX_RECIPE_PARSE_STATUS
{
    EVX_RECIPE_PARSE_BEGIN		= 0,
    EVX_RECIPE_PARSE_COMPLETE,
    EVX_RECIPE_PARSE_FAIL,
    EVX_RECIPE_PARSE_ABORT,
    EVX_MAX_RECIPE_PARSE_STATUS
};

enum EVX_DLOG_STRING_SELECT
{
    EVX_UpdateOutput    = -1,
    EVX_SelectEnable    = 0,
    EVX_SelectImmediate = 1,
    EVX_SelectBuffered  = 2
};

#if __x86_64__
typedef signed int EVXA_LONG;
typedef unsigned int EVXA_ULONG;
#else
typedef long EVXA_LONG;
typedef unsigned long EVXA_ULONG;
#endif

extern	bool	LtxSoftwareUnitTest;

class EVXA_i;

class EVXA {
private:
    static EVXA_i *s_this;

public:
    EVXA();
    ~EVXA();

    enum EVXAStatus {
        OK = 0,
        UNKNOWN_COMMAND = 1,
        BAD_REPLY = 2,
        BAD_TC_DATA = 3,
        BAD_INDEX = 4,
        NOT_EXIST = 5,
        NO_NICIF = 6,
        CONNECT_NOT_ALLOW = 7,
        CONNECTION_TIMEDOUT = 8,
        CONNECTION_RESET = 9,
        DEBUG_SESSION = 10,
        FILE_NOT_OPEN = 11,
        ILLEGAL_VAL = 12,
        BAD_STATUS = 13,
        MULT_PROGS = 14,
        NEED_STRUCTURE = 15,
        LOAD_FAILED = 16,
        PROGRAM_LOADED = 17,
        NO_PROGRAM_LOADED = 18,
        SAVE_FAILED = 19,
        PROGRAM_RUNNING = 20,
        SET_SIGHANDLER_ERR = 21,
        TC_IS_BOOTING = 22,
        TC_IS_BUSY = 23,
        TC_IS_DOWN = 24,
        MODEVAR_NO_EXIST = 25,
        UNIX_ERR = 26,
        EVXIO_ERR = 27,
        FILE_NOT_FOUND = 28,
        FILE_NOT_EXECUTABLE = 29,
        FORK_FAILED = 30,
        RECONNECT_FAILED = 31,
        NO_LTXHOME = 32,
        UNKNOWN_TOOL = 33,
        NO_WINDOW_ID = 34,
        OBJECT_DOWN = 35,
        NO_ENVIF = 36,
        NAME_TOO_LONG = 37,
        ILLEGAL_NULL_PTR = 38,
        OUT_OF_MEMORY = 39,
        NO_MV_NAME = 40,
        UNKNOWN_MV_TYPE = 41,
        NO_MODEVARS = 42,
        NO_MV_VALUE = 43,
        PARSE_ERROR = 44,
        MV_TYPE_MISMATCH = 45,
        INVALID_MV_DATA = 46,
        CANNOT_SET_ARRAY = 47,
        NO_LTX = 48,
        PUTENV_FAILED = 49,
        ILLEGAL_NOTIFICATION_SOCKET_ID = 50,
        NOTIFICATION_REGISTRATION_FAILED = 51,
        NOTIFICATION_UNREGISTRATION_FAILED = 52,
        EXPRESSION_REGISTRATION_FAILED = 53,
        EXPRESSION_UNREGISTRATION_FAILED = 54,
        OBJECT_REGISTRATION_FAILED = 55,
        OBJECT_UNREGISTRATION_FAILED = 56,
        CANNOT_APPEND_VAR = 57,
        KILL_FAILED = 58,
        OPEN_FAILED = 59,
        LOCKF_FAILED = 60,
        POPEN_FAILED = 61,
        UNLOAD_FAILED = 62,
        FILE_NOT_READABLE = 63,
        INVALID_PRINTER = 64,
        NO_PRINTER = 65,
        ILLEGAL_EXPR_VALUE = 66,
        ILLEGAL_EXPR_TYPE = 67,
        ILLEGAL_FAIL_ALARM = 68,
        ILLEGAL_SAMPLE = 69,
        NO_FILE_NAME = 70,
        FOPEN_FAILED = 71,
        SELECT_FAILED = 72,
        SYSTEM_FAILED = 73,
        NO_CLIENTS_CONNECTED = 74,
        NO_SUCH_CLIENT = 75,
        ILLEGAL_STREAM = 76,
        ILLEGAL_OBJECT = 77,
        TOO_FEW_ARGS = 78,
        TESTER_NOT_RESET = 79,
        TESTER_MEMORY_NOT_CLEARED = 80,
        UNKNOWN_DISPLAY_MODE_TYPE = 81,
        UNKNOWN_FILTER_TYPE = 82,
        BAD_CLIENT_NAME = 83,
        FILE_EXISTS = 84,
        BACKUP_OK = 85,
        BACKUP_FAILED = 86,
        NO_DATAVIEWER = 87,
        SUNTC_NOT_RUN = 88,
        ABORT_LOAD_FAILED = 89,
        PROGRAM_NOT_READY = 90,
        DMD_RI_NOT_CONNECTED = 91,
        DMD_RI_SOCKET_ERROR = 92,
        DMD_RI_CONNECTION_LOST = 93,
        DMD_RI_TEST_EXECUTIVE_ERROR = 94,
        DMD_RI_CONNECTION_REFUSED = 95,
		DMD_RI_HOST_RESOLVE_ERROR = 96,
        DMD_RI_FORK_ERROR = 97,
        DMD_RI_INVALID_ARGUMENT = 98,
        DMD_RI_UNKNOWN_ERROR = 99,
        CONNECTION_REFUSED = 100,
        IMA_CONFIGURATION_FAILED = 101,
        IMA_CHECK_VERSIONS_FAILED = 102,
        IMA_VERSIONS_INCOMPATIBLE = 103,
        IMA_UNABLE_GET_MOD_SW_VER = 104,
        IMA_CUR_VER_EMPTY = 105,
        IMA_STATE_NOTIF_THREAD_FAILED = 106,
        IMA_EVXIO_STREAMS_CLIENT_THREAD_FAILED = 107,
        IMA_DATALOG_FILTER_MISMATCH = 108,
        UNSUPPORTED_LEGACY_COMMAND = 109,
        START_BLOCKED = 110,
        COMMAND_NOTIFICATION_REGISTRATION_FAILED = 111,
        COMMAND_NOTIFICATION_UNREGISTRATION_FAILED = 112,
        API_FAIL = 113,
        LAST = 114,
    };
    // When adding new status codes, be sure you also add the corresponding
    // name to the s_codeString[] array in EVXA.cxx!


    enum PATH_MODIFY {
        PATH_REPLACE = 0,
        PATH_APPEND,
        PATH_APPEND_ORIG,
        PATH_PREPEND
    };

    enum WAIT_MODE {
        NO_WAIT,
        WAIT
    };

    enum DISPLAY_MODE {
        NO_DISPLAY,
        DISPLAY
    };

    enum ON_OFF_TYPE {
        OFF = 0,
        ON
    };

    enum LOT_TYPE {
        SUBLOT = EVX_SUBLOT_SUMMARY,
        LOT    = EVX_LOT_SUMMARY
    };

    enum REPORT_TYPE {
        PARTIAL,
        FINAL
    };

    enum DEST_TYPE {
        IO,
        DISK_FILE,
        PRINTER
    };

    enum PAGE_FMT_TYPE {
        CONTINUOUS,
        PART_PER_PAGE
    };

    enum FAIL_ALARM_TYPE {
        FA_UNKNOWN,
        FA_ALL,
        FA_ONLY,
        FA_ANY,
        FA_NONE,
        FA_ALARM_OR_FAIL
    };

    enum CADENCE_FILTER {
        CF_OFF,
        CF_ON,
        CF_FAILS,
        CF_ALARMS,
        CF_FAILS_OR_ALARMS,
        CF_CUSTOM
    };

    enum EXPRESSION_TYPE {
        ET_UNKNOWN,
        ET_PATTERN,
        ET_NUMERIC
    };

    enum EXPRESSION_VAL {
        EV_UNDEFINED,
        EV_ALL,
        EV_EXPR
    };

    enum OPTION_TYPE {
        ALL = 0,
        CRATE,
        TESTHEAD
    };
    

    static EVXAStatus clearStatus();
    static const char *codeString(EVXAStatus code);
    static const char *getTesterType(const char *testerName, int testerDir = 1);
    static const char *getHeadType(const char *testerName, int head);
    static EVXAStatus initEnv(int force = 0);
    static const char *setXLtxhome(const char *releaseName,
                                   const char *testerType);
    static const char *setLtxhome(const char *releaseName,
                                  const char *testerType);
    static const char *setLtxhome(const char *releaseName,
                                  const char *testerType, 
                                  const char *buildNumber);
    static const char *getLtxhome();
    static const char *setLtxpath(const char *pathList,
                                  PATH_MODIFY mod = PATH_APPEND);
    static const char *getLtxpath();
    static const char *searchLtxpath(const char *file);
    static const char *getRevision(const int = 0);
    static const char *getBuildNumber();
    static EVXAStatus setEnvisionEnvironment(char *buildString);
    static EVXAStatus startTool(char *const argv[], pid_t* pid = 0);
    static EVXAStatus killTool(pid_t pid);
    static EVXAStatus restartTester(const char *testerName,
                                    const char *options,
                                    const char *logFile = 0);
    static EVXAStatus endTester(const char *testerName,
                                const char *options,
                                const char *logFile = 0);
    static EVXAStatus getStatus();
    static const char *getStatusBuffer();
    static char *getReleaseInfo(int full = 0);
    static int isEnvifRunning();
    static char *getApplicationName(char* testerName=NULL);
    static EVXAStatus getExitCode(const EVXA_ULONG exit_code);
};

typedef EVXA::EVXAStatus EVXAStatus;
typedef EVXA::PATH_MODIFY PATH_MODIFY;
typedef EVXA::ON_OFF_TYPE ON_OFF_TYPE;
typedef EVXA::WAIT_MODE WAIT_MODE;
typedef EVXA::DISPLAY_MODE DISPLAY_MODE;
typedef EVXA::LOT_TYPE LOT_TYPE;
typedef EVXA::REPORT_TYPE REPORT_TYPE;
typedef EVXA::DEST_TYPE DEST_TYPE;
typedef EVXA::PAGE_FMT_TYPE PAGE_FMT_TYPE;
typedef EVXA::FAIL_ALARM_TYPE FAIL_ALARM_TYPE;
typedef EVXA::CADENCE_FILTER CADENCE_FILTER;
typedef EVXA::EXPRESSION_TYPE EXPRESSION_TYPE;
typedef EVXA::EXPRESSION_VAL EXPRESSION_VAL;

// bit definitions for streams
const EVXA_ULONG  STDOUT     = 0x1;         // Test Method stdout
const EVXA_ULONG  BOOTUP_MSG = 0x2;         // tester boot-up messages
const EVXA_ULONG  DLIST      = 0x4;         // Cadence dlist
const EVXA_ULONG  STDERR     = 0x8;         // Test Method stderr
const EVXA_ULONG  SUM        = 0x10;        // Summary
const EVXA_ULONG  WMAP       = 0x20;        // WaferMap
const EVXA_ULONG  CHRTZ      = 0x40;        // Characterization
const EVXA_ULONG  EXTVALIDATION      = 0x80;        // Extended Validation
const EVXA_ULONG  HWT        = 0x100;       // Hardware Tool
const EVXA_ULONG  STDHDR     = 0x200;       // stdhdr
const EVXA_ULONG  OCSOUT     = 0x400;       // ocs display
const EVXA_ULONG  STDIN      = 0x800;       // stdin
const EVXA_ULONG  EV_DLOG    = 0x1000;      // Default datalog
/////////// reserved for future expansion ///////////
//             0x2000,  0x4000,  0x8000
/////////////////////////////////////////////////////
const EVXA_ULONG  DFLT_STRM  = 0x10000;     // Use client's default
/////////// reserved for future expansion ///////////
//           0x20000, 0x40000,  0x80000
// 0x100000, 0x200000
/////////////////////////////////////////////////////
const EVXA_ULONG  DLUSER9    = 0x400000;    // user dlog 9
const EVXA_ULONG  DLUSER8    = 0x800000;    // user dlog
const EVXA_ULONG  DLUSER7    = 0x1000000;   // user dlog
const EVXA_ULONG  DLUSER6    = 0x2000000;   // user dlog
const EVXA_ULONG  DLUSER5    = 0x4000000;   // user dlog
const EVXA_ULONG  DLUSER4    = 0x8000000;   // user dlog
const EVXA_ULONG  DLUSER3    = 0x10000000;  // user dlog
const EVXA_ULONG  DLUSER2    = 0x20000000;  // user dlog
const EVXA_ULONG  DLUSER1    = 0x40000000;  // user dlog
const EVXA_ULONG  DLUSER0    = 0x80000000;  // user dlog 0

// enumerated i/o client types
// This enum is also used by TestProg object, Operator Tool and ghost_io 
//
enum EV_IO_TYPE {
    EV_IO_TYPE_BEGIN,
    EV_IO_TYPE_XTERM,
    EV_IO_TYPE_EMACS,
    EV_IO_TYPE_PRINTER,
    EV_IO_TYPE_FILE,
    EV_IO_TYPE_DATAVIEWER, /* talk to dataView */
    EV_IO_TYPE_TLI,        /* OSI transport level interface - virtual circuit */
    EV_IO_TYPE_UTLI,       /* OSI TLI - datagram */
    EV_IO_TYPE_SOCKET,     /* tcp stream socket */
    EV_IO_TYPE_USOCKET,    /* UNIX datagram socket */
    EV_IO_TYPE_STREAM,     /* stream with device driver */
    EV_IO_TYPE_END
};	/* taken from tr_typedefs.h - jrm*/

// enumerated flush type for client
// This enum is also used by TestProg object, Operator Tool, Ghost and ghost_io 
//
enum EV_IO_FLUSH {
    EV_IO_FLUSH_BEGIN,
    EV_IO_FLUSH_TEST,     /* end of test */
    EV_IO_FLUSH_LOT,      /* end of lot */
    EV_IO_FLUSH_DUT,      /* end of device */
    EV_IO_FLUSH_WAFER,    /* end of wafer */
    EV_IO_FLUSH_SUMMARY,  /* summary? */
    EV_IO_FLUSH_END
};			/* taken from tr_typedefs.h - jrm*/


// all clients that connect to the eEvxio service will be required to send a
// connection message using this structure

#define MAX_CLIENT_NAME 511

struct CONN_MSG 
{
    int   id;                         // process id number
    short head;                       // associated head of interest
    char  name[MAX_CLIENT_NAME + 1];  // the client's unique name
    EV_IO_TYPE type;
}; 


extern const EV_IO_FLUSH  DFLT_FLUSH;


// Structs for Cadence dlog/dlist.
#define DL_MAX_EXPR_LEN 258

/* Structure to hold command file names for use with ta_status_cmdf() */
#define MAX_CMDF_LEN 256
typedef struct struct_CMDF_STATUS {
    char sys_pwr_up[MAX_CMDF_LEN];
    char sys_reboot[MAX_CMDF_LEN];
    char user_pwr_up[MAX_CMDF_LEN];
    char user_reboot[MAX_CMDF_LEN];
    } CMDF_STATUS;

/* Structure used to query debug state of the TC. Note that we allocate an extra
 * element so we can access the array by the head number 1..n, instead of 0..(n-1).
 * Element [0] of the arrays is unused.  Used with ta_status_debug().
 */
#define MAX_HEADS 2
/* MAX_PATH_LEN is defined in ltx_lib.h */
typedef struct struct_DEBUG_STATUS {
    int             debug_session;
    char            debug_tp[MAX_PATH_LEN];
    unsigned short  debug_id;
    } DEBUG_STATUS;


/* Constant to be used with ta_printer() to set the current printer to be the
 * same as the the default site printer.
 */
#define DEFAULT_SITE_PRINTER "default_site_printer"

/* Structure to hold tester printer status, for use with ta_status_printer() */
#define MAX_PRINTER_LEN 255
typedef struct struct_PRINTER_STATUS {
    char tester[MAX_PRINTER_LEN+1];
    char site[MAX_PRINTER_LEN+1];
    } PRINTER_STATUS;

/* Structures used when querying the free memory in the tester with ta_mem_stats() */
typedef struct struct_TC_MEM_BLOCK {
    EVXA_ULONG start_address;
    EVXA_ULONG end_address;
    } TC_MEM_BLOCK;

typedef struct struct_TC_MEM_STATS {
    EVXA_LONG block_size;
    EVXA_ULONG ltx_os_usage_size;
    EVXA_ULONG free_mem;
    EVXA_ULONG largest_free_block_size;
    TC_MEM_BLOCK *physical_blocks;
    TC_MEM_BLOCK *free_blocks;
    short         physical_block_count;
    short         free_block_count;
    } TC_MEM_STATS;

typedef struct{
    INT    type;      /* type of the partial powerup (e.g. POWER_HDWR_CRATE, POWER_HDWR_TH) */
    BOOL   inv;       /* whether to redo inventory */
    WORD   crate_num; /* crate to powerup if individual crate is selected */
}POWER_HDWR;

typedef struct struct_TC_STATUS {
    EVXA_LONG     power;
    EVXA_LONG     os;
    EVXA_LONG     running;
    EVXA_LONG     debugging;
    EVXA_LONG     locked;
    EVXA_LONG     enable_timeouts;
    short   tc_timeout;
    short   dbus_timeout;    
    } TC_STATUS;

} // namespace FAMODULE