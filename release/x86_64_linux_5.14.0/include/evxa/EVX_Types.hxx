//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// EVX_Types.hxx 
//
//      This header file contains enVision data types.
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 02-07-23  phud      Added EVX_ENVISION_UNLOADED state notification.
// 00-12-21  vas       Added EVX_VX4
// 00-04-28  alam      Added explicit numbers to EVX_Tool for UIC and other Programers
// 99-09-15  JHJ       LTXun04604: Added Enhanced Test Tool.
// 10-05-14  tasatrya  Added DmdTestStatus, TestExecType, IoMsgType
//
//////////////////////////////////////////////////////////////////////
#ifndef EVX_TYPES_HXX
#define EVX_TYPES_HXX

#pragma once

#include <string>
#include <list>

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
enum EVX_PROGRAM_STATE : uint32_t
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
    int          selected; // This acts as a boolean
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

#endif
