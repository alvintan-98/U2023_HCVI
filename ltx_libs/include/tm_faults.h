/*
 *  This header file is the property of LTX Corporation.
 *          Copyright 1987, LTX Corporation
 *
 * tm_faults.h -- Contains fault codes index's to the fault_table for tm's.
 *                Must be included when using 'tm_alarms.h' or
 *                tm_sys_alarms.h
 *
 *  Revision History:
 *
 *  98-02-03	pk	add TM FFT faults
 *  04/13/94    JEC     SPR 4992, partial. change message for TM_OUT_OF_MEMORY to be
 *                      more descriptive.
 *  04/28/92    pk      fix message spelling errors found by Alan LaFleur
 *  03-19-92    FLB     Added TM_LOGIC_ERR to allow the toolbox to fault driver coding
 *                          errors in a generic manner.
 *  05-03-90    ejg     Updates for microtek compiler
 *  05-27-88    pbr     Initial creation from tm_sts_offset.h.
 *  07-01-88    jez     Made compatable with Create_sts tool
 */
/*     tm_tbox's generic Fault Error Codes  */

TM_BAD_EVENT           
TM_BAD_NORMAL_MODE     
TM_BAD_COMMAND         
TM_BAD_COOKIE          
TM_BAD_OPCODE_FOUND
TM_BAD_HANDSHAKE       
TM_PANIC               
TM_BAD_BANK            
TM_PM_EVENT_FAIL       
TM_BAD_LCL_VAR          
TM_BAD_LCL_LST         
TM_BAD_STORED_STATE    
TM_ALARMED_STATE       
TM_BAD_ADDRESS         
TM_BAD_LIST2           
TM_ILLEGAL_TIMER_READ
TM_OUT_OF_MEMORY
TM_BUS_ERROR
TM_ADR_ERROR
TM_NO_ACTIVE_HEAD
TM_BAD_USE_STATES
TM_BAD_USE_DYN_MEM
TM_MATH_OVERFLOW
TM_MATH_UNDERFLOW
    /* 
     * The next error code is used as a generic error where the toolbox detects
     * something wrong which can only be the driver's fault.
     */
TM_LOGIC_ERR
TM_FAST_FFT_NO_SINE_TABLES
TM_FFT_BAD_LENGTH
TM_BAD_HEAD_NUMBER
TM_BAD_IU_NAME
TM_STRING_TOO_LONG
TM_BASELINE_OVERFLOW

/*     tm_tbox's generic fault Error Messages  */

TM_BAD_EVENT_M          "bad event number (ltx/tm)"  
TM_BAD_NORMAL_MODE_M    "bad normal mode command (ltx/tm)"
TM_BAD_COMMAND_M        "bad command mode command (ltx/tm)"
TM_BAD_COOKIE_M         "bad cookie mode command (ltx/tm)"
TM_BAD_OPCODE_FOUND_M   "illegal operation requested (intern/tm)"
TM_BAD_HANDSHAKE_M      "bad tc-tm communication handshake (intern/tm)"
TM_PANIC_M              "software panic - oops (intern/tm)"
TM_BAD_BANK_M           "illegal controller number (ltx/tm)"
TM_PM_EVENT_FAIL_M      "failed pm ram - event test (intern/tm)"
TM_BAD_LCL_VAR_M        "illegal tm variable id (intern/tm)"
TM_BAD_LCL_LST_M        "illegal local list id (intern/tm)"
TM_BAD_STORED_STATE_M   "illegal stored state id (intern/tm)"
TM_ALARMED_STATE_M      "attempt to store a state with active alarms (ltx/tm)"
TM_BAD_ADDRESS_M        "illegal read or write address (intern/tm)"
TM_BAD_LIST2_M          "local list id too big (intern/tm)"
TM_ILLEGAL_TIMER_READ_M "timer must be stopped to be read (intern/tm)"
TM_OUT_OF_MEMORY_M      "out of allocatable processor memory (intern/tm)"
TM_BUS_ERROR_M          "Received a Processor BUS ERROR (ltx/tm)"
TM_ADR_ERROR_M          "Received a Processor ADDRESS ERROR (ltx/tm)"
TM_NO_ACTIVE_HEAD_M     "No active head received (ltx/tm)"
TM_BAD_USE_STATES_M     "Stored states number exceeded allowed total (ltx/tm)"
TM_BAD_USE_DYN_MEM_M    "Amount of dynamic memory exceeded allowed total (ltx/tm)"
TM_MATH_OVERFLOW_M      "math overflow (intern/tm)"
TM_MATH_UNDERFLOW_M     "math underflow (intern/tm)"
TM_LOGIC_ERR_M          "Error detected in driver's internal logic (intern/tm)"
TM_FAST_FFT_NO_SINE_TABLES_M    "Optimized FFT routine requires sine table initialization (intern/tm)"
TM_FFT_BAD_LENGTH_M     "FFT length must be a power of 2 (intern/tm)"
TM_BAD_HEAD_NUMBER_M    "The head number specified is not valid (ltx/tm)"
TM_BAD_IU_NAME_M        "The IU name specified is not valid (ltx/tm)"
TM_STRING_TOO_LONG_M    "The string input is too long (ltx/tm)"
TM_BASELINE_OVERFLOW_M  "This baseline entry exceeds baseline table memory (ltx/tm)"


