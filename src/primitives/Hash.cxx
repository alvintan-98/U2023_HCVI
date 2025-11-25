/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

	Primitive: ev_Hash()

	Created: Don Organ, July 25, 1991

	Purpose: Generate a semi-unique signature or hash value for
		the contents of a block of memory. This routine makes
		no assumptions about the format of the memory (only
		that it is contiguous).

	Maintainance:

 ***************************************************************************/

#include <stdio.h>
#include <math.h>
#include "primitives.h"


/*-------------------------------------------
	ev_Hash()
  -------------------------------------------*/
 /* Based on the routine in "Algorithms in C" (Robert Sedgewick). */
int32
ev_Hash (const void *data, int size, int modulas)
{
    double hash = 0.0;
    double double_modulas = double (modulas);
    char *data_ptr = (char *) data;

    for (int index = 0; index < size; index++) {
	double data_value = double (*(data_ptr++) & 0xff /* Mask off sign extension */ );

	hash = fmod (256.0 * hash + data_value, double_modulas);
    }
    return int32 (hash);
}				       /* ev_Hash() */
