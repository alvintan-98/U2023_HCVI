/******************************************************************************
 * Vector Processor Functions (VP)                                            *
 *                                                                            *
 * This source file is the property of LTX Corporation.                       *
 *        Copyright 1986 - 1997, LTX Corporation.                             *
 *                                                                            *
 * vp_complex.cxx - Complex Math Functions i.e.                               *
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

#ifndef VP_COMPLEX_HXX
#define VP_COMPLEX_HXX

#include <math.h>

#include "include/ltx_std.h"

/*
 ******************************************************************************
 * Public templates
 */

/*-h- VOID tVP_SOFTWARE_CMUL
 *
 * Software, VP complex multiply function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_CMUL(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* 2nd input array */
                       const LCOUNT *const i2,        /* 2nd increment */
                             T      *const v3,        /* output array */
                       const LCOUNT *const i3,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;
          T      *lv3;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT li3;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1 = v1;  lv2 = v2;  lv3 = v3;
    li1 = *i1; li2 = *i2; li3 = *i3;
    lel = *el;
    
    if (v1 == v3 || v2 == v3) {

        FAST T temp;
        

        for (i = 0; i < lel; i++)
        {
            temp.re = ((lv1->re * lv2->re) - (lv1->im * lv2->im));
            temp.im = ((lv1->re * lv2->im) + (lv1->im * lv2->re));
    
            lv3->re = temp.re;
            lv3->im = temp.im;
    
            lv1     = &lv1[li1];
            lv2     = &lv2[li2];
            lv3     = &lv3[li3];
        }

    }else {
        for (i = 0; i < lel; i++)
            {
            lv3->re  = ((lv1->re * lv2->re) - (lv1->im * lv2->im));
            lv3->im = ((lv1->re * lv2->im) + (lv1->im * lv2->re));
    
            lv1     = &lv1[li1];
            lv2     = &lv2[li2];
            lv3     = &lv3[li3];
            }    
        }
    }


/*-h- VOID tVP_SOFTWARE_CDIV
 *
 * Software, VP complex divide function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_CDIV(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* 2nd input array */
                       const LCOUNT *const i2,        /* 2nd increment */
                             T      *const v3,        /* output array */
                       const LCOUNT *const i3,        /* dest increment */
                       const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;
          T      *lv3;

    FAST  T      tmp;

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
        /* Not the best name but a known/common type for the template,
         * and we only want calc this once for both re and im... 
         */
        tmp.im  = ((lv2->re * lv2->re) + (lv2->im * lv2->im));

        lv3->re = ((lv1->re * lv2->re) + (lv1->im * lv2->im)) / tmp.im; 
        lv3->im = ((lv1->im * lv2->re) - (lv1->re * lv2->im)) / tmp.im;

        lv1     = &lv1[li1];
        lv2     = &lv2[li2];
        lv3     = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_MGSQ1
 *
 * Software, VP complex magnitude square function, template.
 *
 */
template <class T1, class T2>
VOID tVP_SOFTWARE_MGSQ1(      T1            dmy,  /* dummy arg to get type */
                              T2     *const v1,   /* 1st input array */
                        const LCOUNT *const i1,   /* 1st increment */
                              T2     *const v2,   /* output array */
                        const LCOUNT *const i2,   /* dest increment */
                        const LCOUNT *const el)   /* number of elements */
    {
    FAST  T2     *lv1;
    FAST  T2     *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    dmy += 1; // Stop complier warnings, not used...
    
    lv1 = v1;  lv2 = v2;
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        lv2->re = (lv1->re * lv1->re) + (lv1->im * lv1->im);
        lv2->im = ( T1 ) 0;

        lv1     = &lv1[li1];
        lv2     = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_MGSQ2
 *
 * Software, VP complex magnitude square function, template.
 *
 */
template <class T1, class T2, class T3>
VOID tVP_SOFTWARE_MGSQ2(      T1            dmy,  /* dummy arg to get type */
                              T2     *const v1,   /* 1st input array */
                        const LCOUNT *const i1,   /* 1st increment */
                              T3     *const v2,   /* output array */
                        const LCOUNT *const i2,   /* dest increment */
                        const LCOUNT *const el)   /* number of elements */
    {
    FAST  T2     *lv1;
    FAST  T3     *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    dmy += 1; // Stop complier warnings, not used...
    
    lv1 = v1;  lv2 = v2;
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = (lv1->re * lv1->re) + (lv1->im * lv1->im);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_RECT
 *
 * Software, VP complex Polar to Cartesian function, template.
 *
 */
template <class T1, class T2>
VOID tVP_SOFTWARE_RECT(      T1            dmy,  /* dummy arg to get type */
                             T2     *const v1,   /* 1st input array */
                       const LCOUNT *const i1,   /* 1st increment */
                             T2     *const v2,   /* output array */
                       const LCOUNT *const i2,   /* dest increment */
                       const LCOUNT *const el)   /* number of elements */ 
                             
    {
    FAST  T2     *lv1;
    FAST  T2     *lv2;

          T1     ca, sa;

    FAST  LCOUNT li1, li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i, ai, ci;
    

    dmy += 1; // Stop complier warnings, not used...

    lv1 = v1;  lv2 = v2;
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    ai = 0; ci = 0;

    for(i = 0; i < lel; i++)
        {
        ca = ( T1 ) cos((DOUBLE) lv1[ai].im);
        sa = ( T1 ) sin((DOUBLE) lv1[ai].im);

        lv2[ci].re = lv1[ai].re * ca;
        lv2[ci].im = lv1[ai].re * sa;

        ai += li1;
        ci += li2;
        }
    }


#endif /* VP_COMPLEX_HXX */

