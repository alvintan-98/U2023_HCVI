//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfmp_complex_math.hxx  --  math module for manipulating oneport
//                           and twoport calfactors
//
// 
//////////////////////////////////////////////////////////////////////
#ifndef RFMP_COMPLEX_MATH_HXX
#define RFMP_COMPLEX_MATH_HXX

#ifdef NO_OUTSIDE_INCLUDES_NECESSARY
#   define VOID  void
#   define FLOAT float
#   define LWORD unsigned int
#   define DOUBLE double
#   define WORD   short unsigned
#   define INT    int
#   define COUNT  short
#   define STS_OK 0
#   define RFMP_REAL_NUM 0
#   define RFMP_IMAG_NUM 1
#   define NUM_COMPLEX_MATH_COMPLEX_NUM 2
#   define RFMP_PI 3.1415927
#   include <string.h>
#   include <stdio.h>
#   include <math.h>
#else /* NO_OUTSIDE ... */
#   include "rfmp_std_lib_includes.h"
#   include "include/ltx_std.h"
#   include "include/status.h"
#   include "include/rfmp.h"
#   include "rfmp_util.hxx"
#endif /* NO_OUTSIDE ... */

LWORD Modify_three_error_terms (FLOAT three_terms_out [NUM_RFMP_E_TERMS_03][2],
                                FLOAT three_terms_in [NUM_RFMP_E_TERMS_03][2],
                                FLOAT s_ptd [2][2][2]);
LWORD Modify_twelve_error_terms (FLOAT twelve_terms_out [12][2],
                                 FLOAT twelve_terms_in [12][2],
                                 FLOAT s_ptd [2][2][2], FLOAT s_thru [2][2][2],
                                 FLOAT s_pfd [2][2][2]);
LWORD complex_to_mag_phase ( FLOAT cmplx[NUM_RFMP_COMPLEX_NUM], RFMP_ANGLE_UNITS units, 
                             FLOAT *mag, FLOAT *phase );                   
LWORD complex_add ( FLOAT *addend1, FLOAT *addend2, FLOAT *ans );          
LWORD complex_subtract ( FLOAT *minuend, FLOAT *subtrahend, FLOAT *ans ) ; 
LWORD complex_multiply ( FLOAT *factor1, FLOAT *factor2, FLOAT *ans ) ;    
LWORD complex_divide ( FLOAT *numer, FLOAT *denom, FLOAT *ans ) ;          
VOID f_cartesian_to_polar(FLOAT  *cart, FLOAT  *polar);
VOID d_cartesian_to_polar(DOUBLE *cart, DOUBLE *polar);
VOID f_polar_to_cartesian(FLOAT  *polar, FLOAT  *cart);
VOID d_polar_to_cartesian(DOUBLE *polar, DOUBLE *cart);

#endif // RFMP_COMPLEX_MATH_HXX
