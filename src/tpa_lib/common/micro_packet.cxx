 /***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	TPA - TC communications micro fifo

	Created: 

	History:
	   3-29-93  vas  Temporary modifications for Delta Series
	   6-24-93  vas  Revised #ifdef DS/MM for multiple TPAs
	   8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                         Remove unneeded S_TPA #defines.


 ***************************************************************************/


#include <stdio.h>
#include "include/param_interchange.h"
#include "include/car.h"


/*-------------------------------------------
	Global Data
  -------------------------------------------*/


static int32 transaction_number = 0;

/**********************************************************************************************/
/*  The following routines should only be accessed by the writer (client side - TC)           */
/**********************************************************************************************/
#if defined(ENVISION_TC)
/*-------------------------------------------
	ev_alloc_micro_packet
  -------------------------------------------*/
ev_Car *
ev_alloc_micro_packet (int32 OINT_SS, int32 total_cell, int32 *trans_num)
{
    return NULL;

}				       /* ev_alloc_micro_packet */

#endif  /* ENVISION_TC */

#if defined(TPA)


#endif  /* TPA */
