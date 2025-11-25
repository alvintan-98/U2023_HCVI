/*
 * Copyright 11/17/99 Sun Microsystems, Inc.  All Rights Reserved.
 */

/*
 * These macros are predefined by the C and C++ compilers when
 *      the -xprefetch=explicit option, or equivalent, has been specified
 *
 *   sparc_prefetch_read_once( addr )
 *      prefetch data for one read
 *          addr must be an expression for the address to be prefetched
 *
 *   sparc_prefetch_read_many( addr )
 *      prefetch data for many reads
 *          addr must be an expression for the address to be prefetched
 *
 *   sparc_prefetch_write_once( addr )
 *      prefetch data for write once
 *          addr must be an expression for the address to be prefetched
 *
 *   sparc_prefetch_write_many( addr )
 *      prefetch data for many writes
 *          addr must be an expression for the address to be prefetched
 *
 */

#ifndef _SUN_PREFETCH_H
#define _SUN_PREFETCH_H

#ifdef  __cplusplus
extern "C" {
#endif


extern void __sparc_prefetch_read_once_intrinsic( void *address );
extern void __sparc_prefetch_read_many_intrinsic( void *address );
extern void __sparc_prefetch_write_once_intrinsic( void *address );
extern void __sparc_prefetch_write_many_intrinsic( void *address );

#pragma no_side_effect ( __sparc_prefetch_read_once_intrinsic )
#pragma no_side_effect ( __sparc_prefetch_read_many_intrinsic )
#pragma no_side_effect ( __sparc_prefetch_write_once_intrinsic )
#pragma no_side_effect ( __sparc_prefetch_write_many_intrinsic )


extern void __sparc_prefetch_aggressive_region_begin_intrinsic( void );
extern void __sparc_prefetch_aggressive_region_end_intrinsic( void );

#pragma no_side_effect( __sparc_prefetch_aggressive_region_begin_intrinsic )
#pragma no_side_effect( __sparc_prefetch_aggressive_region_end_intrinsic )

extern void __sparc_prefetch_moderate_region_begin_intrinsic( void );
extern void __sparc_prefetch_moderate_region_end_intrinsic( void );

#pragma no_side_effect( __sparc_prefetch_moderate_region_begin_intrinsic )
#pragma no_side_effect( __sparc_prefetch_moderate_region_end_intrinsic )

extern void __sparc_prefetch_conservative_region_begin_intrinsic( void );
extern void __sparc_prefetch_conservative_region_end_intrinsic( void );

#pragma no_side_effect( __sparc_prefetch_conservative_region_begin_intrinsic )
#pragma no_side_effect( __sparc_prefetch_conservative_region_end_intrinsic )

extern void __sparc_prefetch_none_region_begin_intrinsic( void );
extern void __sparc_prefetch_none_region_end_intrinsic( void );

#pragma no_side_effect( __sparc_prefetch_none_region_begin_intrinsic )
#pragma no_side_effect( __sparc_prefetch_none_region_end_intrinsic )


#ifdef __SUN_PREFETCH

#define sparc_prefetch_read_once(addr) \
		__sparc_prefetch_read_once_intrinsic( addr )
#define sparc_prefetch_read_many(addr) \
		__sparc_prefetch_read_many_intrinsic( addr )
#define sparc_prefetch_write_once(addr) \
		__sparc_prefetch_write_once_intrinsic( addr )
#define sparc_prefetch_write_many(addr) \
		__sparc_prefetch_write_many_intrinsic( addr )


#define __sparc_prefetch_aggressive_region_begin() \
		__sparc_prefetch_aggressive_region_begin_intrinsic()
#define __sparc_prefetch_aggressive_region_end() \
		__sparc_prefetch_aggressive_region_end_intrinsic()
#define __sparc_prefetch_moderate_region_begin() \
		__sparc_prefetch_moderate_region_begin_intrinsic()
#define __sparc_prefetch_moderate_region_end() \
		__sparc_prefetch_moderate_region_end_intrinsic()
#define __sparc_prefetch_conservative_region_begin() \
		__sparc_prefetch_conservative_region_begin_intrinsic()
#define __sparc_prefetch_conservative_region_end() \
		__sparc_prefetch_conservative_region_end_intrinsic()
#define __sparc_prefetch_none_region_begin() \
		__sparc_prefetch_none_region_begin_intrinsic()
#define __sparc_prefetch_none_region_end() \
		__sparc_prefetch_none_region_end_intrinsic()


#else   /* ! __SUN_PREFETCH */

#define sparc_prefetch_read_once(addr)
#define sparc_prefetch_read_many(addr)
#define sparc_prefetch_write_once(addr)
#define sparc_prefetch_write_many(addr)

#define __sparc_prefetch_aggressive_region_begin()
#define __sparc_prefetch_aggressive_region_end()
#define __sparc_prefetch_moderate_region_begin()
#define __sparc_prefetch_moderate_region_end()
#define __sparc_prefetch_conservative_region_begin()
#define __sparc_prefetch_conservative_region_end()
#define __sparc_prefetch_none_region_begin()
#define __sparc_prefetch_none_region_end()

#endif  /* __SUN_PREFETCH */

#ifdef  __cplusplus
}
#endif

#endif  /* _SUN_PREFETCH_H */

