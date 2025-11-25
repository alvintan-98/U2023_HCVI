/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	Primitive: ev_GetTime()

	Created: Don Organ, March 8, 1991

	Purpose: Return a time, in seconds. A single call is not use.
		Use two calls, the difference between them will be
		elapsed time.

	Maintainance: This routine is decidedly machine specific (non-portable).
		We want to use the "best" way on each machine for implementing
		this routine, where "best" is a combination of resolution (smallest
		time increment available) and run-time speed.

        History:
          12-20-96  vas  Revised for Delta NT (SPR LTXtr08407)
          04-09-97  RST  Modify the TPA_040's ev_GetTime to use bootprom

 ***************************************************************************/

/* This is the SunOS 4.1x implementation. */


#ifndef ev_GetTime_hxx
#define ev_GetTime_hxx


/* ev_GetTime -- returns time in seconds to the nearest few microseconds (system 
   dependent) */

double ev_GetTime();


#if !defined(TPA)

/* Translate time from ev_GetTime to a string... */

const char* ev_GetTime(double double_time);


/* Translate time from ev_GetTime to a string with some custom formatting of returned 
   string */

const char* ev_GetTime(double double_time, const char *format);

#endif


#endif
