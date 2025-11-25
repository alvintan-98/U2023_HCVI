/*
**                 sms_faults.h
**
**  This header file is the property of LTX Corporation.
**
**          Copyright 1998, LTX Corporation
**
**
** sms_faults.h -- Contains fault codes index's to the fault_table for tm's.
**
**               NOTE: This file is only to be used by the tool that creates 
**                      sms_sts.blt.h header file.
**
**  Revision:
**  99-01-20    ll   Compiler faults added
**  98-01-20    bkd  Created.
*/

/* SMS's Fault Error Codes  */

/* Status code name    -- FAULT_INFO = <tc_flag value> */
/*                                       (see tm_flt.h) */

SMS_UNKNOWN_CALC                 -- FAULT_INFO = FLT_NO_RELOAD  
SMS_INV_EXEC_FUNC                -- FAULT_INFO = FLT_NO_RELOAD  
SMS_OUT_OF_MEM                   -- FAULT_INFO = FLT_NO_RELOAD  
SMS_VAR_EXISTS                   -- FAULT_INFO = FLT_NO_RELOAD  
SMS_UNKNOWN_VAR                  -- FAULT_INFO = FLT_NO_RELOAD
SMS_SMALL_ARRAY                  -- FAULT_INFO = FLT_NO_RELOAD
SMS_BAD_VAR_NAME                 -- FAULT_INFO = FLT_NO_RELOAD
SMS_BAD_MOD_NAME                 -- FAULT_INFO = FLT_NO_RELOAD
SMS_ALREADY_BEGAN                -- FAULT_INFO = FLT_NO_RELOAD
SMS_BEGIN_REQD                   -- FAULT_INFO = FLT_NO_RELOAD
SMS_UNKNOWN_PAT                  -- FAULT_INFO = FLT_NO_RELOAD
SMS_BAD_APK                      -- FAULT_INFO = FLT_NO_RELOAD
SMS_NO_SELECT                    -- FAULT_INFO = FLT_NO_RELOAD
SMS_UNKNOWN_REG                  -- FAULT_INFO = FLT_NO_RELOAD
SMS_COMPILER_ERR                 -- FAULT_INFO = FLT_NO_RELOAD
SMS_COMP_API_ERR                 -- FAULT_INFO = FLT_NO_RELOAD
SMS_SRC_CLK_OVERCONSTRAINT       -- FAULT_INFO = FLT_NO_RELOAD
SMS_MSR_CLK_OVERCONSTRAINT       -- FAULT_INFO = FLT_NO_RELOAD
SMS_BAD_SRC_CLK                  -- FAULT_INFO = FLT_NO_RELOAD
SMS_BAD_MSR_CLK                  -- FAULT_INFO = FLT_NO_RELOAD
SMS_MSR_UNPREPARED               -- FAULT_INFO = FLT_NO_RELOAD
SMS_SRC_UNPREPARED               -- FAULT_INFO = FLT_NO_RELOAD
SMS_DATA_UNAVAIL                 -- FAULT_INFO = FLT_NO_RELOAD
SMS_INVALID_FORCED_V             -- FAULT_INFO = FLT_NO_RELOAD
SMS_INVALID_SRC_CMODE            -- FAULT_INFO = FLT_NO_RELOAD
SMS_INVALID_MSR_CMODE            -- FAULT_INFO = FLT_NO_RELOAD
SMS_INVALID_ATTEN_VAL            -- FAULT_INFO = FLT_NO_RELOAD
SMS_FAILED_FLASH_ACCESS          -- FAULT_INFO = FLT_NO_RELOAD 
SMS_NOT_APPLICABLE_TO_HS         -- FAULT_INFO = FLT_NO_RELOAD 
SMS_NOT_APPLICABLE_TO_HR         -- FAULT_INFO = FLT_NO_RELOAD 
SMS_BAD_CHAN_LIST                -- FAULT_INFO = FLT_NO_RELOAD 
SMS_ILLEGAL_PAT                  -- FAULT_INFO = FLT_NO_RELOAD
SMS_UNKNOWN_LABEL                -- FAULT_INFO = FLT_NO_RELOAD
SMS_VAR_NAME_MISSING             -- FAULT_INFO = FLT_NO_RELOAD
SMS_MOD_NOT_FOUND                -- FAULT_INFO = FLT_NO_RELOAD
SMS_VAR_NOT_FOUND                -- FAULT_INFO = FLT_NO_RELOAD
SMS_INVALID_DATA_TYPE            -- FAULT_INFO = FLT_NO_RELOAD
SMS_BAD_COMMAND_SYNTAX           -- FAULT_INFO = FLT_NO_RELOAD
SMS_BAD_FIRST_IDX                -- FAULT_INFO = FLT_NO_RELOAD
SMS_FIRST_IDX_OUT_BOUNDS         -- FAULT_INFO = FLT_NO_RELOAD
SMS_BAD_SECOND_IDX               -- FAULT_INFO = FLT_NO_RELOAD
SMS_SECOND_IDX_OUT_BOUNDS        -- FAULT_INFO = FLT_NO_RELOAD
SMS_R_BRACKET_EXPECTED           -- FAULT_INFO = FLT_NO_RELOAD
SMS_MATH_BAD_FP_OPER             -- FAULT_INFO = FLT_RELOAD_DRVR
SMS_MATH_DIV_BY_ZERO             -- FAULT_INFO = FLT_RELOAD_DRVR
SMS_OTHER_PROG_EXCEPT            -- FAULT_INFO = FLT_RELOAD_DRVR
SMS_ANY_OTHER_EXCEPT             -- FAULT_INFO = FLT_RELOAD_DRVR
SMS_SIM_SIG_RCVD                 -- FAULT_INFO = FLT_RELOAD_DRVR
SMS_RUNTIME_SEQ_ERROR            -- FAULT_INFO = FLT_NO_RELOAD
SMS_HS_TH_INVALID_MSR            -- FAULT_INFO = FLT_NO_RELOAD
SMS_HS_TH_INVALID_SRC            -- FAULT_INFO = FLT_NO_RELOAD
SMS_INVALID_LABEL                -- FAULT_INFO = FLT_NO_RELOAD
SMS_MS_NEEDS_PINS                -- FAULT_INFO = FLT_NO_RELOAD
SMS_INVALID_ACTION_LINE          -- FAULT_INFO = FLT_NO_RELOAD
SMS_MISMATCHED_DATA_TYPE         -- FAULT_INFO = FLT_NO_RELOAD

/*     SMS's fault Error Messages  */

SMS_UNKNOWN_CALC_M               "unrecognized calc name (ltx/sms)"
SMS_INV_EXEC_FUNC_M              "ltx_function syntax error (ltx/sms)"
SMS_OUT_OF_MEM_M                 "not enough memory for requested operation (ltx/sms)"
SMS_VAR_EXISTS_M                 "variable already exists (ltx/sms)"
SMS_UNKNOWN_VAR_M                "unrecognized variable name (ltx/sms)"
SMS_SMALL_ARRAY_M                "destination array too small to hold all data (ltx/sms)"
SMS_BAD_VAR_NAME_M               "invalid variable name (ltx/sms)"
SMS_BAD_MOD_NAME_M               "invalid module name (ltx/sms)"
SMS_ALREADY_BEGAN_M              "already creating new module (ltx/sms)"
SMS_BEGIN_REQD_M                 "begin stmt required before module can be added (ltx/sms)"
SMS_UNKNOWN_PAT_M                "unrecognized pattern name (ltx/sms)"
SMS_BAD_APK_M                    "bad data in action packet (internal ltx/sms)"
SMS_NO_SELECT_M                  "unable to prepare because no waveforms are selected (ltx/sms)"
SMS_UNKNOWN_REG_M                "unrecognized register name (ltx/sms)"
SMS_COMPILER_ERR_M               "error detected by pattern compiler - see status page (ltx/sms)"
SMS_COMP_API_ERR_M               "error during pattern operation - see status page (ltx/sms)"
SMS_SRC_CLK_OVERCONSTRAINT_M     "unable to satisfy src clocking requirements (ltx/sms)"
SMS_MSR_CLK_OVERCONSTRAINT_M     "unable to satisfy msr clocking requirements (ltx/sms)"
SMS_BAD_SRC_CLK_M                "bad source clock selection (ltx/sms)"
SMS_BAD_MSR_CLK_M                "bad measure clock selection (ltx/sms)"
SMS_MSR_UNPREPARED_M             "no measure pattern is currently prepared (ltx/sms)"
SMS_SRC_UNPREPARED_M             "no source pattern is currently prepared (ltx/sms)"
SMS_DATA_UNAVAIL_M               "measurement data not available (ltx/sms)"
SMS_INVALID_FORCED_V_M           "invalid forced voltage specified (ltx/sms)"
SMS_INVALID_SRC_CMODE_M          "invalid source common mode offset specified (ltx/sms)"
SMS_INVALID_MSR_CMODE_M          "invalid measure common mode offset specified (ltx/sms)"
SMS_INVALID_ATTEN_VAL_M          "invalid source attenuation specified (ltx/sms)"
SMS_FAILED_FLASH_ACCESS_M        "write to analog board flash memory failed (ltx/sms)"
SMS_NOT_APPLICABLE_TO_HS_M       "requested action not applicable to HS hardware (ltx/sms)"
SMS_NOT_APPLICABLE_TO_HR_M       "requested action not applicable to HR hardware (ltx/sms)"
SMS_BAD_CHAN_LIST_M              "channel list to small for number of pins (internal ltx/sms)"
SMS_ILLEGAL_PAT_M                "pattern selected not allowed (ltx/sms)"
SMS_UNKNOWN_LABEL_M              "label not found in current pattern (ltx/sms)"
SMS_VAR_NAME_MISSING_M           "variable name missing (ltx/sms)"
SMS_MOD_NOT_FOUND_M              "module name has not been found (ltx/sms)"
SMS_VAR_NOT_FOUND_M              "variable has not been found (ltx/sms)"
SMS_INVALID_DATA_TYPE_M          "invalid data type (ltx/sms)"
SMS_BAD_COMMAND_SYNTAX_M         "bad command syntax (ltx/sms)" 
SMS_BAD_FIRST_IDX_M              "bad first index (ltx/sms)"
SMS_FIRST_IDX_OUT_BOUNDS_M       "first index out of bounds (ltx/sms)"
SMS_BAD_SECOND_IDX_M             "bad second index (ltx/sms)"
SMS_SECOND_IDX_OUT_BOUNDS_M      "second index out of bounds (ltx/sms)"
SMS_R_BRACKET_EXPECTED_M         "right bracket ']' expected (ltx/sms)"
SMS_MATH_BAD_FP_OPER_M           "FPU floating-point operand error (ltx/ppc603)"
SMS_MATH_DIV_BY_ZERO_M           "FPU divide by zero detected (ltx/ppc603)"
SMS_OTHER_PROG_EXCEPT_M          "PPC Program exception detected (ltx/ppc603)"
SMS_ANY_OTHER_EXCEPT_M           "PPC Usupported Exception (ltx/ppc603)"
SMS_SIM_SIG_RCVD_M               "internal error - simulator has been terminated (ltx/sms)"
SMS_RUNTIME_SEQ_ERROR_M          "sequence run-time error detected (ltx/sms)"
SMS_HS_TH_INVALID_MSR_M          "invalid Measure - Out of range for the Sampler (ltx/sms)"
SMS_HS_TH_INVALID_SRC_M          "invalid Source - Out of range for the Sampler (ltx/sms)"
SMS_INVALID_LABEL_M              "invalid or incorrectly formatted label specified (ltx/sms)"
SMS_MS_NEEDS_PINS_M              "multisite date requires a pin/pin list channel argument (ltx/sms)"
SMS_INVALID_ACTION_LINE_M        "invalid action line specified : valid range 1 - 8 (ltx/sms)"
SMS_MISMATCHED_DATA_TYPE_M       "wrong data type for this variable (ltx/sms)"
