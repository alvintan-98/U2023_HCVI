/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.      

    File: ex_TTDLY.cxx

    Created:  Mei-Mei Su

    Purpose: Register exception write / read routines.

    A straight Delay is done. All operations except interrupts are halted until
    the time expires.
    Writes to the TTDLY register will reset the programmed time in TTSDLY.


   ***************************************************************************** */
#include <stdio.h>
#include <assert.h>
#include <hwp.h>

#include <string.h>

/* The traps for delays are only for Hardware */
#include <stdarg.h>

#include <unistd.h>
#include <time.h>
#include <sys/time.h>

/* ***************************************************************************** */

volatile static int32 TTDLY_value = 0;	/* keep a local copy of the last programmed value */
volatile unsigned32 *TTDLY_DelayFlag = 0; /* flag send to the bootprom for it to indicate time expired */
volatile tr_float_t TTDLY_TOTAL = 0.0;

#define DELAY_CAL_LOOPS 25
#define MINIMUM_NS_TIME 1e-6

double max_ns_time =   0.0;
double avg_ns_time =   0.0;

void wr_TTDLY(reg_names reg_name, int32 , int32 value)
{

	TTDLY_value = value;

	volatile tr_float_t DelayTime = value * reg_info[reg_name].rd_default_cal.cal_data1;

	TTDLY_TOTAL = TTDLY_TOTAL + DelayTime;

	TR_DEBUG2(HWP_SOFTWARE, BIT_6, 0, "wr_TTDLY(%d) DelayTime = %10.25e", value, DelayTime);    // Just want to see this value not 
	// everything that gets turned on with bit 1. 
  	if (value > 1e-6) {
	    ev_conf.SyncToFirmware();                           // make sure firmware state machines are not running
	    ev_conf.ResolveDACLevelsBusy();			// need to insure DACs are done before posting delay
	}

	double dtime = DelayTime;
	double rem_time = dtime;
	double st_time;
	double cur_time;
	double end_time;
	double long_ns_time = avg_ns_time * 1.3;
	struct timeval st_tv, et_tv;
	int num_ns = 0, num_lp = 0;

	// Get the start time
	gettimeofday( &st_tv, NULL );
	st_time = ( st_tv.tv_sec + st_tv.tv_usec * 1e-6 );
	cur_time = st_time;

	// Calculate the end time
	end_time = st_time + dtime;

	// Use <= here, otherwise we can escape with a slighly negative
	// value and haven't quite waited enough time.  This is do to
	// a rounding error it seems.
	while( cur_time <= end_time ) {

	    // Calculate remaining time
	    rem_time = end_time - cur_time;

	    if( rem_time > long_ns_time ) {
		struct timespec ns_ts;

		// Divide the remaining time short a long nanosleep by two,
		// this allows us to approach out time with successively
		// shorter nanosleeps till we get cose enough to poll.
		double ns_time = ( rem_time - long_ns_time ) / 2.0;

		// Make sure our time is at least the minimum for the system
		// that doesn't cause us to pass through without sleeping.
		if( ns_time < MINIMUM_NS_TIME )
		    ns_time = MINIMUM_NS_TIME;

		// Setup the nanosleep structure
		ns_ts.tv_sec = int( ns_time );
		ns_ts.tv_nsec = int( ( ns_time - int( ns_time ) ) * 1e9 );

		// Do a nanosleep (if we get a signal we'll just come back
		// around so don't worry about restarting against the remaining
		// time field.)
		nanosleep( &ns_ts, NULL );

		// Get the remaining time
		gettimeofday( &et_tv, NULL );
		cur_time = ( et_tv.tv_sec + et_tv.tv_usec * 1e-6 );

		// Increment the number of nanosleeps
		num_ns++;

	    } else {
		unsigned int lps = 0;
		// Do a tight loop to kill time till we get there
		do {
		    // Get the remaining time
		    gettimeofday( &et_tv, NULL );
		    cur_time = ( et_tv.tv_sec + et_tv.tv_usec * 1e-6 ); 

		    num_lp++;
		    sched_yield(); // Make sure we are MP/MT friendly
		// Use <= here, otherwise we can escape with a slighly negative
		// value and haven't quite waited enough time.  This is do to
		// a rounding error it seems.
		} while( cur_time <= end_time );

		// We're done, get out
		break;
	    }
	}
	TR_DEBUG4(HWP_SOFTWARE, BIT_6, 0, "wr_TTDLY: requested sleep = %10.25le, nsleepcnt = %d, loopcnt = %d, overshoot = %10.25le", dtime, num_ns, num_lp, (cur_time-end_time) );

} /* wr_TTDLY */

/* Use the gethrtime() system call to measure the delay rather than
   using a for loop (which is dependent upon the speed of the CPU). */
void wr_TTDLY_gethrtime(reg_names reg_name, int32 , int32 value)
{

	TTDLY_value = value;

	volatile tr_float_t DelayTime = value * reg_info[reg_name].rd_default_cal.cal_data1;

	TTDLY_TOTAL = TTDLY_TOTAL + DelayTime;

	// Just want to see this value not everything that gets turned on with bit 1. 
	TR_DEBUG2(HWP_SOFTWARE, BIT_6, 0, "wr_TTDLY_gethrtime(%d) DelayTime = %10.25e", value, DelayTime);
  	if (value > 1e-6) {
	    ev_conf.SyncToFirmware();				// make sure firmware state machines are not running
	    ev_conf.ResolveDACLevelsBusy();			// need to insure DACs are done before posting delay
	}

} /* wr_TTDLY_gethrtime */
		
/* ***************************************************************************** */
int32 rd_TTDLY( reg_names , int32 )
{
	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "rd_TTDLY() = %d", TTDLY_value);
	return(TTDLY_value);
}


/* ***************************************************************************** */
void wr_TTDLY_SS(reg_names reg_name, int32 instance, int32 value)
{
	/* write to Stored State */
	if (value != 0) {
		ev_SS_Exception(reg_name, instance, value);
	}

}


static double TimeNanosleep( double time ) {
    struct timeval  st_tv, et_tv;
    struct timespec ns_ts;
    int rv1, rv2, rv3;

    // Setup the nanosleep structure
    ns_ts.tv_sec = int( time );
    ns_ts.tv_nsec = int( ( time - int( time ) ) * 1e9 );
    
    // Get an uninterrupted run of nanosleep
    do {
	rv1 = gettimeofday( &st_tv, NULL );
	rv2 = nanosleep( &ns_ts, NULL );
	rv3 = gettimeofday( &et_tv, NULL );
    } while( rv1 == -1 || rv2 == -1 || rv3 == -1 );

    // Calculate the time spent
    return ( et_tv.tv_sec + et_tv.tv_usec * 1e-6 ) -
	( st_tv.tv_sec + st_tv.tv_usec * 1e-6 );
}

static void CalibrateTimer() {
    struct timeval  st_tv, et_tv;
    struct timespec ns_ts;
    double sum_ns_time =   0.0;

    // Find out the resolution for nanosleep()
    for( int cnt = 0; cnt < DELAY_CAL_LOOPS; cnt++ ) {
	double ns_time = TimeNanosleep( MINIMUM_NS_TIME );
	if( ns_time > max_ns_time ) max_ns_time = ns_time;
	sum_ns_time += ns_time;
    }
    avg_ns_time = sum_ns_time / DELAY_CAL_LOOPS;
}


/* ***************************************************************************** */
/* If this is an UltraSPARC III the CPU's native instruction sets will include
 * "sparcv9+vis2" in the list.  This routine returns 1 if "sparcv9+vis2" is in
 * the list, otherwise it returns 0.
 */
static int isaUltraIII(void)
{
    /* Use a huge buffer size so that we don't need to check to see if
     * the string returned by sysinfo() exceeds our buffer -- don't
     * want to bother with malloc()'s and free()'s and all of the
     * "correct" way of doing things, just use stack space and be done
     * with it.
     */
    return 0;

} /* isaUltraIII() */

/* ***************************************************************************** */
void config_TTDLY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    /* If this is an Ultra III use the delay routine that uses gethrtime().
     *
     * The reason for all of this is because a for loop was used in wr_TTDLY() to
     * measure a delay.  Since the 1.2GHz Ultra III was so much faster than the
     * previous 448 MHz Ultra II it caused the for loop to truncate the delay.
     * Hence, we'll use gethrtime() to measure the delay if we're on an Ultra III.
     */
    if (isaUltraIII()) {
	wset[EVr_NormalReg] = wr_TTDLY_gethrtime;
	wset[EVr_AllPinWriteReg] = wr_TTDLY_gethrtime;
    } else {
	wset[EVr_NormalReg] = wr_TTDLY;
	wset[EVr_AllPinWriteReg] = wr_TTDLY;
    }

    wset[EVr_StoredStateReg] = wr_TTDLY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TTDLY_SS;
    evReg.Configure (reg, rd_TTDLY, wset);

    CalibrateTimer();
}
