/*
 *  include/io.h    --- needs fiofct.h
 */
/* 
 *  Revision History:
 *
 *  12-05-91    FLB     Added struct IO_DESC_REC so that all IO routines can be
 *                          described as having the same interface.
 *                      Added typedef of IO_FCT_PTR to define the expected IO 
 *                          function prototype.
 */

#ifndef IO_H
#define IO_H

#include "include/fiofct.h"

/* Array data types. */
#define  ARRAY_TYPE         0x7fff
#define  IO_WORD_ARR        (IO_WORD    + IO_ARRAY)
#define  IO_UNS_ARR         (IO_LWORD   + IO_ARRAY)
#define  IO_SHORT_ARR       (IO_SHORT   + IO_ARRAY)
#define  IO_INT_ARR         (IO_INTEGER + IO_ARRAY)
#define  IO_FLT_ARR         (IO_FLOAT   + IO_ARRAY)
#define  IO_DBL_ARR         (IO_DOUBLE  + IO_ARRAY)
#define  IO_BOOL_ARR        (IO_BOOLEAN + IO_ARRAY)
#define  IO_STR_ARR         (IO_STRING  + IO_ARRAY)
#define  IO_SET_ARR         (IO_SET     + IO_ARRAY)
#define  IO_LIST_ARR        (IO_LIST    + IO_ARRAY)
#define  IO_STRUCT_ARR      (IO_STRUCT  + IO_ARRAY)

/* Constants used in formatting. */
#define  INTL_BUF_SIZE      1000

#define  DEF_FMT            0
#define  FRAC_FMT           1
#define  EXP_FMT            2

#define  DEF_FLOAT_PREC     2
#define  DEF_DOUBLE_PREC    4

#ifdef ANSI_OBSOLETE
/* Math constants from include/mathfct.h */    
#ifndef  MAX_WORD
#define  MAX_WORD           65535
#endif
#define  MAX_UNS            2147483647
#ifndef  MAX_INT
#define  MAX_INT            2147483647
#endif
#define  MAX_FLT            0.680564e+38   /* changed for turbo */
#define  MAX_DBL            0.359538626972463e+308  /* changed for turbo */
#endif /*ANSI_OBSOLETE*/

/* Special masks and flags. */
#define  SET_SIZE           0x7fff
#define  EXTEND_FLAG        0x8000
#define  IMMED              0x80000000
#define  EXTEND_SET         0xffff
#define  EXTEND_CLR         0

/* Format record pointers.
 */

typedef union
    {
    WORD     *type  ;
    WORD     *io_call ;
    LWORD     ptr  ;
    WORD     *flags  ;   /* first word of io record is always flags */

                     /* PRNT/SPRINT: */
    IO_IREC  *i  ;    /*    integer types (word, int, lword) */
    IO_RREC  *r  ;    /*    real types (float, double) */
    IO_BREC  *b  ;    /*    boolean */
    IO_LREC  *ls  ;   /*    lists and sets */
    IO_SREC  *s  ;    /*    strings */
    IO_CSREC *cs  ;   /*    constant strings */
    IO_IAREC *ia  ;   /*    integer arrays */
    IO_RAREC *ra  ;   /*    real arrays */
    IO_LAREC *lsa  ;  /*    list and set arrays */
    IO_SAREC *sa  ;   /*    string arrays */
    IO_BAREC *ba  ;   /*    boolean arrays */

    IO_WRREC *wr  ;   /* WRITE format record */
    IO_RDREC *rd  ;   /* READ format record */

    IO_INGREC *in  ;  /* INPUT format record */
    IO_INSREC *sin  ; /* String INPUT format record */
    }  IO_REC_PTR ;


/* Special data types.
 */

typedef struct _str_hdr
    {
    BYTE maxlen  ;
    BYTE len  ;
    }  STR_HDR ;



typedef struct _buf_io
    {
    LWORD size  ;         /* buffer size in bytes */
    BYTE *addr  ;         /* pointer to buffer */
    LWORD ct  ;           /* current count */
    BYTE *ptr  ;          /* pointer to next buffer position */
    }  BUF_IO ;


/* The IO_DESC_REC can be of two types depending upon which type of io routine
 * interface is expected to be called.  The IO_BUFFERED type interfaces with a BUF_IO
 * structure whereas a IO_LOGICAL_UNIT type interfaces with the io table in the program
 * block via an index into the table.
 * The IO_TEXT_ARRAY is for use by/with formatted IO routines when the data is
 * being formatted into an array of TEXT.  This eliminates having to create a BUF_IO
 * record although a BUF_IO record will provide the ability to truncate the data if
 * need be.
 */
#define IO_ILLEGAL_TYPE 0
#define IO_BUFFERED     1
#define IO_LOGICAL_UNIT 2
#define IO_TEXT_ARRAY   3

typedef struct io_desc_rec IO_DESC_REC;
typedef LWORD (*IO_FCT_PTR) (IO_DESC_REC *, BYTE *, LWORD, LWORD *);

struct io_desc_rec 
    {
    IO_FCT_PTR  io_rtn ; /* routine to pass this to in order to perform the IO */
    union
        {
        WORD    lu ;     /* filvar   to use for io_type=IO_LOGICAL_UNIT */
        BUF_IO  *io_ptr ;/* buffer   to use for io_type=IO_BUFFERED     */
        TEXT    *str ;   /* (TEXT *) to use for io_type=IO_TEXT_ARRAY   */
        } desc ;

    WORD    io_type ;   /* this is the desc type indicator as defined above */
    };


#endif
