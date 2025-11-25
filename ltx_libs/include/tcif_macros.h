/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1989, LTX Corporation
 *
 *
 *  TCIF_MACROS.H -- debug macros for TCIF based on TM_MACROS.H used by
 *                   the drivers.
 *  
 *  
 *  Revision History
 * 
 *  96-11-05  tbuswell  tcif_debug.h was moved to include/tcif_debug.h
 *  91-11-18  jfs     ANSI Conversion.
 *  02/03/89  Ross    Created
 */

#ifndef TCIF_MACROS_H
#define TCIF_MACROS_H

#ifndef NO_DEBUG     /* ----------------------------------------- */

#include <util/ltx_trans_path.h>
#include "include/tcif_debug.h"

#define DBG_BEGIN( string )           TEXT  *dbx_routine_name   = string; \
                                      DEBUG_NF( enter_subr( dbx_routine_name ); )

#define DBG_END()                     DEBUG_NF( exit_subr( dbx_routine_name ); ) 

#else            /* ----------------------------------------- */

#define DBG_BEGIN( string )
#define DBG_END()

#endif           /* ----------------------------------------- */


/*-----  Debug flag mask definitions  -----*/
#define DFLG_PWR_UP BIT18                                     

/*-----  Conditionally compiled debug macros  -----*/  

#ifndef NO_DEBUG

#define DEBUG_(a)        if (dbg_flags & DFLG_DEBUG) \
                             a

#define DEBUG_NF(a)          a

#define DEBUG_PF(a)      if (dbg_flag & DFLG_RTNS) \
                             a

#define DEBUG_PWR(a)     if (dbg_sflags & DFLG_PWR_UP) \
                             a
#else

#define DEBUG_(a)      /*(a)*/
#define DEBUG_NF(a)    /*(a)*/
#define DEBUG_PWR(a)    /*(a)*/

#endif

#endif /* TCIF_MACROS_H */

