/*  cex_sts.h   -   include file defining CEX status returns
 *
 *             Copyright 1991, LTX Corporation, Westwood, MA
 *                      All rights reserved.
 */
/* Revision History
 * 
 *  93-Sep-09   RTP     fixed typo in CEX_UNKNOWNOPT_M
 *  22-may-93   sherryl Added minibug functionality error messages.
 *  01-16-91    jfs     Created.
 */ 

#ifndef CEX_STS_H
/* ignore */
#define CEX_STS_H 
/* end_ignore */


#define CEX_UNIMPL_CMD      (CEX_STS + 0x0001)
#define CEX_UNIMPL_CMD_M    "Unimplemented command (ltx/cex)"
#define CEX_ILLEGAL_CMD     (CEX_STS + 0x0002)
#define CEX_ILLEGAL_CMD_M   "Illegal command (ltx/cex)"
#define CEX_NO_MVNAME       (CEX_STS + 0x0003)
#define CEX_NO_MVNAME_M     "Missing mode variable name (ltx/cex)"
#define CEX_NO_PGMNAME      (CEX_STS + 0x0004)
#define CEX_NO_PGMNAME_M    "Missing test program name (ltx/cex)"
#define CEX_NEED_ONOFF_SWITCH  (CEX_STS + 0x0005)
#define CEX_NEED_ONOFF_SWITCH_M "\"on\" or \"off\" required (ltx/cex)"
#define CEX_NO_FILT_CNT     (CEX_STS + 0x0006)
#define CEX_NO_FILT_CNT_M   "filter count required (ltx/cex)"
#define CEX_UNKNOWN_SW      (CEX_STS + 0x0007)
#define CEX_UNKNOWN_SW_M    "unrecognized switch (ltx/cex)"
#define CEX_NO_MV_VAL       (CEX_STS + 0x0008)
#define CEX_NO_MV_VAL_M     "unrecognized mode variable value (ltx/cex)"
#define CEX_ILL_VAL         (CEX_STS + 0x0009)
#define CEX_ILL_VAL_M       "illegal value found (ltx/cex)"
#define CEX_NO_TEST_NAME    (CEX_STS + 0x000a)
#define CEX_NO_TEST_NAME_M  "no test name pattern specified (ltx/cex)"
#define CEX_NO_SET_ARRAYS   (CEX_STS + 0x000b)
#define CEX_NO_SET_ARRAYS_M "Sorry.  Mode arrays cannot be set (ltx/cex)"
#define CEX_CANT_OPEN_FILE  (CEX_STS + 0x000c)
#define CEX_CANT_OPEN_FILE_M   "Can't open file (ltx/cex)"
#define CEX_NO_PRINTERNAME  (CEX_STS + 0x000d)
#define CEX_NO_PRINTERNAME_M    "Missing printer name (ltx/cex)"
#define CEX_INVALID_PRINTER     (CEX_STS + 0x000e)
#define CEX_INVALID_PRINTER_M   "(ltx/cex) Printer name not found"
#define CEX_CANT_SET_PRINTER    (CEX_STS + 0x000f)
#define CEX_CANT_SET_PRINTER_M  "Unable to set printer (ltx/cex)" 
#define CEX_TOO_MANY_ARGS       (CEX_STS + 0x0010)
#define CEX_TOO_MANY_ARGS_M     "Too many arguments on line (ltx/cex)" 
#define CEX_FILE_NAME_MISSING   (CEX_STS + 0x0011)
#define CEX_FILE_NAME_MISSING_M "File name missing (ltx/cex)" 
#define CEX_MISSING_VAL         (CEX_STS + 0x0012)
#define CEX_MISSING_VAL_M       "value missing (ltx/cex)"
#define CEX_UNEXPECTED_REPLY    (CEX_STS + 0x0013)
#define CEX_UNEXPECTED_REPLY_M  "unexpected reply (ltx/cex)"
#define CEX_LINE_TOO_LONG        (CEX_STS + 0x0014)
#define CEX_LINE_TOO_LONG_M      "command line too long (ltx/cex)" 
#define CEX_FORCE_NOT_ALLOWED   (CEX_STS + 0x0015)
#define CEX_FORCE_NOT_ALLOWED_M "Force option not allowed with this command (ltx/cex)" 
#define CEX_NOWAIT_NOT_ALLOWED  (CEX_STS + 0x0016)
#define CEX_NOWAIT_NOT_ALLOWED_M "No wait option not allowed with this command (ltx/cex)" 
#define CEX_SWITCH_ERROR        (CEX_STS + 0x0017)
#define CEX_SWITCH_ERROR_M     " CEX switch error (ltx/cex)" 
#define CEX_MEMORY_ERROR        (CEX_STS + 0x0018)
#define CEX_MEMORY_ERROR_M     " CEX memory allocation error (ltx/cex)" 
#define CEX_OPTION_ERROR        (CEX_STS + 0x0019)
#define CEX_OPTION_ERROR_M     " CEX option error (ltx/cex)" 
#define CEX_UNKNOWN_OPT         (CEX_STS + 0x001a)
#define CEX_UNKNOWN_OPT_M      " CEX unknown option error (ltx/cex)" 
#define CEX_OBSOLETE_CMD        (CEX_STS + 0x001b)
#define CEX_OBSOLETE_CMD_M     " CEX obsolete command (ltx/cex)"

#endif /* CEX_STS_H */
