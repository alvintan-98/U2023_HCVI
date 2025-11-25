/*******************************************************************************
 *             Copyright 2008, LTX Corporation, Westwood, MA
 *
 * Author: Ken Basque
 * translator_defs.h  --  
 * 
 *******************************************************************************
 */

#ifndef TRANSLATOR_DEFS_H
#define TRANSLATOR_DEFS_H

// Flag definition

#define XLT_CADENCE_AS_COMMENT  0x00000001
#define XLT_REPLACE_FILES       0x00000002


/* Expression list */ 

typedef struct xlt_e_list XLT_E_LIST;

struct xlt_e_list
    { 
    XLT_E_LIST  *next ;
    char        *expr_str;
    E_TERM      *expr ; 
    LCOUNT       size ;
    WORD         flags ;            /* VD_DATA, PTN_DATA, or BLK_DATA */
    };

 
/* List of items that make up a write AP */ 

typedef struct xlt_fp_list XLT_FP_LIST;

struct xlt_fp_list
    { 
    XLT_FP_LIST   *next ;
    LCOUNT         opcode ; 
    XLT_E_LIST    *elist ; 
    };

typedef char *(*XLT_EXTM_SYS_FPTR)(XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status);
typedef void (*XLT_EXTM_FPTR)(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp);
#endif

