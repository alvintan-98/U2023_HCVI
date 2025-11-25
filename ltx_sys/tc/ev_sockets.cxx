/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1999, LTX Corporation.
 *
 * ev_sockets.c -- contains the functions that manage the TC
 *                 interface with ENVISION.
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~
 *  02-07-22  ming    ALIGNMENT: Changed to work with tc_msg.
 *  02-04-05  phud    Alignment Project: Fixed pointer conversion to
 *                    DSP_HDR *.
 *  00-03-09  jhj     LTXun09436: Corrected closing of connection sockets.
 *  00-02-29  jhj     LTXun07690: Added shared memory between TC and TPA.
 *  00-01-27  jhj     LTXun07690: More reset upgrades.
 *  00-01-21  jhj     LTXun07690: Added command lookup and changed ev_exec_sock
 *                    declaration to fix missing command problem and improve
 *                    lookup speed.
 *  00-01-19  jhj     LTXun07690: Upgraded to handle reset.  Added debug.
 *  00-01-10  jhj     LTXun07690: Created.
 */
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "include/tc_main.ph"
#include "include/tc_sockets.ph"
#include "mtplib/tcid.hxx"
#include "mtplib/nicif_client.hxx"
#include "mtplib/mtp_client.hxx"
#include "evx_include/tc_globals.h"
#include "include/pr_libs.hxx"


ev_TC_Globals *tc_globals = NULL;
static int     tc_shmid   = -1;
 INT extm_tcid = -1;

BOOL ev_debug             = NO;


/*-h- static void ev_create_tpa_shm()
 *
 *    Creates the shared memory between the TC and TPA.  If the memory cannot
 *    be created, dynamic memory is allocated to keep the TC from crashing.
 */
static void ev_create_tpa_shm()
{
    SOCK_IPC sock;
    STS sts;
    int tcid = -1;

/*
 *  make direct connection to NICIF
 *  (avoids having to deal with unexpected messages)
 */
    if (ev_debug) pr (P_LOG,"TC: Getting tester tcid from %s\n",
                          get_service_name(eNicif));

    while (!sock.service_is_published(sim_tester_name, eNicif)) {
        if (ev_debug) pr (P_LOG,"TC: Waiting for %s to become available\n",
                              get_service_name(eNicif));
        sleep (1);
    } /* end while */
    sock.setup (sim_tester_name, eNicif, sts);

/*
 *  get tester tcid from NICIF
 */
    if (sts.ok()) {
        NICIF_CLIENT nicif(&sock, 1, sts);
        nicif.get_tester_tcid (tcid, sts);
        } /* end if */

    if (ev_debug) {
        if (tcid < 0) {
            pr (P_LOG,"TC: Failed to get tester tcid: %s\n", sts.msg());
        } else {
            pr (P_LOG,"TC: Tester tcid = %d\n", tcid);
        } /* end if */
    } /* end if */

/*
 *  create the shared memory
 */
    if (tcid >= 0) {
        tc_shmid = shmget (EVX_GET_KEY(tcid, TPA_TO_TC_KEY_OFFSET),
                           sizeof(ev_TC_Globals), 0666 | IPC_CREAT);    
        if (ev_debug) pr  (P_LOG,"TC: Setting Tester extm_tcid = %d\n", tcid);
        extm_tcid = tcid;

        if (ev_debug) {
            if (tc_shmid < 0) {
                pr (P_LOG,"TC: Failed to create TPA shared memory\n");
            } else {
                pr (P_LOG,"TC: TPA shared memory identifier = %d\n", tc_shmid);
            } /* end if */
        } /* end if */
    } /* end if */

/*
 *  attach to the shared memory
 */
    if (tc_shmid >= 0) {
        tc_globals = (CAST_OK ev_TC_Globals *)shmat (tc_shmid, NULL, 0);
        if (tc_globals == (CAST_OK ev_TC_Globals *)(-1)) {
            if (ev_debug) pr(P_LOG,"TC: Failed to attach to TPA shared memory\n");
            shmctl (tc_shmid, IPC_RMID, NULL);
            tc_shmid = -1;
        } /* end if */
    } /* end if */

/*
 *  allocate memory if necessary
 */
    if (tc_shmid < 0) {
        if (ev_debug) pr (P_LOG,"TC: Dynamically allocating TPA memory\n");
        tc_globals = new ev_TC_Globals;
    } /* end if */

/*
 *  initialize
 */
    //if (ev_debug) pr (P_LOG,"TC: TPA memory address = %#lx\n", (signed int)tc_globals);
    memset (tc_globals, 0, sizeof(ev_TC_Globals));
}


/*-h- static void ev_destroy_tpa_shm()
 *
 *    Destroys the shared memory between the TC and TPA.
 */
static void ev_destroy_tpa_shm()
{
    if (tc_shmid >= 0) {
        shmdt ((char *)tc_globals);
        shmctl (tc_shmid, IPC_RMID, NULL);
    } else if (tc_globals) {
        delete tc_globals;
    } /* end if */

    if (ev_debug) pr (P_LOG,"TC: Destroyed TPA memory\n");
}


/*-h- void ev_init_comm (SOCK_IPC* def_sock, BOOL direct_connect)
 *
 *    SOCK_IPC*  def_sock       - default socket connection to use
 *    BOOL       direct_connect - establish direct connection with envision
 *
 *    Initializes connections to ENVISION.
 *    This routine should only be called once.
 */
void ev_init_comm (SOCK_IPC* , BOOL)
{
    ev_create_tpa_shm();
}

/*-h- void ev_term_comm()
 *
 *    Terminates connections to ENVISION.  This routine should not be called
 *    until connections are to be permanently disabled.
 */
void ev_term_comm()
{
#ifdef UNUSED_CADENCE
    MTP_Client::Disconnect(getCadenceSer(1));
#endif // UNUSED_CADENCE
    ev_destroy_tpa_shm(); //shared memory section with TPA

    if (ev_debug) pr (P_LOG,"TC: Communications terminated\n");
}


/*-h- void ev_init_sock_fd_set (fd_set* fds, int* max_fd)
 *
 *    fd_set*  fds    - list of active connections
 *    int*     max_fd - maximum descriptor of active connections
 *
 *    Initializes the specified fd_set to contain the ENVISION sockets.
 */
void ev_init_sock_fd_set (fd_set* fds, int* max_fd)
    {
    FD_ZERO(fds);
    *max_fd        = -1;
    IPC_MSG* msgin = ev_get_msgin(); 
    SOCK_IPC* sock = (SOCK_IPC*)msgin->rd_ipc();
    if (sock != NULL)
        {
        FD_SET(sock->sid(), fds);
        *max_fd = LTX_MAX((*max_fd), (sock->sid()));
        } /* end if */
    }



/*-h- SOCK_IPC* ev_write_ipc_sock ()
 *
 *    Returns the socket that will be used by tc_msg to send msg.
 */
SOCK_IPC* ev_write_ipc_sock (WORD msg_dest, WORD /*msg_cmd*/, WORD msg_head)
    {
    if (msg_dest == getEvExecDev(msg_head))
        {
        fprintf(stderr, "TC %s %d: Trying to send a message to Ev_exec... BAD IDEA!!!\n",
                __FILE__,__LINE__);
        } /* end if */

    //try this:
    IPC_MSG* msgin = ev_get_msgin(); 
    SOCK_IPC* sock = msgin ? (SOCK_IPC*)msgin->rd_ipc() : NULL;
    if (sock != NULL)
        return sock;
    else
        {
        fprintf(stderr, "Error: %s %d: TC has no available SOCK_IPC for write message!\n", __FILE__, __LINE__);
        return NULL;
        }
    }
