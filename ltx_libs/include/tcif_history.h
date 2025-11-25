/*******************************************************************************
 *                   Copyright 1997, LTX Corporation, Westwood, MA
 *
 * tcif_history.h -- Include file for tcif_history.c
 *
 *******************************************************************************
 */

/* REVISION HISTORY
 *
 *  00-09-08    ll      Change reporting time to GMT.
 *                      Revision changed from "2.0" to "3.0"
 *  98-04-11    ll      Changed revision from "1.2" to "2.0"
 *  98-04-29    ll      Changed revision from "1.1" to "1.2"
 *  98-04-28    ll      P/N prefix added to BOARD_INFO
 *  98-01-27    cheil   Word-aligned fields of the BOARD_INFO structure.
 *  98-01-12    cheil   Increased NAME_LEN from 21 to MAX_BD_NAME_LEN.
 *  97-11-07    cheil   Created.
 */


#ifndef TC_HISTORY_H
#define TC_HISTORY_H

#include "include/invfct.h"
#include "include/tester_board_database.hxx"

#define BLANK_FIELD "----------------------------------------"
#define SPACES      "                                        "

#define PREVIOUS_CONFIG_FILE     ".previous_config" 
#define TESTER_HISTORY_FILE      "tester_history"
#define TESTER_HISTORY_BAK_FILE  "tester_history.bak"
#define TESTER_HISTORY_REV       "4.0"
#define DUMP_DATE_FILE           ".full_dump_date"

#define MAX_HISTORY_FILE_SIZE    5*1000*1024      /* research shows 5MB is adequate */
#define MAX_HISTORY_FILE_TIME    60*60*24*90      /* Get true 90 days - 60secs*60mins*24hours*90days */
#define DATE_SIZE                8                /* Needs to hold YYYYMMDD */    
#define NAME_LEN MAX_BD_NAME_LEN

#define HEAD_CRATE 129
#define HEAD_SLOT  0


typedef struct _BOARD_INFO
    {
        BDHANDLE    handle;
        INV_CRATE   crate;
        INV_SLOT    slot;
        WORD        pn_pfx;
        WORD        part;
        WORD        var;
        TEXT        rev[REV_STRING_LEN];
        TEXT        serial[SERIAL_NO_LEN];
        BD_MFG_DATE mfg_date;
        TEXT        name[NAME_LEN];
    } BOARD_INFO;


extern BOOL build_tester_history (VOID);

#endif /* TC_HISTORY_H */


