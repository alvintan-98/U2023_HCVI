/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation, Westwood, MA.
 */
/*
 *  include/thm_sts.h    ---  TH Matrix status codes.
 *
 *          needs include/status.h
 *
 *  Revision History:
 *  
 *  09-26-90    FLB     Added definitions for THM_BAD_USE_STATES, THM_BAD_USE_STATES_M 
 *                          THM_BAD_STORED_STATE, THM_BAD_STORED_STATE_M,
 *                          THM_NO_SS_ALLOT, THM_NO_SS_ALLOT_M, THM_SS_NOT_ALLOT and 
 *                          THM_SS_NOT_ALLOT_M to help support stored states.
 *  05-09-89    FLB     Added definition for THM_BAD_BANK, THM_BAD_BANK_M, 
 *                          THM_CARD_MISSING, THM_CARD_MISSING_M,
 *                          THM_BAD_ACCESS, and THM_BAD_ACCESS_M 
 *                          for use by the new multiple TM driver.
 */

#define THM_BAD_OPCODE          (THM_STS + 0x0001)
#define THM_BAD_OPCODE_M        "TH Matrix bad opcode (intl/thm)"
#define THM_BAD_LINE            (THM_STS + 0x0002)
#define THM_BAD_LINE_M          "TH Matrix invalid line number (ltx/thm)"
#define THM_BAD_BANK            (THM_STS + 0x0003)                       
#define THM_BAD_BANK_M          "TH Matrix invalid bank number (ltx/thm)"
#define THM_CARD_MISSING        (THM_STS + 0x0004)
#define THM_CARD_MISSING_M      "TH Matrix card not in head (ltx/thm)"
#define THM_BAD_ACCESS          (THM_STS + 0x0005)
#define THM_BAD_ACCESS_M        "TH Matrix unsupported access method (intl/thm)"
#define THM_BAD_USE_STATES      (THM_STS + 0x0006)
#define THM_BAD_USE_STATES_M    "Stored states number exceeded allowed total (ltx/thm)"
#define THM_BAD_STORED_STATE    (THM_STS + 0x0007)
#define THM_BAD_STORED_STATE_M  "illegal stored state id (ltx/thm)"
#define THM_NO_SS_ALLOT         (THM_STS + 0x0008)
#define THM_NO_SS_ALLOT_M       "No stored states allocated (ltx/thm)"
#define THM_SS_NOT_ALLOT        (THM_STS + 0x0009)
#define THM_SS_NOT_ALLOT_M      "Attempt to use stored state not allocated (ltx/thm)"


