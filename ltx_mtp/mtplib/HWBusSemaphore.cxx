//////////////////////////////////////////////////////////////////////
//             Copyright 2006, LTX Corporation, Westwood, MA
//
// Author: Mark Deome
// HWBusSemaphore.cxx  --  
// 
//////////////////////////////////////////////////////////////////////
#include <HWBusSemaphore.h>
#include <errno.h>
#include <sys/types.h>
#include <semaphore.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>

using namespace std;

void HWBusSemaphore::Reset()
{ 
#if EV_ENABLE_HWBUS_SEM
    Counter = 0; 
    NestLevel = 0; 
    UnlockSem();
#endif
}

pthread_mutex_t *HWBusSemaphore::MT = NULL;
int HWBusSemaphore::Counter = 0;
int HWBusSemaphore::Enable = 1000000;		// needs to be high for first access
int HWBusSemaphore::NestLevel = 0;
bool HWBusSemaphore::StaticLocked = false;
int HWBusSemaphore::Tcid = -1;

