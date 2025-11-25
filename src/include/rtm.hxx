#pragma once

#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <signal.h>
#include <pthread.h>
#include <tr_typedefs.h>
#include <tr_error_handler.h>

#include "ShmemMutex.h"

#define I_AM_CHILD             999         // make sure destructor will not do anything

void new_dump_stack(unsigned int pc,unsigned int sp, FILE* file = stderr);
void dump_stack(struct sigcontext *scp, FILE* file = stderr);
extern void ev_rtm_cleanup(int sig);
void tr_cleanup ();
int ev_get_msg_key ();
void ev_return_msg_key (int key);

/* The evGetThreadIndex will give back an integer that can be compared
against the ThreadIndex enum (defined in thread_common.hxx) that will
tell the caller which evtc thread they called this service from. If the
service is called from a process other than evtc, the service will return
a negative 1 (-1). */

int evGetThreadIndex();

/* The ev_exec_thread_only class will bracket a routine as exclusive
for the executive thread of evtc. If one of the other threads call a
service that has an instance of this class defined, a user fault will
be issued and the run time will be halted and reset. */

class ev_exec_thread_only {
public:
    ev_exec_thread_only(const char *service_name = NULL);
    ~ev_exec_thread_only();

private:
    int thread_index;
};

/* The evInExecThread will return true if called from the exec_thread and otherwise will return false. */

bool evInExecThread();

/* ***************************************************************************** */
/* The following is a generic run-time fault interface for the evtc process. This
routine will get called by a FATAL error, by any of the internal asserts, and by a
crash of any of the evtc exec threads (exec, dlog, background). The routine accepts
a parameter that is a signal identifier and a string pointer for an optional error
message. Issuing a zero as the signal will process the error as a generic run-time 
fault. Passing a NULL on the error message will bypass output of the error to the
ErrorTool before doing the hard reset. If this routine is called on any other
process besides the evtc, it will result in a call to tr_cleanup(). */

void ev_RuntimeFault(int sig = 0, const char *str = NULL);

/* ***************************************************************************** */
/* The following class is used to keep track of our user extensible modules so
we can report a crash caused within their code and hopefully get them to fix it.
At this time the extensible modules that we are most concerned about are C++
TestMethods, UserFunctions, UserDlogs, and Microflows which all execute within
the evtc process in either the exec_thread or the dlog thread. */

class evm_BaseMethod;		/* forward reference */

class ev_MethodTrace {
public:
    ev_MethodTrace(const evm_BaseMethod &);
    ~ev_MethodTrace();

private:
    static pthread_key_t Key;
    static pthread_key_t *KeyPtr;

    static void DelMem(void *value);

    ev_MethodTrace();					/* Disable default constructor */
    static void* operator new(size_t);			/* Disable operator new */
    ev_MethodTrace(const ev_MethodTrace &);			/* Disable copy constructor */
    ev_MethodTrace &operator = (const ev_MethodTrace &);	/* Disable operator equal */
};

/* ***************************************************************************** */

class tr_rtm_c
{
private:
    static int prog_count;       // destructor's flag
    static int semid;            // shared memory semaphore id  
    static int my_sock;
    static int sem_sock;         // tpa semaphore sockets
    static int msgsock;
    static unsigned int my_port;   // my port number to communicate with tr_sem_sever
    static char sembuffer[30];   // semaphore utility buffer

    static struct sembuf pb,vb;
    static int exit_sig;
    static int sig_code;         // parameters of exit_sig
    static struct sigcontext *sig_cont; //exit_sig stack information
    static char *sig_addr; //exit_sig stack information
    int child;                   // when child does exit, destructor 
                                 // will not do anything
    int priv_sim_pid[MAX_POSSIBLE_TPA];

public:
    tr_rtm_c();              // constructor
    void rtm_init();         // initialize signals
    void set_exit_sig(int sig) {
         if (exit_sig != SIGSEGV && exit_sig != SIGBUS)
         exit_sig = sig;
    }
    void set_exit_stack(int sig, int code, struct sigcontext *scp, char *addr)
    {
        if (exit_sig != SIGSEGV && exit_sig != SIGBUS) {
            exit_sig  = sig;
            sig_code = code;
            sig_cont  = scp;
            sig_addr = addr;
        }
    } // end set_exit_stack ... 
    void rtm_exit(int errcode);   // release and cleanup resources
    void is_child() {         // yes, I am a child 
        child = I_AM_CHILD;
    }
    ~tr_rtm_c();             // same as rtm_exit. can be executed automatically
    static int query_semid() { return semid; } // 1-31-00 VG
};

extern tr_rtm_c sur_main_rtm;
