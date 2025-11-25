/******************************************************************************
 * Vector Processor Functions (VP)                                            *
 *                                                                            *
 * This source file is the property of LTX Corporation.                       *
 *        Copyright 1986 - 1997, LTX Corporation.                             *
 *                                                                            *
 * vp_trig.cxx - Trigonometry Functions i.e. sin, cos, tan...                 *
 *                                                                            *
 *               NB! No Math error checking will be done by the VP functions. *
 *                   These will be handled at a higher level to improve VP    *
 *                   functions preformance.                                   *
 *                                                                            *
 *               NB! All VP functions will be multi-thread safe.              *
 *                                                                            *
 * Revision History:                                                          *
 *                                                                            *
 * 05-28-2003   tyf   Created from the files that were in "/vobs/ltx_sys/vp", *
 *                    after the removal of hardware VP code.                  *
 ******************************************************************************
 */

#ifndef VP_TRIG_HXX
#define VP_TRIG_HXX

#include <math.h>

#include "include/ltx_std.h"

/*
 ******************************************************************************
 * Public templates
 */

/*-h- VOID tVP_SOFTWARE_SIN
 *
 * Software, VP sine function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SIN(      T      *const v1,        /* 1st input array */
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
        *lv2 = ( T ) sin((DOUBLE) *lv1);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_ASIN
 *
 * Software, VP arc sine function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_ASIN(      T      *const v1,        /* 1st input array */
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
        *lv2 = ( T ) asin((DOUBLE) *lv1);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_COS
 *
 * Software, VP cosine function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_COS(      T      *const v1,        /* 1st input array */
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
        *lv2 = ( T ) cos((DOUBLE) *lv1);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_TAN
 *
 * Software, VP tangent function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_TAN(      T      *const v1,        /* 1st input array */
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
        *lv2 = ( T ) tan((DOUBLE) *lv1);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_ATAN
 *
 * Software, VP atan function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_ATAN(      T      *const v1,        /* 1st input array */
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
        *lv2 = ( T ) atan((DOUBLE) *lv1);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_ATAN2
 *
 * Software, VP arc tangent 2 function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_ATAN2(      T      *const v1,        /* 1st input array */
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

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT li3;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1 = v1;  lv2 = v2;  lv3 = v3; 
    li1 = *i1; li2 = *i2; li3 = *i3;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv3 = ( T ) atan2((DOUBLE) *lv2, (DOUBLE) *lv1);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


#endif /* VP_TRIG_HXX */

