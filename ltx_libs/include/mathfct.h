/* 
**  This source file is the property of LTX Corporation.
**          Copyright 1985-1994, LTX Corporation
**
**  include/mathfct.h -- Header file for tc built-in math functions.
**
** Revision History:          
**  
**  07-21-94    bkd     Changed include from complex.h to math.h, since this is
**                          now where M_PI etc, are located for both suns and apollos.
**  12-11-91    FLB     Made TCOS definition of PI conditional since it is soimetimes
**                          defined in math.h in some environments.
**  12-05-91    FLB     Added TCOS conditional because the standard math.h include
**                          file does not contain the constant definitions which
**                          JTM caused us to depend upon.
**                          Since Apollo has moved them into complex.h we will try
**                          to get them from there as long as it exists.
**                      Added multiple inclusion protection.
**  02/20/89    JTM     Fixed values by defining them in terms
**                          of the defines appearing in /usr/include/math.h
**                          This requires that /usr/include/math.h be included
*/

#ifndef MATHFCT_H
#define MATHFCT_H

#include <math.h>

#include "include/ltx_std.h"

#define	 PI				 M_PI
#define  TWO_DIV_PI      M_2_PI
#define  PI_OVER_2     	 M_PI_2

#define  SQRT_2   		 M_SQRT2
#define  ONE_OVER_SQRT2  M_SQRT1_2
        
#define  NATLOG_2        M_LN2
#define  NATLOG_10       M_LN10

#define  MAX_FLT         ((float)0.3402823466e+39)


#define  IMMED           0x80000000

#define  ZERO			 0
#define	 POSITIVE		 1
#define	 NEGATIVE		 (-1)

#define  RAD_TO_DEG      ( 180.0 / PI ) 
#define  DEG_TO_RAD      ( PI / 180.0 )

#define  NEG_PI_OVER_2   4.712388980384691  
#define  TWO_PI          6.283185307179586
#define  ONE_DIV_2PI     0.1591549430918953
                                           
#define  RECIP_LN2       1.442695040888963
#define  FACTOR          2.302585092994049
                                      
#define  D_TAN_MAX       0.134930376982388e+11 

#define  EXP_MAX         89.41
#define  EXP_MIN         -87.34
    
#define  MAX_WORD        65535              /* 0xffff */
#define  MAX_SHORT       32767              /* 0x7fff */
#define  MAX_UNS         2147483647         /* 0x7fffffff */
#define  MAX_INT         2147483647         /* 0x7fffffff */

#define  MIN_FLT         0.117549e-37

#define  MAX_DBL         0.359538626972463e+308  /* changed to compile on turbo */
                                                 /* 0.359538626972463e+309 */ 

#define  WORD_MOD       (MAX_WORD + 1)      /* word mod factor */
#define  UNS_MOD        (MAX_UNS + 2)       /* unsigned mod factor */

#define  LOG_2_MAX_FFT_LEN  ( 24 )
#define  MAX_FFT_LEN        ( 1 << LOG_2_MAX_FFT_LEN )

extern DOUBLE	internal_pow( DOUBLE x, DOUBLE y, INT *math_sts );

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* MATHFCT_H */

