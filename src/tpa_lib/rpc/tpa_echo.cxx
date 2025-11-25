/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tpa_echo.c

	Created: Don Organ - June 30, 1989

	Purpose: A simple TC to TPA RPC routine. Intended to use in developing
		the communication protocols, and to serve as an RPC coding
		example.

		tpa_echo() does the following:
			a) accepts three parameter: value, sync and display.
			b) if display is non-zero then the other two parameters
				are printed on the TPA.
			c) if sync is non-zero, then value is returned to the TC
				(tpa_echo acts as a synchronous routine).
				Otherwise, no value is returned (tpa_echo acts
				as an asynchronous routine).

	Coding and Maintenance Information:
		This single source file generates code for both the TC and the
		TPA. It should be compiled with either the -DTC, -DSIM or the -DTPA
		flags set.

	History:
	  6-24-93  vas  Revised #ifdef DS/MM for multiple TPAs
	 07-28-97  MWS  Removed M_TPA code.

 ***************************************************************************/

#include <stdio.h>
#include <tpa.h>

/* if RPC's are necessary, these data structures are used to pass the parameters */
#define LOCAL_MAGIC	123456		/* Value is arbitrary - used to verify data integrity */
/*-------------------------------------------
	fifo data structures
  -------------------------------------------*/
 /* The following C structs hold the procedural parameters during transfer across the fifo. There
    will be a unique struct for each TPA-RPC routine with parameters.  */

struct echo_struct {		       /* this struct holds the calling parameters (from TC to TPA) */
    int32 sync_flag;
    int32 echo_value;		       /* should be int32 */
    int32 display;
    int32 magic;		       /* Last parameter - the wrapper passes a known number to the
						handler - to help verify data integrity */
};

struct echo_return_struct {	       /* this struct holds the return parameters (from TPA back to
				          TC) */
    int32 return_value;
    int32 magic;		       /* Last parameter - the handler passes a known number to the
						wrapper - to help verify data integrity */
};


