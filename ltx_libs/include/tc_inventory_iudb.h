/*******************************************************************************
 *             Copyright 1997, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * tc_inventory_iudb.h  --  Routines for the TC local iu database
 * 
 *******************************************************************************
 */

#ifndef TC_INVENTORY_IUDB_H
#define TC_INVENTORY_IUDB_H

#include "include/tc_bif_structs.h"
    
extern 
    BOOL tc_create_iu_database ( );
    
extern 
    TC_STACK_SET *tc_inv_iu_all_chans(const char *iu_name, LWORD *status);

extern  
    VOID dump_tc_iudb ();

extern
    BOOL tc_clear_iudb ();

#endif

