/*****************************************************************************************

Copyright (C) LTX Corp. 2005 ALL RIGHTS RESERVED

Description:
	Attempt to harmonize legacy boolean (int) type and native bool.

	If this is used in a module that runs outside of enVision then the macro STAND_ALONE
	should be defined before including if ENVISION is also defined. If it is desired to
	use the enVision basic typedefs including the non-standard boolean, define only the
	ENVISION macro.

Tabs   : 4 places.

History:
	2005.01.12 - Michael Holman
		-Original
		-Moved here from std_globs.hxx.
*****************************************************************************************/

#ifndef HARMONIZE_BOOL_HXX 
#define HARMONIZE_BOOL_HXX 

// STAND_ALONE is defined when compiling a module for use outside of the enVision
// Ev_exec main process or when all of the enVision basic definitions are not
// wanted or required.
#if defined(LEGACY_BOOLEAN) || (defined(ENVISION) && !defined (STAND_ALONE))
#	include <mtplib/mtp_boolean.h>
#endif


// --- bool/boolean ---
// LTX defines a 'boolean' type which historically has been an int. Since C++
// has a native 'bool' type the two should be reconciled (& boolean deprecated).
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
#		define HAVE_BOOL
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
// legacy boolean uses TRUE/FALSE
#if !defined(TRUE)
#	 define TRUE  true
#endif
#if !defined(FALSE)
#	 define FALSE false
#endif


#endif // HARMONIZE_BOOL_HXX
