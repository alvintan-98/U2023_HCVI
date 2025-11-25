/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/* Module: a_Generic_DCV_Search.cpp
 *
 * Purpose: An example of the API for generic search in DCV
 *
 * Description:
 * This is presently a dummy file so the contents of a_Generic_DCV_Search may be compiled and loaded.
 * before the actual implementation is completed.
 *
 * The immediate application of this generic search API is for Drive Alignment Timing Cal in Stinger.
 *
 * Authors:  Sam Kirk
 *
 * History:  10/1/2013 Sam Kirk created
 */

#include "a_Generic_DCV_Search.h"

//using namespace GX1_TCAL;

/*****************************************************************************/
// Public methods

// NOTE:  Implementations are intentionally empty.

namespace GX1_TCAL {

} // End of GX1_TCAL



/*** NOTES @EOF ***************** NOTES @EOF ****************** NOTES @EOF ***

NOTEA - Return Value Optimization (aka RVO)
In case the implementation decides to put the offResults as a return value rather than a writable
parameter, the following advice from Sean should be kept in mind.
	When a method returns an object, O, the C++ compiler will produce an efficient optimized value
by transparently performing what's called Return Value Optimization.
To get the compiler to do this, should write your code following this form:
	O f() {
		O r;
		return (r);
	}
This will produce a hidden optimization that produces takes the form:
	Od = f();
If you attempt to return one of a number objects, say, r1 and r2, in your function, f, such as:
	O f() {
		O r1, r2;
		if (...) return (r1);
		if (...) return (r2);
	}
then the compiler will not be able to produce an optimization on your returned value.

*/
