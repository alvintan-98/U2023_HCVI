
/*
 *  include/fiofct.h     --   include file for i/o functions.
 */ 
/* 
 *  Revision History:
 *
 *  04-03-02    phud    Removed all macros ALIGN_WORD and ALIGN_BYTE.
 *  06-23-94    sherryl Changed ALIGN_WORD to ALIGN_BYTE for "TEXT" items.
 *              Added "struct_NAME" for debugging in gdb.
 *  03-29-94    alski   Added ALIGN_WORD to structs.
 *  11-07-91    sherryl added include protection
 *  09-16-91    FLB     Removed prototypes for functions from ../util/fmt.c because
 *                          they belong in fmt.h not here.
 *  08-14-91   Sherryl  Added flag IO_DLOG_MC and IO_SITE_KEY
 *  04-03-91   JHP      Added ansi prototypes
 *  04-02-88   NDG      Add IO_SHORT   
 */

#ifndef FIOFCT_H
#define FIOFCT_H
#include "ltx_std.h"
                                                     
/* Type Specifiers */

#define  IO_EOR          0x0000      /* end of record */
#define  IO_WORD         0x0001
#define  IO_LWORD        0x0002
#define  IO_INTEGER      0x0004
#define  IO_SET          0x0008
#define  IO_LIST         0x0010
#define  IO_FLOAT        0x0020
#define  IO_DOUBLE       0x0040
#define  IO_STRING       0x0080
#define  IO_BOOLEAN      0x0100     
#define  IO_CONSTR       0x0200      /* constant string */  
#define  IO_SHORT        0x0400      /* short integer */
#define  IO_STRUCT       0x0800
#define  IO_ARRAY        0x8000                                     

/* I/O Type Modifiers */
#define  IO_INPUT_TYPE   0x0001      /* input and sinput */
#define  IO_PRINT_TYPE   0x0002      /* print and sprint */
#define  IO_READ_TYPE    0x0004      /* read */
#define  IO_WRITE_TYPE   0x0008      /* write */
#define  IO_DLOG_TYPE    0x0010      /* dlog - obsolete? */

#define io_simple_type(typ)         ((typ) & ~IO_ARRAY)

/* Macros for identifying various types */
#define is_array_io_type(typ)    (((typ) & IO_ARRAY) != 0) 
#define is_input_io_type(typ)    (((typ) & IO_INPUT_TYPE) !=0)
#define is_print_io_type(typ)    (((typ) & IO_PRINT_TYPE) !=0)
#define is_read_io_type(typ)     (((typ) & IO_READ_TYPE) !=0)
#define is_write_io_type(typ)    (((typ) & IO_WRITE_TYPE) !=0)
#define is_dlog_io_type(typ)     (((typ) & IO_DLOG_TYPE) !=0)


/* Format Specifiers */
   
/* READ/WRITE options. */
#define  IO_UNFORMAT        0x0001  /* (!u) actual values only */
#define  IO_UNFORMAT_WRITE  (IO_UNFORMAT)

/* PRINT/SPRINT options. */
#define  IO_LEADING_ZEROES  0x0001  /* (!z) force leading zeroes */
#define  IO_EXPONENTIAL     0x0002  /* (!e) exponential format */
#define  IO_FRACTIONAL      0x0004  /* (!f) fractional format */
#define  IO_DEFAULT_FORMAT  0x0008  /* (def) choose smallest format */
#define  IO_SET_BITS        0x0010  /* (!s) set as bit string */
#define  IO_NO_DELIMS       0x0020  /* (!i) no braces for sets/lists */
#define  IO_SIGNED          0x0040  /* (!t) force signed h,b,o */
#define  IO_LOWER_CASE      0x0080  /* lower case digits */
#define  IO_COLUMN          0x0100  /* (!c) one item per column */
#define  IO_KEY             0x0200  /* this item is a key */ 
#define  IO_NOT_KEY         0x0400  /* this item is not a key , only
                                       of interest if item would have 
                                       been a key by default */
#define  IO_TEXT_SPEC       0x0800  /* (!a) the text for this type 
                                       is specified, currently valid
                                       only for boolean types */
#define  IO_NO_PRINT        0x1000  /* (!np) do not actually print this item */
#define  IO_DLOG_MC         0x2000  /* this is the first format packet of a 
                                       format record for a dlog_mc statement */
#define  IO_SITE_KEY        0x4000  /* This format packet is for the site key. */

/* INPUT/SINPUT options. */ 
#define  IO_INPUT_LINE      0x0001  /* (!l) input until end of line */


/* Type Information */        

/* PRINT/SPRINT format records. */
typedef struct struct_IO_IREC      /* WORD, LWORD, SHORT, INTEGER */
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   fw  ;              /* field width */
    COUNT   base  ;            /* base */
    WORD    unit_mod  ;        /* unit modifier (0=none) */
    }  IO_IREC ;                                              

typedef struct struct_IO_RREC      /* FLOAT, DOUBLE */
    {                       
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   fw  ;              /* field width */
    COUNT   precision  ;       /* precision (-1=def) */
    WORD    unit_mod  ;        /* unit modifier (0=none) */
    }  IO_RREC ;

typedef struct struct_IO_BREC     /* BOOLEAN */
    {
    WORD    flags  ;  /* format specifiers */
    WORD    key  ;    /* key number */
    COUNT   fw  ;     /* field width */
    TEXT    t_char  ; /* true character (valid only if IO_TEXT_SPEC) */ 
    TEXT    f_char  ; /* false character (valid only if IO_TEXT_SPEC) */
    }  IO_BREC ;
    
typedef struct struct_IO_LREC     /* LIST, SET */
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   lw  ;              /* line width */
    COUNT   fw  ;              /* field width */
    COUNT   base  ;            /* base */
    }  IO_LREC ;

typedef struct struct_IO_SREC     /* STRING */
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   lw  ;              /* line width */
    COUNT   fw  ;              /* field width */
    }  IO_SREC ;      

typedef struct struct_IO_CSREC     /* CONSTANT STRING */
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    WORD    len  ;             /* length in bytes */
    TEXT    str[1]  ;          /* actual string */
    }  IO_CSREC ;

typedef struct struct_IO_CSREC_H   /* CONSTANT STRING HEADER INFO*/
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    WORD    len  ;             /* length in bytes */
    }  IO_CSREC_H ;

typedef struct struct_IO_IAREC     /* ARRAYS - WORD, LWORD, INTEGER */
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   fw  ;              /* field width for each element */
    COUNT   base  ;            /* base */
    WORD    unit_mod  ;        /* unit modifier (0=none) */

    COUNT   elements  ;        /* number of elements */
    COUNT   lw  ;              /* line width */
    }  IO_IAREC ;                                              

typedef struct struct_IO_RAREC     /* ARRAYS - FLOAT, DOUBLE */
    {                       
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   fw  ;              /* field width for each element */
    COUNT   precision  ;       /* precision (-1=def) */
    WORD    unit_mod  ;        /* unit modifier (0=none) */

    COUNT   elements  ;        /* number of elements */
    COUNT   lw  ;              /* line width */
    }  IO_RAREC ;

typedef struct struct_IO_LAREC     /* ARRAYS - LIST, SET */
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   lw  ;              /* line width */
    COUNT   fw  ;              /* field width for each element */
    COUNT   base  ;            /* base */

    WORD    size  ;            /* appropriate size of element */
    COUNT   elements  ;        /* number of elements */
    }  IO_LAREC ;                                              

typedef struct struct_IO_SAREC     /* ARRAYS - STRING */
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   lw  ;              /* line width */
    COUNT   fw  ;              /* field width for each element */

    WORD    size  ;            /* appropriate size of element */
    COUNT   elements  ;        /* number of elements */
    }  IO_SAREC ;                                              
 
typedef struct struct_IO_BAREC     /* ARRAYS - BOOLEAN */
    {
    WORD    flags  ;           /* format specifiers */
    WORD    key  ;             /* key number */
    COUNT   fw  ;              /* field width for each element */
    TEXT    t_char  ;          /* true character (valid only if IO_TEXT_SPEC) */ 
    TEXT    f_char  ;          /* false character (valid only if IO_TEXT_SPEC) */

    COUNT   elements  ;        /* number of elements */
    COUNT   lw  ;              /* line width */
    }  IO_BAREC ;                                              

          
/* INPUT/SINPUT format records. */
typedef struct struct_IO_INGREC    /* General Input */
    {
    WORD   flags  ;
    COUNT  base  ;
    }  IO_INGREC ;

typedef struct struct_IO_INSREC    /* STRING Input */
    {
    WORD   flags  ;
    COUNT  fw  ;
    }  IO_INSREC ;
    

/* WRITE format records. */
typedef struct struct_IO_WRREC     /* Write */
    {
    WORD   flags  ;
    }  IO_WRREC ;

/* READ format records. */
typedef struct struct_IO_RDREC     /* Read */
    {
    WORD   flags  ;
    COUNT  fw  ;    /* for unformatted reads only */
    }  IO_RDREC ;


#endif
