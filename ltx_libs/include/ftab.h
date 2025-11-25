/*  Header for built-in function table related information 
 *
 *          copyright (c) 1986 - 1991 by LTX Corporation.
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  12/14/90    EYM     Made compatible with C++ and ansi C
 *  08/22/90    JHP     Added special flags in PARM for special interface  
 *                      functions that allow the storage class of their 
 *                      parameters to be checked
 */

/*  Depends on include/ltx2.h 
 */

#ifndef FTAB_H
#define FTAB_H

#ifdef  _LTX_CXX
    extern "C" {
#endif


/* parameter descriptor  
 */ 
typedef struct parm{ 
    TDEF typ;       /* type of argument expected */
    WORD flags;     /* parameter flags, described below */
    TDEF rtyp;      /* type to cast argument to if different, 0 
                       implies no cast */
    } PARM;
#define NULL_INIT_PARM {NULL_INIT_TDEF, 0, NULL_INIT_TDEF}

/* Function number list 
 */ 
typedef struct fnum{ 
    COUNT func_no;          /* function number */
    BASE_TYP  btyp;             /* corresponding first argument type */
    } FNUM;
#define NULL_INIT_FNUM {0, NULL_INIT_BASE_TYP}

/* Function and Procedure descriptor (see func_tab.c for description)
 */ 
struct func_descr { 
    const char *name;       /* name of the routine */
    FNUM *fnum;             /* list of possible function numbers */
    TDEF result;            /* possible result types */
    WORD flags;             /* function flags, defined below */
    PARM *parms;            /* parameter descriptor */
    VOID (*reduce)(E_TERM *, ARG_LIST *); /* EYM */ /* function that reduces if all arguments are constants */
    BOOL bg_safe;           /* Can this function be safely executed in the background? */
    };

/* Special built-in routine table -- for those routines that can't 
 * be parsed by the normal methods
 */   

/* EYM */
#ifdef __cplusplus

typedef VOID (*SPEC_PROC_FUNC)(BOOL, VOID *);
typedef struct spec_proc { 
    const char *name;          /* routine name */
/*  VOID    (*func)(); */     /* function to call to parse it */
    SPEC_PROC_FUNC  func;
    BOOL bg_safe;          /* Can this function be safely executed in the background? */
    } SPEC_PROC;

#else

typedef struct spec_proc { 
    TEXT    *name;          /* routine name */
    VOID    (*func)();      /* function to call to parse it */
    BOOL    bg_safe;        /* Can this function be safely executed in the background? */
    } SPEC_PROC;


#endif

/* Descriptor for special interface functions (on_start, etc.)
 */

typedef struct iff_descr {
    const char *name;          /* routine name */
    LWORD   pnum;           /* procedure number */
    PARM    *parms;         /* required parameter types */
    TDEF    result;         /* result type (none means procedure) */
    } IFF_DESCR;

/* Flags for the arguments to built-in functions 
 */ 
#define FT_EXPR         0x0001      /* corresponding argument is an 
                                       expression, rather than an lval */ 
#define FT_VP_ACC       0x0002      /* corresponding argument can accept 
                                       references to the vector processors 
                                       accumulator */ 
#define FT_XFER_TYP     0x0004      /* the type of this argument should 
                                       be taken from the first argument */ 
#define FT_XFER_SCLR    0x0008      /* the base type of this argument should 
                                       be taken from the first argument */ 
#define FT_XFER_ARR     0x0010      /* the dimension of this argument should 
                                       be taken from the first argument */
#define FT_XFER_BASE_TYP 0x0020     /* the base type of this argument should 
                                       be taken from the underlying type of 
                                       the first argument (integer for groups,
                                       words for lists, etc) */
#define FT_NETWORK      0x0040      /* corresponding argument is a network 
                                       variable */


/* Flags for the built-in function table.  They define special sorts
 * of processing for the built-ins.
 */ 
#define SCLR_RES        0x0001      /* the type of the first arg determines
                                       the base type of the result -- the result
                                       is forced to be a scalar */ 
#define RES_TYP         0x0002      /* the type of the first arg completely
                                       determines the type of of the result. */
#define SCLR_XFER       0x0004      /* the type of the first arg determines
                                       the base type of the result -- the specified
                                       array is left in the result */
#define ARR_XFER        0x0008      /* the dim list of the first arg determines
                                       the dim list of the result.  The specified  
                                       base type is left in the result */
#define RES_TYPES       (SCLR_RES + RES_TYP + SCLR_XFER + ARR_XFER) 
                                    /* all of the flags that indicate that
                                       the result type is in some way dependent  
                                       on the first argument */ 
 
/* 
 * Flags for the arguments to special interface functions (note that these are 
 * stored in the same place (PARM.flags) but have different values from the 
 * flags for built-in functions (above) 
 */ 
 
/* if neither of the following flags is present, no check on storage class is done*/
#define IFF_REF         0x0001      /* the parameter must be by reference */ 
#define IFF_VAL         0x0002      /* the parameter must be by value */

extern SPEC_PROC spec_proc_tab[]; 

#ifdef  _LTX_CXX
    }
#endif
     
#endif /* FTAB_H */
