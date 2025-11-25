/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  inv_uth_def_database_private.h --  Header for reading in the UTH definitions file(s)
 *
 *  REVISION HISTORY:
 *  
 *  97-09-11    gjr     Created
 */

#ifndef INV_UTH_DEF_DATABASE_static_H
#define INV_UTH_DEF_DATABASE_static_H

#include "inv_chan_set.h"

/* This structure holds the list of boards that a board can function as */
typedef struct _FUNC_BD_LIST
    {
    _FUNC_BD_LIST  *next;
    TEXT           *func_board;
    } FUNC_BD_LIST;


typedef struct _UTH_TAB_ENTRY
    {
    _UTH_TAB_ENTRY  *next;
    CHAN_SET        variation;
    LWORD           line_num;
    WORD            pn_pfx;
    WORD            id;
    FUNC_BD_LIST    *func_bd_list; 
    TEXT            *actual_board;  /* The board it really is */
    TEXT            *hd_type     ;  /* Which type of head it uses   */
    } UTH_TAB_ENTRY ;

/* All the set elements are shifted by 1 because these sets have to hold '0' */
#define CONVERT_SET_ELEM(x)  ( (x) + 1 )
#define RESTORE_SET_ELEM(x)  ( (x) - 1 )

extern
    BOOL uth_tab_entry_construct ( UTH_TAB_ENTRY *entry );

extern
    VOID uth_tab_entry_destruct ( UTH_TAB_ENTRY *entry );

extern
    BOOL uth_tab_entry_copy ( UTH_TAB_ENTRY *copy , UTH_TAB_ENTRY *orig );

extern
    UTH_TAB_ENTRY *get_uth_entry_ptr ( INT which_db, WORD index );

extern
    UTH_TAB_ENTRY *get_uth_entry ( INT which_db, TEXT *board );


#endif /* INV_UTH_DEF_DATABASE_static_H */
