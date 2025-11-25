/******************************************************************************
 * Vector Processor Functions (VP)                                            *
 *                                                                            *
 * This source file is the property of LTX Corporation.                       *
 *        Copyright 1986 - 1997, LTX Corporation.                             *
 *                                                                            *
 * vp_logical.hxx - Logical Functions i.e. and, or, xor...                    *
 *                                                                            *
 *               NB! No Math error checking will be done by the VP functions. *
 *                   These will be handled at a higher level to improve VP    *
 *                   functions preformance.                                   *
 *                                                                            *
 *               NB! All VP functions will be multi-thread safe.              *
 *                                                                            *
 * Revision History:                                                          *
 *                                                                            *
 * 05-27-2003   tyf   Created from the files that were in "/vobs/ltx_sys/vp", *
 *                    after the removal of hardware VP code.                  *
 ******************************************************************************
 */

#ifndef VP_LOGICAL_HXX
#define VP_LOGICAL_HXX

#include <math.h>

#include "include/ltx_std.h"

/*
 ******************************************************************************
 * Public templates
 */

/*-h- VOID tVP_SOFTWARE_ADD
 *
 * Software, VP logical AND function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_AND(      T      *const v1,        /* 1st input array */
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
        *lv3 = *lv1 & *lv2;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_OR
 *
 * Software, VP logical OR function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_OR(      T      *const v1,        /* 1st input array */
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
        *lv3 = *lv1 | *lv2;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_XOR
 *
 * Software, VP logical XOR function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_XOR(      T      *const v1,        /* 1st input array */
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
        *lv3 = *lv1 ^ *lv2;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_CMPEQ
 *
 * Software, VP compare to equal function, template.
 *
 * As this function does not take Epsilon into consideration,
 * the results could be incorrect. This was done to be backwards
 * compatible with our legacy code. However, the code was changed
 * from using the 'equal to' to using 'greater than' and 'less than'
 * which is a better (some-what) implementation. What is really
 * required is a function that takes Epsilon into consideration...
 */
template <class T>
VOID tVP_SOFTWARE_CMPEQ(      T      *const v1,        /* 1st input array */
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

    FAST  LCOUNT li1, li2, li3;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2;  lv3 = v3;
    li1 = *i1; li2 = *i2; li3 = *i3;
    lel = *el;

    for (i = 0; i < lel; i++)
        {
        if (*lv1 > *lv2)
            {
            /* Not equal to... */
            *lv3 = ( T ) 0;
            }
        else if (*lv1 < *lv2)
            {
            /* Not equal to... */
            *lv3 = ( T ) 0;
            }
        else 
            {
            /* Equal to (more-or-less, epsilon)... */ 
            *lv3 = ( T ) 1;
            }

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_CMPGE
 *
 * Software, VP compare 'greater than' or 'equal to' function, template.
 *
 * As this function does not take Epsilon into consideration,
 * the results could be incorrect. This was done to be backwards
 * compatible with our legacy code. However, the code was changed
 * from using the 'equal to' to using 'greater than' and 'less than'
 * which is a better (some-what) implementation. What is really
 * required is a function that takes Epsilon into consideration...
 */
template <class T>
VOID tVP_SOFTWARE_CMPGE(      T      *const v1,        /* 1st input array */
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

    FAST  LCOUNT li1, li2, li3;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2;  lv3 = v3;
    li1 = *i1; li2 = *i2; li3 = *i3;
    lel = *el;

    for (i = 0; i < lel; i++)
        {
        if (*lv1 < *lv2)
            {
            /* Not 'greater than' or 'equal to'... */
            *lv3 = ( T ) 0;
            }
        else 
            {
            /* 'Greater than' or 'equal to' (more-or-less, epsilon)... */ 
            *lv3 = ( T ) 1;
            }

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_CMPGT
 *
 * Software, VP compare 'greater than' function, template.
 *
 * As this function does not take Epsilon into consideration,
 * the results could be incorrect. This was done to be backwards
 * compatible with our legacy code. However, the code was changed
 * from using the 'equal to' to using 'greater than' and 'less than'
 * which is a better (some-what) implementation. What is really
 * required is a function that takes Epsilon into consideration...
 */
template <class T>
VOID tVP_SOFTWARE_CMPGT(      T      *const v1,        /* 1st input array */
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

    FAST  LCOUNT li1, li2, li3;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2;  lv3 = v3;
    li1 = *i1; li2 = *i2; li3 = *i3;
    lel = *el;

    for (i = 0; i < lel; i++)
        {
        if (*lv1 > *lv2)
            {
            /* 'Greater than'... */ 
            *lv3 = ( T ) 1;
            }
        else 
            {
            /* 'Less than' or 'equal to' (more-or-less, epsilon)... */
            *lv3 = ( T ) 0;
            }

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


#endif /* VP_LOGICAL_HXX */

