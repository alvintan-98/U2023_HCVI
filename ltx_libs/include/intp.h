/*
**      This source file is the property of LTX Corporation.
**          Copyright 1988-1994, LTX Corporation, Westwood, MA.
**
**  include/intp.h    ---     General structures for the interpreter.
**  
**  Revision History: 
**
**  04-05-02    phud    Removed ALIGN_BYTE from STRING def.
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  11-15-91    FLB     Added multiple inclusion protection and changed DTAB to
**                          contain function with VOID arg rather than none.
**                      Added field strptr to DATA_PTR because I needed it.
*/
#ifndef INTP_H
#define INTP_H


#include "include/ltx_std.h"

/* 
** Cadence string type.
*/
#define     MAX_STR_LEN       255
#define     WORD_ALLIGN     ( ~1  )
#define     LWORD_ALLIGN    ( ~3  )
#define     LWORD_ALIGN     ( 0x3 )
#define     DOUBLE_ALLIGN   ( ~7  )


typedef struct
    {
    BYTE maxlen ;               /* maximum string length in bytes */
    BYTE len ;                  /* actual string length in bytes */
    TEXT txt [MAX_STR_LEN+1] ;  /* string (text) */
    }  STRING ;



/*
** Generic pointer structure.
*/

typedef union /* no endian issue */
    {
    BYTE   *bptr    ;
    WORD   *wptr    ;
    COUNT  *sptr    ;
    LWORD  *lptr    ;
    INT    *iptr    ;
    FLOAT  *fptr    ;
    DOUBLE *dptr    ;
    STRING *strptr  ;
    LWORD  uns      ;
    }  DATA_PTR ;


/*
** Generic data structire:
*/
typedef union /* no endian issue; type is checked */
    {
    BYTE   m_byte;
    WORD   m_word;
    COUNT  m_count;
    LWORD  m_lword;
    INT    m_int;
    FLOAT  m_float;
    DOUBLE m_double;
    }  GENERIC_DATA;


/* Currently, SITE_SET, the type of set_of_active_sites is an LWORD which allows
 * us to expand to up to 32 sites, up from 16 today.  To increase higher, the
 * following typedef must be changed.
 */ 
typedef LWORD  SITE_SET;


#endif /* INTP_H */
