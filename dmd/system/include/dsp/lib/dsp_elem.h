/*
 * THIS PROGRAM IS THE PROPERTY OF CREDENCE SYSTEMS CORP, INC.
 * OR OTHERS  FROM WHOM CREDENCE SYSTEMS CORP. HAS OBTAINED A
 * LICENSING RIGHT, AND IS  FURNISHED PURSUANT TO A WRITTEN
 * LICENSE AGREEMENT.  IT MAY NOT BE USED,  COPIED OR OTHERWISE**
 * REPRODUCED EXCEPT IN ACCORDANCE WITH THE TERMS AND
 * CONDITIONS OF THAT AGREEMENT.
 *
 * COPYRIGHT (C) CREDENCE SYSTEMS CORP, INC. 1991, 1992, 1993, 1994
 *
 * ALL RIGHTS RESERVED
 *
 * ltsource/h %M%  %I%
 * %E% %U%  $Author: daver $
 */

#ifndef DSP_ELEM_H

#define DSP_ELEM_H

#include "prim_types.h"
#include <sys/types.h>
#include <stdio.h>

/*
 *	Useful math constants
 */
#define EXP             2.71828182845904523536

#ifndef PI
#  define    PI      3.14159265358979323846
#endif

/*
 * point component value types.  These constants have a dual use:
 *     1. They are used to check the arguments to functions that
 *        specify components. and
 *     2. They are used to calculate the offset into the data array.
 *        This is done by anding the value with 1.
 *
 * It is important to maintain the fact that IMAG and PHASE have odd
 * values and the others are even.
 *
 * Used with *read_num() and *write_num() functions
 */

#define VALUE   0  /* for RREAL each point has only a VALUE component */

#define REAL    2  /* for CREAL each point has a REAL and IMAG component */
#define IMAG    3

#define MAG     4  /* for CREAL each point has a MAG and PHASE component */
#define PHASE   5

/*
 * Waveform data types
 */

#define RRECT   0
#define CRECT   1
#define POLAR   2
#define RLONG   3

/*
 * Error code definitions
 */

#define NOERROR     0
#define WARN        1
#define FATAL       2
#define CRASH       3
#define GRAPH_ERR   4
#define PARAM_ERR   5

/*
 *  Defines used by wc_boolean 
 */

#define MAX_CYCLES -2
#define AND 999
#define OR  998
#define XOR 997

/*
 * Constants used by the encode/decode DSP/RDSP functions
 */

#define NATURAL_BINARY         0
#define ONES_COMP              1
#define COMP_ONES_COMP         2
#define MOD_ONES_COMP          3
#define TWOS_COMP              4
#define COMP_TWOS_COMP         5
#define SIGN_MAG               6
#define COMP_SIGN_MAG          7
#define MOD_SIGN_MAG           8
#define OFFSET_BINARY          9
#define COMP_OFFSET_BINARY    10
#define BCD_CODE              11
#define GRAY_CODE             12
#define MU_LAW                13
#define A_LAW                 14

/* Windowing function selection codes
 *
 *
 * RECTANGULAR  =0.0                n= 0 to num
 *
 * TRIANGULAR   =n/(num/2)              n= 0 to num/2
 *          =num-n/(num/2)          n= num/2 to num-1
 *
 * HANNING      =.5*(1-cos(2*PI*n/num))     n= 0 to num-1
 *
 * HAMMING      =.54-.46*cos(2*PI*n/num)    n= 0 to num-1
 *
 * BLACKMAN     =.42-.5*cos(2*PI*n/num) +   n= 0 to num-1
 *      .08*cos(4*PI*n/num)
 *
 * FLATTOP      =.36-.49*cos(2*PI*n/N) +    n= 0 to num-1
 *      .14*cos(4*PI*n/N) -
 *      .01*cos(6*PI*n/N)       n= 0 to N-1
 *
 * BARTLETT is the same as TRIANGULAR, use TRIANGULAR
 *
 *  where:  num  = number of elements in array, if even;
 *             number of elements minus one, if odd
 *      n    = index of array element
 *
 */

#define RECTANGULAR 0
#define TRIANGULAR  1
#define HANNING     2
#define HAMMING     3
#define BLACKMAN    4
#define FLATTOP     5

/* End-of-Array algorithm selection codes.
 *
 * EA_REPEAT -- Repeat array ending value.  All elements before the array
 *              start are equal in value to the first element Arr[0], and
 *              all elements after the array end are equal in value to the
 *              last element Arr[N-1], where N is the length of the array.
 *
 * EA_BOUNCE -- "Bounce" off array ends to pick replacement value.  Arr[-i]
 *              is replaced with Arr[+i], and Arr[N-1+i] is replaced with
 *              Arr[N-1-i], where 0 < i < N.
 *
 * EA_INVERT -- "Bounce and invert".  Same as EA_BOUNCE, except the sign of
 *              the selected element is changed.  Thus, Arr[-i] is replaced
 *              with -Arr[+i], etc.
 *
 * EA_WRAP   -- "Wrap" around from the end back to the start and wrap around
 *              from the start to the end.  This makes the array appear
 *              "circular", as if the array was repeated over and over with
 *              the data values in the same order for each repetition.  In
 *              this case, Arr[-i] is replaced with Arr[N-i], and Arr[N-1+i]
 *              is replaced with Arr[i-1], where 0 < i <= N.
 *
 * EA_ZERO   -- An array element with subscript that is not in the array bounds
 *              is set to zero.  So Arr[i] = 0 if i < 0 or i >= N.
 */

#define EA_REPEAT       0
#define EA_BOUNCE       1
#define EA_INVERT       2
#define EA_WRAP         3
#define EA_ZERO         4

/*
 * Flag to indicate direction of search for waveform crossing.
 * Used in the cross routine.
 */

#define DIR_LEFT    0
#define DIR_RIGHT   1

/*
 * Flag to indicate which kind of analysis of histogram to use in pls_hist.
 */
  
#define	DSP_MODE	0
#define DSP_MEAN	1

#define DSP_NOT_DONE          ((ERRORTYPE_t *) -1)
#define DSP_NOERROR           ((ERRORTYPE_t *)  0)
#define DSP_WARN              ((ERRORTYPE_t *)  1)
#define DSP_FATAL             ((ERRORTYPE_t *)  2)

typedef BOOLEAN_t           * BooleanArr_t;

typedef Handle_t              DoubleHdl_t;
typedef double              * DoubleArr_t;

typedef Handle_t              IntHdl_t;
typedef int                 * IntArr_t;

typedef Handle_t              UnsignedHdl_t;
typedef unsigned            * UnsignedArr_t;

typedef Handle_t              WaveHdl_t;
typedef Handle_t              WaveHdlMod_t;
typedef Handle_t            * WaveHdlPtr_t;

#define CP_ABSOLUTE_HANDLE    cp_get_handle(CP_ABSOLUTE_MEMORY)
#define CP_CAPTURE_HANDLE     cp_get_handle(CP_CAPTURE_MEMORY)

#endif /* DSP_ELEM_H */
