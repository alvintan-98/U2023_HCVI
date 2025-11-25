// Copyright (C) LTX 2006
//               ALL RIGHTS RESERVED
//
// Author:  Alexei Goriainov

#include <etic/EVe_BurstWait.hxx>

#include <stdio.h>



#define EV_FLAG_PIPE_STAGES 40
#define EV_FLAG_PIPE_DELAY  (EV_FLAG_PIPE_STAGES * 10e-6)

double ev_GetTime();

void EVe_BurstWait::Execute()
{
	double	timeF1, timeF2, timeElapsed;
	timeF1 = ev_GetTime();
    
	boolean isRunning = true;
	boolean KAMode    = false;
	boolean CONTMode  = false;
	timeElapsed = 0.0;
	int32 TSSTATVal;
	int32 CONTVal;

	// The definition of EV_BURST_WAIT_CONT(Cont wait) is that
	// Reset the cont flag and wait the pattern stop or cont flag on.
	if (Mode & EV_BURST_WAIT_CONT) {
	    TSSTATVal = evReg.Read(TSSTAT, (evTestCh)0);
	    CONTVal   = evReg.Read(IGTSMD, (evTestCh)0);
	    if ((CONTVal & EVr_AC_CONT_FLAG) && (TSSTATVal & EVr_AC_BUSY_BIT)) {
		evReg.Write (IGTSMD, (evTestCh)0, EVr_AC_RESET_CONT_FLAG);
		ev_delay (EV_FLAG_PIPE_DELAY);
	    }
	}
		
	TPAChannelIterator Loop(PinDef, reg_info[TSSTAT].mapped);
	int32 channel = 0;
	while (isRunning && (timeElapsed < Timeout)) {
		isRunning = false;
		PatternStopped = true;
		channel = Loop.Start();
		while (channel != TR_NULL_PIN) {
			ev_SiteNumber site = Loop.Site(); 
			if (site == ev_NoSite)
				site = 1;

			TSSTATVal = evReg.Read(TSSTAT, channel);
			CONTVal   = evReg.Read(IGTSMD, channel);
			if (TSSTATVal & EVr_AC_BUSY_BIT) {
				// if busy bit is up, we are not done
    
				if ((Mode & EV_BURST_WAIT_KA)  && (TSSTATVal & EVr_AC_KAP_BUSY)) {
					// except when we are waiting to switch to keep alive
					// and keep alive bit is also up
				    KAMode = true;
				    PatternStopped[site] = true;
				}
				else if ((Mode & EV_BURST_WAIT_CONT)  && (CONTVal & EVr_AC_CONT_FLAG)) {
					// Check whether the cont flag is on:
				    CONTMode = true;
				    PatternStopped[site] = false;
				}
				else {
				    PatternStopped[site] = false;
				    isRunning = true;
				}
			}
			channel = Loop.Next();
		}
		
		if (isRunning) {
			timeF2 = ev_GetTime();
			timeElapsed = timeF2 - timeF1;
		}
	}
	
	if (!isRunning && !KAMode && !CONTMode) {   // Do not shut down the KAMode pattern running or CONT ON case:
		// to shut down patgens on inactive sites
		evReg.Write(TSSMODE, (evTestCh)0, EVr_AC_PATT_ABORT);
	}
}



