/*******************************************************************************
 *             Copyright 2005, LTX Corporation, Westwood, MA
 *
 * Author: David Phu
 * bswap.h  --  
 * 
 *******************************************************************************
 */

#ifndef BSWAP_H
#define BSWAP_H

#include "stdint.h"

/* Note: byteswap.h is provided with linux OS in /usr/include
 */
#if defined(LINUX) || defined (LINUX_TARGET)

#ifndef HAVE_BYTESWAP_H
#define HAVE_BYTESWAP_H
#endif /* #ifndef HAVE_BYTESWAP_H */

#ifndef NEED_DEFINE_UINT_T
#define NEED_DEFINE_UINT_T
#endif /* #ifndef NEED_DEFINE_UINT_T */

#endif /* LINUX / LINUX_TARGET */


#ifdef HAVE_BYTESWAP_H
#include <byteswap.h>
#else


#ifdef ARCH_X86
inline static unsigned short ByteSwap16(unsigned short x)
{
    ((((x) & 0xff00) >> 8) | (((x) & 0x00ff) << 8));  // 32_to_64_porting
    return x;
/*    
  __asm("xchgb %b0,%h0"	:
        "=q" (x)	:
        "0" (x));
    return x;
*/
}
#define bswap_16(x) ByteSwap16(x)

inline static unsigned int ByteSwap32(unsigned int x)
{
    ((((x) & 0xffff0000) >> 16) | (((x) & 0x0000ffff) << 16));  // 32_to_64_porting
    return x;
    
/*    
#if __CPU__ > 386
 __asm("bswap	%0":
      "=r" (x)     :
#else
 __asm("xchgb	%b0,%h0\n"
      "	rorl	$16,%0\n"
      "	xchgb	%b0,%h0":
      "=q" (x)		:
#endif
      "0" (x));
  return x;
*/  
}
#define bswap_32(x) ByteSwap32(x)

inline static unsigned long long int ByteSwap64(unsigned long long int x)
{
    ((((x) & 0xffff000000000000LLU) >> 48) | (((x) & 0x0000ffff00000000LLU) >> 16) | \
     (((x) & 0x00000000ffff0000LLU) << 16) | (((x) & 0x000000000000ffffLLU) << 48) );  // 32_to_64_porting
    return x;

/*    
  union { __extension__ uint64_t __ll;
          uint32_t __l[2]; } __x;
  asm("xchgl	%0,%1":
      "=r"(__x.__l[0]),"=r"(__x.__l[1]):
      "0"(bswap_32((unsigned long)x)),"1"(bswap_32((unsigned long)(x>>32))));
  return __x.__ll;
*/  
}

#define bswap_64(x) ByteSwap64(x)

#else

 /* Note: x must be of type uint16_t. Be sure to cast x to this type when needed.
  * Important: x must be a variable, not a deferenced hardware register!!! */
#define bswap_16(x) ((((x) & 0x00ff) << 8 | ((x) & 0xff00) >> 8))
 
 /* code from bits/byteswap.h (C) 1997, 1998 Free Software Foundation, Inc.
  * Note: x must be of type uint32_t. Be sure to cast x to this type when needed.
  * Important: x must be a variable, not a deferenced hardware register!!! */
#define bswap_32(x)                                             \
 ((((x) & 0xff000000) >> 24) | (((x) & 0x00ff0000) >>  8) |     \
  (((x) & 0x0000ff00) <<  8) | (((x) & 0x000000ff) << 24))
 
inline static uint64_t ByteSwap64(uint64_t x)
{
    union { 
        uint64_t ll;
        uint32_t l[2]; 
    } w, r;
    w.ll = x;
    r.l[0] = bswap_32 (w.l[1]);
    r.l[1] = bswap_32 (w.l[0]);
    return r.ll;
}
#define bswap_64(x) ByteSwap64(x)

#endif	/* !ARCH_X86 */

#endif	/* !HAVE_BYTESWAP_H */

#ifdef ARCH_X86

// 32_to_64_porting
#define __wswap_constant_16(x) \
     ((((x) & 0xff00) >> 8) | (((x) & 0x00ff) << 8))
//

#define __wswap_constant_32(x) \
     ((((x) & 0xffff0000) >> 16) | (((x) & 0x0000ffff) << 16))

#define wswap_32(x)                                            \
           (__extension__                                      \
	          ({ unsigned long* __p = (unsigned long*)(&(x));  \
		     unsigned long __v, __x = (*__p);                  \
		            if (__builtin_constant_p (__x))            \
			           __v = __wswap_constant_32 (__x);        \
			    else 			                               \
			           __v = __wswap_constant_16 (__x);        \
                       /*
			           __asm__ ( "rorl $16, %0;"               \
			                    : "=r" (__v)                   \
			                    : "0" (__x)                    \
			                    : "cc");                       \
                       */
	       *__p = __v; }))
	       
#define __wswap_constant_64(x) \
     ((((x) & 0xffff000000000000LLU) >> 48) | (((x) & 0x0000ffff00000000LLU) >> 16) | \
      (((x) & 0x00000000ffff0000LLU) << 16) | (((x) & 0x000000000000ffffLLU) << 48) )
     
#define wswap_64(x)	\
	 (__extension__                                                    \
	  ({	    unsigned long long * __p = (unsigned long long *)&(x); \
	   union { __extension__ 					   \
	  	    unsigned long long  __ll;             		   \
	            unsigned long int __l[2]; } __w, __r;                  \
	 if (__builtin_constant_p (*__p))                                  \
	      __r.__ll = __wswap_constant_64 (*__p);                       \
	 else                                                              \
	 {                                                                 \
	    __w.__ll = (*__p);                                             \
	    __r.__l[0] = wswap_32 (__w.__l[1]);                            \
	    __r.__l[1] = wswap_32 (__w.__l[0]);                            \
	 }                                                                 \
	 *__p = __r.__ll;  }))


#else
 
 /* Note: x must be of type uint16_t. Be sure to cast x to this type when needed.
  * Important: x must be a variable, not a deferenced hardware register!!! */
#define wswap_32(x) ((((x) & 0x0000ffff) << 16 | ((x) & 0xffff0000) >> 16 ))

#define wswap_64(x) \
     ((((x) & 0xffff000000000000LLU) >> 48) | (((x) & 0x0000ffff00000000LLU) >> 16) | \
      (((x) & 0x00000000ffff0000LLU) << 16) | (((x) & 0x000000000000ffffLLU) << 48) )

#endif

inline static float ByteSwapFloat(float f)
{
    union {
        float fv;
        uint32_t iv;
    } val;
    val.fv = f;
    val.iv = bswap_32(val.iv);
    return val.fv;
}

inline static double ByteSwapDouble(double d)
{
    union {
        double dv;
        uint64_t iv;
    } val;
    val.dv = d;
    val.iv = bswap_64(val.iv);
    return val.dv;
}

inline static float WordSwapFloat(float f)
{
    union {
        float fv;
        uint32_t iv;
    } val;
    val.fv = f;
    val.iv = wswap_32(val.iv);
    return val.fv;
}

inline static double WordSwapDouble(double d)
{
    union {
        double dv;
        uint64_t iv;
    } val;
    val.dv = d;
    val.iv = wswap_64(val.iv);
    return val.dv;
}

// Convenient failsafe macros
#define SWAPS(x) bswap_16((unsigned short int) (x))
#define SWAPI(x) bswap_32((unsigned int) (x))
#define SWAPF(x) ByteSwapFloat((float) (x))
#define SWAPL(x) SWAPI(x)
#define SWAPD(x) ByteSwapDouble((double) (x))

// Action Packet related swapping (assumes words will be hardware swapped)
#define AP_SWAPSTR(x)  bswap_16((unsigned short int) (x))
#define AP_SWAPS(x)    (x)
#define AP_SWAPI(x)    wswap_32((unsigned int) (x))
#define AP_SWAPF(x)    WordSwapFloat((float) (x))
#define AP_SWAPL(x)    AP_SWAPI(x)
#define AP_SWAPD(x)    WordSwapDouble((double) (x))

#define AP_ISWAPSTR(x)  ( *((unsigned short int *) &x) = AP_SWAPSTR( *((unsigned short int *) &x) ) )
#define AP_ISWAPS(x)
#define AP_ISWAPI(x)    ( *((unsigned int *) &x) = AP_SWAPI( *((unsigned int *) &x) ) )
#define AP_ISWAPF(x)    ( *((float *) &x) = AP_SWAPF( *((float *) &x) ) )
#define AP_ISWAPL(x)    AP_ISWAPI(x)
#define AP_ISWAPD(x)    ( *((double *) &x) = AP_SWAPD( *((double *) &x) ) )

// This function is purely for self-documentation purposes, x must ALWAYS be the lowest byte
#define AP_ISWAP2B(x,y) ( *((unsigned int *) &x) = AP_SWAPSTR( *((unsigned int *) &x) ) )

#define AP_SWAPLEN(ptr, type, op, n) { \
	type *tmp = ( (type*) ptr ) + (n); \
	while( tmp-- > ((type*) (ptr)) ) { \
	    op( *tmp ); \
	} \
    }

#define AP_ISWAPSTRA(x, len) AP_SWAPLEN( &x, unsigned short int, AP_ISWAPSTR, (len) >> 1 )
#define AP_ISWAPSA(x, len)
#define AP_ISWAPIA(x, len)   AP_SWAPLEN( &x, unsigned short int, AP_ISWAPI, len )
#define AP_ISWAPFA(x, len)   AP_SWAPLEN( &x, float,              AP_ISWAPF, len )
#define AP_ISWAPLA(x, len)   AP_SWAPLEN( &x, unsigned short int, AP_ISWAPL, len )
#define AP_ISWAPDA(x, len)   AP_SWAPLEN( &x, double,             AP_ISWAPD, len )

// be2me ... BigEndian to MachineEndian
// le2me ... LittleEndian to MachineEndian

#ifdef WORDS_BIGENDIAN

#define be2me_16(x) (x)
#define be2me_32(x) (x)
#define be2me_64(x) (x)
#define be2me_f(x)  (x)
#define be2me_d(x)  (x)

#define SWAPL(x) SWAPI(x)
#define le2me_16(x) bswap_16(x)
#define le2me_32(x) bswap_32(x)
#define le2me_64(x) bswap_64(x)
#define le2me_f(x)  ByteSwapFloat((float) (x))
#define le2me_d(x)  ByteSwapDouble((double) (x))

#else

#define be2me_16(x) bswap_16(x)
#define be2me_32(x) bswap_32(x)
#define be2me_64(x) bswap_64(x)
#define be2me_f(x)  ByteSwapFloat((float) (x))
#define be2me_d(x)  ByteSwapDouble((double) (x))

#define le2me_16(x) (x)
#define le2me_32(x) (x)
#define le2me_64(x) (x)
#define le2me_f(x)  (x)
#define le2me_d(x)  (x)

#endif

#if defined (__cplusplus) || defined (_cplusplus)
#include <algorithm>

// Generic template function to swap bytes of any given data types
template <class T>
T &bswap(T &input)
    {
    unsigned char *buf = (unsigned char *)&input;
    int len = sizeof(input);
    int i, j;
    for (i = 0, j = len - 1; i < j; i++, j--)
        std::swap(buf[i], buf[j]);

    return *(T *)buf;
    }
#endif /* __cplusplus */

/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif /* BSWAP_H */

