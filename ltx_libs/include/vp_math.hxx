/******************************************************************************
 * Vector Processor Functions (VP)                                            *
 *                                                                            *
 * This source file is the property of LTX Corporation.                       *
 *        Copyright 1986 - 1997, LTX Corporation.                             *
 *                                                                            *
 * vp_math.hxx - Mathematical Functions i.e. add, sub, div...                 *
 *                                                                            *
 *               NB! No Math error checking will be done by the VP functions. *
 *                   These will be handled at a higher level to improve VP    *
 *                   functions preformance.                                   *
 *                                                                            *
 *               NB! All VP functions will be multi-thread safe.              *
 *                                                                            *
 * Revision History:                                                          *
 *                                                                            *
 * 05-15-2003   tyf   Created from the files that were in "/vobs/ltx_sys/vp", *
 *                    after the removal of hardware VP code.                  *
 ******************************************************************************
 */

#ifndef VP_MATH_HXX
#define VP_MATH_HXX

#include <math.h>

#include "include/ltx_std.h"

/*
 ******************************************************************************
 * Public templates
 */

/*-h- VOID tVP_SOFTWARE_ADD
 *
 * Software, VP addition function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_ADD(      T      *const v1,        /* 1st input array */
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
        *lv3 = *lv1 + *lv2;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_SUB
 *
 * Software, VP subtraction function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_SUB(      T      *const v1,        /* 1st input array */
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
        *lv3 = *lv1 - *lv2;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_DIV
 *
 * Software, VP division function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_DIV(      T      *const v1,        /* 1st input array */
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
        *lv3 = *lv1 / *lv2;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_MUL
 *
 * Software, VP multiplication function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MUL(      T      *const v1,        /* 1st input array */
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
        *lv3 = *lv1 * *lv2;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_XPWY
 *
 * Software, VP X to the power of Y function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_XPWY(      T      *const v1,        /* 1st input array */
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
        *lv3 = ( T ) pow((DOUBLE) *lv1, (DOUBLE) *lv2);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_MAX
 *
 * Software, VP maximum function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MAX(      T      *const v1,        /* 1st input array */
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
        *lv3 = LTX_MAX(*lv1, *lv2);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_MIN
 *
 * Software, VP minimum function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MIN(      T      *const v1,        /* 1st input array */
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
        *lv3 = LTX_MIN(*lv1, *lv2);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_ROUND
 *
 * Software, VP round function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_ROUND(      T      *const v1,        /* 1st input array */
                        const LCOUNT *const i1,        /* 1st increment */
                              T      *const v2,        /* output array */
                        const LCOUNT *const i2,        /* dest increment */
                        const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      tmp1;
    FAST  T      tmp2;
    FAST  T      val;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    lv1 = v1;  lv2 = v2;
    li1 = *i1; li2 = *i2;
    lel = *el;

    for (i = 0; i < lel; i++)
        {
        tmp1 = *lv1;

        if (tmp1 < ( T ) 0)
            {
            // Neg number...
            tmp2 = ( T ) ceil((DOUBLE) tmp1);
            val  =  (tmp1 - tmp2) * ( T ) -1;

            if (val > ( T ) 0.5)
                {
                // Greater than...
                // SPR 106989 - Ken - If val is > 0.5 then bumping it by 0.5 is sufficient
                tmp1 -= ( T ) 0.5;
                val   = ( T ) ceil((DOUBLE) tmp1);
                }
            else if(val < ( T ) 0.5)
                {
                // Less than...
                val = tmp2;
                }
            else
                {
                // Equal to...
                if ((LCOUNT) tmp1 % 2)
                    {
                    // Odd number, round to the even number...
                    tmp1 -= ( T ) 1.0;
                    val   = ( T ) ceil((DOUBLE) tmp1);
                    }
                else
                    {
                    val = tmp2;
                    }
                }
            }
        else
            {
            // Pos number...
            tmp2 = ( T ) floor((DOUBLE) tmp1);
            val  =  tmp1 - tmp2;

            if (val > ( T ) 0.5)
                {
                // Greater than...
                // SPR 106989 - Ken - If val is > 0.5 then bumping it by 0.5 is sufficient
                tmp1 += ( T ) 0.5;
                val   = ( T ) floor((DOUBLE) tmp1);
                }
            else if(val < ( T ) 0.5)
                {
                // Less than...
                val = tmp2;
                }
            else
                {
                // Equal to...
                if ((LCOUNT) tmp1 % 2)
                    {
                    // Odd number, round to the even number...
                    tmp1 += ( T ) 1.0;
                    val   = ( T ) floor((DOUBLE) tmp1);
                    }
                else
                    {
                    val = tmp2;
                    }
                }
            }

        *lv2 = val;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_TRUNC
 *
 * Software, VP truncate function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_TRUNC(      T      *const v1,        /* 1st input array */
                        const LCOUNT *const i1,        /* 1st increment */
                              T      *const v2,        /* output array */
                        const LCOUNT *const i2,        /* dest increment */
                        const LCOUNT *const el)        /* number of elements */
    {
    FAST  T      *lv1;
    FAST  T      *lv2;

    FAST  T      tmp;
    FAST  T      val;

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

        if (tmp < ( T ) 0)
            {
            // Neg number...
            val = ( T ) ceil((DOUBLE) tmp);
            }
        else
            {
            // Pos number...
            val = ( T ) floor((DOUBLE) tmp);
            }

        *lv2 = val;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_PICK
 *
 * Software, VP pick function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_PICK(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const start1,    /* 1st start pos */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* output array */
                       const LCOUNT *const start2,    /* dest start pos */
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

    lv1 = &v1[*start1];	
    lv2 = &v2[*start2];
	
    for (i = 0; i < lel; i++)
        {
        *lv2 = *lv1;

        lv1  = &lv1[li1];
        lv2  = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_MERGE
 *
 * Software, VP merge function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MERGE(      T      *const v1,        /* 1st input array */
                        const LCOUNT *const i1,        /* 1st increment */
                              T      *const v2,        /* 2nd input array */
                        const LCOUNT *const i2,        /* 2nd increment */
                              T      *const v3,        /* 3rd input array */
                        const LCOUNT *const i3,        /* 3rd increment */
                              T      *const v4,        /* output array */
                        const LCOUNT *const i4,        /* dest increment */
                        const LCOUNT *const el)        /* number of elements */
    {
    FAST  LCOUNT li1, li2, li3, li4;
    FAST  LCOUNT ii1, ii2, ii3, ii4;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;


    ii1 = 0;   ii2 = 0;   ii3 = 0;   ii4 = 0;
    li1 = *i1; li2 = *i2; li3 = *i3; li4 = *i4;
    lel = *el;

    for (i = 0; i < lel; i++)
        {
        if (v3[ii3] < ( T ) 0)
            {
            v4[ii4] = v2[ii2];
            }
        else
            {
            v4[ii4] = v1[ii1];
            }

        ii1 += li1;
        ii2 += li2;
        ii3 += li3;
        ii4 += li4;
        }
    }


#endif /* VP_MATH_HXX */

