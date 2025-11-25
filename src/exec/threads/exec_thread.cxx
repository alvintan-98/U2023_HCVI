//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// exec_thread.cxx  --  
//
// this is the entry point of the runtime execution thread
//////////////////////////////////////////////////////////////////////

#include <X11/Xlib.h>
#include <pthread.h>
#include <include/pr_libs.hxx>
#include <thread_common.hxx>
#include <RunTimeData.hxx>
#include <mtplib/mtp_client.hxx>
#include "Profiler/ProfilerTimer.hxx"
#include <atomic>
#include "comm_utils/TraceLog.h"

int EV_ServerMain(int);
extern EVR_NestLevel evR_nest_level;
extern EVR_DebuggerNestLevel evR_debugger_nest_level;
extern MT_SOCK_IPC *nicif_sock_ptr;

//defined in evtc_main.cxx now
void envision_session_init(int tcid, int progno);
void envision_evtc_exec_init();

extern void exec_cleanup();
extern void process_filelock();
extern void ev_tester_init (int argc, char **argv, int TestHead, boolean init_mem);
extern void ev_setup_X11_error_handlers();

extern Display* DisplayP;
extern Window WindowID;

extern void evSetThreadIndex(int index);

extern int tcid_arg;
extern int progno_arg;

#ifdef __cplusplus
extern "C"
{
#endif


#if defined(__GNUC__)
void gcc_thread_stack_unwind_hack()
{
    // If this thread still thinks it's locked... let's unlock the mutex
    // This doesn't seem like a good idea at all... but it's what it was doing before.
    SharedMemory::Mutex().unlock();
}
#endif
    
//a wrapper used as cleanup handler to call exec_cleanup
void exec_cleanup_handler(void *)
{
    //mask out all signals inside the thread cleanup handler to avoid getting
    //into signal handler again while being cancelled
    sigset_t new_mask, old_mask;
    sigfillset(&new_mask); //all signals
    pthread_sigmask(SIG_SETMASK, &new_mask, &old_mask); //this is not a cancellation point
    
    //make sure no file is locked
    //do this first to make sure no file is locked
    process_filelock();
    
    //cleanup the execution session stuff
    exec_cleanup();
    //ideally we want to close the old display (X connection), but doing
    //that sometimes cause problem, so we don't do it, there will be a small
    //memory leak but that's fine

    //take care of the top level MTP_Server_ServerLoop object
    //when this object is created on thread stack, when the thread cleanup handler
    //get called, there's no guarantee that the stack is still good
    MTP_Server_ServerLoop *top_server = MTP_Server_ServerLoop::Get_MTP_Server();
    if (top_server)
    {
        //printf("Delete the global top execution thread mtp server!\n");
        delete top_server;
    }
    

    //take care of GCC does not work on Solaris, for WS6.2 on Solaris and GCC on Linux, we
    //don't have to worry about this
    //however, on Linux system, if the thread is cancelled while inside signal handler, we
    //still need to worry about this
    if (hr_type != HR_MSG) //non message (exception is not thrown)
    {
#if defined(__GNUC__)
    //On Linux system only if from signal
    if (hr_type == HR_SIGNAL)
        gcc_thread_stack_unwind_hack();
#endif
    }

    //restore the old signal mask (put this at the end of this function)
    //this is not important because in all those cases the thread will be terminated anyway, doing
    //this just to be complete
    pthread_sigmask(SIG_SETMASK, &old_mask, NULL);
}

int loadNewProgram = 0;

void exec_thread_real (void *init)
{   
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
    EVX_SESSION_TYPE chkSessionType = EVX_NO_SESSION_TYPE;

    chkSessionType = MTP_Client::GetSessionType();
    
    // Check if using the same id from the last session
    if (pthread_equal(old_exec_tid, pthread_self())) // mostly likely to happen in FreeBSD thread lib
    {
        pthread_exit((void *)0);
    }
    
    int do_init = reinterpret_cast<intptr_t>(init);

    if (do_init)
        thread_log_print_event("EVTC created exec thread - Thread ID = %lx\n", exec_tid);
    else  // Don't show this message in dataviewer on internal hard reset
        thread_log_event("EVTC created exec thread - Thread ID = %lx\n", exec_tid);

    thread_log_event("EVTC exec thread init parameter address = %p\n", &init) ;

    switch (chkSessionType)
    {
      case EVX_NO_SESSION_TYPE:
        thread_log_event("EVTC_PWRUP has exec thread" ) ;
        break;
    }

    thread_args->tcid = tcid_arg;
    thread_args->progno = progno_arg;

    //do all the initialization just as the old Ev_exec process does, this include all
    //the code in the common envision ltx_main() function and the old Ev_exec tr_main()
    //function
    //note: the session initialzation and clean up are moved in main_thread.cxx just before
    //starting the execution thread on each session. On hard reset, this initialization is
    //not done!
    if (do_init == 1) //do the initialization only if required! (i.e. a new envision session)
    {
        envision_session_init(thread_args->tcid, thread_args->progno);
        // tell envif that utlrt is done initializng.
        extern std::atomic<bool> utlrtDoneInitializing;
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "utlrtDoneInitializing true" << std::endl;
        utlrtDoneInitializing = true;

        envision_evtc_exec_init();
	int bus_tcid = (tr_sp != NULL) ? ((tr_sp -> tester_tcid > 0) ? tr_sp -> tester_tcid : tr_sp -> tcid) : 28;
    	thread_log_event("EVTC exec thread - setting Bus Semaphore mutex memory segment to %d\n", bus_tcid);
    }
    else
    {
        //otherwise it's not a new envision session, it must be because the execution thread
        //crashed and restarted, or it's a hard reset (given out error/warning in error tool - done
        //in signals.cxx)
        //bump the ghost_pid number to force all expression or shmptr re-evaluation
        shmem_struct::BumpghostPid();

        //always open new X display in case the execution thread restarted because of crash
        //or hard reset - yufeng 09/09/2004
        {
            //there may be a limited on how many clients an X server can have, so XOpenDisplay may
            //return NULL, need to check it
            Display *temp = XOpenDisplay(getenv("DISPLAY"));
            if (temp)
                DisplayP = temp; //if valid new connection, setup the pointer
            //else : else we will try to reuse the old connection, hopefully it works ( we don't have a way to handle this yet)
            else if (!DisplayP)
            {
                printf("Error: evtc can not connect to X server, please check your DISPLAY environment variabe - exiting ...\n");
                exit(1); //just exit, don't care, this should never happen
            }
            WindowID = DefaultRootWindow(DisplayP);
            ev_setup_X11_error_handlers();
        }
        
        //do the necessary setup to recover from a hard reset - reestablish communication with tpa
        //comment those code until the hard reset at evtc <--> tpa commnication point reliably works
        /****************************************************
        evS_reset_modes old_reset_flag = tr_sp->reset_flag;
        SharedMemory::lock shmLock;
        int tpa_bit = 1;
        for (int tpa = 0; tpa < MAX_TPA; tpa++, tpa_bit <<= 1)
            if (tr_sp->s_tpa & tpa_bit)
                ev_tpa_resume(tpa); //resume any paused tpa

        // Initializes configuration and other tester specific aspects.
        //ev_tester_init (0, NULL, tr_sp->test_head, FALSE);
        
        tr_sp->reset_flag = EVs_RUN_MODE;
        
        {
            SharedMemory::lock shmLock;
            tr_system_reset(RESET_PWT);  // reset PWT only 
        }
        tr_sp->reset_flag = old_reset_flag; //for hard reset, restore the old flag
        *******************************************************/
    }

    //this is the serverloop, same code from ServerLoop() function in ev_exec.cxx
    //while(TRUE) //this infinite loop of serverloop is really not necessary
    {
        if( loadNewProgram ) EV_CURTP->loadedDefaultDll();
        evR_nest_level = 0;
	evR_debugger_nest_level = 0;
        EV_ServerMain(do_init);
        thread_log_print_event(" %s, %d: ERROR! CONTINUE WHILE NOT AT BREAKPOINT.\n", EV_NS(__FILE__), __LINE__);
    }

    //envision_evtc_exec_finish();
    //envision_session_finish();

    //close thread log file
    thread_log_close();
    
    //just natually return without calling pthread_exit, same results but
    //guarantee to cause thread stack unwind
    return;
}


void *exec_thread (void *init)
{
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
    // Totalview 2020 supports showing thread names
    pthread_setname_np(pthread_self(), "exec_thread");

    thread_log_start() ;

    thread_log_event("EVTC created exec thread - Thread ID = %lx\n", pthread_self());
    thread_log_event("EVTC exec thread init parameter address = %p\n", &init) ;

    //moved the scope of cleanup to be thread global, this way
    //if thread is terminated by throw exeption, when pthread_exit
    //is called the cleanup handler will still be called
    pthread_cleanup_push(exec_cleanup_handler, (void *)0);     

    evSetThreadIndex(EXEC_TINDEX); 	/* tell the library who the thread is */
    if (tr_sp != NULL)
	tr_sp->utl_exec_thread_id = pthread_self(); /* 126655 add service to monitor exec thread id */
    
    // Enable profiler timer in the main thread
    LTXC::bProfilerTimerEnabled = true;

    try {
        exec_thread_real(init);
    } catch (LTXC::Exception::ResetExecution &ex) {
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "reset execution exception caught" << std::endl;
        pr(P_LOG, "Execution thread caught thread exception - terminate!\n");
        pthread_exit((void *)0);
    } catch (std::exception& ex) {
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "exception: " << ex.what() << std::endl;
        pr(P_LOG, "Execution thread caught unexpected exception - terminate!\n");
        pr(P_LOG, ex.what());
        throw ex;
    } catch (...) {
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "non-std exception type seen" << std::endl;
        pr(P_LOG, "Execution thread caught unexpected exception - terminate!\n");
        throw;
    }

    pthread_cleanup_pop(1); //pop and execute if still any, normally this won't happen
    return (void *)0;
}

#ifdef __cplusplus
}
#endif

