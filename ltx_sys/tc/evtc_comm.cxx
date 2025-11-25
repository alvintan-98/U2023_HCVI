/*
**   This source file is the property of LTX Corporation.
**           Copyright 1985 - 1995, LTX Corporation
**
** suntc_comm.c -- contains the functions that setup the Sun based TC 
**                  interface with the TCIF in the same manner as tc_comm_lib.c
**
**   BOOL       init_comm(VOID)                       
**   DSP_MSG   *get_msg(buffer)                   
**  static VOID       init_sock_fd_set(fd_set *sock_set, INT *max_fd, WORD command)
**   VOID       send_msg(msg)                         
**  static VOID       ebus_wait(VOID)
**  static BOOL       ebus_wait_timeout(struct timeval *tout)
**  static BOOL       handle_ebus_event(VOID)              
**  VOID        send_ebus_msg(COUNT chan, EBUS_MSG *emsg)
**  static VOID       send_ebus_cmd(chan, cmd)             
**  static VOID       send_ebus_data(chan, hdr, src, len)  
**  static LCOUNT     retry_read(int sockfd, BYTE *dataptr, LCOUNT data_left)
**  static LCOUNT     retry_write(int sockfd, BYTE *dataptr, LCOUNT data_left)
**  static VOID       release_chan(chan)                   
**  static CHAN_INFO *assign_tm(chan, tmtype)        
**  static VOID       init_tm_comm(ci)                     
**  static CHAN_INFO *get_chan_info(cctm)            
**  static VOID       fmt_ebus_hdr(hdr, cctm, cmd, aux, len)
**  static VOID       ebus_command(ebuf)                   
**  static TEXT      *suntc_cmd_name(cmd)                   
**  static VOID       print_ehdr(EBUS_HDR *ehdr)
**   WORD       tm_status (tm)                         
**   WORD       tm_status_wait (tm)
**   VOID       tc_dma (dst, tm, len)
**   VOID       tm_dma (tm, src, len)                  
**   VOID       send_tm_cmd (tm, cmd)                  
**   VOID       send_tm_data (tm, reg, ap, len)        
**   VOID       do_suicide (cmd)                       
**  static VOID       suntc_tc_sigapollo_err_handler (sig)    
**   VOID       suntc_tm_suicide (VOID)                  
**   VOID       exit_suntc (VOID)                        
**  
** Revision History:
**
**  04-02-25    yux     removed the protection of 'block_sigs' and 'cond_unblock_sigs',
                        but since the only signals we are concerned is SIGUSR1 (on simulator)
                        and SIGPOLL (on hardware), both has the SA_RESTART flag set in sigaction,
                        the only thing we need to pretect is 'select', which is implementation
                        independent if it restart or return EINTR on signal, 'read', 'write'
                        automatically restart after processing the signal - yux 02/25/2004
**  00-03-09    jhj     LTXun09436: Corrected so cleanup handler is called for
**                      normal termination.
**  00-02-12    cheil   LTXun08975: Disabling most of floating point exceptions.
**                                  Leaving only invalid operation exception enabled.
**  00-01-27    jhj     LTXun07690: More reset upgrades.
**  00-01-10    jhj     LTXun07690: Added new EV_EXEC sockets.
**  99-12-01    jhj     LTXun07690: Upgrade to handle Unix or internet sockets.
**  99-04-21    aday    Created - Cadence / Envision speedup project - sun based TC
**
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <sys/mman.h>

#include "include/cbus_if.h"
#include "include/intp_sts.h"
#include "include/ph_sts.h"
#include "include/tc_sts.h"
#include "include/sim_sts.h"
#include "include/sim_cmds.h" 
#include "include/tm_flt.h"                                  
#include "include/rrt_conv.h"
#include "include/tm_reg_defs.h"
#include "include/tc_tm_comm_lib.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_util.h"
#include "include/tmid.h"
#include "include/tc_runtimes.ph"
#include "include/tm_setup.ph"
#include "include/tc_fixrrt.ph"
#include "include/tc_crate_data.ph"
#include "include/tc_sockets.ph"   // prototypes for SOCK_IPC objects
#include "include/tc_reset.ph"
#include "include/proc_args.hxx"
#include "include/pr_libs.hxx"
#include "include/sim_comm.h"

/*
** Note that tc.h must be included to obtain proper overloading of bomb_tc, tc_reset
** and exit_sim routines.
*/
#include "mtplib/mtp_client.hxx"

#define ChanInfo_For_TM_Dev(tm)     ((CHAN_INFO *)((tm)->data_space))

#define CHAN_TBL_SIZE   (TM_TABLE_SIZE)
                                                       
/*
** Commands for use for use calling init_sock_fd_set() routine
*/
#define SET_DBUS_FD         0x0001
#define SET_DEBUG_FD        0x0002
#define SET_EBUS_CONN_FD    0x0004
#define SET_EBUS_FD         0x0008
#define SET_ALL_FD      (SET_DBUS_FD | SET_DEBUG_FD | SET_EBUS_CONN_FD | SET_EBUS_FD)

#define PSPATH "/bin/ps"      // Absolute path to SYS V ps command.

/*
**  General purpose pointer type
*/


typedef union pointer
    {
    BYTE    *b ALIGN_WORD;
    TEXT    *t ALIGN_WORD;
    WORD    *w ALIGN_WORD;
    LWORD   *l ALIGN_WORD;            
    FLOAT   *f ALIGN_WORD;
    DOUBLE  *d ALIGN_WORD;
    uintptr_t val ALIGN_WORD;  // 32_to_64_porting
    } PTR;



static IPC_MSG *msgin, msgout;      // used to read/write DSP msgs over
                                     // sockets.

MT_SOCK_IPC *nicif_sock_ptr = NULL; //this will point to nicif_sock once it
                                           //is connected

SOCK_IPC* ebus_conn_sock_ptr = NULL;
/*
** ebus_sock[] is an array of SOCK_IPC objects used for handling the individual 
** communication channels (sockets) between the TC and each TM that is connected.
**
** Channel 0 is used by some routines to denote an empty channel, so 
** to keep things less confusing, we won't use ebus_sock[0] either.
*/
SOCK_IPC *ebus_sock[EBUS_CHANNELS+1];    // 32 channels + unused channel 0
static int ebus_sock_chans[FD_SETSIZE];

BOOL      bug_on;     // is a "bug" connected?
static int       newstdout;  // preserve copy of stdout so we can restore it later...

static BOOL         init_from_tcif = NO;
//static COUNT        pad_index = 0;
#define PADS_PER_COL        10
#define PAD_HEIGHT_OFFSET   30
#define PAD_HEIGHT      (1024-32)/PADS_PER_COL
#define PAD_RIGHT       480
#define COL2_PAD_RIGHT  580
#define COL2_PAD_LEFT   200

static const char *sig_names[] = 
    { 
    "         ", /* 0 */
    "SIGHUP   ", /* 1     hangup                                           */
    "SIGINT   ", /* 2*    interrupt (rubout)                               */
    "SIGQUIT  ", /* 3*    quit (ASCII FS)                                  */
    "SIGILL   ", /* 4*    illegal instruction (not reset when caught)      */
    "SIGTRAP  ", /* 5*    trace trap (not reset when caught)               */
    "SIGABRT  ", /* 6     used by abort, replace SIGIOT in the  future     */
    "SIGEMT   ", /* 7*    EMT instruction                                  */
    "SIGFPE   ", /* 8*    floating point exception                         */
    "SIGKILL  ", /* 9     kill (cannot be caught or ignored)               */
    "SIGBUS   ", /* 10*    bus error                                       */
    "SIGSEGV  ", /* 11*   segmentation violation                           */
    "SIGSYS   ", /* 12*   bad argument to system call                      */
    "SIGPIPE  ", /* 13    write on a pipe with no one to read it           */
    "SIGALRM  ", /* 14    alarm clock                                      */
    "SIGTERM  ", /* 15    software termination signal from kill            */
    "SIGUSR1 (INTP_ABORT)", /* 16    user defined signal 1 - INTP_ABORT    */
    "SIGUSR2 (INTP_HALT)", /* 17    user defined signal 2 - INTP_HALT      */
    "SIGCLD   ", /* 18*  **  death of a child                              */
    "SIGAPOLLO", /* 19*   Apollo-specific fault                            */
    "SIGSTOP  ", /* 20   /stop, cannot be caught, held, or ignored         */
    "SIGTSTP  ", /* 21    stop signal generated from keyboard              */
    "SIGCONT  ", /* 22    continue after stop                              */
    "SIGCHLD  ", /* 23    child status has changed                         */
    "SIGTTIN  ", /* 24    background read attempted from control terminal  */
    "SIGTTOU  ", /* 25    background write attempted to control terminal   */
    "SIGPOLL  ", /* 26    -pollable event occured or SIGIO i/o is possible on a descriptor or SIGTINT input record is available at control terminal */
    "SIGXCPU  ", /* 27    cpu time limit exceeded                          */
    "SIGXFSZ  ", /* 28    file size limit exceeded                         */
    "SIGVTALRM", /* 29    virtual time alarm                               */
    "SIGPROF  ", /* 30    profiling timer alarm                            */
    "SIGURG   ", /* 31    urgent condition present on socket               */
    "SIGWINCH "  /* 32    window size changes                              */
    };  

const char **signal_names = &sig_names[0];

/*************************************************************************************/
class SOCK_IPC;

static CHAN_INFO tm_chan[CHAN_TBL_SIZE] = { 0, 0, 0, NULL, 0, NULL, 0};

//those only used in simulator
static VOID ebus_wait (VOID);
static BOOL handle_ebus_event(BOOL *chan_closed);
static BOOL read_ebus_msg(SOCK_IPC* socket, EBUS_MSG *emsg);
static VOID send_ebus_cmd (COUNT chan, EBUS_MSG *cmd);
static VOID ebus_command (EBUS_MSG *ebuf);
static VOID fmt_ebus_hdr(EBUS_HDR *hdr, WORD cctm, COUNT cmd, COUNT aux, LCOUNT len);
static VOID print_ehdr(EBUS_HDR *ehdr);
static CHAN_INFO *get_chan_info (WORD  cctm);

static VOID init_sock_fd_set(fd_set *sock_set, INT *max_fd, WORD command);
static LCOUNT retry_read(int sockfd, BYTE *dataptr, LCOUNT data_left);
static LCOUNT retry_write(int sockfd, BYTE *dataptr, LCOUNT data_left);
static VOID release_chan (COUNT chan);
static const char *tc_cmd_name(WORD cmd);
/*************************************************************************************/

void ev_set_msgin(IPC_MSG* new_msgin)
    {
    msgin = new_msgin;

    //aln_rebase -- set up tc_msg here
    DSP_HDR *msg = msgin->rhdr();
    IPC *ipc = msgin->rd_ipc();
    STS sts;
    sts.clear();
    tc_msg.read_msg (ipc, (DSP_MSG*)msg, sts);
    }

IPC_MSG* ev_get_msgin()
    {
    return msgin;
    }


static BOOL ev_ebus_dispatch(SOCK_IPC* socket);

/*-h- BOOL init_comm (VOID) 
** 
**      Init_comm initializes communication between the TC and 
**      the NIC.  It returns YES if successful and NO if it 
**      wasn't. 
*/ 
BOOL init_comm (VOID)
    { 
    STS     sts;   

    //printf("tester name: %s\n", sim_tester_name);
    //printf("tester_dir: %s\n", tester_dir);

/*
**  Connect to nicif eTc service.
*/
    //note: the connection is made in /vobs/src/exec/threads/main_thread.cxx

    /*
    ** On the Sun, the TCP network protocol's Nagle algorithm causes
    ** extreme delays in certain socket communication exchanges.  This is because 
    ** every time two or more messages in a row are written, there is a 50 ms 
    ** delay during which the first messgae is sent and the rest are buffered 
    ** while waiting for the first one's ack.  The ack would usually piggyback 
    ** on a reply, but if there is no reply, then after 50ms, an ack is sent.  
    ** In the meantime, for us, no other data was sent for that 50ms, and we 
    ** might be waiting for a reply to a later (unsent as of yet) message.  So 
    ** we also get bitten by the 50ms delay.  When this happens thousands of times, 
    ** it adds up quickly to become minutes of delay.  The set_opt() routine 
    ** sets the TCP_NODELAY flag (see tcp man page) so that the the write messages 
    ** after the first aren't buffered while waiting for the ack to the first message.
    */
    nicif_sock_ptr->set_opt(sts);
    
/*
**  initialize ENVISION communication(only the shared memory with tps now)
*/
    ev_init_comm (NULL, FALSE);
/* 
**  Create extm shared memory
*/
    create_extm_shm(); 

/* 
**  Create cx shared memory
*/
    create_cx_shm(); 
    
/*
**  Create EBUS socket for TM's to connect to.
*/
    if (using_sim) //only for simulator
        {
        //init the chans to be a 0, the first channel used is 1
        memset(ebus_sock_chans, 0, sizeof(ebus_sock_chans));
        ebus_conn_sock_ptr = MTP_Server_RegisterCallback (eTm, ev_ebus_dispatch);
        // NULL out all channels so we know which are used and unused.
        }
    
    return (YES); 
    }    


/*-h- static VOID init_sock_fd_set(fd_set *sock_set, INT *max_fd, WORD command)
**
**      fd_set     *sock_set -- list of all socket fd's to listen to
**      INT        *max_fd   -- largest fd in set
**      WORD        command  -- says which fd's to add to sock_set
**
**  init_sock_fd_set() is a routine to initialize an fd_set with
**  the fd's specified by the command parameter,
**
**  Current options include SET_DBUS_FD, SET_DEBUG_FD, and SET_EBUS_FD.
**  SET_ALL_FD specifies all of the above to be performed.
*/
static VOID init_sock_fd_set(fd_set *sock_set, INT *max_fd, WORD command)
    {
    *max_fd = 0;
    FD_ZERO(sock_set);
    
    if (command & SET_DBUS_FD)
        {
        // add ENVISION sockets to list of sockets to check
        ev_init_sock_fd_set (sock_set, max_fd);
        }

    if (using_sim) //only for simulator
        {
        if (command & SET_EBUS_CONN_FD)
            {
            // add ebus connection sock to list of sockets to check
            int ebus_conn_fd = ebus_conn_sock_ptr->sid();
            FD_SET(ebus_conn_fd, sock_set);
            *max_fd = LTX_MAX((ebus_conn_fd), (*max_fd));
            }
    
        if (command & SET_EBUS_FD)
            {
            // loop through all possible channels, add active channels to set
            for (int chan=1; chan <= EBUS_CHANNELS; chan++)
                {
                if (ebus_sock[chan] != (SOCK_IPC *)NULL)
                    {
                    int ebus_fd = ebus_sock[chan]->sid() ;
                    FD_SET(ebus_fd, sock_set);
                    *max_fd = LTX_MAX((ebus_fd), (*max_fd));
                    }
                }
            }
        }
    }



/* -h- int wait_for_all_tm_sims_connect()
 *
 *   int   ebus_fd       - the ebus server socket id
 *
 * This function serves as a server accepting code for all TM simulator connection. It behaves like
 * cond_get() but only listen on the ebus_fd socket for TM simulators to connect to eTm service.
 *
 * It ensures all TM simulators will get connected successfully, or if a 5 seconds timeout happens.
 * After this is done, it can go ahead to do inventory.
 *
 * This function is almost the same as the above one but it tuned for used in a thread
 *
 */

int wait_for_all_tm_sims_connect()
    {
    struct timeval timeout = {0, 0};

    if (debug_inventory || debug_pwrup)
        printf("TC: wait for all TM simulators connecting to eTm service ...\n");

    //if (en_timeouts) //enable timeout
    //  timeout.tv_sec = tm_tout * (show_sim_pads ? 2: 1); //if show pads, double the timeout
    //else
        timeout.tv_sec = debug_sims ? 10 : 5; //5 seconds for detect tm sims socket activity

    //debug message
    printf("Enter eTm server loop, waiting for TM sims connect ...\n");    
    //we'll not use timeout, wait forever, let the caller do the timeout
    //need a way to increase the tm simulator connected count
	LTXServiceMask service(eTm);
    MTP_Server_ServerLoop tm_sim_loop(service, NULL, NULL/*&timeout*/); //loop waiting for eTm service
    tm_sim_loop.Start_ServerLoop();

    return 0;    //this is unreachable
    }


/*-h- VOID send_msg (DSP_MSG *msg)
** 
**      DSP_MSG     *msg        - message to send 
** 
**      Sends a DSP_MSG to the TCIF.  Does not assume anything 
**      about acknowledgements or the contents of the message. 
*/ 
VOID send_msg (DSP_MSG *msg)
    { 
    //call tc_msg::put_msg to send out the message
    STS sts(STS_MSG);

    SOCK_IPC *sock = ev_write_ipc_sock(msg->dest, msg->cmd, msg->head);
    if (sock != NULL)
        {
        sts.clear();
        
        tc_msg.put_msg (sock, *msg, sts);
    
        /*    fprintf (stderr, "put_msg TC_MSG.\n");
         */
        
        if (!sts.ok())  
            {
            fprintf(stderr, "Error in send_msg(): %s\n", sts.msg());
            error_exit();
            }
        }
    } 

/*-p-
******************************************************************************
******************************************************************************
**                                                                          **
**  End of DBUS Sun based tc code:  Routines which follow are for simulation  **
**  of the EBUS structure.                                                  **
**                                                                          **
******************************************************************************
******************************************************************************
*/

/*-h- static TEXT *suntc_cmd_name(WORD cmd)
**
**    Sim_cmd_name returns the text for the given simulator command.
*/
static const char *tc_cmd_name (WORD cmd)
    {
    switch (cmd)
        {
        case SIM_SET_TMID:  return ("Set TMID (SIM_SET_TMID)");
        case SIM_SET_HS:    return ("Set Handshake (SIM_SET_HS)");
        case SIM_SET_STS:   return ("Set Status (SIM_SET_STS)");
        case SIM_CMD:       return ("Command (SIM_CMD)");
        case SIM_CKY:       return ("Cookie (SIM_CKY)");
        case SIM_CLR_FAULT: return ("Clear fault (SIM_CLR_FAULT)");
        case SIM_RD_FAULT:  return ("Read fault (SIM_RD_FAULT)");
        case SIM_SEND_AP:   return ("Send AP (SIM_SEND_AP)");
        case SIM_READ_DATA: return ("Read Data (SIM_READ_DATA)");
        case SIM_DATA:      return ("Data buffer (SIM_DATA)");
        case SIM_TM_ACCEPT: return ("TM accepted by TC (SIM_TM_ACCEPT)");
        case SIM_TM_REJECT: return ("TM rejected by TC (SIM_TM_REJECT)");
        default:            return ("Unknown Simulator command");
        }
    }


/*-h- static VOID ebus_wait (VOID)
**
**  ebus_wait() calls select() and blocks, waiting for activity
**  on any ebus socket.
*/                                                                  
static VOID ebus_wait (VOID)
{
    INT    max_fd = 0;
    INT    select_num, err_save;     
    fd_set sock_set;
                                         
    if (debug_ebus)
        {
        printf("EBUS: ebus_wait(): waiting for any ebus activity...\n");
        }

    init_sock_fd_set(&sock_set, &max_fd, SET_EBUS_FD);

    // wait for activity on ANY socket in sock_set
    while ((select_num = select(max_fd+1, &sock_set, (fd_set *)NULL, 
                             (fd_set *)NULL, (struct timeval *)NULL)) < 0)
        {    // select has returned an error
        err_save=errno; //save errno
        if (err_save == EINTR) //not sure if 'select' will automatically restart on signal (SIGUSR1 or SIGPOLL)
            continue;
        else //not because of signal
            {
            printf("EBUS: ebus_wait(); Error in select() call: %d, errno=%d\n",
                   select_num, err_save);
            perror("\tSelect() error");
            tc_reset();
            break; //just to make sure
            }
        }                                                 
    
    if (debug_ebus)
        {
        printf("EBUS: ebus_wait(): ebus activity detected...\n");
        }
    }
    

    

/*-h- static BOOL handle_ebus_event(BOOL *chan_closed)
**
**  handle_ebus_event() dispatches to service routines for all the things
**  that are mediated by the ebus.  If any of them requires the idle
**  loop to be reentered, it returns TRUE, else it returns FALSE.
**
**  BOGOSITY ALERT: This code ALWAYS RETURNS FALSE (NO).  There is absolutely
**  no provision for returning a TRUE (YES) at this time.
*/
static BOOL ev_ebus_dispatch(SOCK_IPC* socket)
    {
    //assign a channel to this socket if not assigned one
    if (ebus_sock_chans[socket->sid()] == 0)
        {
        int chan = 0;
        //assign channel and also do the init handshake
        for (chan=1; chan <= EBUS_CHANNELS; chan++)
            {
            if (ebus_sock[chan] == (SOCK_IPC *)NULL)
                break;
            }
        if (ebus_sock[chan] != (SOCK_IPC *)NULL)
            {
            printf("EBUS: tm_ebus_connect(): Unable to allow EBUS connection: all channels in use.\n");
            return NO; //break loop
            }

        //got a channel
        ebus_sock_chans[socket->sid()] = chan;
        ebus_sock[chan] = socket; //record the socket

        //now do the initial handshake
        BOOL ok = TRUE;
        //increase the connected tm count (this only count if it made the initial
        //connect, does not count if init_tm_comm is ok)
        tm_sims_connected_count++; //do the increase after init_tm_ebus_connect to prevent ealier cancel

        //if not initialized, release the channel
        if (!ok)
            {
            ebus_sock[chan] = NULL;
            release_chan(chan);
            }
        
        return (ok);
        }
    EBUS_MSG msg;
    BOOL check = read_ebus_msg(socket, &msg);
    if (check == YES)
        ebus_command(&msg);
    else
        {
        //error: delete the socket
        ebus_sock[ebus_sock_chans[socket->sid()]] = NULL;
        release_chan(ebus_sock_chans[socket->sid()]);
        //don't delete the socket here, it's handled by MTP_Server/CommandDispatch classes
        //delete socket;
        }
        
    return check; //if check is YES (ok), don't break; otherwise break
}

static BOOL handle_ebus_event(BOOL *chan_closed)
    {
    INT    max_fd=0;
    INT    err_save;
    INT    select_num;     
    BOOL   keep_polling = YES, chan_open;
    COUNT  chan;
    fd_set sock_set, cur_sock_set;
    EBUS_MSG emsg;
    static struct timeval timeout;

    if (debug_ebus & 0x10)
        printf("Entering handle_ebus_event().\n");

    // chan_closed denotes whether we have seen that any TM channels have closed
    *chan_closed = NO;

    // set timeout for select call to do a poll of socket, then return 
    timeout.tv_sec = 0;
    timeout.tv_usec= 0;

    init_sock_fd_set(&sock_set, &max_fd, SET_EBUS_FD);

    while (keep_polling)
        {
        cur_sock_set = sock_set;

        /*
        ** select on JUST ebus sockets, with 0 timeout to poll once to see
        ** whether there are any messages to read.
        */
        while ((select_num = select(max_fd+1, &cur_sock_set, 
                                 (fd_set *)NULL, (fd_set *)NULL, &timeout)) < 0)
            {    // select has returned an error
            err_save=errno;
            if (err_save == EINTR) //not sure if 'select' will automatically restart on signal (SIGUSR1 or SIGPOLL)
                continue;
            else
                {
                printf("EBUS: handle_ebus_event(); Error in select() call: %d, errno=%d\n",
                       select_num, err_save);
                perror("\tSelect() error");
                tc_reset();
                break;
                }
            }

        if (!select_num)  // select_num == 0; ebus socket had no activity.
            {
            return(NO);
            }

        // check all ebus channels for signs of activity
        for (chan=1; chan <= EBUS_CHANNELS; chan++) 
            {
            if ((ebus_sock[chan] != (SOCK_IPC *)NULL) &&
                      (FD_ISSET(ebus_sock[chan]->sid(), &cur_sock_set)))
                {   // handle ebus activity for this tm channel
                /*
                ** First, read in an EBUS_MSG from this channel.
                ** read_ebus_msg() will detect a channel closure here,
                ** handle it, and signal us by returning a NO into chan_open
                */    
                if (debug_ebus)
                    printf("\tEBUS activity on chan %d:\n", chan);
                chan_open = read_ebus_msg(ebus_sock[chan], &emsg);   

                if (!chan_open)  // chan has closed; skip to next tm socket
                    {
                    // set boolean to show that a TM channel has closed
                    *chan_closed = YES;                                 

                    // rebuild set of alive channels to check for activity
                    init_sock_fd_set(&sock_set, &max_fd, SET_EBUS_FD);

                    continue;  // go back to start of loop
                    }
                    
                if (debug_ebus)
                    printf("handle_ebus_event(): Passing ebus message to ebus_command().\n");
                ebus_command(&emsg);
                }
            } 
        }                    
    if (debug_ebus)
        printf("Exiting handle_ebus_event().\n");
    return (NO);
    }       


/*-h- static BOOL read_ebus_msg(COUNT chan, EBUS_MSG *emsg)
**
**      read_ebus_msg() reads an entire EBUS_MSG from socket ebus_sid
**      into the buffer pointed to by *emsg.  If an EOF is detected,
**      it closes the socket, releases the channel, and returns NO,
**      indicating the channel has closed.  Otherwise, if all went well,
**      read_ebus_msg() returns YES;
*/
static BOOL read_ebus_msg(SOCK_IPC* socket, EBUS_MSG* emsg)
{
    STS sts(STS_DIE);
    INT ebus_sid;
    LCOUNT hdr_size, data_size, data_got, data_left;
    BYTE *dataptr;
                 
    if (debug_ebus)
        {
        printf("read_ebus_msg(): reading an ebus_msg:\n");
        }

    ebus_sid = socket->sid();

    // First read in EBUS_HDR
    hdr_size = read(ebus_sid, emsg, EBUS_HDR_SIZE);
    // Did we get all data asked for?
    if ((hdr_size > 0) && (hdr_size < EBUS_HDR_SIZE))  
        {
        data_left = EBUS_HDR_SIZE - hdr_size;
        dataptr = (BYTE *)emsg + hdr_size;
        // keep asking for however much data is left for us to read
        hdr_size = retry_read(ebus_sid, dataptr, data_left);
        }
    if ((hdr_size < 0) || (hdr_size > EBUS_HDR_SIZE))
        { 
        sts.error (UNIX_STS, "read_ebus_msg(): error reading EBUS_HDR("
            "expected = %d, got = %d)\n", EBUS_HDR_SIZE, hdr_size); 
        tc_reset();
        }
    if (hdr_size == 0)  // EOF encountered: socket has closed
        {
        if (debug_ebus)
            printf("read_ebus_msg(): ebus channel closed.\n");
        return (NO);    // tell caller that channel has closed
        }
                             
    // Check amount of data we're supposed to get
    data_size = emsg->hdr.len;
    if ((data_size < 0) || (data_size > (sizeof(EBUS_MSG) - EBUS_HDR_SIZE)))
        {
        print_ehdr(&(emsg->hdr));
        sts.error (UNIX_STS, "read_ebus_msg(): data size (0x%X) invalid.\n", data_size);
        tc_reset();
        }                                   

    // If any data to read, read it now.
    if (data_size) 
        {
        data_got = read(ebus_sid, emsg->data, (unsigned)data_size);  // get rest of data
        // Did we get all data asked for?
        if ((data_got > 0) && (data_got < data_size))  
            {
            data_left = data_size - data_got;
            dataptr = (BYTE *)(emsg->data) + data_got;
            // keep asking for however much data is left for us to read
            data_got = retry_read(ebus_sid, dataptr, data_left);
            }
        if ((data_got < 0) || (data_got > data_size))
            { 
            sts.error (UNIX_STS, "read_ebus_msg(): error reading EBUS data.\n"); 
            tc_reset();
            }
        if (data_got == 0)  // EOF encountered: socket has closed
            {
            if (debug_ebus)
                printf("read_ebus_msg(): ebus channel closed.\n");
            return (NO);    // tell caller that channel has closed
            }
        }               
    
        if (debug_ebus)
            {      
            printf("Receieved message:\n");
            printf("Exiting read_ebus_msg().\n");
            }

    return (YES);  // channel is still open
    }

/*-h- VOID send_ebus_cmd(COUNT chan, EBUS_MSG *cmd)
**      
**  Send_ebus_cmd transmits only the header of *cmd on the specified 
**  ebus channel.                                                   
*/ 
static VOID send_ebus_cmd (COUNT chan, EBUS_MSG *cmd)
    {        
    STS sts(STS_DIE);
    size_t wlen=0;
    LCOUNT data_left=0;
    BYTE *dataptr;

    if (debug_ebus)
        {
        printf("send_ebus_cmd(): sending an ebus_hdr:\n");
        print_ehdr(&(cmd->hdr));
        }
                                                                  
    /*
    ** The data length must be zero, because the TM side will hang waiting
    ** for the rest of the data if a nonzero length is sent.
    */
    if (cmd->hdr.len != 0) 
        {
        sts.error(STS_ERROR, "send_ebus_cmd(): invalid data length: %d", cmd->hdr.len);
        tc_reset();
        }

    // write the header
    wlen = write(ebus_sock[chan]->sid(), cmd, EBUS_HDR_SIZE);            
    // Did we send all data?
    if ((wlen > 0) && (wlen < EBUS_HDR_SIZE))  
        {
        data_left = EBUS_HDR_SIZE - wlen;
        dataptr = (BYTE *)cmd + data_left;
        // keep asking for however much data is left for us to read
        wlen = retry_write(ebus_sock[chan]->sid(), dataptr, data_left);
        }
    // check for errors
    if (wlen < 0) 
        {
        sts.error(UNIX_STS, "send_ebus_cmd(): error writing message of size %d\n", EBUS_HDR_SIZE); 
        tc_reset();
        }
    if (debug_ebus)
        {
        printf("Exiting send_ebus_cmd().\n");
        }
    }


/*-h- LCOUNT retry_read(int sockfd, BYTE *dataptr, LCOUNT data_left)
**
** keeps attempting to read data_left bytes into buffer dataptr,
** until it gets it all, or detects a read error or socket close
** It returns either the error code, a 0 for socket close, or the amount
** of bytes read.
*/
static LCOUNT retry_read(int sockfd, BYTE *dataptr, LCOUNT data_left)
    {
    LCOUNT data_got=0, data_total=0;

    // keep asking for however much data is left for us to read
    while (data_left > 0)  
        {
        data_got = read(sockfd, dataptr, (int)data_left);
        if (data_got > 0)  
            {
            // update to account for new data read
            data_left -= data_got;
            data_total += data_got;
            dataptr += data_got;
            } 
        else  
            {
            /*
            ** data_got <= 0; either an error, or socket closed
            ** so just break out of loop and return
            */
            break;
            }
        }

    if (data_left)
        return data_got;  // not all data read: this will have <= 0. error value
    else
        return data_total;  // all data gotten, return num bytes read
    }


/*-h- LCOUNT retry_write(int sockfd, BYTE *dataptr, LCOUNT data_left)
**
** keeps attempting to send data_left bytes from buffer dataptr,
** until it send it all, or detects a write error (< 0).
** It returns either the error code, or the amount of bytes sent.
*/
static LCOUNT retry_write(int sockfd, BYTE *dataptr, LCOUNT data_left)
    {
    LCOUNT data_sent, data_total=0;

    // keep asking for however much data is left for us to read
    while (data_left > 0)  
        {
        data_sent = write(sockfd, dataptr, (int)data_left);            
        if (data_sent >= 0)  
            {
            // update to account for new data sent
            data_left -= data_sent;
            data_total += data_sent;
            dataptr += data_sent;
            } 
        else  
            {
            /*
            ** data_sent < 0;  error has occurred,
            ** so just break out of loop and return
            */
            break;
            }
        }

    if (data_left)
        return data_sent;  // not all data read: this will have < 0: error value
    else
        return data_total;  // all data gotten, return num bytes sent
    }


/*-h- static VOID release_chan (COUNT chan)
**        COUNT chan;   -- channel to release
**    
**    Release_chan scans through the channel table and releases any
**    record it finds for that channel
*/                                     
static VOID release_chan (COUNT chan)
    {
    FAST CHAN_INFO   *ci;
    FAST COUNT        i;
         DEV_ENT     *dev_ptr;

    for (ci = tm_chan, i = 0; i < CHAN_TBL_SIZE; ci++, i++)
        if (ci->chan == chan)
            {
            if (debug_ebus)
                printf ("Channel %d for tm type %s (bank %d) released.\n", 
                        chan, tmid_to_tmname (ci->devp->tmid), ci->devp->bank);
            //since it is releasing the channel (i.e. the tm is terminating),
            //it shouldn't display this as a warning - yux 03/26/2004
            //pr ( P_BTUP, "    WARNING - %s TM simulator TERMINATED.\n", 
            //        tmid_to_tmname (ci->devp->tmid) );
            ci->chan = 0;
            ci->sts  = 0;
            ci->hs   = 0;
            ci->dst  = 0;
            ci->len  = 0;
            /* 
            ** make sure the system knows that the TM died if it is in a wait
            */
            gen_fault (TC_TM_NOT_READY, 0);
            break;
            }

    //if didn't find it, just return
    if (i == CHAN_TBL_SIZE)
        {
        pr (P_BTUP, "Warning: release_chan did not find chan %d in tm_chan table!\n", chan);
        return;
        }
    /* 
    ** Note that the TM is no longer "loaded" in the resource table.
    */
    dev_ptr = &(resources.restab[ci->devp->tmid]);
        if (dev_ptr && (dev_ptr->data_space) == (BYTE *)ci)
            {
            tm_mark_loaded (dev_ptr, NO);  /* ci->devp->loaded = NO; for all heads */
            dev_ptr->flt_code   = STS_OK;
            dev_ptr->data_space = NULL;
            }

    ci->devp = NULL;
    gen_mc_resources ();    /* to remove it from the list(s). */
    return;
    }


/*-h- static CHAN_INFO *get_chan_info(WORD cctm)
**    
**    Get_chan_info decodes cctm, returning the address of the correct
**    entry in the channel info array, or NULL if cctm is does not correspond
**    to a TM with sim connection.
*/
static CHAN_INFO *get_chan_info (WORD  cctm)
    {
    FAST CHAN_INFO  *ci = NULL; 
    WORD            tmid;
    HEAD_ID_TYPE    hd = 1;
    
    tmid = cctm_to_tmid (cctm);

    if (((resources.restab[tmid]).base.bptr) == 0)
        {
        ci = ChanInfo_For_TM_Dev(&(resources.restab[tmid]));
        }
    
    if (ci != NULL)
        {
        if (!(ci->chan))
            {
            ci = NULL;
            }
        }
    return (ci);
    }
                                             

/*-h- static VOID fmt_ebus_hdr(EBUS_HDR *hdr, WORD cctm, COUNT cmd, COUNT aux,LCOUNT len)    
 *    
 *    Fmt_ebus_hdr formats the ebus_header at hdr.
 */                     
static VOID fmt_ebus_hdr(EBUS_HDR *hdr, WORD cctm, COUNT cmd, COUNT aux, LCOUNT len)
    {
    hdr->cctm = cctm;
    hdr->eoc  = YES;
    hdr->cmd  = cmd;
    hdr->aux  = aux;
    hdr->len  = len;
    hdr->sts  = SIM_STS_OK;
    }


/*-h- static VOID ebus_command (EBUS_MSG *ebuf)
 *        EBUS_MSG *ebuf;   --  points to the EBUS_MSG containing cmd to do.
 *    
 *    Ebus_command handles all incoming simulator ebus-based commands.
 *
 *    06-08-89  JFS     added FAULT handling.
 */
static VOID ebus_command (EBUS_MSG *ebuf)
    {   
    CHAN_INFO  *ci;  
    LCOUNT      l;
    EBUS_MSG    eb;
    LWORD       status, flags;
    DEV_ENT    *dp;


    if (debug_ebus)
        {
        printf("Entering ebus_command().\nProcessing ebus command:\n");
        print_ehdr(&(ebuf->hdr));
        }
        
    if (!(ci = get_chan_info (ebuf->hdr.cctm)))
        {
        if (debug_ebus)
            printf ("No info for cctm 0x%04x\n", ebuf->hdr.cctm);
        return;
        }

    switch (ebuf->hdr.cmd)
        {
        case SIM_SET_STS:                                            
            if (debug_ebus || debug_msg)
                {
                printf("---> SIM_SET_STS recieved.\n");
                }
            ci->sts = (ebuf->hdr.aux & 0xFF) << 8; // ENDIAN_ISSUE ?
            if (ebuf->hdr.aux & NMI_BIT)    
                {
                if (debug_ebus || debug_msg)
                    {
                    printf ("> NMI received from %s (0x%04x).\n", 
                                    tmid_to_tmname (ci->devp->tmid), ebuf->hdr.cctm);
                    printf("\tAsking sim to transmit fault code:\n");
                    }
/*
**  Handle FAULTS from TMs as bit is posted.  First, we tell the TM to send the
**  fault code and clear itself out.  It will respond and transmit a separate 
**  SIM_RD_FAULT message back.  The posting of the FAULT will occur in this 
**  routine asynchronously.
*/
                fmt_ebus_hdr (&(eb.hdr), ebuf->hdr.cctm, SIM_RD_FAULT, 0, 0);
                send_ebus_cmd (ci->chan, &eb);
                }
            break;                            

        case SIM_RD_FAULT:
            /*  
            **  TM is responding to our earlier request, so post its FAULT, 
            **  resynchronize with it and call gen_fault ();
            */
            if (debug_ebus || debug_msg)
                {
                printf("---> SIM_RD_FAULT recieved.\n");
                }
            status = ebuf->hdr.sts;
            flags  = *(LWORD *)ebuf->data;
            if (status == PH_HALT)
                status = INTP_HALT;
            gen_fault (status, flags);

            /*  JFS 9-19-89     If no head is currently set, use the resource table for
            **                  head 1
            **
            **  FLB 8-01-91 ?????
            */
            dp = ci->devp;

            dp->flt_code = status;

            fmt_ebus_hdr (&(eb.hdr), ebuf->hdr.cctm, SIM_CMD, RESYNCH_MASK, 0);
            send_ebus_cmd (ci->chan, &eb);
            if (!(flags & FLT_NO_RELOAD))
                {
                if (debug_msg)
                    printf ("> %s driver must be reloaded -- removed from resources.\n",
                            tmid_to_tmname (ci->devp->tmid)) ;
                            
                dp->loaded = NO ;
                if (debug_msg)
                    printf("> NMI handler should be generating hw all list\n");
                /** gen_hw_all(); **/
                if (debug_msg)
                    printf("> NMI handler should be generating sys all list\n");
                /** gen_sys_all(); **/
                }
            if (debug_msg)
                printf("> Returning from NMI handler\n");
            break;

        case SIM_SET_HS:
            if (debug_ebus/* || debug_msg*/)
                {
                printf("---> SIM_SET_HS recieved.\n");
                }
            ci->hs = (ebuf->hdr.aux & 0xFF);
            break;

        case SIM_DATA:              /*  Result of a request for data (tc_dma) */
            if (debug_ebus || debug_msg)
                {
                printf("---> SIM_DATA recieved.\n");
                }
            if (ci->len && ci->dst) /* expecting more data for this tm ?      */
                {
                l = (ebuf->hdr.len);
                l = (l > ci->len ? ci->len : l);
                cpw (l, ebuf->data, ci->dst);
                if (ebuf->hdr.eoc)   /* No more data to be gotten ! */
                    {
                    ci->dst = NULL;
                    ci->len = 0;
                    }
                else
                    {
                    ci->dst += l;
                    ci->len -= l;
                    }
                }      
            else
                {
                if (debug_ebus)
                    {
                    printf ("Discarding unexpected data from tm (%s)\n",
                         tmid_to_tmname (ci->devp->tmid));
                    printf("Exiting ebus_command().\n");
                    }
                }
            if (debug_ebus)
                {
                printf("Exiting ebus_command().\n");
                }
            return;

        default:
            if (debug_ebus || debug_msg)
                {
                printf ("Unexpected: %s\n", tc_cmd_name (ebuf->hdr.cmd));
                printf("Exiting ebus_command().\n");
                }
            return;
        }          
    if (debug_ebus) 
        {
        printf("New status for %s: (%04X)\n", tmid_to_tmname(ci->devp->tmid), 
                (ci->hs | ci->sts));
        printf("Exiting ebus_command().\n");
        }
    }                 
                                   

/*-h- static VOID print_ehdr(EBUS_HDR *ehdr)
**
**    Prints out an EBUS_HDR.
*/                          
static VOID print_ehdr(EBUS_HDR *ehdr)
    {
    printf("Header:\n");
    printf("\tcctm: 0x%04X\n\teoc: %c\n\tcmd: %s (0x%04X)\n"
            "\taux: %d\n\tlen: %ld\n\tsts: 0x%04lX\n",
            ehdr->cctm, ((ehdr->eoc) ? 'T' : 'F'), tc_cmd_name(ehdr->cmd), 
            ehdr->cmd, ehdr->aux, ehdr->len, ehdr->sts);
    }


/*-p-***************************************************************************
********************************************************************************                                           
**                                                                            **
**  Second level routines. (apdisp, etc use this interface )                  **
**                                                                            **
********************************************************************************                                           
********************************************************************************                                           
*/


/*-h- WORD tm_status(DEV_ENT *tm)
**
**        DEV_ENT *tm;  - pointer to DEV_ENT for the TM whose status is to 
**                        be returned.
**        
**    tm_status calculates and returns the current status/hs mask for a TM.  If
**    the TM is not in the channels already connected,  simply returns zero:
**    NOTE: should generate a TC_TM_NOT_PRESENT fault.
**          handle_ebus_event is called to allow needed status/hs bits to change!
**    USERS BEWARE that TM_BAD_BIT is returned when the addressed TM is NOT PRESENT.
*/
WORD tm_status (DEV_ENT *tm)
    {
    if (!using_sim) //tester
	return ((volatile WORD)(*((tm)->base.bptr)));

    //simulator code
    FAST CHAN_INFO *ci;
    BOOL tm_closed;  // Not useful here, but needed to pass in to handle_ebus_event
    
    if (debug_ebus & 0x10)
        {
        printf("Entering tm_status().\n");
        }

    ci = ChanInfo_For_TM_Dev(tm);
    if (ci == NULL)
        {
        /** gen_fault(TC_TM_NOT_PRESENT, NULL); **/
        if (debug_ebus) 
            {
            printf("TM (0x%X) not present (tm_status)\n", tm->tmid);
            printf("Exiting tm_status().\n");
            }
        return (TM_BAD_BIT);
        }
    else
        {                            
        if (debug_ebus & 0x10)
            {
            printf("Waiting for handshake...\n");
            }
        handle_ebus_event(&tm_closed);
        if (debug_ebus & 0x10)
            {
            printf("Exiting tm_status().\n");
            }
        return (ci->sts | ci->hs);
        }
    } 


/*-h- WORD tm_status_wait(DEV_ENT *tm)
**
**        DEV_ENT *tm;  - pointer to DEV_ENT for the TM whose status is to
**                        be returned.
**
**    tm_status_wait calculates and returns the current status/hs mask for a TM.  If
**    the TM is not in the channels already connected,  simply returns zero:
**    NOTE: should generate a TC_TM_NOT_PRESENT fault.
**          handle_ebus_event is called to allow needed status/hs bits to change!
**    USERS BEWARE that TM_BAD_BIT is returned when the addressed TM is NOT PRESENT.
**
**    tm_status_wait() is similar to tm_status(), but it calls ebus_wait() before
**    handle_ebus_event().
*/
WORD tm_status_wait(DEV_ENT *tm)
    {
    FAST CHAN_INFO *ci;
    WORD tm_sts;
    BOOL tm_closed;  // Not useful here, but needed to pass in to handle_ebus_event

    if (debug_ebus & 0x10)
        {
        printf("Entering tm_status_wait().\n");
        }

    ci = ChanInfo_For_TM_Dev(tm);
    if (ci == NULL)
        {
        /** gen_fault(TC_TM_NOT_PRESENT, NULL); **/
        if (debug_ebus)
            {
            printf("TM (0x%X) not present (tm_status_wait)\n", tm->tmid);
            printf("Exiting tm_status_wait().\n");
            }
        return (TM_BAD_BIT);
        }
    else
        {
        if (debug_ebus & 0x10)
            {
            printf("Waiting for handshake...\n");
            }
        tm_sts = (ci->sts | ci->hs);
        /* 
        ** Make sure that the bits we might be checking the status on aren't already
        ** set, before we wait for them & hang...
        */
        if (!(tm_sts & (COOK_RDY_BIT | (MEMORY_BITS) | TM_RDY_BIT | TM_BAD_BIT)))
            {
            ebus_wait();
            }
        handle_ebus_event(&tm_closed);
        if (debug_ebus & 0x10)
            {
            printf("Exiting tm_status_wait().\n");
            }
        return (ci->sts | ci->hs);
        }
    }


/*-h- VOID tc_dma(WORD *dst, DEV_ENT *tm, LWORD len)
 * **        WORD    *dst;    -   where data is to go
 * **        DEV_ENT *tm;     -   which tm it comes from
 * **        LWORD    len;    -   how many WORDS to get
 * **
 * **    Tc_dma sends out a SIM_READ_DATA command and gets back one or more
 * **    SIM_DATA commands until the amount of requested data is returned.
 * */
VOID tc_dma(WORD *dst, DEV_ENT *tm, LWORD len)
    {
#ifdef M64BIT_UNUSED_CODE
#endif // M64BIT_UNUSED_CODE
    }



/*-h- VOID send_tm_cmd (DEV_ENT *tm, WORD cmd)
**        DEV_ENT  *tm;     --  who gets it
**        WORD      cmd;    --  the command
**    
**    Send_tm_cmd transmits a COMMAND mode command to a tm
**    NOTE:   06-09-89 JFS Clearing handshake bits when a command is
**                         transmitted, instead of waiting for the reply
**                         from the TM (now redundant)
*/
VOID send_tm_cmd (DEV_ENT *tm, WORD cmd)
    {
#ifdef M64BIT_UNUSED_CODE
#endif // M64BIT_UNUSED_CODE
    }
     

/*-h- VOID send_tm_data(DEV_ENT *tm, WORD reg, WORD *ap, LCOUNT len)
**        DEV_ENT  *tm;     --  who gets it
**        WORD      reg;    --  which port reg
**        WORD     *ap;     --  what they get
**        COUNT     len;    --  how much
**    
**    Transmits data to the indicated TM port register to simulate tm_dma.
*/
VOID send_tm_data (DEV_ENT *tm, WORD reg, WORD *ap, LCOUNT len)
    {
    if (debug_ebus)
        {
        printf("Entering send_tm_data().\n");
        }

    switch (reg)
        {
        case ACTION_PKT_DATA:
            break;
        default:
            gen_fault (TC_SIM_BAD_TM_REG, NO);
            break;
        }

    if (debug_ebus)
        {
        printf("Exiting send_tm_data().\n");
        }
    }                            


/**************************************************************************/



/*-h- INT Is_sim_already_running(TEXT *pname, TEXT *tname)
**
**  TEXT *pname        process name to be look up
**  TEXT *tname        tester name to be look up
**
**  Examine the process passed by the *name argument
**  is already running.
**  If not runnging, return with 0
**   Otherwise, pid
**/
INT Is_sim_already_running(TEXT *pname, TEXT *tname)
    {
    if (!using_sim) //tester version
        return NO;

    //simulator version
    INT     pid = 0;
    FILE   *ptr = NULL ;

    TEXT    one_ln[255] = "" ;
    TEXT    ps_arg[255] = "" ;
    INT     ps_pid = 0 ;

    if ((ptr = popen( PSPATH" -e -o pid,args", "r")) != NULL )
        {
        while (fgets(one_ln, 254, ptr) != NULL)
            {
            sscanf(one_ln, "%d %s", &ps_pid, ps_arg);
            if ( strncmp(ps_arg, pname, strlen(pname)) == 0 )
                {
                if ( strstr(one_ln, tname) )
                    {
                    pid = ps_pid ;
                    break; //done
                    }
                }
            }
        pclose(ptr) ;
        }
    return(pid) ;
    }

/*-h- VOID sim_tm_suicide (VOID)
**
**  signals TM's to commit suicide
*/
VOID sim_tm_suicide (VOID)
    {
    //only do it for simulator
    if (!using_sim)
        return;
    
    if (debug_ebus)
        fprintf(stderr, "%s %d: ENTER sim_tm_suicide\n", __FILE__,__LINE__);
    COUNT i;
    FAST CHAN_INFO *ci;

    /*  
    ** send SIGINT signal to TMs ; do not expect a reply *
    */
    for (i=0, ci=tm_chan ; i<(sizeof(tm_chan)/sizeof(CHAN_INFO)) ; i++, ci++)
        {
        if (ci->chan) 
            {
            //don't do the delete socket here, these sockets are registered in mtp_command_dispatch
            //and will be deleted in MTP_Server_DeleteCallback
            //delete ebus_sock[ci->chan];
            kill( ci->pid , SIGINT );
            ci->chan = 0;
            ci->sts  = 0;
            ci->hs   = 0;
            ci->dst  = 0;
            ci->len  = 0;   
            ci->pid  = 0;
            }
        }

    //kill all dpro simulators
    for (i = 0; i < 8; i++)
        {
        if (dpro_pids[i] > 0)
            {
            kill(dpro_pids[i], SIGINT); //dpro simulator exit on SIGINT
            //make sure they die
            int kill_counter = 0;

            while( kill( dpro_pids[i], 0 ) != -1 )
                {
                kill_counter++;
                sleep(1);

                //if we're waiting too long - kill it for good
                if( kill_counter > 5 )
                    {
                    kill( dpro_pids[i], SIGKILL );
                    break;
                    }
                }
            }
        }

    /*
    ** Let's take this opportunity to shut down all the ebus
    ** sockets by unpublishing the connect socket and then 
    ** closing them all.
    */
    //if (ebus_conn_sock.service_is_published(sim_tester_name, eTm))
    //  ebus_conn_sock.unpublish_service(sim_tester_name, eTm);
    //ebus_conn_sock.close();
    //delete ebus_conn_sock_ptr;
    }


/*-h- VOID exit_sim (VOID)
**
**  This routine exits the program.  It also signals TM's to commit suicide
*/
VOID tc_reset (VOID)
    {
    /* 
    ** Call sim_tm_suicide() to kill all TMs
    */
    sim_tm_suicide();
        
    // terminate ENVISION communication
    ev_term_comm();    
     
    // Destroy extm Shared Mem
    destroy_extm_shm(); 

    // Destroy cx Shared Mem
    destroy_cx_shm(); 

    //this is done in the main thread terminate_process call
    //MTP_Client::Disconnect(eTc);
    nicif_sock_ptr = NULL;

    sleep (1);
    exit (1);
    }

VOID error_exit (VOID)
    {
    tc_reset();
    }
