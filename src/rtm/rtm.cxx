/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: rtm.cxx 

	Created: Ivy Chow  11/28/89

	Purpose: This file provides all the methods for tr_rtm_c class. 
                 tr_rtm_c class is defined in rtm.hxx file. sem.cxx,
                 checksem.cxx, and sur_main.cxx are the clients to this
                 file. It also initialize signals and handler error
                 exit.           

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
        <Short entry for each revision, initials, date and nature of change>

        07-26-13    baf    Fully deleted Signal re-direction code to depend on Cosmlib support
                           for proper C++ exception handling and thread support.

        02-25-04    yux    Removed all signal manipulation during semaphore
                           processing for the following reasons:
                           1. We only need to worry about SIGUSR1 (for simulator) or
                           SIGPOLL (for hardware), both of those signal sigaction has
                           the SA_RESTART flag setup, which means a system call been
                           interrupted by the signal will automatically restart and not
                           return errno; for the ones that we are not sure, e.g. 'select',
                           'semop', since we already check errno to see if it's EINTR in
                           a while loop, we don't need to mask any signal
        05-26-00    pal    Removed the call to mail_fatal_error_info()
                           This is now handled by reportCrashTool and
                           no longer done by CrashMailer.

                3/16/04   rrvt     Removed err_cleanup().                                   

 ***************************************************************************/

//#include "cmrpc.hxx"
#include <stdio.h>
#include <sys/types.h>
#include <memory.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/signal.h>
#include <ev_signal.hxx>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <sys/msg.h>
#include <pthread.h>

#include <tpa.h>
#include <rtm.hxx>
#include <mtplib/tcid.hxx>
#include "cosmlib/thread_support/ThreadTagger.h"
#include <atomic>

union semun {
   int val;
   struct semid_ds *buf;
   ushort *array;
   struct seminfo *__buf;
};


#define CLEANUP_TIMEOUT 30       // wait for children to die within 30 seconds
#define FILENAME_LEN   1024

extern char* tr_program_name;
extern int ev_i_am_operator_tool;
extern int ev_i_am_envif;
extern int ev_i_am_resource_keeper;
extern int ev_i_am_evtc;
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;
extern void ev_clean_msg_key();

static int nsem;     // total number of semaphores this process uses

extern char* tr_program_name;

/* Added the following static member initializations for C++3.0   Neela */
int tr_rtm_c::prog_count       = 0;
sembuf tr_rtm_c::pb	       = {0,0,0};
sembuf tr_rtm_c::vb	       = {0,0,0};
int tr_rtm_c::sem_sock	       = 0;
int tr_rtm_c::exit_sig	       = 0;
int tr_rtm_c::msgsock	       = 0;
int tr_rtm_c::my_sock	       = 0;
unsigned int tr_rtm_c::my_port = 0;
int tr_rtm_c::semid	       = 0;
char tr_rtm_c::sembuffer[]     = "";
int tr_rtm_c::sig_code	       = 0;
char *tr_rtm_c::sig_addr	       = NULL;
struct sigcontext *tr_rtm_c::sig_cont   = NULL;

/***********************************************************************
    tr_rtm_c() : constructor
 **********************************************************************/
tr_rtm_c::tr_rtm_c()
{
    prog_count++;
}
/***********************************************************************
    rtm_init() : initialize signals
 **********************************************************************/
extern int tr_sw_test_program;
extern bool LtxUnitTestProgram;
void tr_rtm_c::rtm_init()
{
    TR_DEBUG0(RTM,BIT_0,0,"Enter rtm_init");

    //evtc signal handler is special (because MT), it does not follow this path anymore
    if (!(ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt))
        {
			LTXC::Cosmos::ThreadTagger (LTXC::Cosmos::ThreadTagger::getProcessTagFile())
				<<1<<"rtm_init: skipping signal setup:"
				<<LtxUnitTestProgram<<", "
				<<tr_sw_test_program<<std::endl;

			// Signal setup code fully removed to depend on Cosmlib support 
			//  for proper C++ exception handling and thread control.
        }
	else {
		LTXC::Cosmos::ThreadTagger (LTXC::Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"rtm_init: evXX skipping signal setup:"
			<<tr_sw_test_program<<", "<<LtxUnitTestProgram<<std::endl;
	}

    semid = 0;
    my_sock = 0;
    sem_sock = 0;
    msgsock = 0;
    my_port = 0;
    memset(sembuffer,0,sizeof(sembuffer));
    child = 0;
    
    TR_DEBUG0(RTM,BIT_0,0,"End rtm_init()");
}
extern const char *ltx_transform_path(const char *);
/*****************************************************************************
     rtm_exit() : responsible for all system resources cleanup.
 ****************************************************************************/

namespace SharedMemory
{
  std::atomic<bool> & ProcessLocked();
}
void tr_rtm_c::rtm_exit(int errcode)
{
    //check if shared memory is removed already to prevent unnecessary calls
    if (!tr_sp)
       return; 

    extern void EV_RmGhostMsgId();
    // extern void ev_on_exit_metrics(int sig);

    //note: make exit_once static so this function will only be called once
    //per process, however, this does not apply to EvTC, where the execution thread
    //can exit multiple times, each time it has to call this function - yux 11/15/2002
    static boolean exit_once = FALSE;

    TR_DEBUG0(RTM,BIT_8,0,"Enter rtm_exit()");
    if (exit_once == TRUE) return;

    if (!(ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt)) //only turn on the safe guard if it's not EvTC
        exit_once = TRUE;    // a device to prevent infinite loop.
    // Remove all system resources here
    TR_DEBUG0(RTM,BIT_8,0,"In rtm_exit(): do metrcs");

    // save tester name and tcid for reporting purpose
    char tshost[HOSTLEN];
    memset(tshost,0,HOSTLEN);
    strcpy(tshost, EV_NS( tr_sp->tshost ));
    int tcid = tr_sp->tcid;
    int is_syntax_checked( void );

    // ev_on_exit_metrics(exit_sig);  // Print some software testing information
    if (exit_sig == SIGSEGV) 
        fprintf(stderr,"%s is killed by SIGSEGV signal\n", EV_NS(tr_program_name));
    else if (exit_sig == SIGBUS) 
        fprintf(stderr,"%s is killed by SIGBUS signal\n", EV_NS(tr_program_name));

    // Tell the operator what to do when one of the tools crashes.
    // This message contains the path to xml log files and extra information needed for
    // navigation in log files.
    if(exit_sig == SIGSEGV || exit_sig == SIGBUS)
    {
        // Print crash data
        time_t crashDate;
        time(&crashDate);
        std::string tester_name("unknown"),
                    username   ("unknown"),
                    hostname   ("unknown"),
                    ltx_testers("unknown");

        char *tmpP = (tr_sp) ? (tr_sp->tester_name) : getenv("LTX_TESTER");
        char tmpB[1024];

        if(tmpP)
            tester_name = tmpP;

        tmpP = (char *) ltx_transform_path("/ltx/testers"); 
        if(tmpP)
            ltx_testers = tmpP;

        getlogin_r(tmpB, 1024);
        username = tmpB;

        gethostname(tmpB, 1024);
        hostname = tmpB;

        std::cerr << std::endl
            << "If you feel that this error is a bug, please send xml log files from "
            << ltx_testers << "/" << tester_name << "/user_data/ "
            << "and following details to Xcerra support." << std::endl
            << "Crash details" << std::endl
            << "Tool  :\t"   << EV_NS(tr_program_name) << std::endl
            << "Time  :\t"   << ctime(&crashDate) // Time is used for navigation in XML file
            << "Tester:\t"   << tester_name << std::endl
            << "User  :\t"   << username    << std::endl
            << "Host  :\t"   << hostname    << std::endl;
    }

    if (ev_i_am_operator_tool == 1 || ev_i_am_resource_keeper == 1 ||
        ev_i_am_envif == 1 || is_syntax_checked() ) {    
       // if it is ot, then all resources should be removed
    TR_DEBUG0(RTM,BIT_8,0,"In rtm_exit(): do remove semaphores and shared memory");
        ev_clean_msg_key();

        // release shared memory semaphore if I holds it.
        // SHM_TODO: clean up from rtm exit?
        //if (ev_is_in_shmsem())
           //semop(semid,&vb,1);
            
        EV_RmGhostMsgId(); // ot removes its link to Ghost
        int status,pid;
        pid = (int)getpid();
                           // wait for me
        int ii = 0;
        for (ii = 0; ii < CLEANUP_TIMEOUT; ii++) {    // max waiting time 30 seconds 
            // Can't use wait(), because one child ev_reset never die!
            // remove 5 children each second
            waitpid(-pid,&status,WNOHANG); 
            waitpid(-pid,&status,WNOHANG); 
            waitpid(-pid,&status,WNOHANG); 
            waitpid(-pid,&status,WNOHANG); 
            if (waitpid(-pid,&status,WNOHANG) != -1)  {

                TR_DEBUG1(RTM,BIT_8,0,"In rtm_exit(): ot is waiting for children %d seconds\n",ii);
            }
            else {
                TR_DEBUG1(RTM,BIT_8,0,"In rtm_exit(): waitpid return %d",errno);
               break;
            }
        }

        // Issue uncatchable kill to make sure no remainning processes 
	char filename[FILENAME_LEN];
	char pid_file[FILENAME_LEN];
        sprintf(pid_file,"%s.%d", EV_NS(tr_sp->PidFileName),tr_sp->tcid);

	FILE *fp = fopen(pid_file,"r");
	if (fp != NULL)  {    
	    while (fscanf(fp,"%d %1023s",&pid,filename) != EOF)  {
		if (strcmp(filename,tr_program_name) != 0) {
		    TR_DEBUG1(RTM,BIT_8,0,"In rtm_exit(): kill file %s\n",filename);
		   if ( pid <= 0 )
		      ev_signal(SIGKILL, SIG_IGN);
		    if (pid != getpid())
		    kill((pid_t)pid,SIGKILL);
		}
	    }
            //close the file and remove it
            fclose(fp);
            unlink(pid_file);
	}

        // clean shared memory if it is there
        EV_SharedMemory::Destroy( tr_sp->tcid, 0, NULL );

        // rm shmem semaphore
        union semun tmp_semnu;
        tmp_semnu.val = 0;
        semctl(semid,1,IPC_RMID,tmp_semnu);

   }

   //for EvTC, only exit the thread; for all others, exit the process
   if (ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt)
       {
       //evtc execution thread will manage it's own death :-) yux 11/18/2002
       //pthread_exit ((void *)errcode);
       }
   else
   {
       // A bit of a hack here, but the other option is to really figure out
       // what tr_cleanup and rtm_exit are for and remove them/replace them
       // with more reasonable code that doesn't call exit/_exit
       if (SharedMemory::ProcessLocked())
       {
          SharedMemory::Mutex().unlock();
          SharedMemory::ProcessLocked().store(false);
          SharedMemory::Locked() = false;
       }
       if (tr_sw_test_program != 1 && LtxUnitTestProgram == false)
           exit(errcode);
   }
}    

/****************************************************************************
    ~tr_rtm_c() : do rtm_exit()
 ***************************************************************************/
tr_rtm_c::~tr_rtm_c()
{
    TR_DEBUG0(RTM,BIT_0,0,"Enter tr_rtm_c destructor()");
    if (child == I_AM_CHILD) exit(0); // do not destroy parent's resources
            if (--prog_count == 0)
                rtm_exit(0);
    TR_DEBUG0(RTM,BIT_0,0,"End tr_rtm_c destructor()");
}

//#ifdef __cplusplus
//extern "C" {
//#endif
/***************************************************************************
    tr_cleanup() : do rtm_exit(), called by signal handler routine.
 **************************************************************************/
void tr_cleanup()
{
    static int count = 0;
    TR_DEBUG0(RTM,BIT_0,0,"Enter tr_cleanup()");

    // This was removed because now all error mailing is done by the
    // reportProblemTool.
    // Pal - 05/26/2000
    
    //if ((tr_rtm_c::get_exit_sig() == SIGSEGV) ||
    //	(tr_rtm_c::get_exit_sig() == SIGBUS))
			// This is to send mail to the EV_CRASH_MAILER in the
			// event of a fatal signal o the process.
    //{
    //   if (count++ > 4) exit(1);
    //	char linebuf[32];
    //	char sigbuf[32];
    //	if (tr_rtm_c::get_exit_sig() == SIGSEGV)
    //	    sprintf(sigbuf,"SIGSEGV");
    //	else
    //	    sprintf(sigbuf,"SIGBUS");
    //	sprintf(linebuf,"%d",__LINE__);
    //	mail_fatal_error_info(__FILE__,linebuf,"SIGNAL",sigbuf);
    //}
    
    sur_main_rtm.rtm_exit(1);
}
//#ifdef __cplusplus
//}
//#endif

/********************************************************************************
 *  ev_get_msg_key() : Allocate msg key value from tr_sp msgque_key_map field.
 *                     msgque_key_map is 256 bits data, each bit represents this
 *                     number is used or not. A key is constructed as tcid * 256
 *                     + msgque_key_map smallest bit with 0 value.
 ******************************************************************************/
int ev_get_msg_key()
{
    int key;
    tr_sp->msgque_key_map[0] |= 3;       // BIT 0 and 1 are reserved for tr_error and tpa_server 
    int ii = 0;
    for (ii = 0; ii < TOTAL_MSG_INT; ii++)  {  
       if (tr_sp->msgque_key_map[ii] != 0xffffffff) break;
    }
    if (ii >= TOTAL_MSG_INT) { 
       for (ii = 0; ii < TOTAL_MSG_INT; ii++) 
       fprintf(stderr,"key map %d=%x\n",ii,tr_sp->msgque_key_map[ii]);
    
       tr_error_handler(ERR_FATAL,RTM,TR,"MSGKEYOVERFLOW",0,__FILE__,__LINE__);
    }
    int jj = 0;
    for (jj = 0; jj < sizeof(int)*8; jj++)  {
       if ((tr_sp->msgque_key_map[ii] & (0x00000001 << jj)) == 0)  {
           tr_sp->msgque_key_map[ii] |= (0x00000001 << jj); // set this bit to bar further usage
             break; 
       }
       else TR_DEBUG3(RTM,BIT_8,0,"ii = %d,jj = %d,map=%x\n",ii,jj,tr_sp->msgque_key_map[ii]);
    }
    key = SHMEM_BASE(tr_sp->tcid) + ii * sizeof(int)*8 + jj;     
    return key;
}

void ev_return_msg_key(int key)
{
   int mkey;

   mkey = key - SHMEM_BASE(tr_sp->tcid); 
   int ii = mkey / (sizeof(int)*8);
   int jj = mkey % (sizeof(int)*8);

   TR_DEBUG3(RTM,BIT_8,0, "ii = %d, jj = %d,mkey = %x\n",ii,jj,mkey);
   if (ii < TOTAL_MSG_INT) { 
      tr_sp->msgque_key_map[ii] &= (~(0x00000001 << jj));   // set this bit to 0
      TR_DEBUG3(RTM,BIT_8,0, "ii = %d,jj = %d,map=%x\n",ii,jj,tr_sp->msgque_key_map[ii]);
   }
}

/****************************************************************************
    ev_clean_msg_key() : remove all msg queues
 ***************************************************************************/
void
ev_clean_msg_key()
{
    int key,msgid;
    for (int ii = 0; ii < TOTAL_MSG_INT; ii++)  {
       if (tr_sp->msgque_key_map[ii] != 0) { 
          for (int jj = 0; jj < sizeof(int)*8; jj++)  {
             if ((tr_sp->msgque_key_map[ii] & (0x00000001 << jj)) != 0)  {
                key = SHMEM_BASE(tr_sp->tcid) + ii * sizeof(int)*8 + jj;
                msgid = msgget(key,0666);
                if (msgid != -1)
                   msgctl(msgid,IPC_RMID, NULL);
             }
          }
       }
    }
}

/* ***************************************************************************** */

static void (*evRTFault)(int, const char *) = NULL;

void ev_ReportRuntimeFault(void (*rtf)(int, const char *))
{
    evRTFault = rtf;
}

void ev_RuntimeFault(int sig, const char *str)
{
    if (evRTFault != NULL)
	evRTFault(sig, str);
    else
	tr_cleanup();
}
