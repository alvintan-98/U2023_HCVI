/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.      

    File: ex_TTWDLY.cxx

    Created:  Mei-Mei Su

    Purpose: Register exception write / read routines.

    Waits until the delay time set by TTSDLY has expired.

   ***************************************************************************** */
#include <stdio.h>
#include <assert.h>
#include <stdarg.h>
#include <hwp.h>
#include <sys/time.h>

/* ***************************************************************************** */

extern double TTSDLY_Delay;


void wr_TTWDLY(reg_names , int32 , int32 )
{
	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "wr_TTWDLY() TTSDLY_Delay = %e", TTSDLY_Delay);

        if ( tr_sp->hwp_to_hw ) {
	    if (TTSDLY_Delay == (double) 0.0) { /* no delay */
		TR_DEBUG0(HWP_SOFTWARE, BIT_1, 0, "wr_TTWDLY() No delay done ");
	    } else {
	    	ev_conf.SyncToFirmware();				// make sure firmware state machines are not running
		ev_conf.ResolveDACLevelsBusy();
		double LastTime;
		do {
		    struct timeval tval;
		    sched_yield(); // Make sure we are MP/MT friendly
		    gettimeofday(&tval, NULL);
		    LastTime = (double) tval.tv_sec;
		    LastTime += (double) tval.tv_usec * 1e-6;
		} while (LastTime < TTSDLY_Delay ); /* wait for the expire */
	    }
	    TTSDLY_Delay = (double) 0.0;
	}
}

/* ***************************************************************************** */
void wr_TTWDLY_SS(reg_names reg_name, int32 instance, int32 value)
{
	/* write to Stored State */
	ev_SS_Exception(reg_name, instance, value);

}
/* ***************************************************************************** */

void config_TTWDLY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TTWDLY;
    wset[EVr_AllPinWriteReg] = wr_TTWDLY;
    wset[EVr_StoredStateReg] = wr_TTWDLY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TTWDLY_SS;
    evReg.Configure (reg, NULL, wset);
}

