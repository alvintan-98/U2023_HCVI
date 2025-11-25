//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Jim Panopulos
// Module: ghost_tc.cxx
// Created: Jul 21, 1998
// Description:
//
/**************************************************************************
  This file holds the communication protocol for Ev_exec talking to the
  cadence TC.

  ************************************************************************/
//
//   Revision History:
//   ~~~~~~~~~~~~~~~~
//   03-07-02  dlr     SPE 74740, removed hardware TC reference
//   00-03-16  jhj     LTXun09947: Added comments for known problems.
//   00-02-18  jhj     LTXun07690: Added shared memory between TC and TPA.
//

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#ifdef PRIVATE
#undef PRIVATE
#endif
#include <evx_include/tc_globals.h>
#include <TestProg.hxx>

/*************************************************************************
Global Variables
*************************************************************************/
volatile ev_TC_Globals *ev_TC_dpr = NULL;

/************************************************************************
*************************************************************************/

void ghost_tc_init (int shm_key)
{
    if (ev_TC_dpr == NULL) {

        /*
        ** The following code is used by EV_EXEC to access the memory shared
        ** between the TC and the TPA.  It will not work on a non-HF tester
        ** (which uses a simulated TPA) with a hardware TC because the
        ** simulated TPA always creates the TC/TPA shared memory if it does not
        ** exist.  So, when EV_EXEC checks for the existence of the segment, it
        ** will always be there, preventing EV_EXEC from mapping the hardware
        ** TC's memory.
        **
        ** If it becomes necessary for ENVISION to access the TC/TPA memory for
        ** non-HF testers, this code will need to change.  - JHJ, LTXun09947
        */

        ev_TC_dpr = (ev_TC_Globals *)shmat(shmget(shm_key, sizeof(ev_TC_Globals), 0), NULL, 0);
        
        if (ev_TC_dpr == (ev_TC_Globals*)(-1)) {
            /* either in simulate mode or something's wrong with TC Shared Memory*/
            // fprintf (stderr, "Ev_exec unable to attach to TC Shared Memory, simulate mode\n");
            ev_TC_dpr = (ev_TC_Globals *) tr_get_shmem_ptr (shm_key, sizeof (ev_TC_Globals), NULL);
            tr_assert (ev_TC_dpr != NULL);
            memset ((void *)ev_TC_dpr, char (0), sizeof (ev_TC_Globals));
        }
    }
}
