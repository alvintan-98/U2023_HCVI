/******************************************************************************
 * Vector Processor Functions (VP)                                            *
 *                                                                            *
 * This source file is the property of LTX Corporation.                       *
 *        Copyright 1986 - 1997, LTX Corporation.                             *
 *                                                                            *
 * vp_scalar.cxx - Scalar Functions i.e. sum, dot...                          *
 *                                                                            *
 *               NB! No Math error checking will be done by the VP functions. *
 *                   These will be handled at a higher level to improve VP    *
 *                   functions preformance.                                   *
 *                                                                            *
 *               NB! All VP functions will be multi-thread safe.              *
 *                                                                            *
 * Revision History:                                                          *
 *                                                                            *
 * 07-80-2004   krg   Added vp_sigma                                          *
 * 10-16-2003   tyf   Added vp_sumsq                                          *
 * 06-02-2003   tyf   Created from the files that were in "/vobs/ltx_sys/vp", *
 *                    after the removal of hardware VP code.                  *
 ******************************************************************************
 */

#ifndef VP_SCALAR_HXX
#define VP_SCALAR_HXX

#include <math.h>

#include "include/ltx_std.h"

/* Error return codes... */
#define VP_SCA_ERROR_NONE                                  (0)
#define VP_SCA_ERROR_BOUNDS                                (1)

/* Factors for tVP_SOFTWARE_RAND... */
#define VP_SCAL_RAND_POLY1                       (1566083941L)
#define VP_SCAL_RAND_POLY2                                (1L)
#define VP_SCAL_RAND_POLY_DIV                   (4294967296LL)

/* Factors for tVP_SOFTWARE_PUNWRAP... */
#define VP_SCAL_PTYPE_FCIRCLE                             (1.0)  
/* Phase Type - Fractions of a circle */

#define VP_SCAL_PTYPE_RAD                                 (0.62831853071795862e001)
/* Phase Type - Radians */


/*
 ******************************************************************************
 * Public templates
 */


/*-h- VOID tVP_SOFTWARE_SUM
 *
 * Software, VP sum of elements function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SUM(      T      *const scl,       /* return sum value */
                            T      *const v1,        /* 1st input array */
                      const LCOUNT *const i1,        /* 1st increment */
                      const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      lsum;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lsum = (( T ) 0);

    for (i = 0; i < lel; i++)
        {
        lsum += *lv1;

        lv1 = &lv1[li1];
        }

    *scl = lsum;
    }


/*-h- VOID tVP_SOFTWARE_SUMSQ
 *
 * Software, VP sum of elements squared, function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SUMSQ(      T      *const scl,       /* return sum value */
                              T      *const v1,        /* 1st input array */
                        const LCOUNT *const i1,        /* 1st increment */
                        const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      lsum;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lsum = (( T ) 0);

    for (i = 0; i < lel; i++)
        {
        lsum += *lv1 * *lv1;

        lv1 = &lv1[li1];
        }

    *scl = lsum;
    }


/*-h- VOID tVP_SOFTWARE_DOT
 *
 * Software, VP dot (inner) product function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_DOT(      T      *const scl,       /* return sum value */
                            T      *const v1,        /* 1st input array */
                      const LCOUNT *const i1,        /* 1st increment */
                            T      *const v2,        /* 2nd input array */
                      const LCOUNT *const i2,        /* 2nd increment */
                      const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      lsum;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    lsum = (( T ) 0);

    for (i = 0; i < lel; i++)
        {
        lsum += *lv1 * *lv2;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }

    *scl = lsum;
    }


/*-h- VOID tVP_SOFTWARE_SET
 *
 * Software, VP set elements to value function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SET(const T      *const scl,       /* set value */
                            T      *const v1,        /* output array */
                      const LCOUNT *const i1,        /* dest increment */
                      const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *scl;

    for (i = 0; i < lel; i++)
        {
        *lv1 = lval;

        lv1 = &lv1[li1];
        }
    }


/*-h- VOID tVP_SOFTWARE_SADD
 *
 * Software, VP scalar add function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SADD(const T      *const scl,       /* add value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      lval;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT i;
    FAST  LCOUNT lel;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;

    lel  = *el;
    lval = *scl;

    for (i = 0; i < lel; i++)
        {
        *lv2 = *lv1 + lval;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_SDIV
 *
 * Software, VP scalar divide function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SDIV(const T      *const scl,       /* div value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      lval;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT i;
    FAST  LCOUNT lel;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;

    lel  = *el;
    lval = *scl;

    for (i = 0; i < lel; i++)
        {
        *lv2 = lval / *lv1;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_SMUL
 *
 * Software, VP scalar multiply function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SMUL(const T      *const scl,       /* mul value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      lval;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT i;
    FAST  LCOUNT lel;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;

    lel  = *el;
    lval = *scl;

    for (i = 0; i < lel; i++)
        {
        *lv2 = *lv1 * lval;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_SMAX
 *
 * Software, VP scalar maximum function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SMAX(const T      *const scl,       /* max value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      tmp;
    FAST  T      lval;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT i;
    FAST  LCOUNT lel;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;

    lel  = *el;
    lval = *scl;

    for (i = 0; i < lel; i++)
        {
        tmp = *lv1;
        if (tmp > lval)
            {
            *lv2 = tmp;
            }
        else
            {
            *lv2 = lval;
            }

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_SMIN
 *
 * Software, VP scalar minimum function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SMIN(const T      *const scl,       /* min value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      tmp;
    FAST  T      lval;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT i;
    FAST  LCOUNT lel;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;

    lel  = *el;
    lval = *scl;

    for (i = 0; i < lel; i++)
        {
        tmp = *lv1;
        if (tmp < lval)
            {
            *lv2 = tmp;
            }
        else
            {
            *lv2 = lval;
            }

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_MAXV
 *
 * Software, VP value of the maximum element function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MAXV(      T      *const scl,       /* return max value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp;
    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *lv1;

    for (i = 1; i < lel; i++)
        {
        lv1 = &lv1[li1];

        tmp = *lv1;
        if (tmp > lval)
            {
            lval = tmp;
            }
        }

    *scl = lval;
    }


/*-h- VOID tVP_SOFTWARE_MINV
 *
 * Software, VP value of the minimum element function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MINV(      T      *const scl,       /* return min value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp;
    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *lv1;

    for (i = 1; i < lel; i++)
        {
        lv1 = &lv1[li1];

        tmp = *lv1;
        if (tmp < lval)
            {
            lval = tmp;
            }
        }

    *scl = lval;
    }


/*-h- VOID tVP_SOFTWARE_MAXI
 *
 * Software, VP index number of the maximum element function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MAXI(      LCOUNT *const scl,       /* return idx value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp; 
    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    FAST  LCOUNT idx;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *lv1;

    for (i = 1, idx = 0; i < lel; i++)
        {
        lv1 = &lv1[li1];

        tmp = *lv1;
        if (tmp > lval)
            {
            lval = tmp;
            idx  = i;
            }
        }

    *scl = ((idx * li1) + 1);
    }


/*-h- VOID tVP_SOFTWARE_MINI
 *
 * Software, VP index number of the minimum element function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MINI(      LCOUNT *const scl,       /* return idx value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp; 
    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    FAST  LCOUNT idx;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *lv1;

    for (i = 1, idx = 0; i < lel; i++)
        {
        lv1 = &lv1[li1];

        tmp = *lv1;
        if (tmp < lval)
            {
            lval = tmp;
            idx  = i;
            }
        }

    *scl = ((idx * li1) + 1);
    }


/*-h- VOID tVP_SOFTWARE_MNMI
 *
 * Software, VP index number of the minimum (absolute) value, element 
 * function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MNMI(      LCOUNT *const scl,       /* return idx value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp; 
    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    FAST  LCOUNT idx;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *lv1;

    /* quick, any type, fabs... */
    if (( T ) 0 > lval)
        {
        lval *= ( T ) -1;
        }

    for (i = 1, idx = 0; i < lel; i++)
        {
        lv1 = &lv1[li1];

        tmp = *lv1;

        /* quick, any type, fabs... */
        if (( T ) 0 > tmp)
            {
            tmp *= ( T ) -1;
            }

        if (tmp < lval)
            {
            lval = tmp;
            idx  = i;
            }
        }

   /* NB! For some 'unknown' reason MXMI and MNMI
    *     are not the same!!! Hence, below has to
    *     be commented out and we are left with
    *     this really 'YUCK' implementation...
    *
    * *scl = ((idx * li1) + 1);
    */

    *scl = idx + 1;
    }


/*-h- VOID tVP_SOFTWARE_MXMI
 *
 * Software, VP index number of the maximum (absolute) value, element 
 * function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MXMI(      LCOUNT *const scl,       /* return idx value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp; 
    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    FAST  LCOUNT idx;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *lv1;

    /* quick, any type, fabs... */
    if (( T ) 0 > lval)
        {
        lval *= ( T ) -1;
        }

    for (i = 1, idx = 0; i < lel; i++)
        {
        lv1 = &lv1[li1];

        tmp = *lv1;

        /* quick, any type, fabs... */
        if (( T ) 0 > tmp)
            {
            tmp *= ( T ) -1;
            }

        if (tmp > lval)
            {
            lval = tmp;
            idx  = i;
            }
        }

    *scl = ((idx * li1) + 1);
    }


/*-h- VOID tVP_SOFTWARE_MNMV
 *
 * Software, VP value of the minimum (absolute) element function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MNMV(      T      *const scl,       /* return min value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp;
    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *lv1;

    /* quick, any type, fabs... */
    if (( T ) 0 > lval)
        {
        lval *= ( T ) -1;
        }

    for (i = 1; i < lel; i++)
        {
        lv1 = &lv1[li1];

        tmp = *lv1;

        /* quick, any type, fabs... */
        if (( T ) 0 > tmp)
            {
            tmp *= ( T ) -1;
            }
        
        if (tmp < lval)
            {
            lval = tmp;
            }
        }

    *scl = lval;
    }


/*-h- VOID tVP_SOFTWARE_MXMV
 *
 * Software, VP value of the maximum (absolute) element function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MXMV(      T      *const scl,       /* return min value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp;
    FAST  T      lval;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;

    lval = *lv1;

    /* quick, any type, fabs... */
    if (( T ) 0 > lval)
        {
        lval *= ( T ) -1;
        }

    for (i = 1; i < lel; i++)
        {
        lv1 = &lv1[li1];

        tmp = *lv1;

        /* quick, any type, fabs... */
        if (( T ) 0 > tmp)
            {
            tmp *= ( T ) -1;
            }
        
        if (tmp > lval)
            {
            lval = tmp;
            }
        }

    *scl = lval;
    }


/*-h- VOID tVP_SOFTWARE_LSHIFT
 *
 * Software, VP scalar left shift function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_LSHIFT(const LCOUNT *const scl,       /* shift value */
                               T      *const v1,        /* 1st input array */
                         const LCOUNT *const i1,        /* 1st increment */
                               T      *const v2,        /* output array */
                         const LCOUNT *const i2,        /* dest increment */
                         const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      lval;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT i;
    FAST  LCOUNT lel;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;

    lel  = *el;
    lval = *scl;

    for (i = 0; i < lel; i++)
        {
	if(lval == 32)
	    *lv2 = 0;
	else
           *lv2 = *lv1 << lval;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_RSHIFT
 *
 * Software, VP scalar right shift function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_RSHIFT(const LCOUNT *const scl,       /* shift value */
                               T      *const v1,        /* 1st input array */
                         const LCOUNT *const i1,        /* 1st increment */
                               T      *const v2,        /* output array */
                         const LCOUNT *const i2,        /* dest increment */
                         const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      lval;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT i;
    FAST  LCOUNT lel;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;

    lel  = *el;
    lval = *scl;

    for (i = 0; i < lel; i++)
        {
	if(lval == 32)
	    *lv2 = 0;
	else	
            *lv2 = *lv1 >> lval;


        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_RAND
 *
 * Software, VP random number function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_RAND(      T      *const scl,       /* in/out seed value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      tmp;

    FAST  signed int   seed;

    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;
    
    seed = (signed int) *scl;

    for (i = 0; i < lel; i++)
        {
        seed = (seed * VP_SCAL_RAND_POLY1) + VP_SCAL_RAND_POLY2;
        tmp  = (( T ) seed) / (( T ) VP_SCAL_RAND_POLY_DIV);

        if (tmp < ( T ) 0)
            {
            tmp += ( T ) 1;
            }

        *lv1 = tmp;
        lv1  = &lv1[li1];
        }

    *scl = ( T ) (unsigned int) seed;
    }


/*-h- VOID tVP_SOFTWARE_CLIP
 *
 * Software, VP clip to limit function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_CLIP(      T      *const scl,       /* limit value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      pos_val;
    FAST  T      neg_val;
    FAST  T      tmp;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1 = v1;  lv2 = v2;
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    pos_val = ( T ) fabs((DOUBLE) *scl);
    neg_val = -pos_val;
    
    for (i = 0; i < lel; i++)
        {
        tmp = *lv1;

        if (tmp > pos_val)
            {
            *lv2 = pos_val;
            }
        else if (tmp < neg_val)
            {
            *lv2 = neg_val;
            }
        else
            {
            *lv2 = tmp;
            }

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_LINE
 *
 * Software, VP line function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_LINE(      T      *const scl1,      /* start value */
                             T      *const scl2,      /* end value */
                             T      *const v1,        /* output array */
                       const LCOUNT *const i1,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      d, d2, d3, d4;
    FAST  T      ri1, ri2, ri3, ri4;

    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1 = v1;
    li1 = *i1;  li1 = 1; // NB!! No inc allowed for this function... 
    lel = *el;

    // Delta's...
    d    = (*scl2 - *scl1) / (( T ) lel - ( T ) 1); 
    d2   = d  + d;
    d3   = d  + d2;
    d4   = d2 + d2;

    ri1  = *scl1;
    ri2  = ri1 + d;
    ri3  = ri1 + d2;
    ri4  = ri1 + d3;

    d   *= ( T ) 4;
    lel -= 3; // Last three outside 'for' loop...
    
    for (i = 0; i < lel; i += 4)
        {
        *lv1 = ri1;
        lv1  = &lv1[li1];

        *lv1 = ri2;
        lv1  = &lv1[li1];

        *lv1 = ri3;
        lv1  = &lv1[li1];

        *lv1 = ri4;
        lv1  = &lv1[li1];

        ri1 += d4;
        ri2 += d4;
        ri3 += d4;
        ri4 += d4;
        }

    if (0 == (*el % 4)) return;
    *lv1 = ri1;

    if (1 == (*el % 4)) return; 
    lv1  = &lv1[li1];
    *lv1 = ri2;

    if (2 == (*el % 4)) return;
    lv1  = &lv1[li1];
    *lv1 = ri3;
    }


/*-h- VOID tVP_SOFTWARE_POLY
 *
 * Software, VP polynomial function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_POLY(const LCOUNT *const scl,       /* iorder value */
                             T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* 2nd input array */
                       const LCOUNT *const i2,        /* 2nd increment */
                             T      *const v3,        /* output array */
                       const LCOUNT *const i3,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;
    FAST  T      *lv3;

    FAST  T      powx;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT li3;
    FAST  LCOUNT i, j;
    FAST  LCOUNT lel;
    FAST  LCOUNT liorder;
    

    lv1 = v1;  lv2 = v2;  lv3 = v3;
    li1 = *i1; li2 = *i2; li3 = *i3;

    liorder = *scl;
    lel     = *el;

    for (i = 0; i < lel; i++)
        {
        *lv3 = (*lv1 * lv2[li2 * (liorder - 1)]) + lv2[li2 * liorder];
        powx = *lv1;

        for (j = li2 * (liorder - 2); j >= 0; j -= li2) 
            {
            powx  = *lv1 * powx;
            *lv3 += (lv2[j] * powx);
            }

        lv1 = &lv1[li1];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_RAMP
 *
 * Software, VP ramp function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_RAMP(      T      *const scl1,      /* offset/start value */
                             T      *const scl2,      /* gain/ramp value */
                             T      *const v1,        /* output array */
                       const LCOUNT *const i1,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      lstart;
    FAST  T      lramp;

    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1 = v1;
    li1 = *i1;
    lel = *el;

    lstart = *scl1;
    lramp  = *scl2;

    *lv1   = lstart;

    for (i = 1; i < lel; i++)
        {
        lv1  = &lv1[li1];

        *lv1 = (( T ) i * lramp) + lstart;
        }
    }


/*-h- VOID tVP_SOFTWARE_TRAPZ
 *
 * Software, VP trapezoidal function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_TRAPZ(      T      *const scl,       /* step value */
                              T      *const v1,        /* 1st input array */
                        const LCOUNT *const i1,        /* 1st increment */
                              T      *const v2,        /* output input array */
                        const LCOUNT *const i2,        /* dest increment */
                        const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      acur, aprev, hd2;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i, ii1, ii2;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    aprev = *lv1;
    *lv2  = ( T ) 0;
    hd2   = *scl / ( T ) 2;

    ii1 = li1;
    ii2 = li2;

    for (i = 2; i <= lel; i++)
        {
        acur = lv1[ii1];

        lv2[ii2] = lv2[ii2 - li2] + ((aprev + acur) * hd2);
        aprev    = acur;

        ii1 += li1; 
        ii2 += li2;
        }
    }


/*-h- VOID tVP_SOFTWARE_PUNWRAP
 *
 * Software, VP Schafer's Phase Unwrap function, template.
 * Used for fractions of a circle or for radians... 
 *
 */
template <class T>
VOID tVP_SOFTWARE_PUNWRAP(      T             fac,       /* factor for the type */
                                T      *const scl,       /* input value */
                                T      *const v1,        /* 1st input array */
                          const LCOUNT *const i1,        /* 1st increment */
                                T      *const v2,        /* output input array */
                          const LCOUNT *const i2,        /* dest increment */
                          const LCOUNT *const el)        /* number of elements */
    {
    //FAST  T      *lv1;
    //FAST  T      *lv2;

    FAST  T      cor, delta, limit;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i, ii1, ii2;
    

    //lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;

    cor   = ( T ) 0;
    limit = fac - *scl;

    v2[0] = v1[0];
    ii1   = li1;
    ii2   = li2;

    for (i = 2; i <= lel; i++)
        {
        delta = v1[ii1] - v1[ii1 - li1];

        if (delta > limit)
            {
            cor -= fac;
            }
        else if (delta < -(limit))
            {
            cor += fac;
            }

        v2[ii2] = v1[ii1] + cor;

        ii1 += li1; 
        ii2 += li2;
        }
    }


/*-h- VOID tVP_SOFTWARE_LINE
 *
 * Software, VP Cosine Wave Generate function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_COSGEN(      T      *const scl1,      /* freq */
                               T      *const scl2,      /* start phase */
                               T      *const v1,        /* output array */
                         const LCOUNT *const i1,        /* dest increment */
                         const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      freq, s_phase, twopi;

    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1 = v1;
    li1 = *i1;
    lel = *el;

    freq    = *scl1;
    s_phase = *scl2;
    twopi   = (FLOAT) (2.0 * 3.1415926536);

    for (i = 0; i < lel; i++)
        {
        *lv1 = (float) cos(twopi * (s_phase + ( ( T ) i * freq)));

        lv1  = &lv1[li1];
        }
    }


/*-h- VOID tVP_SOFTWARE_TBLK
 *
 * Software, VP Table Lookup function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_TBLK(      T      *const v1,        /* table array */
                       const LCOUNT *const l1,        /* table length */

                             T      *const v2,        /* array1 input */
                             T      *const scl1,      /* gain */
                             T      *const scl2,      /* offset */
                       const LCOUNT *const i2,        /* increment, array1 */

                             T      *const v3,        /* output array2 */
                       const LCOUNT *const i3,        /* dest increment */
                       const LCOUNT *const l3)        /* length */
    {
    FAST  LCOUNT li2, li3;
    FAST  LCOUNT ll1, ll3;
    FAST  LCOUNT i, j, iu, iy;
    
    FAST  T      offset, gain, p, f;


    li2  = *i2;   li3    = *i3;
    ll1  = *l1;   ll3    = *l3;
    gain = *scl1; offset = *scl2;

    for (i = 0, iu = 0, iy = 0; i < ll3; i++)
        {
        p = (gain * v2[iu]) + offset;

        if (p <= ( T ) 0.0)
            {
            v3[iy] = v1[0];
            }
        else if (p >= ( T ) (ll1 - 1))
            {
            v3[iy] = v1[ll1 - 1];
            }
        else
            {
            j = (LCOUNT) p;
            f = p - ( T ) j;
            p = (v1[j + 1] - v1[j]);
            p = f * p;
            v3[iy] = (v1[j] + p);
            }

        iu += li2; iy += li3;
        }
    }


/*-h- VOID tVP_SOFTWARE_SIMPS
 *
 * Software, VP Simpson's rule integration function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SIMPS(      T      *const scl,      /* step value */
                              T      *const v1,       /* 1st input array */
                        const LCOUNT *const i1,       /* 1st increment */
                              T      *const v2,       /* output array */
                        const LCOUNT *const i2,       /* dest increment */
                        const LCOUNT *const el)       /* number of elements */
    {
    FAST  T      step, a1, a2, a3;
    
    FAST  LCOUNT li1, li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i, ai, ci;
    

    li1  = *i1; li2 = *i2;
    lel  = *el;
    step = *scl;
    
    a1    = v1[0];
    v2[0] = ( T ) 0;

    if (1 == lel)
        {
        return;
        }

    ai = li1;
    ci = li2;

    a2      = v1[li1];
    v2[li2] = (a1 + a2) * (step / ( T ) 2);

    if (2 == lel)
        {
        return;
        }

    for (i = 3; i <= lel; i++)
        {
        a3 = v1[ai + li1];

        v2[ci + li2] = v2[ci - li2] + (a1 + (( T ) 4 * a2) + a3) * (step / ( T ) 3);

        a1  = a2;
        a2  = a3;

        ai += li1;
        ci += li2;
        }
    }


/*-h- LCOUNT tVP_SOFTWARE_HIST
 *
 * Software, VP compute the Histogram function, template.
 * Will return an error if the array index attempted to go beyond 
 * the length (el).
 *
 */
template <class T>
LCOUNT tVP_SOFTWARE_HIST(      T      *const scl1,    /* max value */
                               T      *const scl2,    /* min value */

                               T      *const v1,      /* 1st input array */
                         const LCOUNT *const i1,      /* 1st increment */

                               T      *const v2,      /* output array */
                         const LCOUNT *const l2,      /* dest length */
                                                      
                         const LCOUNT *const el)      /* number of elements */
    {
    FAST  T      max, min, tmp;
    
    FAST  LCOUNT li1;
    FAST  LCOUNT lel, ll2;
    FAST  LCOUNT i, ai, idx;

          LCOUNT func_err;
    

    li1  = *i1;    
    lel  = *el;    ll2 = *l2;
    max  = *scl1;  min = *scl2;
    
    ai  = 0;
    tmp = ( T ) ll2 / (max - min);

    func_err = VP_SCA_ERROR_NONE;

    for (i = 0; i < lel; i++)
        {
        if (v1[ai] < min)
            {
            idx = 0;
            } 
        else if (v1[ai] < max)
            {
            idx = (LCOUNT) ((v1[ai] - min) * tmp);
            }
        else
            {
            idx = ll2 - 1;
            }

        if ((lel < idx) || (0 > idx))
             {
             func_err = VP_SCA_ERROR_BOUNDS;
             break;
             }

        v2[idx] = v2[idx] + ( T ) 1;

        ai += li1;
        }

    return (func_err);
    }

/*-h- VOID tVP_SOFTWARE_SIGMA
 *
 * Software, VP sigma function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SIGMA(      T      *const scl,       /* return sigma value */
                              T      *const v1,        /* 1st input array */
                        const LCOUNT *const i1,        /* 1st increment */
                        const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;

    FAST  T      avg;
    FAST  T      sum;
    FAST  T      temp;
    FAST  T      sigma;
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1  = v1; 
    li1  = *i1;
    lel  = *el;
    

    temp = ( T ) 0;
    avg  = ( T ) 0;
    sum  = ( T ) 0;
    
   

  
    for(i = 0; i < lel; i++)
    	{
        sum += *lv1;
        lv1  = &lv1[li1];
    	}

    avg = ( T )(sum / ( T ) lel);

    lv1  = v1;
    
    for (i = 0; i < lel; i++)
        {
        temp += (*lv1 - avg) * (*lv1 - avg);
        lv1   = &lv1[li1];
        }

    sigma = ( T ) sqrt(( ( T ) 1 / ( T )(lel - (LCOUNT) 1)) * temp);

    *scl  = sigma;
  
    }
    
#endif /* VP_SCALAR_HXX */

