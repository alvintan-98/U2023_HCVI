/*  ltx_std.h    Standard header for LTX Corporation   
 *  
 *  CONFIDENTIAL and PROPRIETARY INFORMATION
 *  OF LTX CORPORATION, LTX PARK, WESTWOOD MA. 02090
 *
 *  Revision History:
 *  06-06-07  apage    Added macros that enable gcc to check printf style functions
 *  03-07-02  phud     Added some dumpie macros for cast indications.
 *  01-03-05  pssm     SPR LTXun14139 - replaced references to PPC603_TARGET by PPC_TARGET
 *  06-28-94   dano -- Added ALIGN_BYTE attribute.
 *  02-09-94   judd -- Added ALIGN_WORD attribute for SUN_TARGET.
 *  
 *  13-Jun-83  msm  -- original coding
 *  17-Oct-90  jfs  -- changed to watch for prototypes in defining VOID
 *  09-30-91    FLB     Added the ability to prevent ANSI from being defined.
 *  12-03-91    FLB     ANSI TASK FORCE
 *                      Moved definitions for macros iswhite, islalpha and isualpha
 *                          to here from io.h because they make more sense here.
 *                      Altered logic defining NULL such that it is a ((void *)0) for
 *                          MicroTec to avoid redefinition problems caused be standard
 *                          MicroTec headers defining it this way.
 *  02-24-92    SKIP    Conditionally  define VOLATILE as volatile for microtek compilers
 *                      and as null string for all other compilers.
 */

#ifndef LTX_STD_H
#define LTX_STD_H 

#include <stddef.h>
#include <stdint.h>

#ifdef __GNUC__
#define ALIGN_LWORD __attribute__ ((aligned (2), packed))
#define ALIGN_WORD  __attribute__ ((aligned (2), packed))
#define ALIGN_WORD_UNPACKED  __attribute__ ((aligned (2)))
#define ALIGN_BYTE  __attribute__ ((aligned (1)))
/*
* allows gcc/g++ to check to ensure that the arguments passed
* to a 'printf' style function that matches the format string
* Example:  will give a warning where funcf("str = %s\n", integer_var),
* which on many systems can cause a seg fault.
* With gcc/g++ use -Wformat or -Wall to enable checking of arguments
* with this macros.
* 
* Add this macro to functions that take printf style arguments:
* Example:
* 
* void my_printf(const char *fmt, ...) GCC_PRINTF_ARG_ATTRS(1)
* 
* <p>References:  info gcc
* 
* @param FMT_ARG 1-based index of the format string argument
*/
#define GCC_PRINTF_ARG_ATTRS(FMT_ARG) __attribute__ ((format (printf, FMT_ARG, FMT_ARG+1)))
#else
#define ALIGN_LWORD 
#define ALIGN_WORD
#define ALIGN_WORD_UNPACKED
#define ALIGN_BYTE
#define GCC_PRINTF_ARG_ATTRS(FMT_ARG)
#endif

/* #pragma pack(n) is only for SUNpro now */
#ifdef __GNUC__
#define CC_PACK_LWORD ident "For SUNpro only"
#define CC_PACK_WORD ident "For SUNpro only"
#define CC_PACK_NATURAL ident "For SUNpro only"
#else
#define CC_PACK_LWORD
#define CC_PACK_WORD
#define CC_PACK_NATURAL
#endif

#ifdef __cplusplus
#define VOID void 
#define _LTX_PROTOTYPES
#define _LTX_CXX
#else
#    ifdef _cplusplus
#       define VOID void  
#       define _LTX_PROTOTYPES
#       define _LTX_CXX
#    else
#       ifdef __STDC__
#           define VOID void 
#           define _LTX_PROTOTYPES
#       else
#           ifdef c_plusplus
#               define _LTX_PROTOTYPES
#               define _LTX_CXX
#               define VOID void 
#           else
                typedef int VOID;    /* The old Whitesmith's typedef */
#           endif
#       endif
#    endif
#endif

#ifdef _CCXX_COMPILER
#undef _LTX_CXX
#endif

#ifdef _LTX_PROTOTYPES
        /* allow compilation of non ansi from ansi source */
#   ifndef NOT_ANSI
#     ifndef ANSI
#       define ANSI
#     endif
#   endif
#endif

/*  storage classes 
 */

#ifdef _MRI
typedef char TEXT;
#ifdef FAST
#undef FAST
#endif
#define FAST    register
#define Mach
#endif

#if defined(_MRI) || defined(LINUX_TARGET)
#define VOLATILE volatile
#else
#define VOLATILE
#endif

#ifdef LINUX_TARGET
typedef char TEXT;
#define FAST
#define Mach
#define SIG_TYP sighandler_t
#ifndef SIG_PF
#define SIG_PF SIG_TYP
#endif
#endif

#ifdef VXWORKS
typedef char TEXT;
#define FAST register
#define Mach
#endif
   
#ifndef Mach
typedef unsigned char TEXT;
#define FAST
#endif

/*  8 bit types
 */
typedef unsigned char BYTE;
/* TBOOL moved to "mtplib/mtp_boolean.h" */
typedef char TCOUNT, TINY;

/*  16 bit types
 */
typedef unsigned short WORD;
typedef short COUNT, META_TEXT;

/*  32 bit types
 */

typedef unsigned int LWORD;
typedef signed int LCOUNT;
typedef uintptr_t LWORD_PTR;

/*  16 or 32 bit values 
 */
typedef int ARG, INT;

/* BOOL moved to "mtplib/mtp_boolean.h" */
#include "mtplib/mtp_boolean.h"

/*  floating point types
 */
typedef float FLOAT;
typedef double DOUBLE;


#ifndef FOREVER
#define FOREVER for (;;)
#endif

enum StreamLineCodes {    
	EOS = '\0',
	NL  = '\n',
	CR  = '\r'
};

enum { MAX_FNAME = 257, MAX_PNAME = 1025 };

#ifdef LINUX_TARGET
/* OPEN_MAX is defined in limits.h, with value 64, on UNIX; LINUX version does not have it */
#define OPEN_MAX 64
/* MAXNAMELEN is used in the code for maximum size of char array, 1000 or 256 should be fine */
#define MAXNAMELEN 1000
#endif
#define BIT0    0x0001
#define BIT1    0x0002
#define BIT2    0x0004
#define BIT3    0x0008
#define BIT4    0x0010
#define BIT5    0x0020
#define BIT6    0x0040
#define BIT7    0x0080
#define BIT8    0x0100
#define BIT9    0x0200
#define BIT10   0x0400
#define BIT11   0x0800
#define BIT12   0x1000
#define BIT13   0x2000
#define BIT14   0x4000
#define BIT15   0x8000
#define BIT16   0x00010000
#define BIT17   0x00020000
#define BIT18   0x00040000
#define BIT19   0x00080000
#define BIT20   0x00100000
#define BIT21   0x00200000
#define BIT22   0x00400000
#define BIT23   0x00800000
#define BIT24   0x01000000
#define BIT25   0x02000000
#define BIT26   0x04000000
#define BIT27   0x08000000
#define BIT28   0x10000000
#define BIT29   0x20000000
#define BIT30   0x40000000
#define BIT31   0x80000000

/*  some macros
 */
#ifdef __cplusplus
#define M_PI_2	1.57079632679489661923
#endif

/* Macros */
#define iswhite(c)  (( (c) >= 0177 ) || ( (c) <= ' ' ))
#define islalpha(c)  (( (c) >= 'a' ) && ( (c) <= 'z' ))
#define isualpha(c)  (( (c) >= 'A' ) && ( (c) <= 'Z' ))
#define LTX_ABS(x)      ((x) < 0 ? -(x) : (x))
#define LTX_MAX(x, y)   (((x) < (y)) ? (y) : (x))
#define LTX_MIN(x, y)   (((x) < (y)) ? (x) : (y))

/* Dumpie macros used to indicate a typecast's status */
#define CAST_OK        /* cast is safe                          */
#define CAST_BAD       /* cast is unsafe                        */
#define CAST_CK        /* not sure if cast is safe              */
#define CAST_UNUSED    /* obsolete code (not currently used)    */
#define CAST_HOLD      /* holding for a later determination     */


/*-h- walign (num) 
 * 
 *      LWORD       num     - number to word align
 * 
 *      Walign word aligns num.  This simply implies returning
 *      the next even number if num is odd
 */ 

#define walign(num)     (((num) + 1) & ~1)

    
/*-h- lwalign (num) 
 * 
 *      LWORD       num     - number to lword align
 * 
 *      lwalign lword aligns num.  This simply implies returning
 *      the next multiple-of-4 number if num is not a multiple of 4 yet.
 */ 

#define lwalign(num)     (((num) + 3) & ~3)
    

/* The MAX_SITES constant is used with multisite variables since these 
 * variables are represented as arrays with the "hi" of their first dimension 
 * equal to MAX_SITES.
 *
 * IMPORTANT: If the MAX_SITES constant changes, old VTI files will have
 *            problems.  For example: If this constant is increased to 32 
 *            and enVision sends a new size-32 multisite variable to an old
 *            size-16 multisite variable, then the size-32 variable will 
 *            overwrite memory outside the old variable.
 */

#define MAX_SITES 16


#define EVX_TEST_VALUE        1
#define EVX_TEST_VALUE_REC    2
#define EVX_TEST_VALUE_PIN    3
#define EVX_TEST_VALUE_READY  4
#define EVX_DLOG_TEXT         5
#define EVX_DEBUG_TEXT        6
#define EVX_DLOG_READY        7
#define EVX_FORMAT_DLOG       8
#define EVX_EXEC_BIN          9
#define EVX_EXEC_BG_PROC      10
#define EVX_LIMIT_STRUCT_TV   11
#define EVX_EXTM_PARAM_TV     12

/* Define args used inside code returned to via setjmp/longjmp to be volatile.
 * A bug with the GCC compiler will incorrectly optimize in these cases without it.
 */

#ifndef SETJMP_SAFE_TYPE
#if __GNUC__ > 0
#define SETJMP_SAFE_TYPE(TYPE) TYPE volatile
#else
#define SETJMP_SAFE_TYPE(TYPE) TYPE
#endif
#endif

#endif /* ltx_std_h */
