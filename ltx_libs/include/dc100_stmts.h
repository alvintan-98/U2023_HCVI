/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * dc100_stmts.h  --  
 * 
 *******************************************************************************
 */

#ifndef DC100_STMTS_H
#define DC100_STMTS_H

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

    extern void dc100_set_stmts   (STMT    *s);
    extern void dc100_conn_stmts  (STMT    *s);
    extern void dc100_dcon_stmts  (STMT    *s);
    extern void dc100_meas_stmts  (STMT    *s);
    extern void dc100_null_stmts  (STMT    *s);
    extern void dc100_load_stmts  (STMT    *s);
    extern void dc100_store_stmts (STMT    *s);
    extern void dc100_write_stmts (STMT    *s);
    extern void dc100_read_stmts (STMT    *s);
    extern void dc100_wait_for_stmts (STMT    *s);
#else

    extern void dc100_set_stmts  ();    
    extern void dc100_conn_stmts ();
    extern void dc100_dcon_stmts ();
    extern void dc100_meas_stmts ();
    extern void dc100_null_stmts ();
    extern void dc100_load_stmts ();
    extern void dc100_store_stmts ();
    extern void dc100_write_stmts ();
    extern void dc100_read_stmts ();
    extern void dc100_wait_for_stmts ();
    
#endif

#ifdef  _LTX_CXX
    }
#endif
    

/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif /* DC100_STMTS_H */

