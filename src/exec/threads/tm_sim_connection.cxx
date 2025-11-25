//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tm_sim_connection.cxx  --  
//
// This file encapsulate the functions used to start a separate thread
// listening for children TM simulators connection (before we spawn the
// TM simulators, as well as wait for the thread to terminate (when we
// are about to do inventory. The reason we want to use a separate thread
// is that those connections are completely asynchronous, we don't need
// to synchronously wait for those connections, we just need to make sure
// at some point (i.e. before we start inventory) they are connected. Note
// this is only used in simulator, so the speed gain is not that important,
// but on the other hand, this is an excellent example of how useful MT
// can be.
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>
#include <rtm.hxx>

#include "include/pr_libs.hxx"
#include "thread_common.hxx"

//this function is defined in /vobs/ltx_sys/tc/evtc_comm.c, this
//function is not designed around multi-thread, and we don't want to
//expose multi-thread stuff in each subsystem, so we need to wrap it
//to be used for the entry point of a thread
//Note: be careful to make sure these extern references have the exact same
//signatures as their actual declarations (otherwise it is a mismatch and can
//cause problem)
extern int wait_for_all_tm_sims_connect(); //in evtc_comm.c
extern COUNT tm_sims_started_count;
extern COUNT tm_sims_connected_count;

extern void evSetThreadIndex(int index);

#ifdef __cplusplus
extern "C"
{
#endif
void * wait_for_all_tm_sims_connect_thread(void */*arg*/)
{
    evSetThreadIndex(WAIT_TM_SIMS_TINDEX); 	/* tell the library who the thread is */
    
    return (reinterpret_cast<void *>(wait_for_all_tm_sims_connect()));
}
#ifdef __cplusplus
}
#endif

//the thread id
pthread_t wait_tm_sims_tid = 0;
static const int TM_SIMS_WAIT_TIMEOUT = 20; //wait at most 20 seconds for tm sims to connect - should be more than enough


void start_wait_for_all_tm_sims_connect()
{
    //make it system scope (bounded) so it can run with the init thread in parallel (on 2 CPU machine)
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    //pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
    pthread_create(&wait_tm_sims_tid, &attr, wait_for_all_tm_sims_connect_thread, NULL);
    pthread_attr_destroy(&attr); //destroy it after use to prevent memory leak
}


void finish_wait_for_all_tm_sims_connect()
{
    pr(P_LOG, "Wait for all tm simulators finish connecting to evtc ...\n");
    void *join_status = 0;
    int waited_time = 0;
    int err = 0;

    //first test if the thread is still running (it should be looping forever until canceled by this
    //thread

  // Only do when this thread exists - i.e., wait_tm_sims_sid != 0
  if (wait_tm_sims_tid != 0)
  {
    if (thread_alive(wait_tm_sims_tid))
    {
        //we'll wait at most 10 seconds for it, which is more than enough for all
        //TM simulators connection
        while ((tm_sims_connected_count < tm_sims_started_count) && (waited_time < TM_SIMS_WAIT_TIMEOUT))
        {
            pr(P_LOG, "evtc: %d tm sims are connected (total = %d), wait ...\n",
                   tm_sims_connected_count, tm_sims_started_count);
            sleep(1);
            waited_time++;
        }
        //if we reached here, either it's because all are connected or we have waited long enough
        if (waited_time == TM_SIMS_WAIT_TIMEOUT)
        {
            //stop here for debug
            pr(P_BTUP, "Error: a %d second timeout happens while waiting for all TM simulators to connect ...\n",
               TM_SIMS_WAIT_TIMEOUT);
        }

        //note: we can not cancel the thread right away, the tm is connected does not mean it has finished communicating
        //so wait for a couple of seconds until there's no activity
        sleep(2); //wait a couple of seconds for the thread to finish
        
        //cancel the thread, if it is still busy, it should be blocked on 'select' call, which is a
        //cancellation point
        //do the cancel only if not all sims are connected yet, otherwise it should finish normally
        //if (tm_sims_connected_count < tm_sims_started_count)
        {
            err = pthread_cancel(wait_tm_sims_tid);
            //if got error trying cancel it, print error and continue
            if (err)
            {
                char szError[1024];
                pr(P_BTUP, "Error trying to cancel the thread (%s: %x) that is waiting for all TM simulators to connect - %s\n",
                   "wait_for_tm_sims_connect", wait_tm_sims_tid, strerror_r(err, szError, 1024));
                //just leave it alone and continue, can we still join it?
                //return;
            }
        }
    }

    // Either it has already died (crashed?) or been canceled by us
    err = pthread_join(wait_tm_sims_tid, (void **)&join_status);

    // Check join status and possibly report error
    if (join_status == 0) //normal exit
    {
        pr(P_LOG, "Thread %s (%x) terminated successfully!\n", 
               "wait_for_tm_sims_connect", wait_tm_sims_tid);
    }
    else if (err == ESRCH)
    {
        //this should not happen
        //pr(P_BTUP, "The thread is already terminated and joined\n");
    }
    else if (join_status == PTHREAD_CANCELED)
    {
        //not all tm simulators are connected and a timeout force it to be cancelled)
        pr(P_LOG, "Thread %s (%x) is canceled successfully!\n", 
               "wait_for_tm_sims_connect", wait_tm_sims_tid);
    }
    else //thread other problems (software problem)
    {
        //0 - timeout
        //1 - errno (exact error is reported by the thread itself)
        //2 - signal (exact signal is reported by the thread itself)
        pr(P_BTUP, "Thread %s (%x) terminated abnormally - status is %d\n", 
           "wait_for_tm_sims_connect", wait_tm_sims_tid, join_status);
    }

    wait_tm_sims_tid = 0;
  }
  
    if (tm_sims_connected_count == tm_sims_started_count)
        pr(P_LOG, "All %d TM simulators are connected!\n", tm_sims_started_count);
    else
        pr(P_BTUP, "Pwrup error: %d TM simulators are started but only %d are connected!\n",
               tm_sims_started_count, tm_sims_connected_count);    
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//
