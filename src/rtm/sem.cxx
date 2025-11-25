
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: sem.cxx

	Created: Ivy Chow  11/29/89

	Purpose: This file provides all the methods for tr_tpa_sem_c,
                 tr_tcif_sem_c, tr_shm_sem_c and tr_sem_c classes. 

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
		<Short entry for each revision, initials, date and nature of change>
	  3-11-90 .MED.	Restructured flow so not to release tpa on shmem allocation.
	  9-22-99  JCP. Added tcif semaphore.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <memory.h>
#include <sys/utsname.h>
#include <rtm.hxx>
#include <unistd.h>
#include <pthread.h>
#include <thread_common.hxx>
#include <atomic>

namespace SharedMemory
{
    std::atomic<bool> & ProcessLocked();
}

// This check lets the entire process continue if a single thread holds the mutex...
// this is unsafe and bad, but required right now due to the way drivers, bifs, and others
// expect to be able to use shared memory from their worker threads.
// At least the mutex itself will still block per-thread...
tr_check_shm_sem_c::tr_check_shm_sem_c(const char*filename, int line_num)
{
   int using_VMemory( void );
   if( !SharedMemory::ProcessLocked().load() && !using_VMemory() )
      ProcessFailedCheck(filename, line_num);
}

tr_check_shm_sem_c::~tr_check_shm_sem_c()
{
}

void
tr_check_shm_sem_c::ProcessFailedCheck(const char* file, int line)
{
    if (tr_error_handler(FATAL,RTM,TR,"NOSHMSEM",0,file,line) == -1)  {
	// if no error handler, then use fprintf() to convey error message
	fprintf(stderr,"Check shmem semaphore failed. FILE=%s, LINE=%d\n", EV_NS(file), line);
	tr_cleanup();
    }
}
    
/* ***************************************************************************** */

static __thread int evThrIndex = -1;
static long evThrIDs[NUM_TINDEXS] = { -1 };

int evGetThreadIndex()
{
    return evThrIndex;
}

void evSetThreadIndex(int index)
{
    if ((index >= 0) && (index < NUM_TINDEXS)) {
    	evThrIndex = index;
	evThrIDs[index] = pthread_self();
    }
}

bool evInExecThread()
{
    return (evThrIDs[EXEC_TINDEX] == pthread_self()) ? true : false;
}

extern int ev_i_am_evtc;
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;

ev_exec_thread_only::
ev_exec_thread_only(const char *str) : thread_index(evThrIndex)
{
    if ((ev_i_am_utlrt || ev_i_am_evtc || ev_i_am_evrt) && (thread_index != EXEC_TINDEX)) {
	char buff[1024];
	sprintf(buff, "Attempt to %s from within %s thread. This operation is only supported in the exec thread.",
		EV_NS(str), "a background cadence");
	ev_RuntimeFault(0, buff);
    }
}

ev_exec_thread_only::
~ev_exec_thread_only()
{
}

/* ***************************************************************************** */

extern int ev_i_am_evtc;
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;
extern bool LtxSoftwareUnitTest;

/* ***************************************************************************** */

#define EVm_METHOD_STACK_SIZE	128		/* Microflows can get fairly deep in the stack */

struct ev_MethodTrace_t {
    int Num;
    evm_BaseMethod *MList[EVm_METHOD_STACK_SIZE];

    void Init();
    void Push(const evm_BaseMethod &);
    void Pop();
};

void ev_MethodTrace_t::
Init()
{
    Num = 0;
    memset(MList, char(0), sizeof(MList));
}

void ev_MethodTrace_t::
Push(const evm_BaseMethod &method)
{
    if (Num < EVm_METHOD_STACK_SIZE) {
    	MList[Num] = (evm_BaseMethod *)(&method);
	Num++;
    }
}

void ev_MethodTrace_t::
Pop()
{
    Num--;
}


#ifdef  __cplusplus
extern "C" {
#endif
void ev_MethodTrace::
DelMem(void *ptr)
{
    ev_MethodTrace_t *List = (ev_MethodTrace_t *)ptr;
    if (List != NULL) {
	delete List;
    }
}
#ifdef __cplusplus
           }
#endif

ev_MethodTrace::
ev_MethodTrace(const evm_BaseMethod &method)
{
    if (KeyPtr == NULL) {			/* Need a one time initialization */
	KeyPtr = &Key;
	pthread_key_create(KeyPtr, DelMem);
    }
    ev_MethodTrace_t *List = (ev_MethodTrace_t *)pthread_getspecific(Key);
    if (List == NULL) {
        List = new ev_MethodTrace_t;
	List -> Init();
        pthread_setspecific(Key, List);
    }
    List -> Push(method);
}

ev_MethodTrace::
~ev_MethodTrace()
{
    if (KeyPtr == NULL) {			/* Need a one time initialization */
	KeyPtr = &Key;
	pthread_key_create(KeyPtr, DelMem);
    }
    ev_MethodTrace_t *List = (ev_MethodTrace_t *)pthread_getspecific(Key);
    if (List == NULL) {
        List = new ev_MethodTrace_t;
	List -> Init();
        pthread_setspecific(Key, List);
    }
    List -> Pop();
}


pthread_key_t ev_MethodTrace::Key;
pthread_key_t *ev_MethodTrace::KeyPtr = NULL;

