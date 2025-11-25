/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* inv_conf_bdb.h : The configurator's interface to the board database.
 *
 * Revision History:
 * 96-11-01  tbuswell  Created.
 *
 */
#ifndef _INV_CONF_BDB_H
#define _INV_CONF_BDB_H

#include "inv_iu_database.h"

//define the CONFIG_BOARD structure
/* This structure is used in the board database api for
 * queries to the board database from the outside.  The defines
 * just below are used in the var/rev max/min fields.
 */
typedef struct
    {
    TEXT *name;              /* The name of the board: "TMU_CONTROL" */
    
    WORD *revision_begin;      /* A series of range beginnings: {1,15} */
    WORD *revision_end;        /* A series of range endings   : {4,19} */
    COUNT revision_cnt;        /* How many revision ranges    : 2      */
    
    WORD *variation_begin;     /* A series of range beginnings: {0,1}  */
    WORD *variation_end;       /* A series of range endings   : {0,1}  */
    COUNT variation_cnt;       /* How many revision ranges    : 2      */
    } CONFIG_BOARD;


extern BOOL is_in_board_database( WORD crate,
                                                   WORD slot,
                                                   CONFIG_BOARD board,
                                                   BDB_REF *handle);

extern IU_DATA *bdb_query( INT crate, 
                                            INT slot, 
                                            CONFIG_BOARD board);

inline WORD bdb_crateof( BDB_REF handle )
    {
    return ((handle >> 16) & 0xFFFF);
    }

#endif
