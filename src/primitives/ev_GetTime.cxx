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
          04-09-97  RST  Modify the TPA's ev_GetTime to use bootprom

 ***************************************************************************/

/* This is the SunOS 4.1x implementation. */

#include <time.h>
#include <sys/time.h>
#include <ev_timer.hxx>



/*-------------------------------------------
	ev_GetTime(double)
  -------------------------------------------*/
const char *
ev_GetTime (double double_time /* as returned from ev_GetTime() */ )
{
  return (eV_timer::date (double_time));
};				       /* ev_GetTime() */


// Same as ev_GetTime(double_time), but allows custom formatting of returned
// string...
const char *
ev_GetTime (double double_time, const char *format)
{
  return (eV_timer::date (double_time, format));
};				       /* ev_GetTime() */


//------------------------------------------------------------------------------

int ev_usleep_to_nanosleep( int usecs )
// RETURNS: -1 if nanosleep fails and sets errno to indicate the error.
// Need to add lrt to each phase that needs this function so nanosleep function
// is found.  Otherwise a link error occurs.
{
    struct timespec ndelay;
    ndelay.tv_sec=(usecs)/1000000;
    ndelay.tv_nsec=((usecs) % 1000000) *1000; 
    return (nanosleep(&ndelay,NULL));  
}
