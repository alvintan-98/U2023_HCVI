/* pif.h  - header file for pif.c, pif_main.c
 */
/*
 *             Copyright 1996, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~ 
 *
 *  96-04-26    bnk     Created
 */
#ifndef PIF_H
#define PIF_H

#include "include/ltx_names.h"
#include "include/ph_prb.h"

/* pif file name */
#define PIF_MAIN_FNAME      "pif"
/*PIF_MAIN_PNAME is declared in ltx_names.h*/

/* pif log file */
#define PIF_LOG_FILE        "pif.log"
/* pif gpib log file */
#define PIF_GPIB_LOG_FILE   "pif_gpib.log"
#define LOG_FILE_LEN        30000

/* pifrc file */
#define   TESTER_PWRUP_DIR        "/pwrup"
#define   PIFRC_FILE              "pifrc"
/*DEFAULT_PIFRC_FILE is declared in ltx_names.h*/

/****************************************************************
 *  Bit definitions for the components of the pif state vector  *
 ****************************************************************/
#define AUTO_MODE       0x00000001
#define START           0x00000002
#define EOPGM           0x00000004
#define STOP_PENDING    0x00000008
#define STOPPED         0x00000010
#define WAFER_BREAK     0x00000020
#define BREAK_SENT      0x00000040
#define PIF_BUSY        0x00000080
#define HAVE_TEST_START 0x00000100
#define GETPOS          0x00000200
#define HAVE_POS        0x00000400
#define MULTISITE       0x00000800
#define BIN_PENDING     0x00001000
#define CLEAR_PIF       0x00002000
#define PRB_TIMEOUT     0x00004000
#define PRB_ERROR       0x00008000

/****************************************************************
 *  Legal states of the Auto Mode finite state machine          *
 ****************************************************************/
#define PIF_INACTIVE       1
#define PIF_BASE           2

/* Test Start Sequences  */
#define PIF_TS1        100        /* send request for test start */
#define PIF_TS2        101        /* process test start response */

/* Die Position Sequences */
#define PIF_DP1        102        /* send request for die position */
#define PIF_DP2        103        /* process die position response */

/* Binning Sequences */
#define PIF_B1         104        /* send binning string */

/* Cadence command Sequences  */
#define PIF_UC1        106        /* send user command */
#define PIF_UC2        107        /* process user command response */

/* Sequence for Handler-Busy */
#define PIF_GET_INH1   115        /* send request for error code */
#define PIF_GET_INH2   116        /* process error code response */



/****************************************************************
 * pif output flags 
 ****************************************************************/
#define P_OCS       0x0001
#define P_FILE      0x0004
#define P_DEVIF     0x0008
#define P_DBG       0x8000

#define P_IO    (P_OCS | P_DEVIF)
#define P_LOG    P_FILE
#define P_DEBUG  P_DBG


#endif /* PIF_H */

