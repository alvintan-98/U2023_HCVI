/* dlog_sts.h - contains status codes and messages for the dlog system
 */
/*
 *             Copyright 1986 - 1990, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */
/*
 *  Revision History:
 *
 *  95-10-25    sherryl - SPR 7355 - added codes for failure to write to summary files
 *  07-Jul-93   sherryl - added more codes in filter section for use with CEX
 *  20-Nov-92   sherryl - SPR 3521 - added DLOG_NO_DATA_IN_FILE      
 *  04-Sep-92   sherryl - added DLOG_BAD_PIN_NAME      
 *                        reorganized numbers for easier maintainability
 *  02-Sep-92   sherryl - changed text for DLOG_CHAN_NOT_IN_SITE1
 *  28-Aug-92   sherryl - added DLOG_KEY_NOT_PRESENT
 *  16-Dec-91   sherryl - corrected text for some error codes
 *  04-Nov-91   sherryl - added mailbox error codes
 *  18-Oct-91   sherryl - added filter error codes and included status.h
 *  30-Sep-91   sherryl - added summary error codes
 *  30-Aug-91   sherryl - added multisite error codes
 *  01-04-90    Dick    - added DLOG_BAD_DQF_DST
 */

/* At this time the file include/status.h is not double include proctected.
 * If DLOG_STS is NOT defined, include the status.h file.
 */
#ifndef DLOG_STS
#include <util/ltx_trans_path.h>
#endif 

#define DLOG_ERROR              (DLOG_STS + 0x0001)
#define DLOG_ERROR_M            "system error (ltx/dlog)" 
#define DLOG_ALREADY_EXISTS     (DLOG_STS + 0x0002)
#define DLOG_ALREADY_EXISTS_M   "file already exists (ltx/dlog)"
#define DLOG_BOF_ERROR          (DLOG_STS + 0x0003)
#define DLOG_BOF_ERROR_M        "illegal seek offset of 0 (ltx/dlog)"
#define DLOG_DIR_NOT_FOUND      (DLOG_STS + 0x0004)
#define DLOG_DIR_NOT_FOUND_M    "directory in pathname not found (ltx/dlog)"
#define DLOG_END_OF_FILE        (DLOG_STS + 0x0005)
#define DLOG_END_OF_FILE_M      "end of file (ltx/dlog)"
#define DLOG_INVALID_PATHNAME   (DLOG_STS + 0x0006)
#define DLOG_INVALID_PATHNAME_M "invalid pathname (ltx/dlog)"
#define DLOG_NAME_NOT_FOUND     (DLOG_STS + 0x0007)
#define DLOG_NAME_NOT_FOUND_M   "name not found (ltx/dlog)"
#define DLOG_NEVER_CLOSED       (DLOG_STS + 0x0008)
#define DLOG_NEVER_CLOSED_M     "system crash prevented close (ltx/dlog)"
#define DLOG_NO_MORE_STREAMS    (DLOG_STS + 0x0009)
#define DLOG_NO_MORE_STREAMS_M  "no more streams (ltx/dlog)"
#define DLOG_NO_RIGHTS          (DLOG_STS + 0x000a)
#define DLOG_NO_RIGHTS_M        "no rights to access object (ltx/dlog)"
#define DLOG_NOT_OPEN           (DLOG_STS + 0x000b)
#define DLOG_NOT_OPEN_M         "file not open (ltx/dlog)"
#define DLOG_UNIMPL_FOR_PADS    (DLOG_STS + 0x000c)
#define DLOG_UNIMPL_FOR_PADS_M  "not implemented for pads (intnl/dlog)"
#define DLOG_UNIMPL_FOR_OCS     (DLOG_STS + 0x000d)
#define DLOG_UNIMPL_FOR_OCS_M   "not implemented for ocs (intnl/dlog)"
#define DLOG_OCS_NOT_READY      (DLOG_STS + 0x000e)
#define DLOG_OCS_NOT_READY_M    "OCS not responding (intnl/dlog)"                                           
#define DLOG_INVALID_ACCESS     (DLOG_STS + 0x000f)
#define DLOG_INVALID_ACCESS_M   "invalid access type (ltx/dlog)"
#define DLOG_STR_TOO_LONG       (DLOG_STS + 0x0011)
#define DLOG_STR_TOO_LONG_M     "string truncated (ltx/dlog)"
#define DLOG_INVALID_CHAR       (DLOG_STS + 0x0012)
#define DLOG_INVALID_CHAR_M     "invalid character found (ltx/dlog)"
#define DLOG_ILLEGAL_OP         (DLOG_STS + 0x0014)
#define DLOG_ILLEGAL_OP_M       "illegal i/o operation (ltx/dlog)" 

#define DLOG_IN_USE             (DLOG_STS + 0x0015)
#define DLOG_IN_USE_M           "dlog already initialized (intnl/dlog)"
#define DLOG_ALREADY_REPORTING  (DLOG_STS + 0x0016) 
#define DLOG_ALREADY_REPORTING_M "dlog reporting already turned on for this object (ltx/dlog)" 
#define DLOG_NOT_REPORTING      (DLOG_STS + 0x0017) 
#define DLOG_NOT_REPORTING_M    "dlog reporting is not currently on for this object (ltx/dlog)" 
#define DLOG_RPT_STUCK_ON       (DLOG_STS + 0x0018)
#define DLOG_RPT_STUCK_ON_M     "failure to clear dlog reporting (intnl/dlog)"
            
#define DLOG_BAD_SIGNATURE      (DLOG_STS + 0x0019)
#define DLOG_BAD_SIGNATURE_M    "unrecognized dlog file signature (ltx/dlog)"
#define DLOG_OLD_VERSION        (DLOG_STS + 0x0020)
#define DLOG_OLD_VERSION_M      "obsolete dlog file format version (ltx/dlog)"
#define DLOG_BAD_FORMAT         (DLOG_STS + 0x0021)
#define DLOG_BAD_FORMAT_M       "incorrect dlog file format (ltx/dlog)"

#define DLOG_NO_DEF_PR          (DLOG_STS + 0x0022)
#define DLOG_NO_DEF_PR_M        "default printer link not found (ltx/dlog)"
      
#define DLOG_BAD_DQF_DST        (DLOG_STS + 0x0023)
#define DLOG_BAD_DQF_DST_M      "unsupported filter destination (intnl/dlog)"
#define DLOG_KEY_NOT_PRESENT    (DLOG_STS + 0x0024)
#define DLOG_KEY_NOT_PRESENT_M  "Requested key not present in record. (intnl/dlog)"

/* Summary error codes: 0x0050 - 0x005f */
#define DLOG_NO_SUMMARY_INFO         (DLOG_STS + 0x0050)
#define DLOG_NO_SUMMARY_INFO_M       "No data to summarize yet. (intnl/dlog)"
#define DLOG_CANT_OPN_SUMMARY_F      (DLOG_STS + 0x0051)
#define DLOG_CANT_OPN_SUMMARY_F_M    "Error opening summary file. (intnl/dlog)"
#define DLOG_ERROR_DURING_SUMMARY    (DLOG_STS + 0x0052)
#define DLOG_ERROR_DURING_SUMMARY_M  "Error during summary processing. (intnl/dlog)"
#define DLOG_CANT_OPN_SUMMARY_EACCES_F   (DLOG_STS + 0x0053)
#define DLOG_CANT_OPN_SUMMARY_EACCES_F_M "Error occured while writing summary file: Permission denied. (intnl/dlog)"
#define DLOG_CANT_OPN_SUMMARY_ENOENT_F   (DLOG_STS + 0x0054)
#define DLOG_CANT_OPN_SUMMARY_ENOENT_F_M "Error occured while writing summary file: No such file or directory. (intnl/dlog)"

/* Command error codes: 0x0060 - 0x006f */
#define DLOG_CMD_OBSOLETE            (DLOG_STS + 0x0060)
#define DLOG_CMD_OBSOLETE_M          "Requested dlog command is obsolete. (intnl/dlog)"
#define DLOG_MULTIPLE_HEADS          (DLOG_STS + 0x0061)
#define DLOG_MULTIPLE_HEADS_M        "The dlog server can handle only commands for 1 head. (intnl/dlog)"

/* File error codes: 0x0070 - 0x007f */
#define DLOG_ERROR_DURING_CLOSE      (DLOG_STS + 0x0070)
#define DLOG_ERROR_DURING_CLOSE_M    "Error occured while closing dlog file. (intnl/dlog)"
#define DLOG_ERROR_DURING_READ       (DLOG_STS + 0x0071)
#define DLOG_ERROR_DURING_READ_M     "Error occured while reading. (intnl/dlog)"
#define DLOG_ERROR_DURING_WRITE      (DLOG_STS + 0x0072)
#define DLOG_ERROR_DURING_WRITE_M    "Error occured while writing to dlog file. (intnl/dlog)"
#define DLOG_NO_DATA_IN_FILE         (DLOG_STS + 0x0073)
#define DLOG_NO_DATA_IN_FILE_M       "No data found in dlog file (intnl/dlog)"

/* Filter error codes: 0x0080 - 0x008f */
#define DLOG_FILT_NUMERIC            (DLOG_STS + 0x0080)
#define DLOG_FILT_NUMERIC_M          "Filter must be numeric. (intnl/dlog)"
#define DLOG_FILT_NUMERIC_OR_PAT     (DLOG_STS + 0x0081)
#define DLOG_FILT_NUMERIC_OR_PAT_M   "Filter must be numeric or pattern. (intnl/dlog)"
#define DLOG_FILT_PAT_ERR            (DLOG_STS + 0x0082)
#define DLOG_FILT_PAT_ERR_M          "Error in filter match pattern. (intnl/dlog)"
#define DLOG_SIGN_ERR                (DLOG_STS + 0x0083)
#define DLOG_SIGN_ERR_M              "Sign character (-/+) inside number. (intnl/dlog)"
#define DLOG_RANGE_SEQ_ERR           (DLOG_STS + 0x0084)
#define DLOG_RANGE_SEQ_ERR_M         "Range out of sequence. (intnl/dlog)"
#define DLOG_RANGE_IN_ERR            (DLOG_STS + 0x0085)
#define DLOG_RANGE_IN_ERR_M          "Range within range. (intnl/dlog)"
#define DLOG_DOT_ERR                 (DLOG_STS + 0x0086)
#define DLOG_DOT_ERR_M               "'.' inside number. (intnl/dlog)"
#define DLOG_NON_NUMERIC_ERR         (DLOG_STS + 0x0087)
#define DLOG_NON_NUMERIC_ERR_M       "Non-numeric character found in number. (intnl/dlog)"

/* Mailbox error codes: 0x0090 - 0x009f */
#define DLOG_DUP_MBX_ERR             (DLOG_STS + 0x0090)
#define DLOG_DUP_MBX_ERR_M           "Received open request for mailbox already open. (intnl/dlog)"
#define DLOG_CHN_MBX_ERR             (DLOG_STS + 0x0091)
#define DLOG_CHN_MBX_ERR_M           "Request to close channel that is not open. (intnl/dlog)"
#define DLOG_BAD_MBX_ERR             (DLOG_STS + 0x0092)
#define DLOG_BAD_MBX_ERR_M           "Illegal message type received. (intnl/dlog)"

/* Multisite error codes: 0x00a0 - 0x00bf */
#define DLOG_SETUP_MC_BEFORE_SETUP   (DLOG_STS + 0x00a0)
#define DLOG_SETUP_MC_BEFORE_SETUP_M "dlog_setup_mc called before valid dlog_setup (tc/dlog)"
#define DLOG_SETUP_MC_NOT_BOOLEAN    (DLOG_STS + 0x00a1)
#define DLOG_SETUP_MC_NOT_BOOLEAN_M  "only boolean arguments to dlog_setup may be changed in dlog_setup_mc (tc/dlog)"
#define DLOG_SETUP_MC_NOT_SET        (DLOG_STS + 0x00a2)
#define DLOG_SETUP_MC_NOT_SET_M      "boolean arguments in dlog_setup may only be changed to sets in dlog_setup_mc (tc/dlog)"
#define DLOG_CHAN_NUM_MSMTCH         (DLOG_STS + 0x00a3)
#define DLOG_CHAN_NUM_MSMTCH_M       "number of channels does not match number of pins in define_map (tc/dlog)"
#define DLOG_MULT_DEF_CHAN           (DLOG_STS + 0x00a4)
#define DLOG_MULT_DEF_CHAN_M         "multiply defined channel in define_map (tc/dlog)"
#define DLOG_OUT_OF_MEMORY           (DLOG_STS + 0x00a5)
#define DLOG_OUT_OF_MEMORY_M         "ran out of internal memory (tc/dlog)"
#define DLOG_MAP_DOES_NOT_EXIST      (DLOG_STS + 0x00a6)
#define DLOG_MAP_DOES_NOT_EXIST_M    "the specified channel map does not exist (tc/dlog)"
#define DLOG_CHANNEL_OUT_OF_RNG      (DLOG_STS + 0x00a7)
#define DLOG_CHANNEL_OUT_OF_RNG_M    "requested channel number is out of range (tc/dlog)"
#define DLOG_SITE_OUT_OF_RNG         (DLOG_STS + 0x00a8)
#define DLOG_SITE_OUT_OF_RNG_M       "requested site number is out of range (tc/dlog)"
#define DLOG_NO_CHAN_MAP_DEFINED     (DLOG_STS + 0x00a9)
#define DLOG_NO_CHAN_MAP_DEFINED_M   "no channel map has been defined yet (tc/dlog)"
#define DLOG_CHAN_NOT_IN_SITE1       (DLOG_STS + 0x00aa)
#define DLOG_CHAN_NOT_IN_SITE1_M     "requested channel is not in site 1 of current map(tc/dlog)"
#define DLOG_PIN_NAME_TOO_LONG       (DLOG_STS + 0x00ab)
#define DLOG_PIN_NAME_TOO_LONG_M     "pin name too long (tc/dlog)"
#define DLOG_CHANNEL_NOT_IN_MAP      (DLOG_STS + 0x00ac)
#define DLOG_CHANNEL_NOT_IN_MAP_M    "the specified channel is not in the current map (tc/dlog)"
#define DLOG_NO_SETUP_MC             (DLOG_STS + 0x00ad)
#define DLOG_NO_SETUP_MC_M           "dlog_setup_mc must be called before dlog_mc (tc/dlog)"
#define DLOG_BAD_PIN_NAME            (DLOG_STS + 0x00ae)
#define DLOG_BAD_PIN_NAME_M          "pin name specified is not in the current map  (tc/dlog)"

/* Next category error codes: 0x00c0 - 0x00cf */
