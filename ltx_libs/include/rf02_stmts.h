/* 
 *  rf02_stmts.h -- Prototype include file for rf02_stmts.c
 *
 *  Revision History:   (Most Recent First)
 *
 *  Jan-10-91   HCM     File created.
 *  
 */
#ifndef RF02_STMTS_H 
#define RF02_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#ifndef EXCLUDE_PROTOTYPES
        /* Place object prototypes here */


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */

extern    VOID rf02_set_stmts (STMT *s);
extern    VOID rf02_connect_stmts (STMT *s);
extern    VOID rf02_disconnect_stmts (STMT *s); 
extern    VOID rf02_gate_stmts
    (
    STMT *s,
    WORD g_state
    );
extern    VOID rf02_store_stmts (STMT *s);
extern    VOID rf02_load_stmts (STMT *s);
extern    VOID rf02_measure_stmts (STMT *s);
extern    VOID rf02_init_stmts (STMT *s);
extern    VOID rf02_cal_stmts (STMT *s);


#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */

extern    VOID rf02_set_stmts (); 
extern    VOID rf02_connect_stmts ();
extern    VOID rf02_disconnect_stmts ();
extern    VOID rf02_gate_stmts ();
extern    VOID rf02_store_stmts ();
extern    VOID rf02_load_stmts ();
extern    VOID rf02_measure_stmts ();
extern    VOID rf02_init_stmts ();
extern    VOID rf02_cal_stmts ();


#endif /* _LTX_PROTOTYPES */

#endif /* EXCLUDE_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

#endif




