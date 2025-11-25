/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  inv_uth_def_database.h --  Header for reading in the UTH definitions file(s)
 *
 *  REVISION HISTORY:
 *  
 *  97-09-11    gjr     Created
 */

#ifndef INV_UTH_DEF_DATABASE_H
#define INV_UTH_DEF_DATABASE_H
#include <stdio.h>
#include "ltx_std.h"

#define LTX_UTH_DEF_TAB    0
#define USER_UTH_DEF_TAB   1
#define NUM_UTH_DEF_TABS   2

#define ANY_OLD_ID         MAX_WORD  /* from mathfct.h */
#define ANY_OLD_VAR        MAX_WORD  /* from mathfct.h */

extern
    BOOL make_uth_database ( TEXT *file_name, INT which_db ) ;

extern
    VOID dump_uth_db ( FILE *filevar, INT which_db ) ;

extern
    BOOL is_a_uth_entry ( INT which_db, TEXT *board, WORD id, WORD var );

#endif /* INV_UTH_DEF_DATABASE_H */
