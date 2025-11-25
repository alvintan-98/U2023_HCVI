/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.      

    File: ex_TTSDLY.cxx

    Created:  Mei-Mei Su

    Purpose: Register exception write / read routines.

    Sets a Delay time that can be waited on by a write to TTWDLY. Other operations
    will not be effected by this. Writes to the TTDLY register will reset this
    Delay time.

   ***************************************************************************** */
#include <stdio.h>
#include <assert.h>
#include <hwp.h>

/* The traps for delays are only for Hardware */
#include <stdarg.h>

#include <sys/time.h>

/* ***************************************************************************** */

static unsigned32 TTSDLY_value = 0;	/* keep a local copy of the last programmed value */
double TTSDLY_Delay = 0.0;	/* Time to expire */

void wr_TTSDLY(reg_names reg_name, int32 , int32 value)
{
        double DelayTime = value * reg_info[reg_name].rd_default_cal.cal_data1;

	TTSDLY_value = value;

	TR_DEBUG3(HWP_SOFTWARE, BIT_1, 0, "wr_TTSDLY(%d) DelayTime = %e TTSDLY_Delay = %e", 
			value, DelayTime, TTSDLY_Delay);

	if (value == 0) {
		TTSDLY_Delay = (double) 0.0;
		return;
	}
	double LastTime = 0.0;
	struct timeval tval;
	gettimeofday(&tval, NULL);
	LastTime = (double) tval.tv_usec * 1e-6;
	LastTime += (double) tval.tv_sec;
	if ((TTSDLY_Delay - LastTime) < DelayTime) {
		TTSDLY_Delay = DelayTime + LastTime;
	}
	TR_DEBUG3(HWP_SOFTWARE, BIT_1, 0, "wr_TTSDLY() Delay will expire at %e LastTime = %e DelayTime = %e", TTSDLY_Delay, LastTime, DelayTime);
}
	

int32 rd_TTSDLY( reg_names , int32 )
{
	TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "rd_TTSDLY() = %d", TTSDLY_value);
	return(TTSDLY_value);
}


/* ***************************************************************************** */
void wr_TTSDLY_SS(reg_names reg_name, int32 instance, int32 value)
{
	/* write to Stored State */
	if (value != 0) { /* do this only if there is a delay */
		ev_SS_Exception(reg_name, instance, value);
	}

}
/* ***************************************************************************** */

void config_TTSDLY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TTSDLY;
    wset[EVr_AllPinWriteReg] = wr_TTSDLY;
    wset[EVr_StoredStateReg] = wr_TTSDLY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TTSDLY_SS;
    evReg.Configure (reg, rd_TTSDLY, wset);
}

