/******************************************************************************
 * Vector Processor Functions (VP)                                            *
 *                                                                            *
 * This source file is the property of LTX Corporation.                       *
 *        Copyright 1986 - 1997, LTX Corporation.                             *
 *                                                                            *
 * vp_unary.hxx - Unary VP functions i.e. sqr, sqrt, set...                   *
 *                                                                            *
 *               NB! No Math error checking will be done by the VP functions. *
 *                   These will be handled at a higher level to improve VP    *
 *                   functions preformance.                                   *
 *                                                                            *
 *               NB! All VP functions will be multi-thread safe.              *
 *                                                                            *
 * Revision History:                                                          *
 *                                                                            *
 * 05-22-2003   tyf   Created from the files that were in "/vobs/ltx_sys/vp", *
 *                    after the removal of hardware VP code.                  *
 ******************************************************************************
 */

#ifndef VP_UNARY_HXX
#define VP_UNARY_HXX

#include <math.h>

#include "include/ltx_std.h"

/*
 ******************************************************************************
 * Public templates
 */

/*-h- VOID tVP_SOFTWARE_SQR
 *
 * Software, VP square function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SQR(      T      *const v1,        /* 1st input array */
                      const LCOUNT *const i1,        /* 1st increment */
                            T      *const v2,        /* output array */
                      const LCOUNT *const i2,        /* dest increment */
                      const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = *lv1 * *lv1;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_SQRT
 *
 * Software, VP square root function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SQRT(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = ( T ) sqrt((DOUBLE) *lv1);
        
        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_MOV
 *
 * Software, VP move / copy function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MOV(      T      *const v1,        /* 1st input array */
                      const LCOUNT *const i1,        /* 1st increment */
                            T      *const v2,        /* output array */
                      const LCOUNT *const i2,        /* dest increment */
                      const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = *lv1;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_SWAP
 *
 * Software, VP swap / exchange function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SWAP(      T      *const v1,        /* 1st input/output array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* 2nd input/output array */
                       const LCOUNT *const i2,        /* 2nd increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      tmp;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        tmp  = *lv2;
        *lv2 = *lv1;
        *lv1 = tmp;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_ABS
 *
 * Software, VP absolute value function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_ABS(      T      *const v1,        /* 1st input array */
                      const LCOUNT *const i1,        /* 1st increment */
                            T      *const v2,        /* output array */
                      const LCOUNT *const i2,        /* dest increment */
                      const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      tmp;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        tmp = *lv1;

        /* quick, any type, fabs... */
        if (( T ) 0 > tmp)
            {
            tmp *= ( T ) -1;
            }

        *lv2 = tmp;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_NEG
 *
 * Software, VP negate value function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_NEG(      T      *const v1,        /* 1st input array */
                      const LCOUNT *const i1,        /* 1st increment */
                            T      *const v2,        /* output array */
                      const LCOUNT *const i2,        /* dest increment */
                      const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = -*lv1;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_NEG
 *
 * Software, VP exponential function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_EXP(      T      *const v1,        /* 1st input array */
                      const LCOUNT *const i1,        /* 1st increment */
                            T      *const v2,        /* output array */
                      const LCOUNT *const i2,        /* dest increment */
                      const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
		*lv2 = ( T ) expl( (long double) *lv1);
        	 lv1 = &lv1[li1];
        	 lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_LOGD
 *
 * Software, VP Common Logarithm, (Base 10) function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_LOGD(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = ( T ) log10(fabs((DOUBLE) *lv1));

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_LOGE
 *
 * Software, VP Natural Logarithm function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_LOGE(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = ( T ) log((DOUBLE) *lv1);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_RECP
 *
 * Software, VP reciprocal function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_RECP(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const i2,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = ( T ) 1 / *lv1;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_REVR
 *
 * Software, VP reverse function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_REVR(      T      *const v1,        /* in/out array */
                       const LCOUNT *const i1,        /* in/out increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  LCOUNT li1;
    FAST  LCOUNT lel;
    FAST  LCOUNT i, ii1, ix1;

    FAST  T      tmp;


    ii1 = 0;
    li1 = *i1;        
    ix1 = (*el) - li1;
    lel = (*el) / (li1 * 2);

    for (i = 0; i < lel; i++)
        {
        tmp     = v1[ii1];
        v1[ii1] = v1[ix1];
        v1[ix1] = tmp;

        ii1 += li1;
        ix1 -= li1;
        }
    }


#endif /* VP_UNARY_HXX */

