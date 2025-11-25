/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  inv_board_db_structs.h - The public types of the inventory board database
 *
 *  Revision History:
 *
 *  98-04-24  ll        typedef of BOARD_DBASE_ENTRY and NAME_FILTER_ENTRY moved here
 *  96-11-04  tbuswell  Moved CONFIG_BOARD into inv_board_database_private.h
 *  96-10-02    gjr     created
 */

#ifndef INV_BOARD_DB_STRUCTS_H
#define INV_BOARD_DB_STRUCTS_H

#include "include/id_eeproms.h"
#include "pwrup_structs.h"

/*******************************************************************
 * PUBLIC structs of the board database 
 ******************************************************************/

/* BDHANDLES are array indices for indexing into the board database.
 * They are 'handles because the database is private to the .c file,
 * so the handle must be used in conjunction with the provided access
 * files to get any information out.
 */
typedef WORD BDHANDLE;

/* BOARD_DBASE_ENTRY is a basic record of the inventory board database.
 * It is used in board database api, and in the hw_prober.
 */
typedef struct
    {
    ID_EEPROM          ee_array;      /* The eeprom array */
    NAME_FILTER_ENTRY  *name_filter;  /* Reference to the name_filter table record */
    COUNT              crate;         /* The crate number */
    COUNT              slot;          /* The slot number */
    COUNT              pn_pfx;        /* the prefix of the real part number */
    WORD               mc_mask;       /* multicast mask for this board */
    LWORD              base_addr;     /* The base address of the board */
    WORD               status;        /* the status of the board (BD_STS_INST or BD_STS_AVAIL) */
    } BOARD_DBASE_ENTRY;
#define NULL_INIT_BOARD_DBASE_ENTRY  {NULL_INIT_ID_EEPROM,NULL,0,0,0,0,0,0}


#endif /* INV_BOARD_DB_STRUCTS_H */
