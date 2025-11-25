/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Primitive: nearly_equal

	Created: Don Organ, May 26, 1989

	Purpose: Determines whether two floating point numbers are almost
		equivalent. Useful since floating point numbers are often
		approximations suffering from roundoff.

	Example:
		float f1, f2;
		f1 = ...
		f2 = ...
		if ( nearly_equal( f1, f2 ) ...

	Bugs:	None known.

	Limitations & Side effects:

	Performance:

	Coding and Maintenance Information:

	History: Modified for C++  09/16/93 -Neela

 ***************************************************************************/


#include "tr_typedefs.h"

// Add this so that the compiler knows that nearly_equal is extern "C"

#define FABS(a) ( (a)>0? (a) : -1*(a) )

/*-------------------------------------------
	nearly_equal()
  -------------------------------------------*/
 /* Determine if two floating point values are nearly equal to each other. (Useful, since there is
    often some loss of precision in floating point evaluations (i.e. 2/3) and floating point
    numbers are therefore not always exactly equal.) This routine is passed a tolerance, and
    returns whether no two numbers are within this tolerance of each other. */
boolean
nearly_equal (float a, float b, float tolerance)
{
    if (FABS (a) > tolerance) {	       /* Consider tolerance as a ratio */
	if (a >= 0)
	    return boolean ( (a * (1.0 + tolerance) >= b) && (a * (1.0 - tolerance) <= b) );
	else
	    return boolean ( (a * (1.0 - tolerance) >= b) && (a * (1.0 + tolerance) <= b) );
    }
    else {			       /* a < tolerance *//* Consider tolerance as an absolute
				          value */
	return boolean (FABS (a - b) < tolerance);
    }				       /* if else */
}				       /* nearly_equal */

