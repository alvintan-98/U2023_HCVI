/* pif_sts.h - contains status codes and messages from pif
 */
/*
 *             Copyright 1996, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~
 *
 *  96-04-26   bnk   created
 *
 */

#define PIF_PROBER_BUSY                (PIF_STS + 0x0001)
#define PIF_PROBER_BUSY_M              "pif is busy (ltx/pif)"  

#define PIF_GETPOS_NOT_ENABLED         (PIF_STS + 0x0002)
#define PIF_GETPOS_NOT_ENABLED_M       "automatic position request not enabled (ltx/pif)"  

#define PIF_UNKNOWN_PROTOCOL           (PIF_STS + 0x0003)
#define PIF_UNKNOWN_PROTOCOL_M         "unknown protocol specified (ltx/pif)"  

#define PIF_UNEXPECTED_PROBER_RSP      (PIF_STS + 0x0004)
#define PIF_UNEXPECTED_PROBER_RSP_M    "unexpected response from prober received (ltx/pif)"  

#define PIF_ZERO_BIN_SITES_FOUND       (PIF_STS + 0x0005)
#define PIF_ZERO_BIN_SITES_FOUND_M     "zero bin site information (ltx/pif)"  

#define PIF_GPIB_COMM_ERROR            (PIF_STS + 0x0006)
#define PIF_GPIB_COMM_ERROR_M          "GPIB communications error (ltx/pif)"  

#define PIF_NOT_LOADED                 (PIF_STS + 0x0007)
#define PIF_NOT_LOADED_M               "pif not loaded and enabled (ltx/pif)"  

