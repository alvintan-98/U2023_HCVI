/*****************************************************************************************

  Copyright (C) LTX Corp. 2008 ALL RIGHTS RESERVED

  Module : EVX_TypeString.cxx
  Purpose: Provides string values for EVX types.

  History:
	2008.10.16 - Michael Holman
		-Original
*****************************************************************************************/

#include "EVX_TypeString.hxx"
using namespace std;


// struct for doing text lookups
struct text_lookup_entry
{
	int 		code;
	const char* text;
};
const int END_TBL = -1;

ostream& operator <<(ostream& ost, const ProgramControlBinInfoStruct* v)
{
	ost << "ProgramControlBinInfoStruct:\n";
    for (int i = 0; i < v->d_no_bin_objs; ++i)
    {   ost << "\tname =" << v->d_bin_name[i]
            << "; type =" << v->d_bin_type[i]
            << "; count=" << v->d_bin_count[i]
            << "; hwbin=" << v->d_hwbin[i]
            << "; swbin=" << v->d_swbin[i]
            << endl;
    }
    return ost;
}

ostream& operator <<(ostream& ost, const WAIT_MODE v)
{
	return ost << "EVXA::" << (v == EVXA::WAIT ? "WAIT" : "NO_WAIT");
}

ostream& operator <<(ostream& ost, const DISPLAY_MODE v)
{
	return ost << "EVXA::" << (v == EVXA::DISPLAY ? "DISPLAY" : "NO_DISPLAY");
}

ostream& operator <<(ostream& ost, const EVX_OBJMAN_ABORT_TYPE v)
{
    const char* name;
    switch (v)
    {
        case EVX_OBJMAN_ABORT_SAVE   : name = "EVX_OBJMAN_ABORT_SAVE"; break;    // Abort for save actions 
        case EVX_OBJMAN_ABORT_TIMECAL: name = "EVX_OBJMAN_ABORT_TIMECAL"; break; // Abort for timing cal actions.
        case EVX_OBJMAN_ABORT_MAX    : name = "EVX_OBJMAN_ABORT_MAX"; break;
        default                      : name = "EVX_OBJMAN_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_CONVERT_USER_MODE v)
{
    const char* name;
    switch (v)
    {
        case EVX_CONVERT_PERIOD_ADDERS  : name = "EVX_CONVERT_PERIOD_ADDERS"; break;
        case EVX_CONVERT_ALL_BASE_PERIOD: name = "EVX_CONVERT_ALL_BASE_PERIOD"; break;
        default                         : name = "EVX_CONVERT_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_PROCESS_HEALTH_STATE v)
{
    const char* name;
    switch (v)
    {
        case EVX_PROCESS_IDLE      : name = "EVX_PROCESS_IDLE"; break;
        case EVX_PROCESS_NOT_IDLE  : name = "EVX_PROCESS_NOT_IDLE"; break;
        case EVX_PROCESS_NOT_HUNG  : name = "EVX_PROCESS_NOT_HUNG"; break;
        case EVX_PROCESS_AT_BREAKPT: name = "EVX_PROCESS_AT_BREAKPT"; break;
        case EVX_PROCESS_AT_ERROR  : name = "EVX_PROCESS_AT_ERROR"; break;
        case EVX_PROCESS_WAIT_SEM  : name = "EVX_PROCESS_WAIT_SEM"; break;
        case EVX_PROCESS_AT_INPUT  : name = "EVX_PROCESS_AT_INPUT"; break;
        case EVX_PROCESS_MAYBE_HUNG: name = "EVX_PROCESS_MAYBE_HUNG"; break;
        case EVX_PROCESS_UNKNOWN   : name = "EVX_PROCESS_UNKNOWN"; break;
        case EVX_PROCESS_CRASH     : name = "EVX_PROCESS_CRASH"; break;
        case EVX_PROCESS_HUNG      : name = "EVX_PROCESS_HUNG"; break;
        case EVX_PROCESS_END_STATE : name = "EVX_PROCESS_END_STATE"; break;
        default                    : name = "EVX_PROCESS_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EV_IO_TYPE v)
{
    const char* name;
    switch (v)
    {
        case EV_IO_TYPE_BEGIN     : name = "EV_IO_TYPE_BEGIN"; break;
        case EV_IO_TYPE_XTERM     : name = "EV_IO_TYPE_XTERM"; break;
        case EV_IO_TYPE_EMACS     : name = "EV_IO_TYPE_EMACS"; break;
        case EV_IO_TYPE_PRINTER   : name = "EV_IO_TYPE_PRINTER"; break;
        case EV_IO_TYPE_FILE      : name = "EV_IO_TYPE_FILE"; break;
        case EV_IO_TYPE_DATAVIEWER: name = "EV_IO_TYPE_DATAVIEWER"; break; /* talk to dataView */
        case EV_IO_TYPE_TLI       : name = "EV_IO_TYPE_TLI"; break;        /* OSI transport level interface - virtual circuit */
        case EV_IO_TYPE_UTLI      : name = "EV_IO_TYPE_UTLI"; break;       /* OSI TLI - datagram */
        case EV_IO_TYPE_SOCKET    : name = "EV_IO_TYPE_SOCKET"; break;     /* tcp stream socket */
        case EV_IO_TYPE_USOCKET   : name = "EV_IO_TYPE_USOCKET"; break;    /* UNIX datagram socket */
        case EV_IO_TYPE_STREAM    : name = "EV_IO_TYPE_STREAM"; break;     /* stream with device driver */
        case EV_IO_TYPE_END       : name = "EV_IO_TYPE_END"; break;
        default                   : name = "EV_IO_TYPE_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EV_IO_FLUSH v)
{
    const char* name;
    switch (v)
    {
        case EV_IO_FLUSH_BEGIN  : name = "EV_IO_FLUSH_BEGIN"; break;
        case EV_IO_FLUSH_TEST   : name = "EV_IO_FLUSH_TEST"; break;     /* end of test */
        case EV_IO_FLUSH_LOT    : name = "EV_IO_FLUSH_LOT"; break;      /* end of lot */
        case EV_IO_FLUSH_DUT    : name = "EV_IO_FLUSH_DUT"; break;      /* end of device */
        case EV_IO_FLUSH_WAFER  : name = "EV_IO_FLUSH_WAFER"; break;    /* end of wafer */
        case EV_IO_FLUSH_SUMMARY: name = "EV_IO_FLUSH_SUMMARY"; break;  /* summary? */
        case EV_IO_FLUSH_END    : name = "EV_IO_FLUSH_END"; break;
        default                 : name = "EV_IO_FLUSH_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_EXPR_DISPLAY_MODE v)
{
    const char* name;
    switch (v)
    {
        case EVX_SHOW_EXPRESSION : name = "EVX_SHOW_EXPRESSION"; break;
        case EVX_SHOW_VALUE      : name = "EVX_SHOW_VALUE"; break;
        case EVX_SHOW_MULTI_VALUE: name = "EVX_SHOW_MULTI_VALUE"; break;
        case EVX_SHOW_MULTI_RANGE: name = "EVX_SHOW_MULTI_RANGE"; break;
        default                  : name = "EVX_SHOW_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_SUMMARY_TYPE v)
{
    const char* name;
    switch (v)
    {
        case EVX_UpdateFinal   : name = "EVX_UpdateFinal"; break;
        case EVX_UpdateBreakout: name = "EVX_UpdateBreakout"; break;
        case EVX_ClearPartial  : name = "EVX_ClearPartial"; break;
        case EVX_ClearFinal    : name = "EVX_ClearFinal"; break;
        default                : name = "EVX_SUMMARY_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_LOT_TYPE_SUMMARY v)
{
    const char* name;
    switch (v)
    {
        case EVX_SUBLOT_SUMMARY: name = "EVX_SUBLOT_SUMMARY"; break;
        case EVX_LOT_SUMMARY   : name = "EVX_LOT_SUMMARY"; break;
        default                : name = "EVX_LOT_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_Filter v)
{
    const char* name;
    switch (v)
    {
        case EVX_FilterOn         : name = "EVX_FilterOn"; break;
        case EVX_FilterOff        : name = "EVX_FilterOff"; break;
        case EVX_FilterFail       : name = "EVX_FilterFail"; break;
        case EVX_FilterTrigger    : name = "EVX_FilterTrigger"; break;
        case EVX_FilterFailFunWave: name = "EVX_FilterFailFunWave"; break;
        case EVX_FilterFailFunPat : name = "EVX_FilterFailFunPat"; break;
        default                   : name = "EVX_Filter_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_FlowPolicy v)
{
    const char* name;
    switch (v)
    {
        case EVX_FlowPolicyFastBin        : name = "EVX_FlowPolicyFastBin"; break;
        case EVX_FlowPolicyRunToEnd       : name = "EVX_FlowPolicyRunToEnd"; break;
        case EVX_FlowPolicyOverrideFails  : name = "EVX_FlowPolicyOverrideFails"; break;
        case EVX_FlowPolicyOverrideTrigger: name = "EVX_FlowPolicyOverrideTrigger"; break;
        default                           : name = "EVX_FlowPolicy_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_OPERATION_MODE v)
{
    const char* name;
    switch (v)
    {
        case INVALID_OPERATION_MODE : name = "INVALID_OPERATION_MODE"; break;
        case EVX_PRODUCTION_MODE    : name = "EVX_PRODUCTION_MODE"; break;
        case EVX_ENGINEERING_MODE   : name = "EVX_ENGINEERING_MODE"; break;
        default                     : name = "EVX_OPERATION_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_PERFORMANCE_STATE v)
{
    const char* name;
    switch (v)
    {
        case EVX_PerformanceParameter            : name = "EVX_PerformanceParameter"; break;
        case EVX_PerformanceOverrideConfiguration: name = "EVX_PerformanceOverrideConfiguration"; break;
        case EVX_PerformanceFlownodeSpecs        : name = "EVX_PerformanceFlownodeSpecs"; break;
        case EVX_PerformanceUseStoredStates      : name = "EVX_PerformanceUseStoredStates"; break;
        case EVX_PerformancePseqCache            : name = "EVX_PerformancePseqCache"; break;
        case EVX_PerformanceTpaLoadFlag          : name = "EVX_PerformanceTpaLoadFlag"; break;
        default                                  : name = "EVX_PERFORMANCE_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_COMMENT_TYPE v)
{
    const char* name;
    switch (v)
    {
        case EVX_CommentProgramHeader        : name = "EVX_CommentProgramHeader"; break; 
        case EVX_CommentProgramComment       : name = "EVX_CommentProgramComment"; break; 
        case EVX_CommentDatalogHeader        : name = "EVX_CommentDatalogHeader"; break; 
        case EVX_CommentDatalogComment       : name = "EVX_CommentDatalogComment"; break; 
        case EVX_CommentSummaryHeader        : name = "EVX_CommentSummaryHeader"; break; 
        case EVX_CommentSummaryComment       : name = "EVX_CommentSummaryComment"; break; 
        case EVX_CommentInitializationHeader : name = "EVX_CommentInitializationHeader"; break; 
        case EVX_CommentInitializationComment: name = "EVX_CommentInitializationComment"; break;
        default                              : name = "EVX_COMMENT_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_ACTIVEOBJECT_TYPE v)
{
    const char* name;
    switch (v)
    {
        case EVX_ActiveAdapter   : name = "EVX_ActiveAdapter"; break;
        case EVX_ActiveBinmap    : name = "EVX_ActiveBinmap"; break;
        case EVX_ActiveFlow      : name = "EVX_ActiveFlow"; break;
        case EVX_ActiveTrigger   : name = "EVX_ActiveTrigger"; break;
        case EVX_ActiveWafer     : name = "EVX_ActiveWafer"; break;
        case EVX_ActivePatternMap: name = "EVX_ActivePatternMap"; break;
        case EVX_ActiveLimitTable: name = "EVX_ActiveLimitTable"; break;
        default                  : name = "EVX_ACTIVEOBJECT_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_PROFILER_MODE v)
{
    const char* name;
    switch (v)
    {
        case EVX_PROFILER_OFF      : name = "EVX_PROFILER_OFF"; break;
        case EVX_PROFILER_AUTOMATIC: name = "EVX_PROFILER_AUTOMATIC"; break;
        case EVX_PROFILER_MANUAL   : name = "EVX_PROFILER_MANUAL"; break;
        case EVX_PROFILER_TEST     : name = "EVX_PROFILER_TEST"; break;
        case EVX_PROFILER_PROGRAM  : name = "EVX_PROFILER_PROGRAM"; break;
        case EVX_PROFILER_LAST     : name = "EVX_PROFILER_LAST"; break;
        default                    : name = "EVX_PROFILER_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_TESTID_TYPE v)
{
    const char* name;
    switch (v)
    {
        case EVX_CurrentTestID  : name = "EVX_CurrentTestID"; break;
        case EVX_MajorID        : name = "EVX_MajorID"; break;
        case EVX_MinorID        : name = "EVX_MinorID"; break;
        case EVX_TestIDConcatStr: name = "EVX_TestIDConcatStr"; break;
        case EVX_GeneratorStr   : name = "EVX_GeneratorStr"; break;
        default                 : name = "EVX_TESTID_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_TESTID_INT_TYPE v)
{
    const char* name;
    switch (v)
    {
        case EVX_CurrentIntTestID  : name = "EVX_CurrentIntTestID"; break;
        case EVX_IntMajorID        : name = "EVX_IntMajorID"; break;
        case EVX_IntMinorID        : name = "EVX_IntMinorID"; break;
        case EVX_NextMajorIDdefault: name = "EVX_NextMajorIDdefault"; break;
        case EVX_GetMajorIDdefault : name = "EVX_GetMajorIDdefault"; break;
        default                    : name = "EVX_TESTID_INT_UNKNOWN"; break;
    }
    return ost << name;
}

ostream& operator <<(ostream& ost, const EVX_TESTID_INTEGERMODE v)
{
    const char* name;
    switch (v)
    {
        case EVX_Concat     : name = "EVX_Concat"; break;
        case EVX_Add        : name = "EVX_Add"; break;
        case EVX_IllegalMode: name = "EVX_IllegalMode"; break;
        default             : name = "EVX_TESTID_INTEGERMODE_UNKNOWN"; break;
    }
    return ost << name;
}


ostream& operator <<(ostream& ost, const EVXAStatus v)
{
    const char* name;
    switch (v)
    {
        case EVXA::OK: name = "OK"; break;
        case EVXA::UNKNOWN_COMMAND: name = "UNKNOWN_COMMAND"; break;
        case EVXA::BAD_REPLY: name = "BAD_REPLY"; break;
        case EVXA::BAD_TC_DATA: name = "BAD_TC_DATA"; break;
        case EVXA::BAD_INDEX: name = "BAD_INDEX"; break;
        case EVXA::NOT_EXIST: name = "NOT_EXIST"; break;
        case EVXA::NO_NICIF: name = "NO_NICIF"; break;
        case EVXA::CONNECT_NOT_ALLOW: name = "CONNECT_NOT_ALLOW"; break;
        case EVXA::CONNECTION_TIMEDOUT: name = "CONNECTION_TIMEDOUT"; break;
        case EVXA::CONNECTION_RESET: name = "CONNECTION_RESET"; break;
        case EVXA::DEBUG_SESSION: name = "DEBUG_SESSION"; break;
        case EVXA::FILE_NOT_OPEN: name = "FILE_NOT_OPEN"; break;
        case EVXA::ILLEGAL_VAL: name = "ILLEGAL_VAL"; break;
        case EVXA::BAD_STATUS: name = "BAD_STATUS"; break;
        case EVXA::MULT_PROGS: name = "MULT_PROGS"; break;
        case EVXA::NEED_STRUCTURE: name = "NEED_STRUCTURE"; break;
        case EVXA::LOAD_FAILED: name = "LOAD_FAILED"; break;
        case EVXA::PROGRAM_LOADED: name = "PROGRAM_LOADED"; break;
        case EVXA::NO_PROGRAM_LOADED: name = "NO_PROGRAM_LOADED"; break;
        case EVXA::SAVE_FAILED: name = "SAVE_FAILED"; break;
        case EVXA::PROGRAM_RUNNING: name = "PROGRAM_RUNNING"; break;
        case EVXA::SET_SIGHANDLER_ERR: name = "SET_SIGHANDLER_ERR"; break;
        case EVXA::TC_IS_BOOTING: name = "TC_IS_BOOTING"; break;
        case EVXA::TC_IS_BUSY: name = "TC_IS_BUSY"; break;
        case EVXA::TC_IS_DOWN: name = "TC_IS_DOWN"; break;
        case EVXA::MODEVAR_NO_EXIST: name = "MODEVAR_NO_EXIST"; break;
        case EVXA::UNIX_ERR: name = "UNIX_ERR"; break;
        case EVXA::EVXIO_ERR: name = "EVXIO_ERR"; break;
        case EVXA::FILE_NOT_FOUND: name = "FILE_NOT_FOUND"; break;
        case EVXA::FILE_NOT_EXECUTABLE: name = "FILE_NOT_EXECUTABLE"; break;
        case EVXA::FORK_FAILED: name = "FORK_FAILED"; break;
        case EVXA::RECONNECT_FAILED: name = "RECONNECT_FAILED"; break;
        case EVXA::NO_LTXHOME: name = "NO_LTXHOME"; break;
        case EVXA::UNKNOWN_TOOL: name = "UNKNOWN_TOOL"; break;
        case EVXA::NO_WINDOW_ID: name = "NO_WINDOW_ID"; break;
        case EVXA::OBJECT_DOWN: name = "OBJECT_DOWN"; break;
        case EVXA::NO_ENVIF: name = "NO_ENVIF"; break;
        case EVXA::NAME_TOO_LONG: name = "NAME_TOO_LONG"; break;
        case EVXA::ILLEGAL_NULL_PTR: name = "ILLEGAL_NULL_PTR"; break;
        case EVXA::OUT_OF_MEMORY: name = "OUT_OF_MEMORY"; break;
        case EVXA::NO_MV_NAME: name = "NO_MV_NAME"; break;
        case EVXA::UNKNOWN_MV_TYPE: name = "UNKNOWN_MV_TYPE"; break;
        case EVXA::NO_MODEVARS: name = "NO_MODEVARS"; break;
        case EVXA::NO_MV_VALUE: name = "NO_MV_VALUE"; break;
        case EVXA::PARSE_ERROR: name = "PARSE_ERROR"; break;
        case EVXA::MV_TYPE_MISMATCH: name = "MV_TYPE_MISMATCH"; break;
        case EVXA::INVALID_MV_DATA: name = "INVALID_MV_DATA"; break;
        case EVXA::CANNOT_SET_ARRAY: name = "CANNOT_SET_ARRAY"; break;
        case EVXA::NO_LTX: name = "NO_LTX"; break;
        case EVXA::PUTENV_FAILED: name = "PUTENV_FAILED"; break;
        case EVXA::ILLEGAL_NOTIFICATION_SOCKET_ID: name = "ILLEGAL_NOTIFICATION_SOCKET_ID"; break;
        case EVXA::NOTIFICATION_REGISTRATION_FAILED: name = "NOTIFICATION_REGISTRATION_FAILED"; break;
        case EVXA::NOTIFICATION_UNREGISTRATION_FAILED: name = "NOTIFICATION_UNREGISTRATION_FAILED"; break;
        case EVXA::EXPRESSION_REGISTRATION_FAILED: name = "EXPRESSION_REGISTRATION_FAILED"; break;
        case EVXA::EXPRESSION_UNREGISTRATION_FAILED: name = "EXPRESSION_UNREGISTRATION_FAILED"; break;
        case EVXA::OBJECT_REGISTRATION_FAILED: name = "OBJECT_REGISTRATION_FAILED"; break;
        case EVXA::OBJECT_UNREGISTRATION_FAILED: name = "OBJECT_UNREGISTRATION_FAILED"; break;
        case EVXA::CANNOT_APPEND_VAR: name = "CANNOT_APPEND_VAR"; break;
        case EVXA::KILL_FAILED: name = "KILL_FAILED"; break;
        case EVXA::OPEN_FAILED: name = "OPEN_FAILED"; break;
        case EVXA::LOCKF_FAILED: name = "LOCKF_FAILED"; break;
        case EVXA::POPEN_FAILED: name = "POPEN_FAILED"; break;
        case EVXA::UNLOAD_FAILED: name = "UNLOAD_FAILED"; break;
        case EVXA::FILE_NOT_READABLE: name = "FILE_NOT_READABLE"; break;
        case EVXA::INVALID_PRINTER: name = "INVALID_PRINTER"; break;
        case EVXA::NO_PRINTER: name = "NO_PRINTER"; break;
        case EVXA::ILLEGAL_EXPR_VALUE: name = "ILLEGAL_EXPR_VALUE"; break;
        case EVXA::ILLEGAL_EXPR_TYPE: name = "ILLEGAL_EXPR_TYPE"; break;
        case EVXA::ILLEGAL_FAIL_ALARM: name = "ILLEGAL_FAIL_ALARM"; break;
        case EVXA::ILLEGAL_SAMPLE: name = "ILLEGAL_SAMPLE"; break;
        case EVXA::NO_FILE_NAME: name = "NO_FILE_NAME"; break;
        case EVXA::FOPEN_FAILED: name = "FOPEN_FAILED"; break;
        case EVXA::SELECT_FAILED: name = "SELECT_FAILED"; break;
        case EVXA::SYSTEM_FAILED: name = "SYSTEM_FAILED"; break;
        case EVXA::NO_CLIENTS_CONNECTED: name = "NO_CLIENTS_CONNECTED"; break;
        case EVXA::NO_SUCH_CLIENT: name = "NO_SUCH_CLIENT"; break;
        case EVXA::ILLEGAL_STREAM: name = "ILLEGAL_STREAM"; break;
        case EVXA::ILLEGAL_OBJECT: name = "ILLEGAL_OBJECT"; break;
        case EVXA::TOO_FEW_ARGS: name = "TOO_FEW_ARGS"; break;
        case EVXA::TESTER_NOT_RESET: name = "TESTER_NOT_RESET"; break;
        case EVXA::TESTER_MEMORY_NOT_CLEARED: name = "TESTER_MEMORY_NOT_CLEARED"; break;
        case EVXA::UNKNOWN_DISPLAY_MODE_TYPE: name = "UNKNOWN_DISPLAY_MODE_TYPE"; break;
        case EVXA::UNKNOWN_FILTER_TYPE: name = "UNKNOWN_FILTER_TYPE"; break;
        case EVXA::BAD_CLIENT_NAME: name = "BAD_CLIENT_NAME"; break;
        case EVXA::FILE_EXISTS: name = "FILE_EXISTS"; break;
        case EVXA::BACKUP_OK: name = "BACKUP_OK"; break;
        case EVXA::BACKUP_FAILED: name = "BACKUP_FAILED"; break;
        case EVXA::NO_DATAVIEWER: name = "NO_DATAVIEWER"; break;
        case EVXA::SUNTC_NOT_RUN: name = "SUNTC_NOT_RUN"; break;
        case EVXA::ABORT_LOAD_FAILED: name = "ABORT_LOAD_FAILED"; break;
        case EVXA::PROGRAM_NOT_READY: name = "PROGRAM_NOT_READY"; break;
        default: name = "EVXAStatus_UNKNOWN"; break;
    }
    return ost << "EVXA::" << name;
}

ostream& operator <<(ostream& ost, const EVX_LOTINFO_TYPE v)
{
    const char* name;
    switch (v)
    {
        case EVX_LotDevice            : name = "EVX_LotDevice"; break; 
        case EVX_LotNextSerial        : name = "EVX_LotNextSerial"; break;
        case EVX_LotLotID             : name = "EVX_LotLotID"; break;
        case EVX_LotSublotID          : name = "EVX_LotSublotID"; break;
        case EVX_LotLotState          : name = "EVX_LotLotState"; break;
        case EVX_LotLotStatus         : name = "EVX_LotLotStatus"; break;
        case EVX_LotLotDescription    : name = "EVX_LotLotDescription"; break;
        case EVX_LotProductID         : name = "EVX_LotProductID"; break;
        case EVX_LotFabricationID     : name = "EVX_LotFabricationID"; break;
        case EVX_LotWaferID           : name = "EVX_LotWaferID"; break;
        case EVX_LotProberHandlerID   : name = "EVX_LotProberHandlerID"; break;
        case EVX_LotUser              : name = "EVX_LotUser"; break;
        case EVX_LotStartTime         : name = "EVX_LotStartTime"; break;
        case EVX_LotOperator          : name = "EVX_LotOperator"; break;
        case EVX_LotShift             : name = "EVX_LotShift"; break;
        case EVX_LotHead              : name = "EVX_LotHead"; break;
        case EVX_LotTestMode          : name = "EVX_LotTestMode"; break;
        case EVX_LotProtectionCode    : name = "EVX_LotProtectionCode"; break;
        case EVX_LotCommandMode       : name = "EVX_LotCommandMode"; break;
        case EVX_LotTcName            : name = "EVX_LotTcName"; break;
        case EVX_LotTesterType        : name = "EVX_LotTesterType"; break;
        case EVX_LotFileName          : name = "EVX_LotFileName"; break;
        case EVX_LotFileNameRev       : name = "EVX_LotFileNameRev"; break;
        case EVX_LotSystemName        : name = "EVX_LotSystemName"; break;
        case EVX_LotTargetName        : name = "EVX_LotTargetName"; break;
        case EVX_LotTestPhase         : name = "EVX_LotTestPhase"; break;
        case EVX_LotTestTemp          : name = "EVX_LotTestTemp"; break;
        case EVX_LotUserText          : name = "EVX_LotUserText"; break;
        case EVX_LotAuxDataFile       : name = "EVX_LotAuxDataFile"; break;
        case EVX_LotPackage           : name = "EVX_LotPackage"; break;
        case EVX_LotDateCode          : name = "EVX_LotDateCode"; break;
        case EVX_LotTestFacility      : name = "EVX_LotTestFacility"; break;
        case EVX_LotTestFloor         : name = "EVX_LotTestFloor"; break;
        case EVX_LotOperFreq          : name = "EVX_LotOperFreq"; break;
        case EVX_LotTestSpecName      : name = "EVX_LotTestSpecName"; break;
        case EVX_LotTestSpecRev       : name = "EVX_LotTestSpecRev"; break;
        case EVX_LotActiveFlowName    : name = "EVX_LotActiveFlowName"; break;
        case EVX_LotTestSetup         : name = "EVX_LotTestSetup"; break;
        case EVX_LotDesignRev         : name = "EVX_LotDesignRev"; break;
        case EVX_LotEngrLotId         : name = "EVX_LotEngrLotId"; break;
        case EVX_LotRomCode           : name = "EVX_LotRomCode"; break;
        case EVX_LotTesterSerNum      : name = "EVX_LotTesterSerNum"; break;
        case EVX_LotSupervisor        : name = "EVX_LotSupervisor"; break;
        case EVX_LotDispCode          : name = "EVX_LotDispCode"; break;
        case EVX_LotExecDesc          : name = "EVX_LotExecDesc"; break;
        case EVX_LotHandlerType       : name = "EVX_LotHandlerType"; break;
        case EVX_LotCardType          : name = "EVX_LotCardType"; break;
        case EVX_LotCardId            : name = "EVX_LotCardId"; break;
        case EVX_LotLoadBrdType       : name = "EVX_LotLoadBrdType"; break;
        case EVX_LotLoadBrdId         : name = "EVX_LotLoadBrdId"; break;
        case EVX_LotDIBType           : name = "EVX_LotDIBType"; break;
        case EVX_LotActiveLoadBrdName : name = "EVX_LotActiveLoadBrdName"; break;
        case EVX_LotIfCableType       : name = "EVX_LotIfCableType"; break;
        case EVX_LotIfCableId         : name = "EVX_LotIfCableId"; break;
        case EVX_LotContactorType     : name = "EVX_LotContactorType"; break;
        case EVX_LotContactorId       : name = "EVX_LotContactorId"; break;
        case EVX_LotLaserType         : name = "EVX_LotLaserType"; break;
        case EVX_LotLaserId           : name = "EVX_LotLaserId"; break;
        case EVX_LotExtEquipType      : name = "EVX_LotExtEquipType"; break;
        case EVX_LotExtEquipId        : name = "EVX_LotExtEquipId"; break;
        case EVX_LotFabWaferId        : name = "EVX_LotFabWaferId"; break;
        case EVX_LotFabWaferFrame     : name = "EVX_LotFabWaferFrame"; break;
        case EVX_LotWaferMask         : name = "EVX_LotWaferMask"; break;
        case EVX_LotWaferUserDesc     : name = "EVX_LotWaferUserDesc"; break;
        case EVX_LotActiveWaferMapName: name = "EVX_LotActiveWaferMapName"; break;
        default                       : name = "EVX_Lot_UNKNOWN"; break;
    }
    return ost << name;
}




