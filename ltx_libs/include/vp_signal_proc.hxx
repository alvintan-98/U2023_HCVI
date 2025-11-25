/******************************************************************************
 * Vector Processor Functions (VP)                                            *
 *                                                                            *
 * This source file is the property of LTX Corporation.                       *
 *        Copyright 1986 - 1997, LTX Corporation.                             *
 *                                                                            *
 * vp_signal_proc.hxx - Signal Processing Functions                           *
 *                                                                            *
 *              NB! No Math error checking will be done by the VP functions.  *
 *                  These will be handled at a higher level to improve VP     *
 *                  functions preformance.                                    *
 *                                                                            *
 *              NB! All VP functions will be multi-thread safe.               *
 *                                                                            *
 * Revision History:                                                          *
 *                                                                            *
 * 06-18-2003   tyf   Created from the files that were in "/vobs/ltx_sys/vp", *
 *                    after the removal of hardware VP code.                  *
 ******************************************************************************
 */

#ifndef VP_SIG_PROC_HXX
#define VP_SIG_PROC_HXX

#include <math.h>
#include <malloc.h>

#include "include/ltx_std.h"

/* Error return codes... */
#define VP_SIG_ERROR_NONE                                  (0)
#define VP_SIG_ERROR_BOUNDS                                (1)
#define VP_SIG_ERROR_MEMALLOC                              (2)

#define VP_SIG_PI                                          (3.14159265)
#define VP_SIG_NEGPI                              (-VP_SIG_PI)


/*
 ******************************************************************************
 * Public templates
 */

/*-h- VOID tVP_SOFTWARE_BOUND
 *
 * Software, VP bound to limits function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_BOUND(      T      *const v1,        /* 1st input array */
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

    FAST  T      pos_val;
    FAST  T      neg_val;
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
        pos_val = ( T ) fabs((DOUBLE) *lv2);
        neg_val = -pos_val;

        tmp = *lv1;

        if (tmp > pos_val)
            {
            *lv3 = pos_val;
            }
        else if (tmp < neg_val)
            {
            *lv3 = neg_val;
            }
        else
            {
            *lv3 = tmp;
            }

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_IBOUND
 *
 * Software, VP inverse bound to limits function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_IBOUND(      T      *const v1,        /* 1st input array */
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

    FAST  T      pos_val;
    FAST  T      neg_val;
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
        pos_val = ( T ) fabs((DOUBLE) *lv2);
        neg_val = -pos_val;

        tmp = *lv1;

        if (( T ) fabs((DOUBLE) tmp) > pos_val)
            {
            *lv3 = tmp;
            }
        else if (tmp < ( T ) 0)
            {
            *lv3 = neg_val;
            }
        else
            {
            *lv3 = pos_val;
            }

        lv1 = &lv1[li1];
        lv2 = &lv2[li2];
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_CONV
 *
 * Software, VP convolution function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_CONV(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* 2nd input array */
                       const LCOUNT *const i2,        /* 2nd increment */
                       const LCOUNT *const el2,       /* 2nd req elements */
                             T      *const v3,        /* output array */
                       const LCOUNT *const i3,        /* dest increment */
                       const LCOUNT *const el3)       /* dest req elements */
    {
    FAST  T      *lv1;     
    FAST  T      *lv2;     
    FAST  T      *lv3;

    FAST  LCOUNT li1, li2, li3;
    FAST  LCOUNT i, j, k;

          LCOUNT le2, le3;

    lv1 = v1;   lv2 = v2;   lv3 = v3;
    li1 = *i1;  li2 = *i2;  li3 = *i3;
                le2 = *el2; le3 = *el3;
    
    for (i = 0; i < le3; i++)
        {
        *lv3 = ( T ) 0;
        for (j = le2 - 1, k = i * li1; j >= 0; j--, k += li1)
            {
            *lv3 = (lv1[k] * lv2[j * li2]) + *lv3; 
            }
        
        lv3 = &lv3[li3];
        }
    }


/*-h- VOID tVP_SOFTWARE_CORR
 *
 * Software, VP correlation function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_CORR(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* 2nd input array */
                       const LCOUNT *const i2,        /* 2nd increment */
                       const LCOUNT *const el2,       /* 2nd req elements */
                             T      *const v3,        /* output array */
                       const LCOUNT *const i3,        /* dest increment */
                       const LCOUNT *const el3)       /* dest req elements */
    {
    FAST  T      *lv1;     
    FAST  T      *lv2;     
    FAST  T      *lv3;

    FAST  LCOUNT li1, li2, li3;
    FAST  LCOUNT i, j, k;

          LCOUNT le2;
          LCOUNT le3;
    

    lv1 = v1;   lv2 = v2;   lv3 = v3;
    li1 = *i1;  li2 = *i2;  li3 = *i3;
                le2 = *el2; le3 = *el3;
    
    for (i = 0; i < le3; i++)
        {
        *lv3 = ( T ) 0;
        for (j = 0, k = i * li1; j < le2; j++, k += li1)
            {
            *lv3 = (lv1[k] * lv2[j * li2]) + *lv3; 
            }
        
        lv3 = &lv3[li3];
        }
    }


/*-h- LCOUNT tVP_SOFTWARE_SCAT_ADD
 *
 * Software, VP scattered add function, template.
 * Will return an error if the array idx attempted to go beyond 
 * the length (el)
 */
template <class T1, class T2>
LCOUNT tVP_SOFTWARE_SCAT_ADD(      T1     *const v1,        /* 1st input array */
                             const LCOUNT *const i1,        /* 1st increment */
                                   T2     *const v2,        /* 2nd input array */
                             const LCOUNT *const i2,        /* 2nd increment */
                                   T1     *const v3,        /* output array */
                             const LCOUNT *const el)        /* req elements */
    {
    FAST  T1     *lv1;     
    FAST  T1     *lv3;

    FAST  T2     *lv2;     

    FAST  LCOUNT li1, li2;
    FAST  LCOUNT ii1, ii2;

    FAST  LCOUNT i, le;  
    FAST  LCOUNT idx;

          LCOUNT func_err;
    

    lv1 = v1;   lv2 = v2;   lv3 = v3;
    li1 = *i1;  li2 = *i2;  
    le  = *el; 

    ii1 = 0; ii2 = 0;   

    func_err = VP_SIG_ERROR_NONE;

    for (i = 0; i < le; i++)
        {
        idx = (LCOUNT) lv2[ii2];

        if ((le < idx) || (0 > idx))
            {
            func_err = VP_SIG_ERROR_BOUNDS;
            break;
            }

        lv3[idx] = lv3[idx] + lv1[ii1];

        ii1 += li1;
        ii2 += li2;
        }

    return (func_err);
    }


/*-h- LCOUNT tVP_SOFTWARE_SCAT
 *
 * Software, VP scatter function, template.
 * Will return an error if the array idx attempted to go beyond 
 * the length (el)
 */
template <class T1, class T2>
LCOUNT tVP_SOFTWARE_SCAT(      T1     *const v1,        /* 1st input array */
                         const LCOUNT *const i1,        /* 1st increment */
                               T2     *const v2,        /* 2nd input array */
                         const LCOUNT *const i2,        /* 2nd increment */
                               T1     *const v3,        /* output array */
                         const LCOUNT *const el)        /* req elements */
    {
    FAST  T1     *lv1;     
    FAST  T1     *lv3;

    FAST  T2     *lv2;     

    FAST  LCOUNT li1, li2;
    FAST  LCOUNT ii1, ii2;

    FAST  LCOUNT i, le;
    FAST  LCOUNT idx;

          LCOUNT func_err;
    

    lv1 = v1;   lv2 = v2;   lv3 = v3;
    li1 = *i1;  li2 = *i2;  
    le  = *el;  

    ii1 = 0; ii2 = 0;   

    func_err = VP_SIG_ERROR_NONE;

    for (i = 0; i < le; i++)
        {
        idx = (LCOUNT) lv2[ii2];

        if ((le < idx) || (0 > idx))
            {
            func_err = VP_SIG_ERROR_BOUNDS;
            break;
            }

        lv3[idx] = lv1[ii1];

        ii1 += li1;
        ii2 += li2;
        }

    return (func_err);
    }


/*-h- LCOUNT tVP_SOFTWARE_GATH
 *              
 * Software, VP gather function, template.
 * Will return an error if the array idx attempted to go beyond 
 * the length (l1).
 * NB! Array idx starts from ZERO.
 */
template <class T1, class T2>
LCOUNT tVP_SOFTWARE_GATH(      T1     *const v1,        /* 1st input array */
                         const LCOUNT *const l1,        /* 1st array length */
                               T2     *const v2,        /* 2nd input array */
                         const LCOUNT *const i2,        /* 2nd increment */
                               T1     *const v3,        /* output array */
                         const LCOUNT *const i3,        /* dest increment */
                         const LCOUNT *const el)        /* req elements */
    {
    FAST  T1     *lv1;     
    FAST  T1     *lv3;

    FAST  T2     *lv2;     

    FAST  LCOUNT li2, li3;
    FAST  LCOUNT ii2, ii3;

    FAST  LCOUNT i, le, ll1;
    FAST  LCOUNT idx;

          LCOUNT func_err;
    

    lv1 = v1;   lv2 = v2;   lv3 = v3;
                li2 = *i2;  li3 = *i3;  
    le  = *el;  ll1 = *l1;
    
    ii2 = 0; ii3 = 0;   

    func_err = VP_SIG_ERROR_NONE;

    for (i = 0; i < le; i++)
        {
        idx = (LCOUNT) lv2[ii2];

        if ((ll1 < idx) || (0 > idx))
            {
            func_err = VP_SIG_ERROR_BOUNDS;
            break;
            }

        lv3[ii3] = lv1[idx];

        ii2 += li2;
        ii3 += li3;
        }

    return (func_err);
    }


/*-h- LCOUNT tVP_SOFTWARE_INDEX
 *              
 * Software, VP idx function, template.
 * Will return an error if the array idx attempted to go beyond 
 * the length (l1).
 * NB! Array idx starts from ONE.
 */
template <class T1, class T2>
LCOUNT tVP_SOFTWARE_INDEX(      T1     *const v1,        /* 1st input array */
                          const LCOUNT *const l1,        /* 1st array length */
                                T2     *const v2,        /* 2nd input array */
                          const LCOUNT *const i2,        /* 2nd increment */
                                T1     *const v3,        /* output array */
                          const LCOUNT *const i3,        /* dest increment */
                          const LCOUNT *const el)        /* req elements */
    {
    FAST  T1     *lv1;     
    FAST  T1     *lv3;

    FAST  T2     *lv2;     

    FAST  LCOUNT li2, li3;
    FAST  LCOUNT ii2, ii3;

    FAST  LCOUNT i, le, ll1;
    FAST  LCOUNT idx;

          LCOUNT func_err;
    

    lv1 = v1;   lv2 = v2;   lv3 = v3;
                li2 = *i2;  li3 = *i3;  
    le  = *el;  ll1 = *l1;
    
    ii2 = 0; ii3 = 0;   

    func_err = VP_SIG_ERROR_NONE;

    for (i = 0; i < le; i++)
        {
        idx = ((LCOUNT) lv2[ii2]) - 1;

        if ((ll1 < idx) || (0 > idx))
            {
            func_err = VP_SIG_ERROR_BOUNDS;
            break;
            }

        lv3[ii3] = lv1[idx];

        ii2 += li2;
        ii3 += li3;
        }

    return (func_err);
    }


/*-h- VOID tVP_SOFTWARE_COMP
 *              
 * Software, VP compress function, template.
 */
template <class T>
VOID tVP_SOFTWARE_COMP(      T      *const v1,        /* 1st input array */
                       const LCOUNT *const i1,        /* 1st increment */
                             T      *const v2,        /* 2nd input array */
                       const LCOUNT *const i2,        /* 2nd increment */
                             T      *const v3,        /* output array */
                       const LCOUNT *const i3,        /* dest increment */
                       const LCOUNT *const el)        /* req elements */
    {
    FAST  T      *lv1;     
    FAST  T      *lv2;     
    FAST  T      *lv3;

    FAST  LCOUNT li1, li2, li3;
    FAST  LCOUNT ii1, ii2, ii3;

    FAST  LCOUNT i, le;


    lv1 = v1;   lv2 = v2;   lv3 = v3;
    li1 = *i1;  li2 = *i2;  li3 = *i3;
    le  = *el; 
    
    ii1 = 0; ii2 = 0; ii3 = 0;   

    for (i = 0; i < le; i++)
        {
        // This will give compiler warnings when when T is unsigned date type such as LWORD
        //if ((v2[ii2] > ( T ) 0) || (v2[ii2] < ( T ) 0))
            /* Same as "!=", but a bit 'better' to use above method
             * for floating point numbers. Epsilon is NOT used in 
             * our code (overhead not worth the effort...) ??????
             */
        if ((v2[ii2] != ( T ) 0))
            {
            v3[ii3] = v1[ii1];

            ii3 += li3;
            }

        ii1 += li1;
        ii2 += li2;
        }
    }



/*-h- LCOUNT tVP_SOFTWARE_SIFFT
 *
 * Software, VP sequential, inverse forward Fourier Transform, template.
 * Will return an error if the calloc failed.
 */
template <class T1, class T2> 
LCOUNT tVP_SOFTWARE_SIFFT(      T1     *const v1,        /* 1st input array */
                          const LCOUNT *const i1,        /* 1st increment */
                                T2     *const v2,        /* output array */
                          const LCOUNT *const i2,        /* dest increment */
                          const LCOUNT *const el)        /* req elements */
    {
          T1     *acc_vec;

    FAST  T1     w, x;

#ifdef LINUX_TARGET
    FAST  T1     tmp, tmp2;
#endif
    
          T2     theta;

    FAST  LCOUNT li1, li2;

    FAST  LCOUNT i, j, k, m, le;  

          LCOUNT complx_size, mmax, istep;


    li1 = *i1;  li2 = *i2;  
    le  = (*el / 2) + 1; 

    complx_size = *el;
    mmax        = complx_size / 2;

    acc_vec = ( T1 *)calloc(sizeof( T1 ), (le * 2));
    if (NULL == acc_vec)
        {
        return (VP_SIG_ERROR_MEMALLOC);
        }

    for (j = 0, i = 0; i < le; i++, j += li1) 
        {
        acc_vec[i].re = v1[j].re;
        acc_vec[i].im = v1[j].im;
        }

    k = (li1 * le) - 1;
    for (j = 1, m = 1, i = le; i < complx_size; i++, m++, j += li1)
        {
        acc_vec[i].re =  v1[(k - j)].re;
        acc_vec[i].im = -v1[(k - j)].im;
        }

    while (mmax > 0) 
        { 
        istep = mmax * 2;

        for (m = 0; m < mmax; m++)  
            {
            theta = (( T2 )VP_SIG_NEGPI * ( T2 )(1 - (m + 1))) / ( T2 ) mmax;
             
            w.re = ( T2 ) cos((DOUBLE) theta);
            w.im = ( T2 ) sin((DOUBLE) theta);
             
            for (i = m; i < complx_size; i += istep) 
                {
                j = i + mmax;
                x.re = acc_vec[i].re - acc_vec[j].re;
                x.im = acc_vec[i].im - acc_vec[j].im;
                    
                acc_vec[i].re = acc_vec[i].re + acc_vec[j].re;
                acc_vec[i].im = acc_vec[i].im + acc_vec[j].im;

                // Both statement: acc_vec[j].re = (w.re * x.re) - (w.im * x.im);
                // and acc_vec[j].im = (w.re * x.im) + (w.im * x.re); might give a different result
                // in Linux build.  Dont know why yet.  The workaround is to use temp variables.
#ifdef LINUX_TARGET
                tmp.re = (w.re * x.re);
                tmp2.re = (w.im * x.im);
                acc_vec[j].re = tmp.re - tmp2.re;
                tmp.im = (w.re * x.im);
                tmp2.im = (w.im * x.re);
                acc_vec[j].im = tmp.im + tmp2.im;
#else           
                acc_vec[j].re = (w.re * x.re) - (w.im * x.im);
                acc_vec[j].im = (w.re * x.im) + (w.im * x.re);
#endif
                }
            }

        mmax /= 2;
        }

    x.re = (( T2 ) 1) / ( T2 ) complx_size;
    x.im = ( T2 ) 0;
    for (i = 0; i < complx_size; i++) 
        {
        acc_vec[i].re = (acc_vec[i].re * x.re) - (acc_vec[i].im * x.im);
        acc_vec[i].im = (acc_vec[i].re * x.im) + (acc_vec[i].im * x.re);
        }
       
    /* Index adjust... */
    for (i = 0, j = 0; i < complx_size; i++) 
        {
        if (i - j < 0) 
            {
            /* j idx is one based... */
            x.re = acc_vec[j].re;
            x.im = acc_vec[j].im;

            /* i idx is zero based... */
            acc_vec[j].re = acc_vec[i].re;
            acc_vec[j].im = acc_vec[i].im;

            acc_vec[i].re = x.re;
            acc_vec[i].im = x.im;
            }

        m = complx_size / 2;

        while (j - m >= 0) 
            {
            j -= m;
            m  = (m + 1) / 2;
            }

        j += m;
        }

    for (j = 0, i = 0; i < complx_size; i++, j += li2) 
        {
        v2[j] = acc_vec[i].re;
        }

    free(acc_vec);

    return (VP_SIG_ERROR_NONE);
    }


/*-h- LCOUNT tVP_SOFTWARE_SFFT
 *
 * Software, VP sequential, forward Fourier Transform, template.
 * Will return an error if the calloc failed.
 */
template <class T1, class T2> 
LCOUNT tVP_SOFTWARE_SFFT(      T1     *const v1,        /* 1st input array */
                         const LCOUNT *const i1,        /* 1st increment */
                               T2     *const v2,        /* output array */
                         const LCOUNT *const i2,        /* dest increment */
                         const LCOUNT *const el)        /* req elements */
    {
          T2     *acc_vec;

    FAST  T2     w, x;

#ifdef LINUX_TARGET
    FAST  T2     tmp, tmp2;
#endif

          T1     theta;

    FAST  LCOUNT li1, li2;

    FAST  LCOUNT i, j, m, le;  

          LCOUNT mmax, istep;


    li1 = *i1;  li2 = *i2;  
    le  = *el; 

    mmax = le / 2;

    acc_vec = ( T2 *)calloc(sizeof( T2 ), le);
    if (NULL == acc_vec)
        {
        return (VP_SIG_ERROR_MEMALLOC);
        }

    for (j = 0, i = 0; i < le; i++, j += li1) 
        {
        acc_vec[i].re = v1[j];
        acc_vec[i].im = ( T1 ) 0;
        }

    while (mmax > 0) 
        { 
        istep = mmax * 2;

        for (m = 0; m < mmax; m++)  
            {
            theta = (( T1 ) VP_SIG_PI * ( T1 )(1 - (m + 1))) / ( T1 ) mmax;
             
            w.re = ( T1 ) cos((DOUBLE) theta);
            w.im = ( T1 ) sin((DOUBLE) theta);
             
            for (i = m; i < le; i += istep) 
                {
                j = i + mmax;
                x.re = acc_vec[i].re - acc_vec[j].re;
                x.im = acc_vec[i].im - acc_vec[j].im;

                acc_vec[i].re = acc_vec[i].re + acc_vec[j].re;
                acc_vec[i].im = acc_vec[i].im + acc_vec[j].im;
                
                // Both statement: acc_vec[j].re = (w.re * x.re) - (w.im * x.im);
                // and acc_vec[j].im = (w.re * x.im) + (w.im * x.re); might give a different result
                // in Linux build.  Dont know why yet.  The workaround is to use temp variables.
#ifdef LINUX_TARGET
                tmp.re = (w.re * x.re);
                tmp2.re = (w.im * x.im);
                acc_vec[j].re = tmp.re - tmp2.re;
                tmp.im = (w.re * x.im);
                tmp2.im = (w.im * x.re);
                acc_vec[j].im = tmp.im + tmp2.im;
#else
                acc_vec[j].re = (w.re * x.re) - (w.im * x.im);
                acc_vec[j].im = (w.re * x.im) + (w.im * x.re);
#endif
                }
            }

        mmax /= 2;
        }

    /* Index adjust... */
    for (i = 0, j = 0; i < le; i++) 
        {
        if (i - j < 0) 
            {
            /* j idx is one based... */
            x.re = acc_vec[j].re;
            x.im = acc_vec[j].im;

            /* i idx is zero based... */
            acc_vec[j].re = acc_vec[i].re;
            acc_vec[j].im = acc_vec[i].im;

            acc_vec[i].re = x.re;
            acc_vec[i].im = x.im;
            }

        m = le / 2;

        while (j - m >= 0) 
            {
            j -= m;
            m  = (m + 1) / 2;
            }

        j += m;
        }

    le = (le / 2) + 1;
    for (j = 0, i = 0; i < le; i++, j += li2) 
        {
        v2[j].re = acc_vec[i].re;
        v2[j].im = acc_vec[i].im;
        //fprintf(stderr, "vp_signal_proc.hxx: v2[%d].re = %e, v2[%d].im = %e\n",  (int)j, v2[j].re, (int)j, v2[j].im);
        }

    free(acc_vec);

    return (VP_SIG_ERROR_NONE);
    }


/*-h- VOID tVP_SOFTWARE_MMULTI
 *
 * Software, VP matrix multiply function, template.
 *
 */
template <class T>
VOID tVP_SOFTWARE_MMULTI(      T      *const v1,        /* 1st input array */
                         const LCOUNT *const ci1,       /* column 1 increment */
                         const LCOUNT *const ri1,       /* row 1 increment */

                               T      *const v2,        /* 2nd input array */
                         const LCOUNT *const ci2,       /* column 2 increment */
                         const LCOUNT *const ri2,       /* row 2 increment */

                               T      *const v3,        /* output array */
                         const LCOUNT *const ci3,       /* col dest inc */
                         const LCOUNT *const ri3,       /* row dest inc */

                         const LCOUNT *const r1,        /* v1 number of rows */
                         const LCOUNT *const r2,        /* v2 number of rows */
                         const LCOUNT *const c2)        /* v2 number of cols */
    {
    FAST  LCOUNT lc1, lc2, lc3;
    FAST  LCOUNT lr1, lr2, lr3;
    FAST  LCOUNT rr1, rr2, rc2;
    FAST  LCOUNT i, j, k;

          LCOUNT idxu, idxv, idxy;

          T      sum;
    

    lc1 = *ci1;  lc2 = *ci2;  lc3 = *ci3;
    lr1 = *ri1;  lr2 = *ri2;  lr3 = *ri3;
    rr1 = *r1;   rr2 = *r2;   rc2 = *c2;

    lc1 = lc1 * lr1 * rr2;
    lc2 = lc2 * lr2 * rc2;
    lc3 = lc3 * lr3 * rc2;

    for(k = 1; k <= rc2; k++)
        {
        idxy = 1 + ((k - 1) * lr3);

        for(j = 1; j <= rr1; j++)
            {
            sum  = ( T ) 0;
            idxu = 1 + ((j - 1) * lc1);
            idxv = 1 + ((k - 1) * lr2);

            for(i = 1; i <= rr2; i++)
                {
                sum  = sum  + (v1[idxu - 1] * v2[idxv - 1]);
                idxu = idxu + lr1;
                idxv = idxv + lc2;
                }

            v3[idxy - 1] = sum;
            idxy         = idxy + lc3;
            }
        }
    }

#endif /* VP_SIG_PROC_HXX */

