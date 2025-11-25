
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: delay.c - delay routines.
	routines:
		ev_delay	set delay and wait specified seconds.
		ev_set_delay	start a delay process of specified seconds.
		ev_delay_wait	wait for the started delay process to end.

	Date   : 01/15/90
	Created: Mei-Mei Su

	Coding and Maintenance Information:

 ***************************************************************************/

#include <hwp.h>

/************************************************************************
 *		wait routines 
 ************************************************************************/
#include <stdarg.h>


/* ev_delay:
 * 	Delay and wait specified seconds.  
 */
int
ev_delay(tr_float_t dtime)
{
	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "ev_delay  : time in seconds=%g ", dtime);
		
	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "ev_delay  : tr_read_f(TTDLY) was %e",
		tr_read_f(TTDLY, 0, 0));

	evWrite(TTDLY, evTestCh(0), dtime, 0);

	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "ev_delay  : tr_read_f(TTDLY) is %e",
		tr_read_f(TTDLY, 0, 0));

	return(0);
}

/* ev_set_delay:
 *	Start a delay counter so that other processes can be done
 *	while the timer is keeping track of time.
 */
int
ev_set_delay(tr_float_t dtime)
{
	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "ev_delay_set  : tr_read_f(TTSDLY) was %e",
		tr_read_f(TTSDLY, 0, 0));

	evWrite(TTSDLY, evTestCh(0), dtime, 0);

	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "ev_delay_set  : tr_read_f(TTSDLY) is %e",
		tr_read_f(TTSDLY, 0, 0));

	return(0);

}

/* ev_delay_wait:
 *	Waits until the delay process started by ev_set_delay() finished.
 */

int
ev_delay_wait() 
{
	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "ev_delay_wait  : tr_read_f(TTSDLY) was %e",
		tr_read_f(TTSDLY, 0, 0));

	evWrite(TTWDLY, evTestCh(0), 0);
	return(0);
}



