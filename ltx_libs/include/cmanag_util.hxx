/*  
 *  cmanag_util.cxx  --  general purpose incremental compiler utilities.  Created
 *                       to help ease integration of pattern editor and X version
 *                       of editor.  Generally contains routines that are 
 *                       different in the new editor 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  Jul-22-91   JHP     Created 
 */

#ifndef CMANAG_UTIL_H
#define CMANAG_UTIL_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

    extern VOID led_warning (const char *fmt, ...);
 
#else 
 
    extern VOID led_warning();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* CMANAG_UTIL_H */
