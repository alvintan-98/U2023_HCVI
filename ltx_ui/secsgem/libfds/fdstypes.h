/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		Basic type definitions.
 *
 * FILE NAME:		$Workfile: fdstypes.h $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
 *
 * PROJECT:			Utility
 *
 * REFERENCES:		None.
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * Date         Version Author      Details
 *
 * $History: fdstypes.h $
 * 
 **************************************************************************************************
 */

#if !defined(FDSTYPES_H)
#define FDSTYPES_H


// Library includes

// Program includes
#include "platform.h"



/**************************************************************************************************
 *
 *          D E F I N I T I O N S
 *
 **************************************************************************************************
 */

// Sized integer types:
typedef unsigned char		Byte_T;
typedef unsigned char		Uint8_T;
typedef unsigned short		Uint16_T;
typedef unsigned int		Uint32_T;
typedef signed char			Int8_T;
typedef signed short		Int16_T;
typedef signed int			Int32_T;

#if PLATFORM == PLATFORM_TRU64_ALPHA || PLATFORM == PLATFORM_LINUX_I386 || PLATFORM_SOL_SPARC

typedef unsigned long long	Uint64_T;
typedef long long			Int64_T;

#elif PLATFORM == PLATFORM_WIN32_I386

// Win32 on PC, MS and Borland compilers.
typedef unsigned __int64	Uint64_T;
typedef __int64				Int64_T;

#else

#error "*** unknown platform"

#endif



#endif	/* FDSTYPES_H */

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
