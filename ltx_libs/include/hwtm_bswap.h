/*******************************************************************************
 *             Copyright 2005, LTX Corporation, Westwood, MA
 *
 * Author: Todor Petrov
 * hwtm_bswap.h - Facilitates bytes swapping for TMs with embedded processors.
 *                The initial intent is to use it with the mixed-signal 
 *                compatibility driver to handle the endian issues when
 *                coposing SMS action packets on the fly.
 * 
 *******************************************************************************
 */
#include "tc_ph.h"
#include "mtplib/bswap.h"

#if defined(LINUX) || defined (LINUX_TARGET)

// Scalar functions:
inline unsigned short hwtm_bswap (unsigned short value)
{ return (using_sim) ? value: SWAPS(value);}

inline short hwtm_bswap (short value)
{ return (using_sim) ? value: SWAPS(value);}

inline unsigned int hwtm_bswap (unsigned int value)
{ return (using_sim) ? value: SWAPL(value);}

inline int hwtm_bswap (int value)
{ return (using_sim) ? value: SWAPL(value);}

inline float hwtm_bswap (float value)
{ return (using_sim) ? value: SWAPF(value);}

inline double hwtm_bswap (double value)
{ return (using_sim) ? value: SWAPD(value);}

// Array functions:
inline unsigned short* hwtm_bswap_ar (unsigned short* values, unsigned count)
{ 
    if (!using_sim)
    {
        unsigned short *pval = values;
        for (;count--; pval++)
            *pval = SWAPS(*pval);
    }	    
    return values;
}

inline short* hwtm_bswap_ar (short* values, unsigned count)
{ 
    if (!using_sim)
    {
        short *pval = values;
        for (;count--; pval++)
            *pval = SWAPS(*pval);
    }	    
    return values;
}

inline unsigned int* hwtm_bswap_ar (unsigned int* values, unsigned count)
{ 
    if (!using_sim)
    {
        unsigned int *pval = values;
        for (;count--; pval++)
            *pval = SWAPL(*pval);
    }	    
    return values;
}

inline int * hwtm_bswap_ar (int * values, unsigned count)
{ 
    if (!using_sim)
    {
        int *pval = values;
        for (;count--; pval++)
            *pval = SWAPL(*pval);
    }	    
    return values;
}

inline float * hwtm_bswap_ar (float * values, unsigned count)
{ 
    if (!using_sim)
    {
        float *pval = values;
        for (;count--; pval++)
            *pval = SWAPL(*pval);
    }	    
    return values;
}

inline double * hwtm_bswap_ar (double * values, unsigned count)
{ 
    if (!using_sim)
    {
        double *pval = values;
        for (;count--; pval++)
            *pval = SWAPL(*pval);
    }	    
    return values;
}

inline bool hwtm_need_swap ()
{ return (using_sim) ? false: true;}

#else
inline unsigned short hwtm_bswap (unsigned short value)
{ return value;}

inline short hwtm_bswap (short value)
{ return value;}

inline unsigned int hwtm_bswap (unsigned int value)
{ return value;}

inline int hwtm_bswap (int value)
{ return value;}

inline float hwtm_bswap (float value)
{ return value;}

inline double hwtm_bswap (double value)
{ return value;}

inline unsigned short* hwtm_bswap_ar (unsigned short* values, unsigned)
{ return values;}

inline short* hwtm_bswap_ar (short* values, unsigned)
{ return values;}

inline unsigned int* hwtm_bswap_ar (unsigned int* values, unsigned)
{ return values;}

inline int * hwtm_bswap_ar (int * values, unsigned)
{ return values;}

inline float * hwtm_bswap_ar (float * values, unsigned)
{ return values;}

inline double * hwtm_bswap_ar (double * values, unsigned)
{ return values;}

inline bool hwtm_need_swap ()
{ return false;}
#endif
