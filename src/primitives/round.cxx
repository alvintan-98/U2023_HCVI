
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Primitive: round (round off a floating point number)

	Created: Don Organ, June 19, 1989

	Purpose: Returned a floating point value, which is significant
		only to a specified resolution, further significance
		is rounded off. Useful for limiting the precision of
		an output value to that of the hardware instrumentation
		it represents.

	Example:
		printf("Nearest nickel of $%.2f is $%.2f\n", 0.99, round(0.99, 0.05) );
		would generate: Nearest nickel of $0.99 is $1.00 and
		printf("Nearest nickel of $%.2f is $%.2f\n", 0.97, round(0.97, 0.05) );
		would generate: Nearest nickel of $0.97 is $0.95

		To smooth a DAC value to the nearest LSB of 2.5mV call
		smoothed = round ( dac_value, 0.0025 );

	Bugs:	None known.


	Coding and Maintenance Information:
		This file is in two sections. The top part is the useful
		code. The bottom part is a software diagnostic
		(regression tests) to verify the top half. Normally, this
		file is compiled into a .o which could be ar(1) into a
		library.

		To read the code: start at the function round() (also, looking
		at the test cases under main() should help you see what it
		is trying to do). From round() work backwards to its
		subordinate routines (which come before it in the source
		code).

       History: Modified to build under C++  09/16/93  -Neela

 ***************************************************************************/

//extern "C" double fmod (double, double );  /* In math.h */

#include <math.h>

/*-------------------------------------------
	tr_round()
  -------------------------------------------*/
 /* Return a result nearly equal to the parameter value, but that is limited to the resolution of
    the parameter res. */
double 
tr_round (double value, double res)
{
    res = fabs( res );
    /* fmod(a,b) returns the remainder of a/b */
    if (res == 0.0)
	return value;		       /* Avoid divide by 0 */
    if (value > 0)
	return value + res / 2.0 - fmod (value + res / 2.0, res);
    else
	return value - res / 2.0 - fmod (value - res / 2.0, res);
}				       /* tr_round */

