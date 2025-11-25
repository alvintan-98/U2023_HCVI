/*
**  This header file is the property of LTX Corporation.
**          Copyright 1995, LTX Corporation
**
** sms_dist_faults.h -- Contains fault codes index's to the fault table for the 
**                  SMS_DIST driver
**
**  NOTE: This file is only to be used by the tool that creates the sms_dist_sts.h file.
**
** Revision History:
**  
**  00-01-28    pssm    SPR LTXun07345 - included faults SMS_DIST_BAD_SYNC_PORT and
**                      SMS_DIST_BAD_CHANNEL.
**  98-01-22    bkd     Created file.
*/

SMS_DIST_SMS_NOT_PRESENT
SMS_DIST_SMS_NOT_PRESENT_M  "SMS is required to execute this instruction (ltx/sms_dist)"

SMS_DIST_BAD_PM_LINE
SMS_DIST_BAD_PM_LINE_M      "invalid PM line (ltx/sms_dist)"

SMS_DIST_CLK_OVERCONSTRAINT 
SMS_DIST_CLK_OVERCONSTRAINT_M  "unable to satisfy all clocking requirements (ltx/sms_dist)"

SMS_DIST_BAD_FREQ
SMS_DIST_BAD_FREQ_M  "invalid sms local clock frequency (ltx/sms_dist)"

SMS_DIST_BAD_APK
SMS_DIST_BAD_APK_M  "bad data in action packet (internal ltx/sms_dist)"

SMS_DIST_UNKNOWN_REG
SMS_DIST_UNKNOWN_REG_M  "unrecognized register name (ltx/sms_dist)"

SMS_DIST_TIMEOUT
SMS_DIST_TIMEOUT_M   "timeout waiting for SMS completion (ltx/sms_dist)"

SMS_DIST_INV_EXEC_FUNC
SMS_DIST_INV_EXEC_FUNC_M  "ltx_function syntax error (ltx/sms_dist)"

SMS_DIST_NO_MASTER_CLKDIST
SMS_DIST_NO_MASTER_CLKDIST_M "master SMS clock distribution board not present"

SMS_DIST_BAD_SYNC_PORT
SMS_DIST_BAD_SYNC_PORT_M "invalid sync port number (ltx/sms_dist)"

SMS_DIST_INVALID_ACTION
SMS_DIST_INVALID_ACTION_M "invalid action number specified : valid range 1 - 8 (ltx/sms_dist)"
