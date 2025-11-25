
/* ***************************************************************************
    Copyright (C) LTX 1993.  All rights reserved.

    File: ev_enum.cxx

    Created:  Ivy Chow   Oct. 4, 1993

    Purpose: This file intents to contain all enums that enVision objects
        use them internally and customer uses them externally.
       
        Their Name functions are also included here to translate the enum to
        char string for display purposes. 


    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    16-08-95 JWY Added Calibration object
    04-09-97 RST Added EXEC_AUTOPROFILER enum in the ev_action name.
    04-21-97 JCP Added EV_CENTRAL_END_LOAD_TP and EXEC_END_LOAD_TP
    09-27-97 RST Added EXEC_DLL_METHOD enum in the ev_action name.
    12-03-98 JT  Added EV_EXPR_OBJECT in ev_type_name
    
   ***************************************************************************/
#include <stdio.h>
#include <tr_typedefs.h>
#include <ev_enum.hxx>

extern const char *EV_Name_ev_action(int);

const char *unknown = "UNKNOWN";

static struct {
    EV_TESTPROGSTATE state;
    const char *name;
} tp_names[] = {

    { EV_TP_LOADING, "Loading" },
    { EV_TP_RELEASING, "Releasing" },
    { EV_TP_READY, "Ready" },
    { EV_TP_RUNNING, "Running" },
    { EV_TP_BREAK, "Break" },
    { EV_TP_RESET, "Resetting" },
    { EV_TP_ABORT, "Abort" },
    { EV_TP_SAVING, "Saving" },
    { EV_TP_QUITTING, "Quitting" },
    { EV_TP_DELETING, "Deleting" },
    { EV_TP_CALIBRATING, "FocusCal" },
    { EV_TP_PATLOADING, "Loading Pattern" },
    { EV_TP_RESOLVING, "Resolving Timing" },
    { EV_TP_CT_LINKING, "Linking Cal Tables" },
    { EV_TP_CALFILE_LOAD, "Loading Calfile" },
    { EV_TP_CALFILE_SAVE, "Saving Calfile" },
    { EV_TP_TRANSLATING, "Translating Patterns" },
    { EV_TP_VALIDATING, "Validating Test Program" },
    { EV_TP_CADENCE_BREAK, "At Source BreakPoint" },
    { EV_TP_LIBCOMPILING, "Building Libraries" },
    { EV_TP_PATCOMPILING, "Building Patterns" },
    { EV_TP_BREAK_FAULT, "Fault" },
    { EV_TP_END, "Unknown" }
};                


static struct {
    EV_LOT_TEST test_lot;
    const char *name;
} test_lot_name[] = {
    { EV_NEW_TEST, "New Test" },
    { EV_RETEST, "Retest" },
    { EV_UNKNOWN_TEST,"Unknown" }
};

static struct {
    EV_LOT_BURN burn_lot;
    const char *name;
} burn_lot_name[] = {
    { EV_PRE_BURN, "Pre Burn" },
    { EV_POST_BURN, "Post Burn" },
    { EV_UNKNOWN_BURN, "Unknown" }
};

static struct {
    EV_FILTER_TYPE filter;
    const char *name;
} filter_name[] = {
    {EV_FILTER_ON, "FilterOn"},
    {EV_FILTER_FAIL_ONLY, "FailOnly"},
    {EV_FILTER_AS_TRIG, "AsTriggered"},
    {EV_FILTER_OFF, "FilterOff"},
    {EV_FILTER_FAIL_FUNPAT, "FuncPattern"},
    {EV_FILTER_FAIL_FUNWAV, "FuncWaveform"},
    {EV_FILTER_LAST_TYPE, "unknown"}
};

static struct {
    DLOG_FREQ freq;
    const char* name;
} freq_name[] = {
  {EV_FREQ_SESSION, "Session"},
  {EV_FREQ_LOT, "Lot"},
  {EV_FREQ_SUBLOT, "SubLot"},
  {EV_FREQ_WAFER, "Wafer"},
  {EV_FREQ_UNKNOWN, "unknown"}
};

static struct {
    EV_SELECT_ACTIVE_TP rule;
    const char *name;
} select_name[] = {
    {EV_MOST_RECENT,  "MOST_RECENT"},
    {EV_FIRST_REGISTERED,   "EV_FIRST_REGISTERED"},
    {EV_ALL_ON,       "EV_ALL_ON"},
    {EV_ALL_OFF,       "EV_ALL_OFF"},
    {EV_DEFAULT_ONLY,  "EV_DEFAULT_ONLY"}
};

const char *EV_Name_TP_State(EV_TESTPROGSTATE state)
{
    if (state < 0 || state >= EV_TP_END)
       return unknown;
    return tp_names[state].name;
}


const char *EV_Name_Lot_Test(EV_LOT_TEST test_lot)
{
    if (test_lot < 0 || test_lot >= EV_UNKNOWN_TEST)
        return unknown;
    return test_lot_name[test_lot].name;
}

const char *EV_Name_Lot_Burn(EV_LOT_BURN burn_lot)
{
    if (burn_lot < 0 || burn_lot >= EV_UNKNOWN_BURN)
        return unknown;
    return burn_lot_name[burn_lot].name;
}

const char *EV_Name_Trigger_Filter(EV_FILTER_TYPE filter)
{
    if (filter < 0 || filter > EV_FILTER_LAST_TYPE)
       return unknown;
    else return filter_name[filter].name; 
}

const char *EV_Name_Trigger_Freq(DLOG_FREQ freq)
{
    if (freq < 0 || freq > EV_FREQ_UNKNOWN)
       return unknown;
    else return freq_name[freq].name; 
}

// following enums are defined in tr_typedefs.h
static struct {
    ev_type type;
    const char *name;
} ev_type_name[] = {
    { EV_BEGIN_TYPES, "EV_BEGIN_TYPES" },
    { EV_LOADBOARD, "EV_LOADBOARD" },
    { EV_PIN_GROUP, "EV_PIN_GROUP" },
    { EV_LEVELS, "EV_LEVELS" },
    { EV_PATTERN_GROUP, "EV_PATTERN_GROUP" },
    { EV_SPEC, "EV_SPEC" },
    { EV_FLOW, "EV_FLOW" },
    { EV_PARAM, "EV_PARAM" },
    { EV_PIN_TYPE, "EV_PIN_TYPE" },
    { EV_TEST_OPTIONS, "EV_TEST_OPTIONS" },
    { EV_PLOT, "EV_PLOT" },
    { EV_RESERVED_WORD, "EV_RESERVED_WORD" },
    { EV_MID_TEST_METHOD, "EV_MID_TEST_METHOD" },
    { EV_MASK, "EV_MASK" },
    { EV_TRIGGER, "EV_TRIGGER" },
    { EV_PIN, "EV_PIN" },
    { EV_ICON, "EV_ICON" },
    { EV_LOG, "EV_LOG" },
    { EV_PAT_SEQ, "EV_PAT_SEQ" },
    { EV_TEST_PROG, "EV_TEST_PROG" },     // 23
    { EV_AXIS, "EV_AXIS" },
    { EV_WFCAPTURE, "EV_WFCAPTURE" },
    { EV_THREAD, "EV_THREAD" },
    { EV_ZIPPER, "EV_ZIPPER" },
    { EV_HARDWARE, "EV_HARDWARE" },
    { EV_SEARCH, "EV_SEARCH" },
    { EV_MID_USER_FUNC, "EV_MID_USER_FUNC" },
    { EV_MID_DLOG_FORMAT, "EV_MID_DLOG_FORMAT" },
    { EV_MID_EXT_INTF, "EV_MID_EXT_INTF" },
    { EV_NULL_SYMBOL, "EV_NULL_SYMBOL" },
    { EV_TI_PATTERN, "EV_TI_PATTERN" },
    { EV_PATTERN_LV, "EV_PATTERN_LV" },
    { EV_WAVEFORM_TABLE, "EV_WAVEFORM_TABLE" },
    { EV_MICRO_FLOW, "EV_MICRO_FLOW" },
    { EV_SIGNAL_HEADER, "EV_SIGNAL_HEADER" },
    { EV_WFC_TABLE, "EV_WFC_TABLE" },
    { EV_EXTINTF, "EV_EXTINTF" },           // 45
    { EV_WAFER_DESCRIPTOR, "EV_WAFER_DESCRIPTOR" },
    { EV_NEW_FLOW, "EV_NEW_FLOW" },
    { EV_SUBFLOW, "EV_SUBFLOW" },
    { EV_SHARED_SUBFLOW, "EV_SHARED_SUBFLOW" },
    { EV_FLOWNODE, "EV_FLOWNODE" },
    { EV_SHARED_FLOWNODE, "EV_SHARED_FLOWNODE" },
    { EV_BIN, "EV_BIN" },
    { EV_PIN_STATE, "EV_PIN_STATE" }, 
    { EV_BIN_MAP, "EV_BIN_MAP" },
    { EV_SUSPEND, "EV_SUSPEND" },
    { EV_MARGIN, "EV_MARGIN" },
    { EV_EXPR_CONTEXT, "EV_EXPR_CONTEXT" },
    { EV_CALIBRATION, "EV_CALIBRATION" },
    { EV_MEMORY_DESCRIPTOR , "EV_MEMORY_DESCRIPTOR" },
    { EV_MEMORY_BITMAP , "EV_MEMORY_BITMAP" },
    { EV_CONNECTION_SETUP , "EV_CONNECTION_SETUP" },
    { EV_EXPR_OBJECT, "EV_EXPR_OBJECT" },
    { EV_EXTERNAL_REF, "EV_EXTERNAL_REF" },
    { EV_PATTERN_MAP, "EV_PATTERN_MAP" },
    { EV_ETEST, "EV_ETEST" },
    { EV_PATTERN_DEBUG, "EV_PATTERN_DEBUG" },
    { EV_MSD_OBJ, "EV_MSD_OBJ" },
    { EV_GDT, "EV_GDT" },
    { EV_CTEST, "EV_CTEST" },
    { EV_PAT_SETUP, "EV_PAT_SETUP" },
    { EV_TIMESET, "EV_TIMESET" },
    { EV_WAVEFORM_FORMAT, "EV_WAVEFORM_FORMAT" },
    { EV_ALIAS_MAP, "EV_ALIAS_MAP" },
    { EV_SYNC_REFERENCE, "EV_SYNC_REFERENCE" },
    { EV_UTEST, "EV_UTEST" },
    { EV_MID_TM_FAMILY, "EV_MID_TM_FAMILY" },
    { EV_MID_FUNC_DESCRIPTOR, "EV_MID_FUNC_DESCRIPTOR" },
    { EV_MID_DATALOG_METHOD, "EV_MID_DATALOG_METHOD" },
    { EV_FUNCTION_CALL, "EV_FUNCTION_CALL" },
    { EV_APPL_LIB, "EV_APPL_LIB" },
    { EV_BREAKPOINT, "EV_BREAKPOINT" },
    { EV_LIMIT_TABLE, "EV_LIMIT_TABLE" },   
    { EV_LIMIT_STRUCT, "EV_LIMIT_STRUCT" },
    { EV_SERMAP, "EV_SERMAP" },
    { EV_TESTGROUP, "EV_TESTGROUP" },
    { EV_CTESTGROUP, "EV_CTESTGROUP" },
    { EV_UWAVEFORM_TABLE, "EV_UWAVEFORM_TABLE" },
    { EV_FORMAT_SET, "EV_FORMAT_SET" },
    { EV_IMM_MODE, "EV_IMM_MODE" },
    { EV_SHMOO, "EV_SHMOO" },
    { EV_DEVICE_SETUP, "EV_DEVICE_SETUP" },

    { EV_END_TYPES, "EV_END_TYPES" },


    { EV_WAVEFORM_CELL, "EV_WAVEFORM_CELL" },
    { EV_END_VALUES, "EV_END_VALUES" }
};

static struct {
    ev_action action;
    const char *name;
} ev_action_name[] = {
    { EV_BEGIN_ACTIONS, "EV_BEGIN_ACTIONS" },
    { EV_RENAME, "EV_RENAME" },
    { EV_DELETE, "EV_DELETE" },
    { EV_CHANGE, "EV_CHANGE" },
    { EV_CURSOR_CHANGE, "EV_CURSOR_CHANGE" },
    { EV_QUIT, "EV_QUIT" },
    { EV_GLOBAL_REFRESH, "EV_GLOBAL_REFRESH" },
    { EV_KEY_PRESS, "EV_KEY_PRESS" },
    { EV_QUEUED_EVENTS, "EV_QUEUED_EVENTS" },
    { EV_OBJECT_NEW, "EV_OBJECT_NEW" },
    { EV_OBJECT_DEL, "EV_OBJECT_DEL" },
    { EV_CHANGE_USER_MODE, "EV_CHANGE_USER_MODE" },
    { EV_EXPR_ATTR_CHANGE, "EV_EXPR_ATTR_CHANGE" },
    { EV_INTERTOOL, "EV_INTERTOOL" },
    { EV_START_OF_WAFER, "EV_START_OF_WAFER" },
    { EV_END_OF_WAFER, "EV_END_OF_WAFER" },
    { EV_START_OF_LOT, "EV_START_OF_LOT" },
    { EV_END_OF_LOT, "EV_END_OF_LOT" },
    { EV_DISPLAY_SITE_CHANGE, "EV_DISPLAY_SITE_CHANGE" },
    { EV_LOADED_SITE_CHANGE, "EV_LOADED_SITE_CHANGE"},
    { EV_ENABLED_SITE_CHANGE, "EV_ENABLED_SITE_CHANGE"},
    { EV_SELECTED_SITE_CHANGE, "EV_SELECTED_SITE_CHANGE"},
    { EV_BREAKPOINT_CHANGE, "EV_BREAKPOINT_CHANGE" },
    { EV_GET_ENG_LICENSE, "EV_GET_ENG_LICENSE" },
    { EV_REL_ENG_LICENSE, "EV_REL_ENG_LICENSE" },
    { EV_GET_TM_LICENSE, "EV_GET_TM_LICENSE" },
    { EV_REL_TM_LICENSE, "EV_REL_TM_LICENSE" },
    { EV_CHANGE_LICENSE, "EV_CHANGE_LICENSE" },
    { EV_NOTIFY_LICENSE, "EV_NOTIFY_LICENSE" },
    { EV_START, "EV_START" },
    { EV_QUITTING, "EV_QUITTING" },
    { EV_DISCONNECT, "EV_DISCONNECT" },
    { EV_SWITCH_TP, "EV_SWITCH_TP" },
    { EV_END_SWITCH_TP, "EV_END_SWITCH_TP" },
    { EV_LOAD_TP, "EV_LOAD_TP" },
    { EV_END_LOAD_TP, "EV_END_LOAD_TP" },
    { EV_SAVE_TP, "EV_SAVE_TP" },
    { EV_END_SAVE_TP, "EV_END_SAVE_TP" },
    { EV_START_OF_TEST, "EV_START_OF_TEST" },
    { EV_END_OF_TEST, "EV_END_OF_TEST" },
    { EV_RESET, "EV_RESET" },
    { EV_END_RESET, "EV_END_RESET" },
    { EV_DELETING_TP, "EV_DELETING_TP" },
    { EV_TP_DELETE, "EV_TP_DELETE" },
    { EV_RELEASE_RESOURCE, "EV_RELEASE_RESOURCE" },
    { EV_ERROR_REPORT, "EV_ERROR_REPORT" },
    { EV_CENTRAL_LOAD, "EV_CENTRAL_LOAD" },
    { EV_CENTRAL_SAVE, "EV_CENTRAL_SAVE" },
    { EV_CENTRAL_RELEASE, "EV_CENTRAL_RELEASE" },
    { EV_CENTRAL_SWITCH, "EV_CENTRAL_SWITCH" },
    { EV_CENTRAL_DELETE, "EV_CENTRAL_DELETE" },
    { EV_CENTRAL_QUIT, "EV_CENTRAL_QUIT" },
    { EV_CENTRAL_DOTEST, "EV_CENTRAL_DOTEST" },
    { EV_CENTRAL_DORETEST, "EV_CENTRAL_DORETEST" },
    { EV_CENTRAL_DORESET, "EV_CENTRAL_DORESET" },
    { EV_CENTRAL_MID, "EV_CENTRAL_MID" },
    { EV_CENTRAL_SPAWN_OT, "EV_CENTRAL_SPAWN_OT" },
    { EV_CENTRAL_SPAWN_EXEC, "EV_CENTRAL_SPAWN_EXEC" },
    { EV_CENTRAL_KILL_EXEC, "EV_CENTRAL_KILL_EXEC" },
    { EV_CENTRAL_EXEC, "EV_CENTRAL_EXEC" },
    { EV_CENTRAL_EIMID_CHANGE, "EV_CENTRAL_EIMID_CHANGE" },
    { EV_WINDOW_NOTIFY, "EV_WINDOW_NOTIFY" },
    { EV_TESTPROG_AOA, "EV_TESTPROG_AOA" },
    { EV_NULL_RPC, "EV_NULL_RPC" },
    { EV_BAD_PROGNO, "EV_BAD_PROGNO" },
    { EV_BAD_RPC, "EV_BAD_RPC" },
    { EV_FOREMAN_QUIT, "EV_FOREMAN_QUIT" },
    { EV_INTRD_REGISTER, "EV_INTRD_REGISTER" },
    { EV_INTRD_UNREGISTER, "EV_INTRD_UNREGISTER" },
    { EV_INTRD_TABLE, "EV_INTRD_TABLE" },
    { EV_INTRD_ADD, "EV_INTRD_ADD" },
    { EV_INTRD_REMOVE, "EV_INTRD_REMOVE" },
    { EXEC_OBJECT, "EXEC_OBJECT" },
    { EXEC_CONTINUE, "EXEC_CONTINUE" },
    { EXEC_RESET, "EXEC_RESET" },
    { EXEC_BREAK_DEBUG, "EXEC_BREAK_DEBUG" },
    { EXEC_PCBB_READ, "EXEC_PCBB_READ" },
    { EXEC_PCBB_WRITE, "EXEC_PCBB_WRITE" },
    { EXEC_PRELOAD, "EXEC_PRELOAD" },
    { EXEC_QDIAG, "EXEC_QDIAG" },
    { EXEC_HWDRIVER, "EXEC_HWDRIVER" },
    { EXEC_HWTOOL, "EXEC_HWTOOL" },
    { EXEC_GDTTOOL, "EXEC_GDTTOOL" },
    { EXEC_FLOWNODE, "EXEC_FLOWNODE" },
    { EXEC_HW_RESET, "EXEC_HW_RESET" },
    { EXEC_DELETE_TPO, "EXEC_DELETE_TPO" },
    { EXEC_DELETE_TPA, "EXEC_DELETE_TPA" },
    { EXEC_OUTPUT_CHANGE, "EXEC_OUTPUT_CHANGE" },
    { EXEC_DLMID_CHANGE, "EXEC_DLMID_CHANGE" },
    { EXEC_START_PROGRAM_LOAD, "EXEC_START_PROGRAM_LOAD" },
    { EXEC_PROGRAM_LOAD, "EXEC_PROGRAM_LOAD" },
    { EXEC_PROGRAM_UNLOAD, "EXEC_PROGRAM_UNLOAD" },
    { EXEC_START_OF_WAFER, "EXEC_START_OF_WAFER" },
    { EXEC_END_OF_WAFER, "EXEC_END_OF_WAFER" },
    { EXEC_START_OF_LOT, "EXEC_START_OF_LOT" },
    { EXEC_END_OF_LOT, "EXEC_END_OF_LOT" },
    { EXEC_SUMMARY, "EXEC_SUMMARY" },
    { EXEC_SAVE_CALFILE, "EXEC_SAVE_CALFILE" },
    { EXEC_RESTORE_CALFILE, "EXEC_RESTORE_CALFILE" },
    { EXEC_PARAM_CHECK, "EXEC_PARAM_CHECK" },
    { EXEC_MF_PARAM_CHECK, "EXEC_MF_PARAM_CHECK" },
    { EXEC_MF_START_AT_INDEX, "EXEC_MF_START_AT_INDEX" },
    { EXEC_MF_SINGLE_ROW, "EXEC_MF_SINGLE_ROW" },
    { EXEC_RECAPTURE_RTLS, "EXEC_RECAPTURE_RTLS"},
    { EXEC_RECALIBRATION, "EXEC_RECALIBRATION" },
    { EXEC_USERCAL_LINK, "EXEC_USERCAL_LINK" },
    { EXEC_CONFIG_UPDATE, "EXEC_CONFIG_UPDATE" },
    { EXEC_PLOT_RESTORE, "EXEC_PLOT_RESTORE" },
    { EXEC_DELETE_METHOD_PTR, "EXEC_DELETE_METHOD_PTR" },
    { EXEC_FOREMAN, "EXEC_FOREMAN" },
    { EXEC_EIMID_CHANGE, "EXEC_EIMID_CHANGE" },
    { EXEC_EXTINTF_INPUT, "EXEC_EXTINTF_INPUT" },
    { EXEC_EXTINTF_UPDATE, "EXEC_EXTINTF_UPDATE" },
    { EXEC_FOREMAN_GENERIC, "EXEC_FOREMAN_GENERIC" },
    { EXEC_FLOW_ENTRYPOINT, "EXEC_FLOW_ENTRYPOINT" },
    { EXEC_FLOW_ENTRYPOINT_WITH_RESET, "EXEC_FLOW_ENTRYPOINT_WITH_RESET" },
    { EV_SRC_DEBUG_ON, "EV_SRC_DEBUG_ON" },
    { EV_SRC_DEBUG_OFF, "EV_SRC_DEBUG_OFF" },
    { EV_SRC_DEBUG_BREAK, "EV_SRC_DEBUG_BREAK" },
    { EXEC_UNISON_IDE, "EXEC_UNISON_IDE" },
    { EXEC_FUNCTION_CALL, "EXEC_FUNCTION_CALL" },
    { PREPARE_RECORD_FFF, "PREPARE_RECORD_FFF" },
    { SAVE_FFF, "SAVE_FFF" },
    { TERMINATE_RECORD_FFF, "TERMINATE_RECORD_FFF" },
    { LOAD_UDS_SETUP_XMLFILES, "LOAD_UDS_SETUP_XMLFILES" },
    { LOAD_UDS_SETUPLIST, "LOAD_UDS_SETUPLIST" },
    { UNLOAD_UDS_LIBRARY, "UNLOAD_UDS_LIBRARY" },
    { EXEC_SMC_COMMAND, "EXEC_SMC_COMMAND" },
    { EXEC_UNISON_DEBUG_DUMP, "EXEC_UNISON_DEBUG_DUMP" },
    { EXEC_TEST_FLOW_ENTRYPOINT, "EXEC_TEST_FLOW_ENTRYPOINT" },
    { EXEC_PATTERN_TRANSLATE, "EXEC_PATTERN_TRANSLATE" },
    { EXEC_GENERIC_PATTERN_TRANSLATE, "EXEC_GENERIC_PATTERN_TRANSLATE" },
    { EXEC_GENERIC_PATTERN_TRANSLATE_VEC, "EXEC_GENERIC_PATTERN_TRANSLATE_VEC" },
    { EV_FOREMAN_RECONNECT, "EV_FOREMAN_RECONNECT" },
    { EXEC_AUTOPROFILER, "EXEC_AUTOPROFILER" },
    { EV_CENTRAL_END_LOAD_TP, "EV_CENTRAL_END_LOAD_TP" },
    { EXEC_END_LOAD_TP, "EXEC_END_LOAD_TP" },
    { EXEC_EXPR_ACTION, "EXEC_EXPR_ACTION" },
    { EV_COMPOUND_MSG, "EV_COMPOUND_MSG" },
    { EXEC_DLL_METHOD, "EXEC_DLL_METHOD" },
    { EXEC_CUSTOM_ACTION, "EXEC_CUSTOM_ACTION" },
    { EXEC_BUILD_CADENCE_MID, "EXEC_BUILD_CADENCE_MID" },
    { EXEC_CONNECT_SOCKET, "EXEC_CONNECT_SOCKET" },
    { EXEC_EXTINTF_COMMAND, "EXEC_EXTINTF_COMMAND" },
    { EXEC_EXTINTF_DATA, "EXEC_EXTINTF_DATA" },
    { EXEC_TMS_PACKET, "EXEC_TMS_PACKET" },
    { EXEC_BEFORE_CAL_DONE, "EXEC_BEFORE_CAL_DONE" },
    { EXEC_AFTER_CAL_DONE, "EXEC_AFTER_CAL_DONE" },
    { EXEC_DIE, "EXEC_DIE" },
    { EXEC_TRANSLATE_UTEST_ASCII, "EXEC_TRANSLATE_UTEST_ASCII" },
    { EXEC_TRANSLATE_TESTGROUP_ASCII, "EXEC_TRANSLATE_TESTGROUP_ASCII" },
    { EXEC_LOAD_SEARCH_PATH_LIBS, "EXEC_LOAD_SEARCH_PATH_LIBS" },
    { EXEC_PATTERN_SETUP, "EXEC_PATTERN_SETUP" },
    { EXEC_REMOVE_DATALOG, "EXEC_REMOVE_DATALOG" },
    { EXEC_SHMOO_CLEANUP, "EXEC_SHMOO_CLEANUP" },
    { EXEC_DESTRUCT_PATTERN, "EXEC_DESTRUCT_PATTERN" },       // sbadalya 157757 06-01-2015
    { EXEC_DESTRUCT_PATTERNLV, "EXEC_DESTRUCT_PATTERNLV" },   // sbadalya 157757 06-01-2015
    { EXEC_REMAP_PATTERN, "EXEC_REMAP_PATTERN" },
    { EXEC_OBJECT_PROCESSOR, "EXEC_OBJECT_PROCESSOR" },
    { EXEC_DUMP_VSA, "EXEC_DUMP_VSA" },
    { EXEC_UNISON_VERIFY_PATTERN, "EXEC_UNISON_VERIFY_PATTERN"},
    { EV_PAT_FIND_STATUS, "EV_PAT_FIND_STATUS" },
    { EV_END_ACTIONS, "EV_END_ACTIONS" }
};

static char buffer[8];
const char *EV_Name_ev_action(int action)
{
    
    if (action < EV_END_VALUES && action > 0 && ev_type_name[action].type == action)
       return ev_type_name[action].name;
    else if (action > EV_END_VALUES && action < EV_END_ACTIONS &&
       ev_action_name[action - EV_BEGIN_ACTIONS].action == action)
       return ev_action_name[action-EV_END_VALUES].name;
    else {
       sprintf(buffer," %d ",action);
       return buffer;
    }
}


