/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 198? - 1991 , LTX Corporation, Westwood, MA
 *
 *************************************************************/
/* 
 * ltx2_dlog.h - compiler related dlog structures. 
 */                     
/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *  
 *  28-Feb-91    EYM  : Modified for ansi c and c++
 *******************************************************************************/

#ifndef LTX2_DLOG_H 
#define LTX2_DLOG_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

 
typedef struct dl_frec DL_FREC;
struct dl_frec { 
    DL_FREC     *next;      /* next format record */ 
    LWORD       offset;     /* format record number */
    INT         len;        /* length of format record (bytes) */
    BYTE        *frec;      /* pointer to actual format record */ 
    }; 
 
typedef struct dl_key DL_KEY;
struct dl_key { 
    DL_KEY      *next;          /* next key record */ 
    INT         num;            /* key number (used to identify the key) */  
    TEXT        name[34];       /* key name */ 
    };




#ifdef  _LTX_CXX
    }
#endif
     
#endif /* LTX2_DLOG_H */

