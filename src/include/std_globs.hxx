/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2008 ALL RIGHTS RESERVED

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
	2004-01.11 Michael Holman
		-Replace include tr_typedefs.h with mtplib/mtp_boolean.h since we are only
		 concerned with boolean here.
	2005.01.12 - Michael Holman
		-Modify for new C++ headers and g++3.3.2/SC6.2.
		-Moved bool/boolean harmonization code to harmonize_bool.hxx.
		-Move numeric data buffer size definitions to sizes.hxx
		-Change from NO_LONGDOUBLE to HAVE_LONGDOUBLE
	2005.11.03 - Michael Holman
		-implicit_cast as template/inline
	2007.04.04 - Michael Holman
		-Reworked the pesky mtplib/ev_iostream.hxx handling
	2008.04.30 - Michael Holman
		-Changed includes from "" to <>; tweaked comments.
*****************************************************************************************/

#if !defined (STD_GLOBS_HXX) && !defined (_STD_GLOBS_HXX_)
#define STD_GLOBS_HXX 
#define _STD_GLOBS_HXX_ // legacy in case an old version coexists

#if defined (__GNUC__) && !defined (GCC_VERSION)
//	create value of form MMmmpp (MM=major; mm=minor; pp=patch; e.g. 30200 for 3.2.0)
#	define GCC_VERSION (__GNUC__ * 10000 + __GNUC_MINOR * 100 + __GNUC_PATCHLEVEL__)
#endif

#if defined (ENVISION)
	// this is an enVision compile which means: the ev_iostream.hxx debacle
	// mtplib/ev_iostream.hxx (negative) effects:
	//     GCC: standard headers: iostream,   fstream    iomanip; using namespace std
	//     else: classic headers: iostream.h, fstream.h, iomanip.h, strstream.h
	// If both standard and classic headers are included, compiler errors will likely
	// report name conflicts between plain types and std types; "using" will not help.
#	if defined (EV_IOSTREAMS_HXX)
		// ev_iostream.hxx was already included ahead of this file
#		define STD_STREAMS_INCLUDED
//#		error "STD_STREAMS_INCLUDED prior to std_globs.hxx"
#		if defined (NO_EV_IOSTREAM)
			// horrors! we were trying to avoid it but it was included before this file
#			error "ev_iostream.hxx included despite NO_EV_IOSTREAM flag; check include order"
				// Linux
#				define USING_NAMESPACE_STD // flag to allow some handling of this
#		endif
#	else // defined (EV_IOSTREAMS_HXX)
		// ev_iostream.hxx has not been included yet
#		if defined (NO_EV_IOSTREAM)
			// we want to exclude it
#			define EV_IOSTREAMS_HXX // trigger multiple-inclusion guards in mtplib/ev_iostream.hxx
#			define EV_IOSTREAMS_EXCLUDED
#		else
			// Unfortunately, we are forced to include the evil mtplib/ev_iostream.hxx which blindly
			// includes three standard headers; uses the classic ones for Solaris; happily uses new
			// ones for Linux but then ruins it by doing 'using namespace std' which is a bad thing
			// to do in a header file. If you are in the situation of requiring a feature in the new
			// standard headers but are in enVision in Solaris, you may end up with errors due to
			// both new and classic headers being included. This file may help you.
#		endif // defined (NO_EV_IOSTREAM)
#	endif // defined (EV_IOSTREAMS_HXX)
#endif // defined (ENVISION) && !defined (STAND_ALONE)

#if defined (DEBUG_COMPILE)
#	if defined (STD_STREAMS_INCLUDED)
#		error "STD_STREAMS_INCLUDED"
#	endif
#	if defined (USING_CLASSIC_HEADERS)
#		error "USING_CLASSIC_HEADERS"
#	endif
#	if defined (USING_NAMESPACE_STD)
#		error "USING_NAMESPACE_STD"
#	endif
#	if defined (EV_IOSTREAMS_EXCLUDED)
#		error "EV_IOSTREAMS_EXCLUDED"
#	endif
#endif

#include <sys/types.h>
#include <harmonize_bool.hxx>

// highlight type conversions that the compiler would accept even without static_cast
// from boost.org
template<typename Target, typename Source>
inline Target implicit_cast( Source s ) { return s; }


// for "safe" handling of string pointers that can be null
inline const char* null_str_safe(const char* s) { return s ? s : "<NULL>"; }
inline bool isnullstr(const char* s)   { return !s || *s == '\0'; } // legacy
inline bool is_null_str(const char* s) { return !s || *s == '\0'; } // readable


enum
{
	HUNDRED 	= 100,
	THOUSAND 	= 1000,
	MILLION 	= 1000000,
	BILLION 	= 1000000000
};


// check for long double (quadruple)
#if defined (LDBL_DIG) && !defined (HAVE_LONGDOUBLE)
#	define HAVE_LONGDOUBLE
#endif


#endif // STD_GLOBS_HXX
