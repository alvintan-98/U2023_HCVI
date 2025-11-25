
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : std_globs.hxx                
        VERSION NO.     : 1.9
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 07/20/12 19:39:54
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.std_globs.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  std_globs.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First release of std_globs.hxx       ***/
/***        1.2     10/07/00    Eliminate static str for SCCS        ***/
/***        1.3     01/15/04    Add EV_NS                            ***/
/***  dvo   1.4     02/19/04    Cleanup and bug fixes from Michael   ***/
/***                            Holman visit February 2004           ***/
/***  dvo   1.5     02/19/04    Change EV_NS to #define              ***/
/***  dvo   1.6     04/25/04    Check ifndef EV_NS before define     ***/
/***  dvo   1.7     05/04/06    Linux compile updates                ***/
/***  dvo   1.8     10/07/11    Remove EV_NS, use LTX function from  ***/
/***                            LTX Release R15 onward               ***/
/***  dvo   1.9     07/20/12    Unison integration                   ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Copyright (C) LTX Corp. 2001-2004 ALL RIGHTS RESERVED

  Description:
	Standard defintions for use with Sun or GNU compilers under Solaris.

	If this is used in a module that runs outside of enVision then the macro STAND_ALONE
	should be defined before including if ENVISION is also defined. If it is desired to
	use the enVision basic typedefs including the non-standard boolean, define only the
	ENVISION macro.

  Tabs   : 4 places.

  History:
	2001.02.09 Michael Holman
	2003-11.19 Michael Holman
		-Removed some debug-specific defs.
		-Add long double conditionals
		-Add float string buf sizes
	2004-01.15 Michael Holman
		-Updated macro usage comments in header.
*****************************************************************************************/

#ifndef _STD_GLOBS_HXX_ 
#define _STD_GLOBS_HXX_ 

#include <limits.h>
#include <sys/types.h>

#if !defined(UNISON) || defined(ENVISION)

// STAND_ALONE is defined when compiling a module for use outside of the enVision
// Ev_exec main process or when all of the enVision basic definitions are not
// wanted or required.
#if defined(LEGACY_BOOLEAN) || (defined(ENVISION) && !defined (STAND_ALONE))
#	include <tr_typedefs.h>
#endif


// --- bool/boolean ---
// LTX defines a 'boolean' type which historically has been an int. Since C++
// now has a native 'bool' type the two should be reconciled (& boolean deprecated).
// In stand-alone modules there is no reason to use the legacy boolean type.
// For compatibility the following code will harmonize bool & boolean if possible.
//     native bool | legacy boolean | result
//     -------------------------------------------------------------------------
//     no          | no             | bool = int (ideally unsigned char); boolean = bool
//     no          | yes            | bool = boolean (int)
//     yes         | no             | boolean = bool
//     yes         | yes            | no action (unharmonized until boolean is bool)

// from mtp_boolean.h (incl. via tr_typedefs.h); maybe someday boolean will be defined as bool
#if defined(MTP_BOOLEAN_H) && !defined(LEGACY_BOOLEAN)
#	define LEGACY_BOOLEAN
#endif

#if !defined(HAVE_BOOL)
#	if defined(__SUNPRO_CC)
#		if defined(_BOOL)
#			define HAVE_BOOL
#		endif
#	else
#		define HAVE_BOOL
#	endif
#endif

#if !defined(HAVE_BOOL)
	// there is no native bool type
#	if !defined(LEGACY_BOOLEAN)
		typedef int bool; // Standard bool uses 1 byte unsigned char
		typedef bool boolean;
#	else
		typedef boolean bool;
#	endif
	const bool true  = 1;
	const bool false = 0;
#else
	// we have a native bool type
#	if !defined(LEGACY_BOOLEAN)
		typedef bool boolean;
#	endif
#endif
#else // UNISON
#include <mtplib/mtp_boolean.h>
#endif  // !UNISON
// legacy boolean uses TRUE/FALSE
#if !defined(TRUE)
#	 define TRUE  true
#endif
#if !defined(FALSE)
#	 define FALSE false
#endif

#if defined(UNISON)
// for "safe" handling of string pointers that can be null
#ifndef EV_NS
#define EV_NS(s) (s)? s: "(null)"
#endif
#endif // UNISON

inline const char* NPTR(const char* s) { return s ? s : "<NULL>"; }

inline bool isnullstr(const char* s) { return (!s || *s == '\0') ? true : false; }


enum
{
	HUNDRED 	= 100,
	THOUSAND 	= 1000,
	MILLION 	= 1000000,
	BILLION 	= 1000000000
};


// currently GNU does not have long double (quadruple)
#if !defined (__SUNPRO_CC)
#	if !defined (_NO_LONGDOUBLE)
#		define _NO_LONGDOUBLE
#	endif
#	if !defined (_NO_QUADRUPLE)
#		define _NO_QUADRUPLE
#	endif
#endif

// max buffer sizes for string representations of floating point values
// values from from SUN SC5.0 <cfloat> placed here for compatibility with SC4.2 and GCC
#if !defined (FLT_MAX_10_EXP)
#	define	FLT_MAX_10_EXP	(+38)
#endif
#if !defined (DBL_MAX_10_EXP)
#	define	DBL_MAX_10_EXP	(+308)
#endif
#if !defined (_NO_LONGDOUBLE) && (!defined (LDBL_MAX_10_EXP) || !defined (LDBL_DIG))
#	if defined(i386) || defined(__i386)
		// IEEE standard for 80-bit floating point
#		define	LDBL_DIG	18
#		define	LDBL_MAX_10_EXP	(+4932)
#	elif defined(sparc) || defined(__sparc)
		// IEEE standard for 128-bit floating point
#		define	LDBL_DIG	33
#		define	LDBL_MAX_10_EXP	(+4932)
#	else
#		error "Unknown architecture!"
#	endif
#endif
// use the max limits to determine max buffer sizes to hold strings
const size_t FLT_BUF_OVERHEAD  = 2 + 2 + 2 + 1;        // for mantissa sign & decimal + exponent sign & e/E + 2 exponent digits + NUL
const size_t DBL_BUF_OVERHEAD  = FLT_BUF_OVERHEAD + 1; // has 3 exponent digits
const size_t LDBL_BUF_OVERHEAD = FLT_BUF_OVERHEAD + 2; // has 4 exponent digits
#ifdef LINUX
#define FLT_DIG	6
#define DBL_DIG 15
#endif
const size_t FLT_STRING_BUF_SIZE  = (FLT_MAX_10_EXP  + FLT_DIG  + FLT_BUF_OVERHEAD); // IEEE:   38 +  6
const size_t DBL_STRING_BUF_SIZE  = (DBL_MAX_10_EXP  + DBL_DIG  + DBL_BUF_OVERHEAD); // IEEE:  308 + 15
#if !defined (_NO_LONGDOUBLE)
const size_t LDBL_STRING_BUF_SIZE = (LDBL_MAX_10_EXP + LDBL_DIG + LDBL_BUF_OVERHEAD); // IEEE: 4932 + 18
#endif
// int buffers are small so use the int64 buffer size for all
const size_t INT64_STRING_BUF_SIZE = 23; // allow int64 any printf format w/ flag effects
const size_t INT_STRING_BUF_SIZE = INT64_STRING_BUF_SIZE;


#endif // _STD_GLOBS_HXX_
