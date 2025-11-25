
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: signal_sleep.c - Routines to signal between the sur_main
		and TPA emulation processes.

	Purpose: During TPA emulation (when a software TPA is used),
		communication is handled through the shared memory. Both
		sides polls (busy-wait) this memory to determine when a
		message is recieved. Although this works well when the
		TPA is an embedded processor, it is inefficient when the
		TPA is a processe that competes for CPU cycles with other
		processes. The routines in this file help this situation.
		light_sleep() suspends a process for a given number
			of seconds (like sleep(3)). However if SIGUSR1
			is received (see signal(3)) the process wakes
			up early. The signal handler for SIGUSR1 is
			overridden by this routine to do nothing.
		send_signal() sends the SIGUSR1 signal to the other process.

        Created: Don Organ October 2, 1989

        Revision History:

        10/28/2002  Yufeng Xiong   The combinated use of SIGALRM and pause is
                                   not necessary anymore. 'sleep' is implented
                                   as so and it can be interrupted by any signal

 ***************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#if !defined(PHASE_TPA)
#include <unistd.h>
#endif
#include <signal.h>
#include <tpa.h>

#include <sys/types.h>

/* There are no signals defined in MRI 68K compiler */
#if defined(PHASE_TPA)
#ifdef SIGUSR1
#undef SIGUSR1
#endif
#define SIGUSR1	0
#endif /* PHASE_TPA */


/*-----------------------------------------------------
    send_signal()
  ----------------------------------------------------*/
 /* Send the USR1 signal to the indicated process. Intended for use with emulated TPAs (TPA
    processes) */
int
send_signal (int pid)
{
    int result = 0;
    return(result);
}



/*-----------------------------------------------------
    tr_signal_and_sleep()
  ----------------------------------------------------*/
 /* Send a signal to the the other process (typically TPA simulator from the TC or vice versa) and
    wait for a return signal. */
int
tr_signal_and_sleep (int pid, int seconds)
{
    int result = 0;
    return(result);
}				       /* tr_signal_and_sleep() */
