
/***************************************************************************
	/tmp_mnt/net/disk22/C2.1/Test/sar/hwp/s.reg_sim.cxx

	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	reg_sim - Register simulator

	Created: Rod Jackson/Don Organ, April 1989

	Purpose:

	Example:

	Performance:

	Bugs:

        History: 09/16/93 Modified to build under C++ -Neela

***************************************************************************/

#define MAX_REGISTERS 1000	       /* Limit of the different registers this simulator can keep
				          track off. */


#include "tr_typedefs.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

static volatile unsigned32 binary_mem_ptr = 0;







#ifdef TEST
main ()
{
}

#endif
