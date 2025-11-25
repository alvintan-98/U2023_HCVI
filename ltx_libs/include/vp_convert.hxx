/******************************************************************************
 * Vector Processor Functions (VP)                                            *
 *                                                                            *
 * This source file is the property of LTX Corporation.                       *
 *        Copyright 1986 - 1997, LTX Corporation.                             *
 *                                                                            *
 * vp_convert.hxx - Convert or Cast Functions i.e. int to float... This code  *
 *                                                                            *
 *               NB! No Math error checking will be done by the VP functions. *
 *                   These will be handled at a higher level to improve VP    *
 *                   functions preformance.                                   *
 *                                                                            *
 *               NB! All VP functions will be multi-thread safe.              *
 *                                                                            *
 * Revision History:                                                          *
 *                                                                            *
 * 06-11-2003   tyf   Created from the files that were in "/vobs/ltx_sys/vp", *
 *                    after the removal of hardware VP code.                  *
 ******************************************************************************
 */

#ifndef VP_CONVERT_HXX
#define VP_CONVERT_HXX

#include "include/ltx_std.h"

/*
 ******************************************************************************
 * Public templates
 */

/*-h- VOID tVP_SOFTWARE_CAST_TYPE2TYPE
 *
 * Software, VP typecast function, template.
 *
 */
template <class T1, class T2>
VOID tVP_SOFTWARE_CAST_TYPE2TYPE(      T1     *const v1,        /* 1st input array */
                                 const LCOUNT *const i1,        /* 1st increment */
                                       T2     *const v2,        /* output array */
                                 const LCOUNT *const i2,        /* dest increment */
                                 const LCOUNT *const el)        /* number of elements */
    {
    FAST  T1     *lv1;
    FAST  T2     *lv2;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = ( T2 ) *lv1;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_DIV_BITSIZE_S
 *
 * Software, VP fractional values of bit size (SIGNED) of type function, 
 * template.
 *
 */
template <class T1, class T2>
VOID tVP_SOFTWARE_DIV_BITSIZE_S(      T1     *const v1, /* 1st input array */
                                const LCOUNT *const i1, /* 1st increment */
                                      T2     *const v2, /* output array */
                                const LCOUNT *const i2, /* dest increment */
                                const LCOUNT *const el) /* number of elements */
    {
    FAST  T1     *lv1;
    FAST  T2     *lv2;

    FAST  T2     signed_pow_bitsize;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;

          LCOUNT bitsizeof;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;

    bitsizeof = (sizeof( T1 ) * 8) - 1; // NB! Treats this as signed, hence (- 1)!!!

    for (i = 1, signed_pow_bitsize = ( T2 ) 1; i <= bitsizeof; i++)
        {
        signed_pow_bitsize *= ( T2 ) 2;
        }
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = (( T2 ) *lv1) / signed_pow_bitsize;

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


/*-h- VOID tVP_SOFTWARE_MUL_BITSIZE_S
 *
 * Software, VP fractional values of bit size (SIGNED) of type function, 
 * template.
 *
 */
template <class T1, class T2>
VOID tVP_SOFTWARE_MUL_BITSIZE_S(      T1     *const v1, /* 1st input array */
                                const LCOUNT *const i1, /* 1st increment */
                                      T2     *const v2, /* output array */
                                const LCOUNT *const i2, /* dest increment */
                                const LCOUNT *const el) /* number of elements */
    {
    FAST  T1     *lv1;
    FAST  T2     *lv2;

    FAST  T2     signed_pow_bitsize;

    FAST  LCOUNT li1;
    FAST  LCOUNT li2;
    FAST  LCOUNT lel;
    FAST  LCOUNT i;

          LCOUNT bitsizeof;
    

    lv1 = v1;  lv2 = v2; 
    li1 = *i1; li2 = *i2;
    lel = *el;

    bitsizeof = (sizeof( T2 ) * 8) - 1; // NB! Treats this as signed, hence (- 1)!!!

    for (i = 1, signed_pow_bitsize = T2(1); i <= bitsizeof; i++)
        {
        signed_pow_bitsize = (T2) (signed_pow_bitsize * T2(2));
        }
    
    for (i = 0; i < lel; i++)
        {
        *lv2 = (T2) ((T2) (*lv1) * signed_pow_bitsize);

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        }
    }


#endif /* VP_CONVERT_HXX */

