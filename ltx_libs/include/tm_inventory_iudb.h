/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * tm_inventory.h  --  Routines for the TM local iu database
 * 
 *******************************************************************************
 */

#ifndef TM_INVENTORY_H
#define TM_INVENTORY_H

#include "include/ltx_std.h"
#include "include/tc_bif_structs.h"
#include "include/cadence_set.h"
#include "include/token.h"
#include "include/iu_name_list.h"

/* external (to the driver) prototype headers */
#include "include/tm_alarm_lib.ph"
#include "include/tm_tbox_lib.ph"

#include "include/tm_inv_opcodes.h"

#define MAX_CHARS_IN_SET   60


/************* MASTER CONTROL MACROS ***************/
#if defined VXWORKS
#define VXWORKS_OR_SIM
#elif defined SIM
#define VXWORKS_OR_SIM
#endif

/*********************** DYNAMIC MEMORY MACROS *********************************/
#if defined VXWORKS_OR_SIM
#define LTX_CALLOC_FCT(x,y)  calloc( (x), (y) )
#define LTX_FREE_FCT(x)      free  ( (x) )
#else  /* Microtec */
#define LTX_CALLOC_FCT(x,y)  0
#define LTX_FREE_FCT(x)      
#endif


#ifdef _LTX_CXX
extern "C"
    {
#endif


extern 
    LWORD tm_clear_iudb (COUNT hd);
    
extern 
    BOOL create_iu_database ( WORD hd );

extern 
    BOOL iudb_add_entry ( TEXT *iu_name, TC_STACK_SET iu_set, WORD hd );

extern 
    TC_STACK_SET *tm_inv_iu_all_chans ( WORD hd, TEXT *iu_name, LWORD *status );

extern
    BOOL tm_inv_iu_set_present ( WORD hd, TEXT *iu_name,
                                 TC_STACK_SET *set, LWORD *status);

extern  
    BOOL tm_inv_iu_elem_present ( WORD hd, TEXT *iu_name,
                                  WORD chan, LWORD *status);

extern  
    VOID dump_tm_iudb ( WORD hd );
#ifdef _LTX_CXX
    }
#endif

#endif

