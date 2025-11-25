/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2005 ALL RIGHTS RESERVED

Description:
	Definitions for string buffer sizes suitable for containing various numeric data.

Tabs   : 4 places.

History:
	2005.01.12 - Michael Holman
		-Original from std_globs.hxx.
*****************************************************************************************/

#ifndef SIZES_HXX 
#define SIZES_HXX 

#include <cfloat>
#include <sys/types.h>
#include <climits>

// use the max limits to determine max buffer sizes to hold strings in DECIMAL for floats
const size_t FLT_BUF_OVERHEAD  = 2 + 2 + 2 + 1;        // for mantissa sign & decimal + exponent sign & e/E + 2 exponent digits + NUL
const size_t DBL_BUF_OVERHEAD  = FLT_BUF_OVERHEAD + 1; // has 3 exponent digits
const size_t LDBL_BUF_OVERHEAD = FLT_BUF_OVERHEAD + 2; // has 4 exponent digits
const size_t FLT_STRING_BUF_SIZE  = (FLT_MAX_10_EXP  + FLT_DIG  + FLT_BUF_OVERHEAD); // IEEE:   38 +  6
const size_t DBL_STRING_BUF_SIZE  = (DBL_MAX_10_EXP  + DBL_DIG  + DBL_BUF_OVERHEAD); // IEEE:  308 + 15
#if defined (LDBL_DIG)
const size_t LDBL_STRING_BUF_SIZE = (LDBL_MAX_10_EXP + LDBL_DIG + LDBL_BUF_OVERHEAD); // IEEE: 4932 + 18 (33 significant for 128bit)
#endif


#define LARGEST_INT_BASIC_TYPE long long
// allow for largest int in binary (worst case for buffer size)
const size_t MAX_INT_BITS = sizeof(LARGEST_INT_BASIC_TYPE) * CHAR_BIT;
const size_t INT_STRING_BUF_SIZE = MAX_INT_BITS + 1;



#endif // SIZES_HXX
